/*
 * r_base_device.cpp
 *
 *  Created on: 2026年1月29日
 *      Author: r2h
 */
#include <spdlog/fmt/fmt.h>
#include "r_base_device.hpp"

namespace orb_devices
{
r_base_device::r_base_device(uint32_t base, uint32_t bits, R_MODEL_T id):_base(base), _bits(bits), _model_identifier(id)
{
	pthread_mutexattr_t  attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

	auto ret = pthread_mutex_init(&_device_lock, &attr);
	pthread_mutexattr_destroy(&attr);
	if(ret != 0)
	{
		auto temp = fmt::format("Fail to initialize lock for device@0x{:08x}.", base);
		throw posix_api_ex(ret, temp.c_str());
	}
}

r_base_device::~r_base_device()
{
	pthread_mutex_destroy(&_device_lock);
}

int32_t r_base_device::_device_write_lock(timespec* timeout) noexcept
{
	if(timeout == nullptr)
		return pthread_mutex_lock(&_device_lock);
	else
		return pthread_mutex_timedlock(&_device_lock, timeout);
}

int32_t r_base_device::_device_read_lock(timespec* timeout) noexcept
{
	if(timeout == nullptr)
		return pthread_mutex_lock(&_device_lock);
	else
		return pthread_mutex_timedlock(&_device_lock, timeout);
}

int32_t r_base_device::_device_unlock() noexcept
{
	return pthread_mutex_unlock(&_device_lock);
}

uint32_t r_base_device::get_device_switch()
{
	return 0;
}
void r_base_device::set_device_switch(uint32_t sw)
{

}


}
