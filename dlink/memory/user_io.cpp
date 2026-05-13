/*
 * user_io.cpp
 *
 *  Created on: 2026年2月7日
 *      Author: r2h
 */

#include <cstring>

#include "user_io.hpp"

namespace orb_dlink
{
user_io::user_io(int32_t size): __memory_size(size), __memory_ptr(nullptr)
{
	try
	{
		__memory_ptr = new uint8_t[size];
		memset(__memory_ptr, 0, __memory_size);

		pthread_mutexattr_t  attr;
		pthread_mutexattr_init(&attr);
		pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
		pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

		auto ret = pthread_mutex_init(&__memory_lock, &attr);
		pthread_mutexattr_destroy(&attr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for dlink user io.");
	}
	catch(...)
	{
		if(__memory_ptr != nullptr)
			delete[] __memory_ptr;
		throw;
	}
}
user_io::~user_io()
{
	pthread_mutex_destroy(&__memory_lock);
	delete[] __memory_ptr;
}

int32_t user_io::host_write(int32_t start, int32_t length, const uint8_t *data)
{
	int32_t max = host_can_write(start);
	int32_t ret = max > length ? length : max;
	pthread_mutex_lock(&__memory_lock);
	memcpy(__memory_ptr + start, data, ret);
	pthread_mutex_unlock(&__memory_lock);
	return ret;
}

int32_t user_io::host_read(int32_t start, int32_t length, uint8_t *data)
{
	int32_t max = host_can_read(start);
	int32_t ret = max > length ? length : max;
	pthread_mutex_lock(&__memory_lock);
	memcpy(data, __memory_ptr + start, ret);
	pthread_mutex_unlock(&__memory_lock);
	return ret;
}

int32_t user_io::device_write(int32_t start, int32_t length, const uint8_t *data)
{
	return host_write(start, length, data);
}

int32_t user_io::device_read(int32_t start, int32_t length, uint8_t *data)
{
	return host_read(start, length, data);
}

int32_t user_io::host_can_read(int32_t start) noexcept
{
	if(start >= __memory_size)
		return 0;
	else
		return __memory_size - start;
}

int32_t user_io::host_can_write(int32_t start) noexcept
{
	return host_can_read(start);
}
}
