/*
 * cip_assembly_io_helper.hpp
 *
 *  Created on: 2026年2月15日
 *      Author: r2h
 */

#ifndef MAIN_DEVICE_HELPER_NET_CIP_CIP_ASSEMBLY_IO_HELPER_HPP_
#define MAIN_DEVICE_HELPER_NET_CIP_CIP_ASSEMBLY_IO_HELPER_HPP_

#include "cip_assembly_io_helper_def.hpp"
#include "../../device_helper.hpp"

namespace orb_main
{
class cip_assembly_io_helper : public device_io_helper
{
public:
	cip_assembly_io_helper(const std::shared_ptr<orb_peripheral::cip_assembly_io> &device_ptr, uint8_t* local_process_in_data, int32_t buffer_size);
	virtual ~cip_assembly_io_helper();

	virtual void bind_to_dlink_memory_object(const std::shared_ptr<orb_dlink::device_io> &device_io, const std::shared_ptr<orb_dlink::task_info> &task_info) override;
	virtual void exchange_process_data(const timespec& time, void *param, bool refresh_diagnostic, bool refresh_process_in, bool refresh_process_out, void* local_process_out_data_ptr) override;
	virtual void exchange_control_data(void *param) override;
	virtual void process_out_data_migration(void *param, bool local_to_remote, void* local_process_out_data_ptr) override;
	virtual void safe_state(void *param) noexcept override;

	virtual bool append_side_band_rx(const DEVICE_SIDE_BAND_T &band) noexcept override;
	virtual bool append_side_band_tx(const DEVICE_SIDE_BAND_T &band) noexcept override;
	virtual bool append_side_band_rx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept override;
	virtual bool append_side_band_tx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept override;

private:
	std::shared_ptr<orb_peripheral::cip_assembly_io>				__device_ptr;
	uint8_t*														__process_tx_data;
	uint8_t*														__process_tx_io_data;
	CIP_ASSEMBLY_IO_H_DIAG_AREA_T*									__process_tx_diag_data;
	orb_dlink::SEGMENT_DEVICE_IO_STATUS_T 							__device_io_status;
	orb_dlink::SEGMENT_TASK_INFO_ITEM								__dlink_task_info_item;
};






}
#endif /* MAIN_DEVICE_HELPER_NET_CIP_CIP_ASSEMBLY_IO_HELPER_HPP_ */
