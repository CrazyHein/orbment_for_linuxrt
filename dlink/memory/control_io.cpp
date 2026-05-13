/*
 * control_io.cpp
 *
 *  Created on: 2026年2月7日
 *      Author: r2h
 */
#include <cstring>
#include "control_io.hpp"

namespace orb_dlink
{
sys_control::sys_control()
{
	memset(&__control_in, 0 , sizeof(SEGMENT_SYS_CONTROL_IN_T));
	memset(&__control_out, 0 , sizeof(SEGMENT_SYS_CONTROL_OUT_T));
	__control_in.host_handshake_byte = NOT_A_HANDSHAKE_VALUE;
	__control_out.device_handshake_byte = NOT_A_HANDSHAKE_VALUE;

	pthread_mutexattr_t  attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

	auto ret = pthread_mutex_init(&__lock, &attr);
	pthread_mutexattr_destroy(&attr);
	if(ret != 0)
		throw posix_api_ex(ret, "Fail to initialize lock for dlink sys control.");
}

sys_control::~sys_control()
{
	pthread_mutex_destroy(&__lock);
}

int32_t sys_control::host_write(int32_t start, int32_t length, const uint8_t *data)
{
	CONTROL_SEGMENT_REGION_MASK_T addr;
	addr.control_mask = start;

	if(addr.control_out)
		throw orbment_ex(error_classification_t::orbment, DLINK_MEMORY_ACCESS_DENIED, "Host can not write sys_control_out region.");

	if(addr.control_in)
	{
		int32_t ret = length > (int32_t)sizeof(SEGMENT_SYS_CONTROL_IN_T) ? sizeof(SEGMENT_SYS_CONTROL_IN_T) : length;
		pthread_mutex_lock(&__lock);
		memcpy(&__control_in, data, ret);
		pthread_mutex_unlock(&__lock);
		return ret;
	}
	else
		return 0;
}
int32_t sys_control::host_read(int32_t start, int32_t length, uint8_t *data)
{
	CONTROL_SEGMENT_REGION_MASK_T addr;
	addr.control_mask = start;

	int32_t left = length;
	int32_t ret = 0;
	pthread_mutex_lock(&__lock);
	if(addr.control_in && left > 0)
	{
		auto batch = left > (int32_t)sizeof(SEGMENT_SYS_CONTROL_IN_T) ? sizeof(SEGMENT_SYS_CONTROL_IN_T) : left;
		memcpy(data, &__control_in, batch);
		left -= batch;
		ret += batch;
	}
	if(addr.control_out && left > 0)
	{
		auto batch = left > (int32_t)sizeof(SEGMENT_SYS_CONTROL_OUT_T) ? sizeof(SEGMENT_SYS_CONTROL_OUT_T) : left;
		memcpy(data + ret, &__control_out, batch);
		ret += batch;
	}
	pthread_mutex_unlock(&__lock);
	return ret;
}
int32_t sys_control::device_write(int32_t start, int32_t length, const uint8_t *data)
{
	CONTROL_SEGMENT_REGION_MASK_T addr;
	addr.control_mask = start;

	int32_t left = length;
	int32_t ret = 0;
	pthread_mutex_lock(&__lock);
	if(addr.control_in && left > 0)
	{
		auto batch = left > (int32_t)sizeof(SEGMENT_SYS_CONTROL_IN_T) ? sizeof(SEGMENT_SYS_CONTROL_IN_T) : left;
		memcpy(&__control_in, data, batch);
		left -= batch;
		ret += batch;
	}
	if(addr.control_out && left > 0)
	{
		auto batch = left > (int32_t)sizeof(SEGMENT_SYS_CONTROL_OUT_T) ? sizeof(SEGMENT_SYS_CONTROL_OUT_T) : left;
		memcpy(&__control_out, data + ret, batch);
		ret += batch;
	}
	pthread_mutex_unlock(&__lock);
	return ret;
}
int32_t sys_control::device_read(int32_t start, int32_t length, uint8_t *data)
{
	return host_read(start, length, data);
}
int32_t sys_control::host_can_read(int32_t start) noexcept
{
	CONTROL_SEGMENT_REGION_MASK_T addr;
	addr.control_mask = start;
	int32_t ret = 0;
	if(addr.control_in)
		ret += sizeof(SEGMENT_SYS_CONTROL_IN_T);
	if(addr.control_out)
		ret += sizeof(SEGMENT_SYS_CONTROL_OUT_T);
	return ret;
}
int32_t sys_control::host_can_write(int32_t start) noexcept
{
	CONTROL_SEGMENT_REGION_MASK_T addr;
	addr.control_mask = start;

	if(addr.control_out)
		return 0;
//		throw orbment_ex(error_classification_t::orbment, DLINK_MEMORY_ACCESS_DENIED, "Host can not write sys_control_out region.");

	if(addr.control_in)
		return sizeof(SEGMENT_SYS_CONTROL_IN_T);
	else
		return 0;
}


task_control::task_control()
{
	memset(&__control_in, 0 , sizeof(SEGMENT_TASK_CONTROL_IN_T));
	memset(&__control_out, 0 , sizeof(SEGMENT_TASK_CONTROL_OUT_T));
	__control_in.host_handshake_byte = NOT_A_HANDSHAKE_VALUE;
	__control_out.device_handshake_byte = NOT_A_HANDSHAKE_VALUE;

	pthread_mutexattr_t  attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

	auto ret = pthread_mutex_init(&__lock, &attr);
	pthread_mutexattr_destroy(&attr);
	if(ret != 0)
		throw posix_api_ex(ret, "Fail to initialize lock for dlink task control.");
}

task_control::~task_control()
{
	pthread_mutex_destroy(&__lock);
}

int32_t task_control::host_write(int32_t start, int32_t length, const uint8_t *data)
{
	CONTROL_SEGMENT_REGION_MASK_T addr;
	addr.control_mask = start;

	if(addr.control_out)
		throw orbment_ex(error_classification_t::orbment, DLINK_MEMORY_ACCESS_DENIED, "Host can not write task_control_out region.");

	if(addr.control_in)
	{
		int32_t ret = length > (int32_t)sizeof(SEGMENT_TASK_CONTROL_IN_T) ? sizeof(SEGMENT_TASK_CONTROL_IN_T) : length;
		pthread_mutex_lock(&__lock);
		memcpy(&__control_in, data, ret);
		pthread_mutex_unlock(&__lock);
		return ret;
	}
	else
		return 0;
}
int32_t task_control::host_read(int32_t start, int32_t length, uint8_t *data)
{
	CONTROL_SEGMENT_REGION_MASK_T addr;
	addr.control_mask = start;

	int32_t left = length;
	int32_t ret = 0;
	pthread_mutex_lock(&__lock);
	if(addr.control_in && left > 0)
	{
		auto batch = left > (int32_t)sizeof(SEGMENT_TASK_CONTROL_IN_T) ? sizeof(SEGMENT_TASK_CONTROL_IN_T) : left;
		memcpy(data, &__control_in, batch);
		left -= batch;
		ret += batch;
	}
	if(addr.control_out && left > 0)
	{
		auto batch = left > (int32_t)sizeof(SEGMENT_TASK_CONTROL_OUT_T) ? sizeof(SEGMENT_TASK_CONTROL_OUT_T) : left;
		memcpy(data + ret, &__control_out, batch);
		ret += batch;
	}
	pthread_mutex_unlock(&__lock);
	return ret;
}
int32_t task_control::device_write(int32_t start, int32_t length, const uint8_t *data)
{
	CONTROL_SEGMENT_REGION_MASK_T addr;
	addr.control_mask = start;

	int32_t left = length;
	int32_t ret = 0;
	pthread_mutex_lock(&__lock);
	if(addr.control_in && left > 0)
	{
		auto batch = left > (int32_t)sizeof(SEGMENT_TASK_CONTROL_IN_T) ? sizeof(SEGMENT_TASK_CONTROL_IN_T) : left;
		memcpy(&__control_in, data, batch);
		left -= batch;
		ret += batch;
	}
	if(addr.control_out && left > 0)
	{
		auto batch = left > (int32_t)sizeof(SEGMENT_TASK_CONTROL_OUT_T) ? sizeof(SEGMENT_TASK_CONTROL_OUT_T) : left;
		memcpy(&__control_out, data + ret, batch);
		ret += batch;
	}
	pthread_mutex_unlock(&__lock);
	return ret;
}
int32_t task_control::device_read(int32_t start, int32_t length, uint8_t *data)
{
	return host_read(start, length, data);
}
int32_t task_control::host_can_read(int32_t start) noexcept
{
	CONTROL_SEGMENT_REGION_MASK_T addr;
	addr.control_mask = start;
	int32_t ret = 0;
	if(addr.control_in)
		ret += sizeof(SEGMENT_TASK_CONTROL_IN_T);
	if(addr.control_out)
		ret += sizeof(SEGMENT_TASK_CONTROL_OUT_T);
	return ret;
}
int32_t task_control::host_can_write(int32_t start) noexcept
{
	CONTROL_SEGMENT_REGION_MASK_T addr;
	addr.control_mask = start;

	if(addr.control_out)
		return 0;
//		throw orbment_ex(error_classification_t::orbment, DLINK_MEMORY_ACCESS_DENIED, "Host can not write task_control_out region.");

	if(addr.control_in)
		return sizeof(SEGMENT_TASK_CONTROL_IN_T);
	else
		return 0;
}
}
