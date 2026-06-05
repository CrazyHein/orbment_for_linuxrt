/*
 * server.cpp
 *
 *  Created on: 2026年3月20日
 *      Author: r2h
 */
#include <pthread.h>
#include <socket/socket.hpp>
#include <tools/tools.hpp>

#include "server.hpp"

namespace orb_slmp
{
server::server(const std::shared_ptr<d_registers> &d, const std::shared_ptr<d_registers> &w, size_t rbuffer_size, size_t sbuffer_size, size_t concurrent):
		__rbuffer_size{rbuffer_size}, __sbuffer_size{sbuffer_size},__concurrent{concurrent}, __d{d}, __w{w}
{
	pthread_mutexattr_t attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

	try
	{
		auto ret = pthread_mutex_init(&__server_op_mutex, &attr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for slmp_server op.");

		ret = pthread_mutex_init(&__obsolete_workers_op_mutex, &attr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for obsolete_workers op.");

		__obsolete_workers.reserve(concurrent);

		pthread_mutexattr_destroy(&attr);
	}
	catch(...)
	{
		pthread_mutexattr_destroy(&attr);
		__clean();
		throw;
	}
}

server::~server()
{
	if(status() == SERVER_STATUS_T::RUNNING)
		stop_server();
	__clean();
}

void server::__clean() noexcept
{
	pthread_mutex_destroy(&__server_op_mutex);
	pthread_mutex_destroy(&__obsolete_workers_op_mutex);
}

SERVER_STATUS_T server::status()
{
	SERVER_STATUS_T res;
	pthread_mutex_lock(&__server_op_mutex);
	res = __status;
	pthread_mutex_unlock(&__server_op_mutex);
	return res;
}

void server::start_server(uint16_t port, int32_t rtimeout, int32_t stimeout, int32_t listen_backlog, int32_t listen_priority, int32_t worker_priority)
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
			throw orbment_ex(error_classification_t::orbment, SLMP_SERVER_IS_RUNNING);

		__listen_thread_handle = 0;
		__listen_socket = INVALID_SOCKET_VALUE;

		__listen_socket = orb_utility::socket_create();
		orb_utility::socket_bind_listen(__listen_socket, 0, __port, __backlog);
		auto ret = sem_init(&__worker_sem, 0, 1 + __concurrent);
		if(ret != 0)
			throw posix_api_ex(errno, "Fail to initialize semaphore for slmp_server.");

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
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to create listen_routine task for slmp_server.");
		else
			pthread_setname_np(__listen_thread_handle, __listen_routine_name);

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

void server::stop_server()
{
	try
	{
		pthread_mutex_lock(&__server_op_mutex);
		if(__status == SERVER_STATUS_T::STOPPED)
			throw orbment_ex(error_classification_t::orbment, SLMP_SERVER_IS_STOPPED);

		__stop_flag.store(true, std::memory_order_seq_cst);

		if(__listen_socket != INVALID_SOCKET_VALUE)
			orb_utility::socket_close_noexcept(__listen_socket);

		sem_post(&__worker_sem);
		pthread_cancel(__listen_thread_handle);
		pthread_join(__listen_thread_handle, nullptr);

		if(__temporary_socket_handle != INVALID_SOCKET_VALUE)
		{
			orb_utility::socket_close_noexcept(__temporary_socket_handle);
			__temporary_socket_handle = INVALID_SOCKET_VALUE;
		}
		if(__temporary_worker_running)
		{
			pthread_join(__temporary_worker_handle, nullptr);
			__temporary_worker_handle = 0;
			__temporary_worker_running = false;
		}
		if(__temporary_message)
		{
			delete __temporary_message;
			__temporary_message = nullptr;
		}

		for(auto &t : __workers_storage)
		{
			orb_utility::socket_close_noexcept(t.second->_socket_handle);
			pthread_join(t.first, nullptr);
			delete t.second;
		}
		__listen_socket = INVALID_SOCKET_VALUE;
		__listen_thread_handle = 0;
		__workers_storage.clear();
		__obsolete_workers.clear();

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


void* server::__listen_routine(void *param)
{
	server* host = (server*)param;
	orb_utility::IPv4_STRING ip;
	uint16_t port;

	pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, nullptr);
	pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, nullptr);

	while(true)
	{
		sem_wait(&(host->__worker_sem));

		pthread_mutex_lock(&(host->__obsolete_workers_op_mutex));
		for(auto &t : host->__obsolete_workers)
		{
			pthread_join(t, nullptr);
			orb_utility::socket_close_noexcept(host->__workers_storage[t]->_socket_handle);
			delete host->__workers_storage[t];
			host->__workers_storage.erase(t);
		}
		host->__obsolete_workers.clear();
		pthread_mutex_unlock(&(host->__obsolete_workers_op_mutex));

		if(host->__stop_flag.load(std::memory_order_seq_cst))
		{
			sem_post(&(host->__worker_sem));
			break;
		}

		if(host->__temporary_socket_handle != INVALID_SOCKET_VALUE)
		{
			orb_utility::socket_close_noexcept(host->__temporary_socket_handle);
			host->__temporary_socket_handle = INVALID_SOCKET_VALUE;
		}
		if(host->__temporary_worker_running)
		{
			pthread_join(host->__temporary_worker_handle, nullptr);
			host->__temporary_worker_handle = 0;
			host->__temporary_worker_running = false;
		}
		if(host->__temporary_message)
		{
			delete host->__temporary_message;
			host->__temporary_message = nullptr;
		}

		try
		{
			orb_utility::socket_accept(host->__listen_socket, ip, &port, &host->__temporary_socket_handle);
			host->__temporary_message = new message(host, host->__temporary_socket_handle, host->__d, host->__w, host->__rbuffer_size, host->__sbuffer_size);
			pthread_attr_t attr;
			pthread_attr_init (&attr);
			pthread_attr_setinheritsched (&attr, PTHREAD_EXPLICIT_SCHED);
			pthread_attr_setschedpolicy (&attr,SCHED_FIFO);
			sched_param param;
			param.sched_priority = host->__worker_priority;
			pthread_attr_setschedparam(&attr,&param);

			auto ret = orb_utility::__pthread_create__(&host->__temporary_worker_handle, &attr, __worker_routine, host->__temporary_message);
			pthread_attr_destroy(&attr);
			if(ret != 0)
				throw posix_api_ex(ret, "Fail to create worker_routine task for ilink_server.");
			else
				pthread_setname_np(host->__temporary_worker_handle, __worker_routine_name);

			host->__temporary_worker_running = true;

			host->__workers_storage[host->__temporary_worker_handle] = host->__temporary_message;
			host->__temporary_socket_handle = INVALID_SOCKET_VALUE;
			host->__temporary_worker_handle = 0;
			host->__temporary_message = nullptr;
			host->__temporary_worker_running = false;
		}
		catch(std::exception&)
		{
			if(host->__temporary_socket_handle != INVALID_SOCKET_VALUE)
			{
				orb_utility::socket_close_noexcept(host->__temporary_socket_handle);
				host->__temporary_socket_handle = INVALID_SOCKET_VALUE;
			}
			sem_post(&(host->__worker_sem));
		}
		sched_yield();
	}
	return 0;
}


void* server::__worker_routine(void *param)
{
	message* msg = (message*)param;
	server* host = (server*)(msg->_host);

	while(true)
	{
		try
		{
			msg->on_command(host->__rtimeout_s, host->__stimeout_s);
			sched_yield();
		}
		catch(...)
		{
			break;
		}
	}
	pthread_mutex_lock(&(host->__obsolete_workers_op_mutex));
	host->__obsolete_workers.push_back(pthread_self());
	pthread_mutex_unlock(&(host->__obsolete_workers_op_mutex));
	sem_post(&(host->__worker_sem));
	return 0;
}

}
