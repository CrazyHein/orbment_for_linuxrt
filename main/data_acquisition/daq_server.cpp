/*
 * daq_server.cpp
 *
 *  Created on: 2026年2月13日
 *      Author: r2h
 */
#include <cstring>

#include <tools/tools.hpp>

#include "daq_server.hpp"

namespace orb_main
{
daq_server::daq_server(const char* ip, uint16_t port, const std::shared_ptr<daq_data_queue> &data_queue,
		MD5_HASH &var_md5, MD5_HASH &io_md5,
		int32_t listen_priority, int32_t worker_priority, int32_t rtimeout, int32_t wtimeout,
		const std::shared_ptr<orb_dlink::task_info> &task_info_segment, const orb_dlink::SEGMENT_TASK_INFO_ITEM_T &daq_task_info_item, const std::shared_ptr<abstract_logger> &logger_ptr):
		__protocol(INVALID_SOCKET_VALUE, data_queue, var_md5, io_md5, rtimeout, wtimeout),
		__binding_port{port}, __status{DAQ_SERVER_STATUS_T::STOPPED}, __listen_priority{listen_priority}, __worker_priority{worker_priority},
		__logger{logger_ptr}
{
	if(ip == nullptr)
		memset(__binding_ip, 0, sizeof(__binding_ip));
	else
	{
		orb_utility::whether_ip_is_valid(ip);
		strcpy(__binding_ip, ip);
	}
	__task_info_segment = task_info_segment;
	__daq_task_info_item = daq_task_info_item;

	pthread_mutexattr_t  attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

	try
	{
		auto ret = pthread_mutex_init(&__server_op_mutex, &attr);
		pthread_mutexattr_destroy(&attr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for daq_server op.");

//		ret = sem_init(&__workers_sem_guard, 0, 2);
//		if(ret != 0)
//			throw posix_api_ex(ret, "Fail to initialize semaphore guard for daq_server.");
	}
	catch(...)
	{
		__clean();
		throw;
	}
}

daq_server::~daq_server()
{
	if(status() == DAQ_SERVER_STATUS_T::RUNNING)
		stop();
	__clean();
}

void daq_server::__clean() noexcept
{
	memset(__binding_ip, 0, sizeof(__binding_ip));
	pthread_mutex_destroy(&__server_op_mutex);
}

DAQ_SERVER_STATUS_T daq_server::status()
{
	DAQ_SERVER_STATUS_T res;
	pthread_mutex_lock(&__server_op_mutex);
	res = __status;
	pthread_mutex_unlock(&__server_op_mutex);
	return res;
}

void daq_server::start()
{
	try
	{
		pthread_mutex_lock(&__server_op_mutex);
		if(__status == DAQ_SERVER_STATUS_T::RUNNING)
			throw orbment_ex(error_classification_t::orbment, DAQ_SERVER_IS_RUNNING);

		__listen_socket = orb_utility::socket_create();
		orb_utility::socket_bind_listen(__listen_socket, __binding_ip, __binding_port, 4);
		auto ret = sem_init(&__workers_sem_guard, 0, 2);
		if(ret != 0)
			throw posix_api_ex(errno, "Fail to initialize semaphore for daq_server.");

		sem_wait(&__workers_sem_guard);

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
			throw posix_api_ex(ret, "Fail to create listen_routine task for daq_server.");

		__status = DAQ_SERVER_STATUS_T::RUNNING;

		pthread_mutex_unlock(&__server_op_mutex);
	}
	catch(...)
	{
		if(__listen_socket != INVALID_SOCKET_VALUE)
			orb_utility::socket_close_noexcept(__listen_socket);
		__listen_socket = INVALID_SOCKET_VALUE;
		sem_destroy(&__workers_sem_guard);
		__workers_sem_guard = {};
		pthread_mutex_unlock(&__server_op_mutex);
		throw;
	}
}

void daq_server::stop()
{
	try
	{
		pthread_mutex_lock(&__server_op_mutex);
		if(__status == DAQ_SERVER_STATUS_T::STOPPED)
			throw orbment_ex(error_classification_t::orbment, DAQ_SERVER_IS_STOPPED);

		__stop_flag.store(true, std::memory_order_seq_cst);

		if(__listen_socket != INVALID_SOCKET_VALUE)
			orb_utility::socket_close_noexcept(__listen_socket);

		sem_post(&__workers_sem_guard);
		pthread_cancel(__listen_thread_handle);
		pthread_join(__listen_thread_handle, nullptr);

		if(__worker_socket != INVALID_SOCKET_VALUE)
			orb_utility::socket_close_noexcept(__worker_socket);
		if(__worker_thread_running == true)
			pthread_join(__worker_thread_handle, nullptr);

		__worker_socket = INVALID_SOCKET_VALUE;
		__listen_socket = INVALID_SOCKET_VALUE;
		__listen_thread_handle = 0;
		__worker_thread_handle = 0;
		__worker_thread_running = false;

		sem_destroy(&__workers_sem_guard);
		__workers_sem_guard = {0};

		__stop_flag.store(false, std::memory_order_seq_cst);

		__status = DAQ_SERVER_STATUS_T::STOPPED;

		pthread_mutex_unlock(&__server_op_mutex);
	}
	catch(...)
	{
		pthread_mutex_unlock(&__server_op_mutex);
		throw;
	}
}

void* daq_server::__listen_routine(void *param)
{
	daq_server* host = (daq_server*)param;
	orb_utility::IPv4_STRING ip;
	uint16_t port;

	pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, nullptr);
	pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, nullptr);

	while(true)
	{
		sem_wait(&(host->__workers_sem_guard));
		if(host->__worker_socket != INVALID_SOCKET_VALUE)
		{
			orb_utility::socket_close_noexcept(host->__worker_socket);
			host->__worker_socket = INVALID_SOCKET_VALUE;
			pthread_join(host->__worker_thread_handle, nullptr);
			host->__worker_thread_handle = 0;
			host->__worker_thread_running = false;
		}
		if(host->__stop_flag.load(std::memory_order_seq_cst))
		{
			sem_post(&(host->__workers_sem_guard));
			break;
		}
		try
		{
			orb_utility::socket_accept(host->__listen_socket, ip, &port, &host->__worker_socket);
			pthread_attr_t attr;
			pthread_attr_init(&attr);
			pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
			pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
			sched_param schedparam;
			schedparam.sched_priority = host->__worker_priority;
			pthread_attr_setschedparam(&attr, &schedparam);

			auto ret = orb_utility::__pthread_create__(&host->__worker_thread_handle, &attr, __worker_routine, host);
			pthread_attr_destroy(&attr);
			if(ret == 0)
				pthread_setname_np(host->__worker_thread_handle, host->__worker_routine_name);
			else
				throw posix_api_ex(ret, "Fail to create worker_routine task for daq_server.");
			host->__worker_thread_running = true;
		}
		catch(std::exception&)
		{
			if(host->__worker_socket != INVALID_SOCKET_VALUE)
				orb_utility::socket_close_noexcept(host->__worker_socket);
			host->__worker_socket = INVALID_SOCKET_VALUE;
			sem_post(&(host->__workers_sem_guard));
		}
		sched_yield();
	}
	return 0;
}

void* daq_server::__worker_routine(void *param)
{
	daq_server* host = (daq_server*)param;
	host->__protocol.set_socket(host->__worker_socket);

	host->__daq_task_info_item.error_code = 1;
	host->__task_info_segment->device_write(orb_dlink::MAKE_TASK_INFO_ADDR(host->__daq_task_info_item.index),
			sizeof(orb_dlink::SEGMENT_TASK_INFO_ITEM_T),(uint8_t*)&(host->__daq_task_info_item));

	while(true)
	{
		try
		{
			host->__protocol.on_sync_data();
		}
		catch(socket_op_timeout_ex&)
		{
			break;
		}
		catch(socket_driver_ex&)
		{
			break;
		}
		catch(orbment_ex&)
		{
			orb_utility::socket_clr(host->__worker_socket, 1000);
		}
		catch(...)
		{
			break;
		}
	}

	host->__daq_task_info_item.error_code = 0;
	host->__task_info_segment->device_write(orb_dlink::MAKE_TASK_INFO_ADDR(host->__daq_task_info_item.index),
				sizeof(orb_dlink::SEGMENT_TASK_INFO_ITEM_T),(uint8_t*)&(host->__daq_task_info_item));

	sem_post(&host->__workers_sem_guard);
	return 0;
}

}
