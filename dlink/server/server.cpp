/*
 * server.cpp
 *
 *  Created on: 2026年2月9日
 *      Author: r2h
 */
#include "server.hpp"
#include <socket/socket.hpp>
#include <tools/tools.hpp>


namespace orb_dlink
{
const char* remote_server::__listen_routine_name = "dlink_listen";//"dlink_server listening task";
const char* remote_server::__worker_routine_name = "dlink_work";//"dlink_server working task";

remote_server::remote_server(const std::shared_ptr<sys_info> &sys_info, const std::shared_ptr<task_info> &task_info,
		const std::shared_ptr<device_io> &device_io, const std::shared_ptr<user_io> &user_io,
		const std::shared_ptr<sys_control> &sys_control, const std::shared_ptr<task_control> &task_control):
		__server_internal_buffer_ptr{nullptr},
		__server_internal_buffer_size{(MAX_PACKAGE_SIZE - sizeof(DATA_PACKAGE_HEAD_T))*MAX_PACKAGE_QUANTITY}
{
	try
	{
		__server_internal_buffer_ptr = new uint8_t[__server_internal_buffer_size];

//		auto ret = sem_init(&__worker_sem, 0, 2);
//		if(ret != 0)
//			throw posix_api_ex(ret, "Fail to initialize semaphore for dlink_server.");

		__segments[(uint8_t)MEMORY_SEGMENT_T::SYS_INFO] = sys_info;
		__segments[(uint8_t)MEMORY_SEGMENT_T::TASK_INFO] = task_info;
		__segments[(uint8_t)MEMORY_SEGMENT_T::DEVICE_IO] = device_io;
		__segments[(uint8_t)MEMORY_SEGMENT_T::USER_IO] = user_io;
		__segments[(uint8_t)MEMORY_SEGMENT_T::SYS_CONTROL] = sys_control;
		__segments[(uint8_t)MEMORY_SEGMENT_T::TASK_CONTROL] = task_control;
	}
	catch(...)
	{
		if(__server_internal_buffer_ptr != nullptr)
			delete[] __server_internal_buffer_ptr;
		throw;
	}
}

remote_server::~remote_server()
{
	if(__server_started)
		stop_server();
	delete[] __server_internal_buffer_ptr;
}

std::tuple<uint16_t, uint8_t*> remote_server::query_remote_data_ptr(PROTOCOL_FUNC_CODE_T func, MEMORY_SEGMENT_T segment, int32_t start, int32_t length) noexcept
{
	int32_t segment_capacity = 0;

	if((uint8_t)segment >= (uint8_t)MEMORY_SEGMENT_T::NUN_OF_SEGMENTS)
		return std::make_tuple(orb_dlink_server_error::INVALID_MEMORY_SEGMENT, nullptr); // @suppress("Function cannot be instantiated")

	auto current_segment = __segments[(uint8_t)segment];
	switch(func)
	{
	case PROTOCOL_FUNC_CODE_T::WRITE:
		segment_capacity = current_segment->host_can_write(start);
		break;
	case PROTOCOL_FUNC_CODE_T::READ:
		segment_capacity = current_segment->host_can_read(start);
		break;
	default:
		return std::make_tuple(orb_dlink_server_error::UNSUPPORTED_FUNCTION, nullptr); // @suppress("Function cannot be instantiated")
	}
	if(segment_capacity < length || segment_capacity == 0)
		return std::make_tuple(orb_dlink_server_error::ACCESS_DENIED, nullptr); // @suppress("Function cannot be instantiated")

	if(__server_internal_buffer_size >= length)
		return std::make_tuple(0, __server_internal_buffer_ptr); // @suppress("Function cannot be instantiated")
	else
		return std::make_tuple(orb_dlink_server_error::OUT_OF_SERVER_INTERNAL_BUFFER, nullptr); // @suppress("Function cannot be instantiated")
}

int32_t remote_server::sync_remote_data(PROTOCOL_FUNC_CODE_T func, MEMORY_SEGMENT_T segment, int32_t start, int32_t length, uint8_t *data_ptr) noexcept
{
	if((uint8_t)segment >= (uint8_t)MEMORY_SEGMENT_T::NUN_OF_SEGMENTS)
		return 0;

	auto current_segment = __segments[(uint8_t)segment];
	try
	{
		switch(func)
		{
		case PROTOCOL_FUNC_CODE_T::WRITE:
			return current_segment->host_write(start, length, data_ptr);
		case PROTOCOL_FUNC_CODE_T::READ:
			return current_segment->host_read(start, length, data_ptr);
		default:
			return 0;
		}
	}
	catch(...)
	{
		return 0;
	}
}

void remote_server::start_server(uint16_t port, int32_t rtimeout, int32_t stimeout, int32_t listen_backlog, int32_t listen_priority, int32_t worker_priority)
{
	if(__server_started)
		throw orbment_ex(error_classification_t::orbment, DLINK_SERVER_HAS_STARTED, "n/a");

	__port = port;
	__rtimeout = rtimeout;
	__stimeout = stimeout;
	orb_utility::ms_to_timespec(rtimeout, &__rtimeout_s);
	orb_utility::ms_to_timespec(stimeout, &__stimeout_s);
	__backlog = listen_backlog;
	__listen_priority = listen_priority;
	__worker_priority = worker_priority;

	__listen_thread_handle = 0;
	__listen_socket = INVALID_SOCKET_VALUE;

	try
	{
		__listen_socket = orb_utility::socket_create();
		orb_utility::socket_bind_listen(__listen_socket, 0, __port, __backlog);
		auto ret = sem_init(&__worker_sem, 0, 2);
		if(ret != 0)
			throw posix_api_ex(errno, "Fail to initialize semaphore for dlink_server.");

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
			throw posix_api_ex(ret, "Fail to create listen_routine task for dlink_server.");

		__server_started = true;
	}
	catch(...)
	{
		if(__listen_socket != INVALID_SOCKET_VALUE)
			orb_utility::socket_close_noexcept(__listen_socket);
		__listen_socket = INVALID_SOCKET_VALUE;
		sem_destroy(&__worker_sem);
		__worker_sem = {0};
		throw;
	}
}

void remote_server::stop_server()
{
	if(__server_started)
	{
		__stop_flag.store(true, std::memory_order_seq_cst);

		if(__listen_socket != INVALID_SOCKET_VALUE)
			orb_utility::socket_close_noexcept(__listen_socket);

		sem_post(&__worker_sem);
		pthread_cancel(__listen_thread_handle);
		pthread_join(__listen_thread_handle, nullptr);

		if(_socket_handle != INVALID_SOCKET_VALUE)
			orb_utility::socket_close_noexcept(_socket_handle);
		if(__worker_thread_running)
			pthread_join(__worker_thread_handle, nullptr);

		_socket_handle = INVALID_SOCKET_VALUE;
		__listen_socket = INVALID_SOCKET_VALUE;
		__listen_thread_handle = 0;
		__worker_thread_handle = 0;
		__worker_thread_running = false;

		sem_destroy(&__worker_sem);
		__worker_sem = {0};

		__stop_flag.store(false, std::memory_order_seq_cst);
		__server_started = false;
	}
	else
		throw orbment_ex(error_classification_t::orbment, DLINK_SERVER_HAS_NOT_STARTED, "n/a");
}

void* remote_server::__listen_routine(void *param)
{
	remote_server* host = (remote_server*)param;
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
				throw posix_api_ex(ret, "Fail to create worker_routine task for dlink_server.");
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

//	if(host->_socket_handle != -1)
//	{
//		orb_utility::socket_close_noexcept(host->_socket_handle);
//		host->_socket_handle = -1;
//		pthread_join(host->__worker_thread_handle,nullptr);
//		host->__worker_thread_handle = 0;
//	}
	return 0;
}

void* remote_server::__worker_routine(void *param)
{
	remote_server* host = (remote_server*)param;
	while(true)
	{
		try
		{
			host->remote_dispatch_host_request(host->__rtimeout_s, host->__stimeout_s);
			sched_yield();
		}
		catch(...)
		{
			break;
		}
	}
	sem_post(&(host->__worker_sem));
	return 0;
}

}
