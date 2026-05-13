/*
 * r_tc_device_helper.hpp
 *
 *  Created on: 2026年3月26日
 *      Author: r2h
 */

#ifndef MAIN_DEVICE_HELPER_ANALOG_TC_R_TC_DEVICE_HELPER_HPP_
#define MAIN_DEVICE_HELPER_ANALOG_TC_R_TC_DEVICE_HELPER_HPP_

#include "r_tc_device_helper_def.hpp"
#include "../../device_helper.hpp"
#include "../../../../rdevices/analog/tc/r_tc_device.hpp"

namespace orb_main
{
class r_tc_device_helper : public device_io_helper
{
public:
	r_tc_device_helper(const std::shared_ptr<orb_devices::r_tc_device> &device_ptr, R_TC_DEVICE_PROCESS_IN_DATA_T *local_process_in_data);
	virtual ~r_tc_device_helper();

	virtual void exchange_process_data(const timespec& time, void *param, bool refresh_diagnostic, bool refresh_process_in, bool refresh_process_out, void* local_process_out_data_ptr) override;
	virtual void exchange_control_data(void *param) override;
	virtual void process_out_data_migration(void *param, bool local_to_remote, void* local_process_out_data_ptr) override;
	virtual void safe_state(void *param) noexcept override;

	virtual bool append_side_band_rx(const DEVICE_SIDE_BAND_T &band) noexcept override;
	virtual bool append_side_band_tx(const DEVICE_SIDE_BAND_T &band) noexcept override;
	virtual bool append_side_band_rx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept override;
	virtual bool append_side_band_tx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept override;

	virtual void clear_side_band_rx() override;
	virtual void clear_side_band_tx() override;
private:
	std::shared_ptr<orb_devices::r_tc_device> 	__device_ptr;
	uint32_t __base;
	uint32_t __bits;

	R_TC_DEVICE_PROCESS_IN_DATA_T* 				__process_in_data;
	R_TC_DEVICE_PROCESS_OUT_DATA_T				__process_out_data;
	orb_dlink::SEGMENT_DEVICE_IO_STATUS_T 		__device_io_status;
	R_TC_DEVICE_CONTROL_IN_DATA_T				__control_in_data;
	R_TC_DEVICE_CONTROL_OUT_DATA_T				__control_out_data;

	orb_devices::R_TC_DEV_TYPE_T				__device_type;

	R_TC_DEVICE_CH_INDEX_T						__channel_default_index_mask{};
	R_TC_DEVICE_CH_AREA_T						__channel_default_area_mask[R_TC_DEV_NUM_OF_CHANNEL]{};
};



}
#endif /* MAIN_DEVICE_HELPER_ANALOG_TC_R_TC_DEVICE_HELPER_HPP_ */
