/*
 * r_buffer_device.hpp
 *
 *  Created on: 2026年1月30日
 *      Author: r2h
 */

#ifndef RDEVICES_BUF_R_BUFFER_DEVICE_HPP_
#define RDEVICES_BUF_R_BUFFER_DEVICE_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "../xy/r_xy_device.hpp"

using namespace orb_common;

namespace orb_devices
{
class r_buf_device : public r_xy_device
{
public:
	r_buf_device(uint32_t base, uint32_t size, R_MODEL_T id);
	virtual ~r_buf_device();

	void read_buffer(uint32_t offset, uint32_t size, uint16_t* data);
	void write_buffer(uint32_t offset, uint32_t size, uint16_t* data);

	virtual	bool ready_flag() = 0;

	static constexpr uint32_t batch_size = 16384;
};
}

#endif /* RDEVICES_BUF_R_BUFFER_DEVICE_HPP_ */
