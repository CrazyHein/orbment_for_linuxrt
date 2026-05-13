/*
 * r_xy_device_helper.hpp
 *
 *  Created on: 2026年2月11日
 *      Author: r2h
 */

#ifndef MAIN_DEVICE_HELPER_DISCRETE_R_XY_DEVICE_HELPER_HPP_
#define MAIN_DEVICE_HELPER_DISCRETE_R_XY_DEVICE_HELPER_HPP_

#include "r_xy_device_helper_def.hpp"
#include "../device_helper.hpp"
#include "../../../rdevices/xy/r_xy_device.hpp"

namespace orb_main
{
class r_xy_device_helper : public device_io_helper
{
public:
	r_xy_device_helper(const std::shared_ptr<orb_devices::r_xy_device> &device_ptr, R_XY_DEVICE_PROCESS_IN_DATA_T *local_process_in_data);
	virtual ~r_xy_device_helper();

	virtual void exchange_process_data(const timespec& time, void *param, bool refresh_diagnostic, bool refresh_process_in, bool refresh_process_out, void* local_process_out_data_ptr) override;
	virtual void exchange_control_data(void *param) override;
	virtual void process_out_data_migration(void *param, bool local_to_remote, void* local_process_out_data_ptr) override;
	virtual void safe_state(void *param) noexcept override;

	virtual bool append_side_band_rx(const DEVICE_SIDE_BAND_T &band) noexcept override;
	virtual bool append_side_band_tx(const DEVICE_SIDE_BAND_T &band) noexcept override;
	virtual bool append_side_band_rx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept override;
	virtual bool append_side_band_tx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept override;

private:
	std::shared_ptr<orb_devices::r_xy_device> __device_ptr;
	uint32_t __base;
	uint32_t __bits;
	orb_devices::r_xy_access_mode_t __mode;

	R_XY_DEVICE_PROCESS_IN_DATA_T* 			__process_in_data;
	R_XY_DEVICE_PROCESS_OUT_DATA_T 			__process_out_data;
	orb_dlink::SEGMENT_DEVICE_IO_STATUS_T 	__device_io_status;
};
}





#endif /* MAIN_DEVICE_HELPER_DISCRETE_R_XY_DEVICE_HELPER_HPP_ */
