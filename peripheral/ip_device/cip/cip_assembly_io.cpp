/*
 * cip_assembly_io.cpp
 *
 *  Created on: 2026年2月15日
 *      Author: r2h
 */
#include <cstring>
#include <signal.h>
#include <limits>

#include <tools/tools.hpp>
#include "cip_assembly_io.hpp"

namespace orb_peripheral
{
const char* cip_assembly_io::__data_sync_routine_name = "cip_sync";//"cip assembly io DataSync task";

std::shared_ptr<cip_assembly_io> cip_assembly_io::CIP_MESSAGE_IO(const orb_utility::IPv4_STRING ip, uint16_t port, int32_t sync_priority, int32_t sig_idx,
			int32_t timeout, int32_t interval, uint16_t input_Length, uint16_t output_length)
{
	return std::make_shared<cip_assembly_io>(ip, port, sync_priority, sig_idx, timeout, interval, input_Length, output_length);
}

cip_assembly_io::cip_assembly_io(const orb_utility::IPv4_STRING ip, uint16_t port, int32_t sync_priority, int32_t sig_idx,
		int32_t timeout, int32_t interval, uint16_t input_Length, uint16_t output_length):
				ip_base_device(ip, port, timeout, timeout, interval, IP_MODEL_T::CIP_ASSEMBLY_IO), __protocol(INVALID_SOCKET_VALUE, nullptr)
{
	strncpy(__info.remote_ip, ip, sizeof(orb_utility::IPv4_STRING) - 1);
	__info.remote_port = port;
	__info.interval = interval;
	__info.timeout = timeout;
	__info.signal_index = sig_idx;
	__info.sync_priority = sync_priority;
	__info.input_size_in_byte = input_Length;
	__info.output_size_in_byte  = output_length;

	pthread_mutexattr_t  mattr;
	pthread_attr_t tattr;
	try
	{
		__input_data_ptr = new uint8_t[input_Length];
		memset(__input_data_ptr, 0, input_Length);
		__output_data_ptr = new uint8_t[output_length];
		memset(__output_data_ptr, 0, output_length);
		__input_data_backend_ptr = new uint8_t[input_Length];
		memset(__input_data_backend_ptr, 0, input_Length);
		__output_data_backend_ptr = new uint8_t[output_length];
		memset(__output_data_backend_ptr, 0, output_length);

		pthread_mutexattr_init(&mattr);
		pthread_mutexattr_setprotocol(&mattr, PTHREAD_PRIO_INHERIT);
		pthread_mutexattr_settype(&mattr, PTHREAD_MUTEX_RECURSIVE);

		auto ret = pthread_mutex_init(&__sync_access_mutex, &mattr);
		pthread_mutexattr_destroy(&mattr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for cip_message_io device.");

		sigemptyset(&__sync_set);
		sigaddset(&__sync_set, SIGRTMIN+sig_idx);
		pthread_sigmask(SIG_BLOCK, &__sync_set, nullptr);

	    sigevent sev{};
	    itimerspec its{};
	    sev.sigev_notify = SIGEV_SIGNAL;
	    sev.sigev_signo  = SIGRTMIN+sig_idx;

	    ret = timer_create(CLOCK_MONOTONIC, &sev, &__sync_timer_id);
	    if(ret != 0)
	    	throw posix_api_ex(errno, "Fail to create timer for cip_message_io device.");

	    its.it_value.tv_sec     = interval / 1000;
	    its.it_value.tv_nsec    = interval % 1000 * 1000 * 1000;
	    its.it_interval.tv_sec  = interval / 1000;
	    its.it_interval.tv_nsec = interval % 1000 * 1000 * 1000;

	    ret = timer_settime(__sync_timer_id, 0, &its, nullptr);
	    if(ret != 0)
	   	    throw posix_api_ex(errno, "Fail to set the timer of cip_message_io device.");

		pthread_attr_init(&tattr);
		pthread_attr_setinheritsched(&tattr, PTHREAD_EXPLICIT_SCHED);
		pthread_attr_setschedpolicy(&tattr, SCHED_FIFO);
		sched_param schedparam;
		schedparam.sched_priority = sync_priority;
		pthread_attr_setschedparam(&tattr, &schedparam);

		ret = orb_utility::__pthread_create__(&__sync_task, &tattr, __sync_routine, this);
		pthread_attr_destroy(&tattr);
		if(ret == 0)
			pthread_setname_np(__sync_task, __data_sync_routine_name);
		else
			throw posix_api_ex(ret, "Fail to create data_sync_routine task for cip_message_io device.");
	}
	catch(...)
	{
		timer_delete(__sync_timer_id);
		pthread_mutex_destroy(&__sync_access_mutex);
		__clean();
		throw;
	}
}


cip_assembly_io::~cip_assembly_io()
{
	pthread_mutex_lock(&__sync_access_mutex);
	__sync_task_terminate = true;
	pthread_mutex_unlock(&__sync_access_mutex);
	pthread_join(__sync_task, nullptr);

	timer_delete(__sync_timer_id);
	pthread_mutex_destroy(&__sync_access_mutex);
	__clean();
}

void cip_assembly_io::__clean()
{
	if(__input_data_ptr) {
		delete[] __input_data_ptr;
		__input_data_ptr = nullptr;
	}
	if(__output_data_ptr) {
		delete[] __output_data_ptr;
		__output_data_ptr = nullptr;
	}
	if(__input_data_backend_ptr){
		delete[] __input_data_backend_ptr;
		__input_data_backend_ptr = nullptr;
	}
	if(__output_data_backend_ptr){
		delete[] __output_data_backend_ptr;
		__output_data_backend_ptr = nullptr;
	}
}

void* cip_assembly_io::__sync_routine(void *host)
{
	cip_assembly_io* pHost = (cip_assembly_io*)host;
	uint16_t expectLength;

	int32_t retry = 0;

	timespec loopEnter{}, lastLoopEnter{}, delta{};
	bool lastLoopValid = false;
	CIP_ASSEMBLY_IO_UNIT_DIAG_T diag;

	diag.connection_status = CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::NOT_CONNECTED;
	diag.status_code = 0;
	diag.interval = pHost->__info.interval;
	diag.interval_max = pHost->__info.interval;
	diag.interval_min = pHost->__info.interval;

	timespec op_timeout{};
	orb_utility::ms_to_timespec(pHost->__info.timeout, &op_timeout);

	siginfo_t si;
	sigwaitinfo(&pHost->__sync_set, &si);

	while(true)
	{
		try
		{
			sigwaitinfo(&pHost->__sync_set, &si);
			clock_gettime(CLOCK_MONOTONIC, &loopEnter);

			if(diag.connection_status == CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::NOT_CONNECTED)
			{
				if(pHost->_socket != INVALID_SOCKET_VALUE)
					orb_utility::socket_close_noexcept(pHost->_socket);
				pHost->_socket = INVALID_SOCKET_VALUE;

				pHost->_socket = orb_utility::socket_create();

				orb_utility::socket_connect(pHost->_socket, pHost->__info.remote_ip, pHost->__info.remote_port);

				pHost->__protocol.set_socket(pHost->_socket);
				lastLoopValid = false;
				diag.connection_status = CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::CONNECTED;

				retry = 0;
			}
			else
			{
				if(lastLoopValid == false)
				{
					diag.interval = pHost->__info.interval;;
					lastLoopValid = true;
				}
				else if(retry == 0)
				{
					orb_utility::timespec_diff(&lastLoopEnter, &loopEnter, &delta);
					diag.interval = orb_utility::timespec_to_ms(&delta);
					if(diag.interval > diag.interval_max)
						diag.interval_max = diag.interval;
					if(diag.interval < diag.interval_min)
						diag.interval_min = diag.interval;
				}
				lastLoopEnter = loopEnter;

				expectLength = pHost->__info.input_size_in_byte;
				diag.status_code = pHost->__protocol.get_assembly_input(pHost->__input_data_backend_ptr, &expectLength, op_timeout);
				diag.actual_input_size_in_byte = expectLength;
				if(diag.status_code != 0)
					diag.connection_status = CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::CONNECTED_WITH_EXCEPTION;
				else if(expectLength > pHost->__info.input_size_in_byte)
					diag.connection_status = CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::CONNECTED_WITH_DATA_MISSING;
				else
					diag.connection_status = CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::CONNECTED;

				retry = 0;
			}
		}
		catch(socket_connect_timeout_ex&)
		{
			diag.connection_status = CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::NOT_CONNECTED;
		}
		catch(socket_op_timeout_ex&)
		{
			orb_utility::socket_clr(pHost->_socket, 500);
			if(retry != 2)
			{
				retry++;
			}else
				diag.connection_status = CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::NOT_CONNECTED;
		}
		catch(socket_driver_ex&)
		{
			diag.connection_status = CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::NOT_CONNECTED;
		}
		catch(orbment_ex&)
		{
			diag.connection_status = CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::NOT_CONNECTED;
		}
		catch(...)
		{
			break;
		}
		pthread_mutex_lock(&pHost->__sync_access_mutex);
		if(pHost->__sync_task_terminate)
		{
			pthread_mutex_unlock(&pHost->__sync_access_mutex);
			break;
		}
		else
		{
			memcpy(&pHost->__diag, &diag, sizeof(CIP_ASSEMBLY_IO_UNIT_DIAG_T));
			memcpy(pHost->__input_data_ptr, pHost->__input_data_backend_ptr, pHost->__info.input_size_in_byte);
			pthread_mutex_unlock(&pHost->__sync_access_mutex);
		}

	}
	diag.connection_status = CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::SYNC_TASK_TERMINATED;
	diag.interval = 0;
	if(pHost->_socket != INVALID_SOCKET_VALUE)
		orb_utility::socket_close_noexcept(pHost->_socket);
	pHost->_socket = INVALID_SOCKET_VALUE;
	pthread_mutex_lock(&pHost->__sync_access_mutex);
	memcpy(&pHost->__diag, &diag, sizeof(CIP_ASSEMBLY_IO_UNIT_DIAG_T));
	pthread_mutex_unlock(&pHost->__sync_access_mutex);
	return 0;
}

void cip_assembly_io::read_info(CIP_ASSEMBLY_IO_UNIT_INFO_T &info) const
{
	memcpy(&info, &__info, sizeof(CIP_ASSEMBLY_IO_UNIT_INFO));
}

void cip_assembly_io::read_input_data(uint8_t* data, uint16_t &length, CIP_ASSEMBLY_IO_UNIT_DIAG_T &status)
{
	length = length > __info.input_size_in_byte ? __info.input_size_in_byte :length;
	pthread_mutex_lock(&__sync_access_mutex);
	memcpy(&status, &__diag, sizeof(CIP_ASSEMBLY_IO_UNIT_DIAG_T));
	if(length > 0)
	{
		if(__diag.connection_status != CIP_ASSEMBLY_IO_UNIT_CONNECTION_T::CONNECTED && __tx_data_holding == false)
			memset(data, 0, length);
		else
			memcpy(data, __input_data_ptr, length);
	}
	pthread_mutex_unlock(&__sync_access_mutex);
}

void cip_assembly_io::set_device_switch(uint32_t sw)
{
	pthread_mutex_lock(&__sync_access_mutex);
	__tx_data_holding = ((sw & 0x00000001) != 0);
	pthread_mutex_unlock(&__sync_access_mutex);
}

uint32_t cip_assembly_io::get_device_switch()
{
	uint32_t ret = 0x00000000;
	pthread_mutex_lock(&__sync_access_mutex);
	if(__tx_data_holding)
		ret |= 0x00000001;
	pthread_mutex_unlock(&__sync_access_mutex);
	return ret;
}

}
