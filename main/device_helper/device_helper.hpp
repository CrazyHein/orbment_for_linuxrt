/*
 * device_helper.hpp
 *
 *  Created on: 2026年2月10日
 *      Author: r2h
 */

#ifndef MAIN_DEVICE_HELPER_DEVICE_HELPER_HPP_
#define MAIN_DEVICE_HELPER_DEVICE_HELPER_HPP_

#include <pthread.h>

#include <vector>

#include "../../dlink/memory/device_io.hpp"
#include "../../dlink/memory/task_info.hpp"
#include "device_helper_def.hpp"

namespace orb_main
{
class device_io_helper
{
public:
	device_io_helper();
	virtual ~device_io_helper();
	virtual void exchange_process_data(const timespec& time, void *param, bool refresh_diagnostic, bool refresh_process_in, bool refresh_process_out, void* local_process_out_data_ptr) = 0;
	virtual void exchange_control_data(void *param) = 0;
	virtual void process_out_data_migration(void *param, bool local_to_remote, void* local_process_out_data_ptr) = 0;
	virtual void safe_state(void *param) noexcept = 0;

	virtual void bind_to_dlink_memory_object(const std::shared_ptr<orb_dlink::device_io> &device_io, const std::shared_ptr<orb_dlink::task_info> &task_info);
	virtual bool append_side_band_rx(const DEVICE_SIDE_BAND_T &band) noexcept = 0;
	virtual bool append_side_band_tx(const DEVICE_SIDE_BAND_T &band) noexcept = 0;
	virtual bool append_side_band_rx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept = 0;
	virtual bool append_side_band_tx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept = 0;
	virtual void clear_side_band_rx();
	virtual void clear_side_band_tx();
	virtual void set_side_band_rw_lock(pthread_mutex_t* txLock, pthread_mutex_t* rxLock);
	static uint32_t data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T data_type);
	static uint32_t data_align_in_byte(DEVICE_SIDE_DATA_TYPE_T data_type);

	inline static constexpr uint32_t expected_io_image_alignment = 16;
protected:
	uint16_t										_device_io_index;
	std::shared_ptr<orb_dlink::device_io>			_dlink_memory_device_io;
	std::shared_ptr<orb_dlink::task_info>			_dlink_memory_task_info;
	orb_dlink::SEGMENT_DEVICE_IO_ATTR_T				_dlink_device_io_attribute;
	std::vector<DEVICE_SIDE_BAND_T>					_side_band_rx_vector;
	std::vector<DEVICE_SIDE_BAND_T>					_side_band_tx_vector;
	pthread_mutex_t* 								_side_band_rx_rwlock;
	pthread_mutex_t*								_side_band_tx_rwlock;
	static uint32_t									_data_type_size_in_byte(DEVICE_SIDE_DATA_TYPE_T data_type);
	static uint32_t									_data_type_size_in_bit(DEVICE_SIDE_DATA_TYPE_T data_type);
	static bool 									_is_basic_data_type(DEVICE_SIDE_DATA_TYPE_T data_type);
	static void 									_raw_data_merge(std::vector<DEVICE_SIDE_BAND_T> &v, DEVICE_SIDE_CHANNEL_T raw_channel);
	static bool 									_bit_area_data_merge(std::vector<DEVICE_SIDE_BAND_T> &v, DEVICE_SIDE_CHANNEL_T bit, DEVICE_SIDE_CHANNEL_T byte);
};

inline uint32_t device_io_helper::_data_type_size_in_byte(DEVICE_SIDE_DATA_TYPE_T data_type)
{
	switch(data_type)
	{
	case DEVICE_SIDE_DATA_TYPE_T::BYTE:
	case DEVICE_SIDE_DATA_TYPE_T::SBYTE:
		return 1;
	case DEVICE_SIDE_DATA_TYPE_T::SHORT:
	case DEVICE_SIDE_DATA_TYPE_T::USHORT:
		return 2;
	case DEVICE_SIDE_DATA_TYPE_T::INT:
	case DEVICE_SIDE_DATA_TYPE_T::UINT:
	case DEVICE_SIDE_DATA_TYPE_T::FLOAT:
		return 4;
	case DEVICE_SIDE_DATA_TYPE_T::DOUBLE:
		return 8;
	case DEVICE_SIDE_DATA_TYPE_T::FP3201:
		return 4;
	case DEVICE_SIDE_DATA_TYPE_T::FP3202:
		return 4;
	case DEVICE_SIDE_DATA_TYPE_T::FP6401:
		return 8;
	case DEVICE_SIDE_DATA_TYPE_T::FP6402:
		return 8;
	case DEVICE_SIDE_DATA_TYPE_T::FP6404:
		return 8;
	case DEVICE_SIDE_DATA_TYPE_T::FINGERPRINT:
		return 16;
	case DEVICE_SIDE_DATA_TYPE_T::ECT_CIA402_DEFAULT_TX:
		return 42;
	case DEVICE_SIDE_DATA_TYPE_T::ECT_CIA402_DEFAULT_RX:
		return 30;
	case DEVICE_SIDE_DATA_TYPE_T::DN_MFC_DEFAULT_TX:
		return 6;
	case DEVICE_SIDE_DATA_TYPE_T::DN_MFC_DEFAULT_RX:
		return 4;
	case DEVICE_SIDE_DATA_TYPE_T::DN_UPC_DEFAULT_TX:
		return 10;
	case DEVICE_SIDE_DATA_TYPE_T::DN_UPC_DEFAULT_RX:
		return 6;
	case DEVICE_SIDE_DATA_TYPE_T::DN_FRC_DEFAULT_RX:
	case DEVICE_SIDE_DATA_TYPE_T::DN_FRC_DEFAULT_TX:
		return 6;
	default:
		if(((uint32_t)data_type & 0xFFFF) == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW)
			return ((uint32_t)data_type) >> 16;
		else
			return 0;
	}
}

inline uint32_t device_io_helper::_data_type_size_in_bit(DEVICE_SIDE_DATA_TYPE_T data_type)
{
	switch(data_type)
	{
	case DEVICE_SIDE_DATA_TYPE_T::BIT:
		return 1;
	default:
		return _data_type_size_in_byte(data_type)*8;
	}
}

inline bool device_io_helper::_is_basic_data_type(DEVICE_SIDE_DATA_TYPE_T data_type)
{
	return ((uint32_t)data_type) < 0x0010;
}

inline uint32_t device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T data_type)
{
	return _data_type_size_in_bit(data_type);
}

inline uint32_t device_io_helper::data_align_in_byte(DEVICE_SIDE_DATA_TYPE_T data_type)
{
	switch(data_type)
	{
	case DEVICE_SIDE_DATA_TYPE_T::BYTE:
	case DEVICE_SIDE_DATA_TYPE_T::SBYTE:
		return 1;
	case DEVICE_SIDE_DATA_TYPE_T::SHORT:
	case DEVICE_SIDE_DATA_TYPE_T::USHORT:
		return 2;
	case DEVICE_SIDE_DATA_TYPE_T::INT:
	case DEVICE_SIDE_DATA_TYPE_T::UINT:
	case DEVICE_SIDE_DATA_TYPE_T::FLOAT:
		return 4;
	case DEVICE_SIDE_DATA_TYPE_T::DOUBLE:
		return 8;
	case DEVICE_SIDE_DATA_TYPE_T::FP3201:
		return 4;
	case DEVICE_SIDE_DATA_TYPE_T::FP3202:
		return 4;
	case DEVICE_SIDE_DATA_TYPE_T::FP6401:
		return 8;
	case DEVICE_SIDE_DATA_TYPE_T::FP6402:
		return 8;
	case DEVICE_SIDE_DATA_TYPE_T::FP6404:
		return 8;
	case DEVICE_SIDE_DATA_TYPE_T::FINGERPRINT:
		return 1;
	case DEVICE_SIDE_DATA_TYPE_T::ECT_CIA402_DEFAULT_TX:
	case DEVICE_SIDE_DATA_TYPE_T::ECT_CIA402_DEFAULT_RX:
	case DEVICE_SIDE_DATA_TYPE_T::DN_MFC_DEFAULT_TX:
	case DEVICE_SIDE_DATA_TYPE_T::DN_MFC_DEFAULT_RX:
	case DEVICE_SIDE_DATA_TYPE_T::DN_UPC_DEFAULT_TX:
	case DEVICE_SIDE_DATA_TYPE_T::DN_UPC_DEFAULT_RX:
	case DEVICE_SIDE_DATA_TYPE_T::DN_FRC_DEFAULT_RX:
	case DEVICE_SIDE_DATA_TYPE_T::DN_FRC_DEFAULT_TX:
		return 2;
	default:
		if(((uint32_t)data_type & 0xFFFF) == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW)
			return 1;
		else
			return 0;
	}
}
}





#endif /* MAIN_DEVICE_HELPER_DEVICE_HELPER_HPP_ */
