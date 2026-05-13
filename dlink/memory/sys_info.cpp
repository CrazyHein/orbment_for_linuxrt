/*
 * sys_info.cpp
 *
 *  Created on: 2026年2月7日
 *      Author: r2h
 */
#include <cstring>
#include "sys_info.hpp"

namespace orb_dlink
{
sys_info::sys_info(const SEGMENT_SYS_INFO_T &info)
{
	memcpy(&__info, &info,sizeof(SEGMENT_SYS_INFO_T));

	pthread_mutexattr_t  attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

	auto ret = pthread_mutex_init(&__lock, &attr);
	pthread_mutexattr_destroy(&attr);
	if(ret != 0)
		throw posix_api_ex(ret, "Fail to initialize lock for dlink sys info.");
}

sys_info::~sys_info()
{
	pthread_mutex_destroy(&__lock);
}

int32_t sys_info::host_write(int32_t start, int32_t length, const uint8_t *data)
{
	return 0;
}

int32_t sys_info::host_read(int32_t start, int32_t length, uint8_t *data)
{
	int32_t max = host_can_read(start);
	int32_t ret = max > length ? length : max;
	pthread_mutex_lock(&__lock);
	memcpy(data, (uint8_t*)&__info + start, ret);
	pthread_mutex_unlock(&__lock);
	return ret;
}

int32_t sys_info::device_write(int32_t start, int32_t length, const uint8_t *data)
{
	int32_t max = host_can_read(start);
	int32_t ret = max > length ? length : max;
	pthread_mutex_lock(&__lock);
	memcpy((uint8_t*)&__info + start, data, ret);
	pthread_mutex_unlock(&__lock);
	return ret;
}

int32_t sys_info::device_read(int32_t start, int32_t length, uint8_t *data)
{
	return host_read(start, length, data);
}

int32_t sys_info::host_can_read(int32_t start) noexcept
{
	return start >= (int32_t)sizeof(SEGMENT_SYS_INFO_T) ? 0 : (int32_t)sizeof(SEGMENT_SYS_INFO_T) - start;
}

int32_t sys_info::host_can_write(int32_t start) noexcept
{
	return 0;
}











}
