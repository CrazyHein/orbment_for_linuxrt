/*
 * server.cpp
 *
 *  Created on: 2026年3月6日
 *      Author: r2h
 */
#include <iostream>
#include <pthread.h>

#include <socket/socket.hpp>
#include <cJSON/cJSON.h>
#include <tools/tools.hpp>
#include <spdlog/fmt/fmt.h>

#include "server.hpp"
#include "../engine/expression/arithmetic_unit/au.hpp"


namespace orb_ilink
{
const char* protocol_server::__listen_routine_name = "ilink_listen";//"ilink_server listening task";
const char* protocol_server::__worker_routine_name = "ilink_work";//"ilink_server working task";

protocol_server::protocol_server(const std::shared_ptr<engine> &e, void* controller, ilink_logger logger, pthread_mutex_t *ext_lock): data_packager(ext_lock), __engine_ptr(e),
		__controller_ptr(controller), __logger(logger)
{
	pthread_mutexattr_t  attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

	try
	{
		auto ret = pthread_mutex_init(&__server_op_mutex, &attr);
		pthread_mutexattr_destroy(&attr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for ilink_server op.");

		__server_buffer_ptr = new uint8_t[server_buffer_size];
	}
	catch(...)
	{
		__clean();
		throw;
	}
}

protocol_server::~protocol_server()
{
	if(status() == SERVER_STATUS_T::RUNNING)
		stop_server();
	__clean();
}

void protocol_server::__clean() noexcept
{
	pthread_mutex_destroy(&__server_op_mutex);
	if(__server_buffer_ptr != nullptr)
		delete[] __server_buffer_ptr;
}

SERVER_STATUS_T protocol_server::status()
{
	SERVER_STATUS_T res;
	pthread_mutex_lock(&__server_op_mutex);
	res = __status;
	pthread_mutex_unlock(&__server_op_mutex);
	return res;
}

void protocol_server::start_server(uint16_t port, int32_t rtimeout, int32_t stimeout, int32_t listen_backlog, int32_t listen_priority, int32_t worker_priority)
{
	__port = port;
	__rtimeout = rtimeout;
	__stimeout = stimeout;
	orb_utility::ms_to_timespec(rtimeout, &__rtimeout_s);
	orb_utility::ms_to_timespec(stimeout, &__stimeout_s);
	__backlog = listen_backlog;
	__listen_priority = listen_priority;
	__worker_priority = worker_priority;

	try
	{
		pthread_mutex_lock(&__server_op_mutex);
		if(__status == SERVER_STATUS_T::RUNNING)
			throw orbment_ex(error_classification_t::orbment, ILINK_SERVER_IS_RUNNING);

		__listen_thread_handle = 0;
		__listen_socket = INVALID_SOCKET_VALUE;

		__listen_socket = orb_utility::socket_create();
		orb_utility::socket_bind_listen(__listen_socket, 0, __port, __backlog);
		auto ret = sem_init(&__worker_sem, 0, 2);
		if(ret != 0)
			throw posix_api_ex(errno, "Fail to initialize semaphore for ilink_server.");

		sem_wait(&__worker_sem);

		pthread_attr_t attr;
		pthread_attr_init (&attr);
		pthread_attr_setinheritsched (&attr, PTHREAD_EXPLICIT_SCHED);
		pthread_attr_setschedpolicy (&attr,SCHED_FIFO);
		sched_param param;
		param.sched_priority = __listen_priority;
		pthread_attr_setschedparam(&attr, &param);

		ret = orb_utility::__pthread_create__(&__listen_thread_handle, &attr, __listen_routine, this);
		pthread_attr_destroy(&attr);
		if(ret == 0)
			pthread_setname_np(__listen_thread_handle, __listen_routine_name);
		else
			throw posix_api_ex(ret, "Fail to create listen_routine task for ilink_server.");

		__status = SERVER_STATUS_T::RUNNING;

		pthread_mutex_unlock(&__server_op_mutex);
	}
	catch(...)
	{
		if(__listen_socket != INVALID_SOCKET_VALUE)
			orb_utility::socket_close_noexcept(__listen_socket);
		__listen_socket = INVALID_SOCKET_VALUE;
		sem_destroy(&__worker_sem);
		__worker_sem = {0};
		pthread_mutex_unlock(&__server_op_mutex);
		throw;
	}

}

void protocol_server::stop_server()
{
	try
	{
		pthread_mutex_lock(&__server_op_mutex);
		if(__status == SERVER_STATUS_T::STOPPED)
			throw orbment_ex(error_classification_t::orbment, ILINK_SERVER_IS_STOPPED);

		__stop_flag.store(true, std::memory_order_seq_cst);

		if(__listen_socket != INVALID_SOCKET_VALUE)
			orb_utility::socket_close_noexcept(__listen_socket);

		sem_post(&__worker_sem);
		pthread_cancel(__listen_thread_handle);
		pthread_join(__listen_thread_handle, nullptr);

		if(_socket_handle != INVALID_SOCKET_VALUE)
			orb_utility::socket_close_noexcept(_socket_handle);
		if(__worker_thread_running == true)
			pthread_join(__worker_thread_handle, nullptr);

		_socket_handle = INVALID_SOCKET_VALUE;
		__listen_socket = INVALID_SOCKET_VALUE;
		__listen_thread_handle = 0;
		__worker_thread_handle = 0;
		__worker_thread_running = false;

		sem_destroy(&__worker_sem);
		__worker_sem = {0};

		__stop_flag.store(false, std::memory_order_seq_cst);
		__status = SERVER_STATUS_T::STOPPED;

		pthread_mutex_unlock(&__server_op_mutex);
	}
	catch(...)
	{
		pthread_mutex_unlock(&__server_op_mutex);
		throw;
	}
}

void* protocol_server::__listen_routine(void *param)
{
	protocol_server* host = (protocol_server*)param;
	orb_utility::IPv4_STRING ip;
	uint16_t port;

	pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, nullptr);
	pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, nullptr);

	while(true)
	{
		sem_wait(&(host->__worker_sem));
		if(host->_socket_handle != INVALID_SOCKET_VALUE)
		{
			orb_utility::socket_close_noexcept(host->_socket_handle);
			host->_socket_handle = INVALID_SOCKET_VALUE;
			pthread_join(host->__worker_thread_handle, nullptr);
			host->__worker_thread_handle = 0;
			host->__worker_thread_running = false;
		}
		if(host->__stop_flag.load(std::memory_order_seq_cst))
		{
			sem_post(&(host->__worker_sem));
			break;
		}
		try
		{
			orb_utility::socket_accept(host->__listen_socket, ip, &port, &host->_socket_handle);
			pthread_attr_t attr;
			pthread_attr_init (&attr);
			pthread_attr_setinheritsched (&attr, PTHREAD_EXPLICIT_SCHED);
			pthread_attr_setschedpolicy (&attr,SCHED_FIFO);
			sched_param param;
			param.sched_priority = host->__worker_priority;
			pthread_attr_setschedparam(&attr,&param);

			auto ret = orb_utility::__pthread_create__(&host->__worker_thread_handle, &attr, __worker_routine, host);
			pthread_attr_destroy(&attr);
			if(ret == 0)
				pthread_setname_np(host->__worker_thread_handle, host->__worker_routine_name);
			else
				throw posix_api_ex(ret, "Fail to create worker_routine task for ilink_server.");
			host->__worker_thread_running = true;
		}
		catch(std::exception&)
		{
			if(host->_socket_handle != INVALID_SOCKET_VALUE)
				orb_utility::socket_close_noexcept(host->_socket_handle);
			host->_socket_handle = INVALID_SOCKET_VALUE;
			sem_post(&(host->__worker_sem));
		}
		sched_yield();
	}
	return 0;
}

void* protocol_server::__worker_routine(void *param)
{
	protocol_server* host = (protocol_server*)param;
	while(true)
	{
		try
		{
			host->__dispatch_host_request(host->__rtimeout_s, host->__stimeout_s);
			sched_yield();
		}
		catch(socket_op_timeout_ex&)
		{
			break;
		}
		catch(...)
		{
			break;
		}
	}
	sem_post(&(host->__worker_sem));
	return 0;
}

void protocol_server::__dispatch_host_request(const timespec &rtimeout, const timespec &stimeout)
{
	int32_t exceptionCode = ORBMENT_OK;
	int32_t recvsendSize = 0;
	PROTOCOL_FRAME_T* frame = (PROTOCOL_FRAME_T*)__server_buffer_ptr;
	uint32_t contentLength = 0;
	cJSON *pJSON = nullptr;
	std::string echo;

	timespec rtimeout_s = rtimeout;
	timespec stimeout_s = stimeout;

	data_recv(__server_buffer_ptr, server_buffer_size, &recvsendSize, &rtimeout_s);
	if (recvsendSize > server_buffer_size)
		throw orbment_ex(error_classification_t::orbment, ILINK_RECV_DATA_TRUNC);
	else if (strncmp(frame->protocol_head.protocolFlag, ILINK_PROTOCOL_FLAG_INFO, ILINK_PROTOCOL_FLAG_SIZE) != 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_INVALID_PROTOCOL);

	switch(frame->function_head.function)
	{
	case PROTOCOL_FUNC_CODE_T::DOWNLOAD:
		contentLength = frame->download_request_head.content_size_in_byte;
		if ((uint32_t)recvsendSize != contentLength + sizeof(PROTOCOL_RECIPE_DOWNLOAD_RSQ_FRAME_T) || contentLength == 0)
		{
			exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_RECV_DATA_CORRUPT);
			__target_log(error_classification_t::orbment, ILINK_RECV_DATA_CORRUPT, __worker_routine_name, "DOWNLOAD");
		}
		else
		{
			*(__server_buffer_ptr + sizeof(PROTOCOL_RECIPE_DOWNLOAD_RSQ_FRAME_T) + contentLength - 1) = '\0';
			try
			{
				pJSON = cJSON_Parse((const char*)(__server_buffer_ptr + sizeof(PROTOCOL_RECIPE_DOWNLOAD_RSQ_FRAME_T)));
				switch (frame->download_request_head.recipe_segment)
				{
				case PROTOCOL_RECIPE_SEGMENT_T::GLOBAL_EVENT:
					__engine_ptr->rcp_add_global_events(pJSON);
					break;
				case PROTOCOL_RECIPE_SEGMENT_T::STEP:
					__engine_ptr->rcp_set_steps(pJSON);
					break;
				case PROTOCOL_RECIPE_SEGMENT_T::SCROLL:
					__engine_ptr->rcp_add_scrolls(pJSON);
					break;
				case PROTOCOL_RECIPE_SEGMENT_T::EXCEPTION:
					__engine_ptr->rcp_set_exception_response(pJSON);
					break;
				default:
					exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_NOT_SUPPORTED_BY_ENGINE);
					__target_log(error_classification_t::orbment, ILINK_NOT_SUPPORTED_BY_ENGINE, __worker_routine_name,
							fmt::format("DOWNLOAD - The specified rcp segment({}) is not supported.", (uint8_t)frame->download_request_head.recipe_segment));
				}

			}
			catch(orbment_ex &e)
			{
				exceptionCode = e.integrated_errorno();
				__target_log(e.classification(), e.errorno(), __worker_routine_name, e.what());
			}
			catch (std::exception &e)
			{
//				std::cout << e.what() << std::endl;;
				exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_CPP_RUNTIME_EXCEPTION);
				__target_log(error_classification_t::orbment, ILINK_CPP_RUNTIME_EXCEPTION, __worker_routine_name, e.what());
			}
			if (pJSON != nullptr)
				cJSON_Delete(pJSON);
			pJSON = nullptr;
		}
		frame->function_head.function = make_response_func_code(frame->function_head.function);
		frame->download_response_head.exception = exceptionCode;
		data_send(__server_buffer_ptr, sizeof(PROTOCOL_RECIPE_DOWNLOAD_RSP_FRAME_T), &recvsendSize, &stimeout_s);
		break;
	case PROTOCOL_FUNC_CODE_T::ECHO:
		if(recvsendSize != sizeof(PROTOCOL_RECIPE_ECHO_RSQ_FRAME_T))
		{
			exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_RECV_DATA_CORRUPT);
			__target_log(error_classification_t::orbment, ILINK_RECV_DATA_CORRUPT, __worker_routine_name, "ECHO");
		}
		else
		{
			try
			{
				switch(frame->echo_request_head.recipe_segment)
				{
				case PROTOCOL_RECIPE_SEGMENT_T::GLOBAL_EVENT:
					echo = __engine_ptr->rcp_global_events_echo(frame->echo_request_head.start_index, frame->echo_request_head.end_index);
					break;
				case PROTOCOL_RECIPE_SEGMENT_T::STEP:
					echo = __engine_ptr->rcp_step_slots_echo(frame->echo_request_head.start_index, frame->echo_request_head.end_index);
					break;
				case PROTOCOL_RECIPE_SEGMENT_T::SCROLL:
					echo = __engine_ptr->rcp_scrolls_echo(frame->echo_request_head.start_index, frame->echo_request_head.end_index);
					break;
				case PROTOCOL_RECIPE_SEGMENT_T::EXCEPTION:
					echo = __engine_ptr->rcp_exception_response_echo();
					break;
				case PROTOCOL_RECIPE_SEGMENT_T::USER_VAR:
					echo = __engine_ptr->rcp_user_variables_echo(frame->echo_request_head.start_index, frame->echo_request_head.end_index);
					break;
				default:
					exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_NOT_SUPPORTED_BY_ENGINE);
					__target_log(error_classification_t::orbment, ILINK_NOT_SUPPORTED_BY_ENGINE, __worker_routine_name,
							fmt::format("ECHO - The specified rcp segment({}) is not supported.", (uint8_t)frame->echo_request_head.recipe_segment));
				}
			}
			catch(orbment_ex &e)
			{
				exceptionCode = e.integrated_errorno();
				__target_log(e.classification(), e.errorno(), __worker_routine_name, e.what());
			}
			catch (std::exception &e)
			{
				exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_CPP_RUNTIME_EXCEPTION);
				__target_log(error_classification_t::orbment, ILINK_CPP_RUNTIME_EXCEPTION, __worker_routine_name, e.what());
			}
		}
		if(exceptionCode == ORBMENT_OK)
		{
			if (echo.size() > echo_size - 1)
			{
				exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_SERVER_OUT_OF_BUFFER);
				__target_log(error_classification_t::orbment, ILINK_SERVER_OUT_OF_BUFFER, __worker_routine_name,
						fmt::format("Not having enough buffer space to store the echo text.({} > {})", echo.size(), echo_size - 1));
				contentLength = 0;
			}
			else
			{
				strcpy((char*)(__server_buffer_ptr + sizeof(PROTOCOL_RECIPE_ECHO_RSP_FRAME_T)), echo.c_str());
				contentLength = echo.size() + 1;
			}
		}
		frame->function_head.function = make_response_func_code(frame->function_head.function);
		frame->echo_response_head.exception = exceptionCode;
		frame->echo_response_head.content_size_in_byte = contentLength;
		data_send(__server_buffer_ptr, sizeof(PROTOCOL_RECIPE_ECHO_RSP_FRAME_T) + contentLength, &recvsendSize, &stimeout_s);
		break;
	case PROTOCOL_FUNC_CODE_T::CLEAR:
		if(recvsendSize != sizeof(PROTOCOL_RECIPE_CLEAR_RSQ_FRAME_T))
		{
			exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_RECV_DATA_CORRUPT);
			__target_log(error_classification_t::orbment, ILINK_RECV_DATA_CORRUPT, __worker_routine_name, "CLEAR");
		}
		else
		{
			try
			{
				switch(frame->clear_request_head.recipe_segment)
				{
				case PROTOCOL_RECIPE_SEGMENT_T::GLOBAL_EVENT:
					__engine_ptr->rcp_remove_global_events(frame->clear_request_head.start_index, frame->clear_request_head.end_index);
					break;
				case PROTOCOL_RECIPE_SEGMENT_T::STEP:
					__engine_ptr->rcp_reset_step_slots(frame->clear_request_head.start_index, frame->clear_request_head.end_index);
					break;
				case PROTOCOL_RECIPE_SEGMENT_T::SCROLL:
					__engine_ptr->rcp_remove_scrolls(frame->clear_request_head.start_index, frame->clear_request_head.end_index);
					break;
				case PROTOCOL_RECIPE_SEGMENT_T::EXCEPTION:
					__engine_ptr->rcp_reset_exception_response();
					break;
				default:
					exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_NOT_SUPPORTED_BY_ENGINE);
					__target_log(error_classification_t::orbment, ILINK_NOT_SUPPORTED_BY_ENGINE, __worker_routine_name,
							fmt::format("CLEAR - The specified rcp segment({}) is not supported.", (uint8_t)frame->clear_request_head.recipe_segment));
				}
			}
			catch(orbment_ex &e)
			{
				exceptionCode = e.integrated_errorno();
				__target_log(e.classification(), e.errorno(), __worker_routine_name, e.what());
			}
			catch (std::exception &e)
			{
				exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_CPP_RUNTIME_EXCEPTION);
				__target_log(error_classification_t::orbment, ILINK_CPP_RUNTIME_EXCEPTION, __worker_routine_name, e.what());
			}
		}
		frame->function_head.function = make_response_func_code(frame->function_head.function);
		frame->clear_response_head.exception = exceptionCode;
		data_send(__server_buffer_ptr, sizeof(PROTOCOL_RECIPE_CLEAR_RSP_FRAME_T), &recvsendSize, &stimeout_s);
		break;
	case PROTOCOL_FUNC_CODE_T::INFO:
		if(recvsendSize != sizeof(PROTOCOL_ENGINE_INFO_RSQ_FRAME))
		{
			exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_RECV_DATA_CORRUPT);
			__target_log(error_classification_t::orbment, ILINK_RECV_DATA_CORRUPT, __worker_routine_name, "INFO");
		}
		else
		{
			frame->info_response_head.version = engine::version;
			frame->info_response_head.step_capacity = __engine_ptr->step_capacity();
			frame->info_response_head.throughput = __engine_ptr->throughput();
		}
		frame->function_head.function = make_response_func_code(frame->function_head.function);
		frame->info_response_head.exception = exceptionCode;
		data_send(__server_buffer_ptr, sizeof(PROTOCOL_ENGINE_INFO_RSP_FRAME_T), &recvsendSize, &stimeout_s);
		break;
	case PROTOCOL_FUNC_CODE_T::INITIALIZE:
		contentLength = frame->initialize_request_head.content_size_in_byte;
		if ((uint32_t)recvsendSize != contentLength + sizeof(PROTOCOL_RECIPE_INITIALIZE_RSQ_FRAME_T) || contentLength == 0)
		{
			exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_RECV_DATA_CORRUPT);
			__target_log(error_classification_t::orbment, ILINK_RECV_DATA_CORRUPT, __worker_routine_name, "INITIALIZE");
		}
		else
		{
			*(__server_buffer_ptr + sizeof(PROTOCOL_RECIPE_INITIALIZE_RSQ_FRAME_T) + contentLength - 1) = '\0';
			try
			{
				pJSON = cJSON_Parse((const char*)(__server_buffer_ptr + sizeof(PROTOCOL_RECIPE_INITIALIZE_RSQ_FRAME_T)));
				__engine_ptr->rcp_initialize_state(pJSON);
			}
			catch(orbment_ex &e)
			{
				exceptionCode = e.integrated_errorno();
				__target_log(e.classification(), e.errorno(), __worker_routine_name, e.what());
			}
			catch (std::exception &e)
			{
				exceptionCode = orbment_ex::make_integrated_errorno(error_classification_t::orbment, ILINK_CPP_RUNTIME_EXCEPTION);
				__target_log(error_classification_t::orbment, ILINK_CPP_RUNTIME_EXCEPTION, __worker_routine_name, e.what());
			}
			if (pJSON != nullptr)
				cJSON_Delete(pJSON);
			pJSON = nullptr;
		}
		frame->function_head.function = make_response_func_code(frame->function_head.function);
		frame->initialize_response_head.exception = exceptionCode;
		data_send(__server_buffer_ptr, sizeof(PROTOCOL_RECIPE_INITIALIZE_RSP_FRAME_T), &recvsendSize, &stimeout_s);
		break;
	default:
		break;
	}
}

void protocol_server::__target_log(error_classification_t cls, int32_t code, std::string_view source, std::string_view msg) noexcept
{
	if(__controller_ptr != nullptr && __logger != nullptr)
		__logger(__controller_ptr, cls, code, source, msg);
}

}
