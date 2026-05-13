/*
 * r_base_device.hpp
 *
 *  Created on: 2026年1月29日
 *      Author: r2h
 */
#ifndef RDEVICES_BASE_R_BASE_DEVICE_HPP_
#define RDEVICES_BASE_R_BASE_DEVICE_HPP_

#include <pthread.h>
#include <sched.h>
#include <iomanip>
#include <tuple>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

using namespace orb_common;

namespace orb_devices
{
class r_base_device
{
public:
	r_base_device(uint32_t base, uint32_t bits, R_MODEL_T id);
	virtual ~r_base_device();

	R_MODEL_T device_model_identifier() const noexcept;
	virtual uint32_t get_device_switch();
	virtual void set_device_switch(uint32_t sw);
	std::tuple<uint32_t, uint32_t> get_address() const noexcept;

protected:
	uint32_t _base;
	uint32_t _bits;
	R_MODEL_T _model_identifier;

	pthread_mutex_t _device_lock;

	int32_t _device_write_lock(timespec* timout) noexcept;
	int32_t _device_read_lock(timespec* timeout) noexcept;
	int32_t _device_unlock() noexcept;

};

inline R_MODEL_T r_base_device::device_model_identifier() const noexcept
{
	return _model_identifier;
}

inline std::tuple<uint32_t, uint32_t> r_base_device::get_address() const noexcept
{
	return std::make_tuple(_base, _bits); // @suppress("Function cannot be instantiated")
}

}


#endif /* RDEVICES_BASE_R_BASE_DEVICE_HPP_ */
