/*
 * cip_assembly_io_helper.cpp
 *
 *  Created on: 2026年2月15日
 *      Author: r2h
 */
#include <cstring>
#include "cip_assembly_io_helper.hpp"

namespace orb_main
{
cip_assembly_io_helper::cip_assembly_io_helper(const std::shared_ptr<orb_peripheral::cip_assembly_io> &device_ptr, uint8_t* local_process_in_data, int32_t buffer_size):
		__process_tx_data(local_process_in_data), __process_tx_io_data(nullptr), __process_tx_diag_data(nullptr), __device_io_status{}
{
	if(buffer_size != (int32_t)(sizeof(CIP_ASSEMBLY_IO_H_DIAG_AREA_T) + device_ptr->input_size_in_byte()))
		throw orbment_ex(error_classification_t::orbment, HELP_INVALID_PARAM, "The size of local_process_in_buffer does not meet requirement.");
	__device_ptr = device_ptr;

	memset(__process_tx_data, 0, sizeof(CIP_ASSEMBLY_IO_H_DIAG_AREA_T) + device_ptr->input_size_in_byte());
	__process_tx_io_data = __process_tx_data + sizeof(CIP_ASSEMBLY_IO_H_DIAG_AREA_T);
	__process_tx_diag_data = (CIP_ASSEMBLY_IO_H_DIAG_AREA_T*)__process_tx_data;

	_dlink_device_io_attribute.id = (uint16_t)device_ptr->device_model_identifier();

	_dlink_device_io_attribute.type = (uint16_t)DEVICE_TYPE_T::CIP_ASSEMBLY_IO;
	_dlink_device_io_attribute.io_address = 0;
	_dlink_device_io_attribute.memory_address = 0;
	_dlink_device_io_attribute.process_in_size = sizeof(CIP_ASSEMBLY_IO_H_DIAG_AREA_T) + device_ptr->input_size_in_byte();
	_dlink_device_io_attribute.process_out_size = 0;
	_dlink_device_io_attribute.control_out_size = 0;
	_dlink_device_io_attribute.control_in_size = 0;

	device_ptr->read_info(((CIP_ASSEMBLY_IO_H_DIAG_AREA_T*)__process_tx_data)->info);

	memset(&__dlink_task_info_item, 0, sizeof(orb_dlink::SEGMENT_TASK_INFO_ITEM));
	__dlink_task_info_item.index = 0;
	__dlink_task_info_item.type = orb_dlink::TASK_TYPE_T::PERIODIC;
	strncpy(__dlink_task_info_item.name, cip_assembly_io::__data_sync_routine_name, TASK_NAME_LENGTH - 1);
	__dlink_task_info_item.task_periodic_param.priority = __process_tx_diag_data->info.sync_priority;
	__dlink_task_info_item.task_periodic_param.policy = orb_dlink::TASK_SCHED_POLICY_T::FIFO;
	__dlink_task_info_item.task_periodic_param.period_time_sec = __process_tx_diag_data->info.interval / 1000;
	__dlink_task_info_item.task_periodic_param.period_time_nsec = (__process_tx_diag_data->info.interval % 1000) * 1000000;
}

cip_assembly_io_helper::~cip_assembly_io_helper(){}

void cip_assembly_io_helper::bind_to_dlink_memory_object(const std::shared_ptr<orb_dlink::device_io> &device_io, const std::shared_ptr<orb_dlink::task_info> &task_info)
{
	device_io_helper::bind_to_dlink_memory_object(device_io, task_info);
	__dlink_task_info_item.index = (uint16_t)_dlink_memory_task_info->quantity_of_tasks();
	_dlink_memory_task_info->add_task_info(__dlink_task_info_item);
}

void cip_assembly_io_helper::exchange_process_data(const timespec& time, void *param, bool refresh_diagnostic, bool refresh_process_in, bool refresh_process_out, void* local_process_out_data_ptr)
{
	orb_dlink::DEVICE_IO_REGION_MASK ioMask;
	if(refresh_process_in)
	{
		uint16_t ioLength = __process_tx_diag_data->info.input_size_in_byte;
		__device_ptr->read_input_data(__process_tx_io_data, ioLength, __process_tx_diag_data->diag);

		__device_io_status.i_refresh_nsec = time.tv_nsec;
		__device_io_status.i_refresh_sec = time.tv_sec;

		ioMask.io_mask = 0;ioMask.process_in = 1;
		_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
				_dlink_device_io_attribute.process_in_size, __process_tx_data);

		__dlink_task_info_item.error_code = (int32_t)((uint32_t)(__process_tx_diag_data->diag.connection_status) + (int32_t)((__process_tx_diag_data->diag.status_code) << 8) + (int32_t)(__process_tx_diag_data->diag.actual_input_size_in_byte << 16));
		__dlink_task_info_item.task_periodic_param.monitoring_time_sec = __process_tx_diag_data->diag.interval / 1000;
		__dlink_task_info_item.task_periodic_param.monitoring_time_nsec = (__process_tx_diag_data->diag.interval % 1000) * 1000000;
		__dlink_task_info_item.task_periodic_param.max_monitoring_time_sec = __process_tx_diag_data->diag.interval_max / 1000;
		__dlink_task_info_item.task_periodic_param.max_monitoring_time_nsec = (__process_tx_diag_data->diag.interval_max % 1000) * 1000000;
		__dlink_task_info_item.task_periodic_param.min_monitoring_time_sec = __process_tx_diag_data->diag.interval_min / 1000;
		__dlink_task_info_item.task_periodic_param.min_monitoring_time_nsec = (__process_tx_diag_data->diag.interval_min % 1000) * 1000000;

		_dlink_memory_task_info->device_write(orb_dlink::MAKE_TASK_INFO_ADDR(__dlink_task_info_item.index),
				 sizeof(__dlink_task_info_item), (uint8_t*)&__dlink_task_info_item);

//		if(_side_band_tx_rwlock)
//		{
//			pthread_mutex_lock(_side_band_tx_rwlock);
			for(auto iter = _side_band_tx_vector.begin(); iter !=  _side_band_tx_vector.end(); ++ iter)
			{
				switch(iter->channel)
				{
				case DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_RAW:
					memcpy(iter->data_ptr, __process_tx_io_data + iter->index, _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)iter->data_type));
					break;
				case DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_BIT_AREA:
					if((*((uint8_t*)__process_tx_io_data +  iter->index/8)&(1<<((iter->index)%8))) != 0)
						*(uint16_t*)(iter->data_ptr) |= 1<<(iter->bit_index);
					else
						*(uint16_t*)(iter->data_ptr) &= ~(1<<(iter->bit_index));
					break;
				case DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_STATUS32:
					*(int32_t*)iter->data_ptr = __dlink_task_info_item.error_code;
					break;
				default:
					break;
				}
			}
//			pthread_mutex_unlock(_side_band_tx_rwlock);
//		}
	}
	ioMask.io_mask = 0;ioMask.status = 1;
	_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(orb_dlink::SEGMENT_DEVICE_IO_STATUS_T), (uint8_t*) &__device_io_status);

}

void cip_assembly_io_helper::exchange_control_data(void *param){}
void cip_assembly_io_helper::process_out_data_migration(void *param, bool local_to_remote, void* local_process_out_data_ptr){}
void cip_assembly_io_helper::safe_state(void *param) noexcept{}

bool cip_assembly_io_helper::append_side_band_rx(const DEVICE_SIDE_BAND_T &band) noexcept{
	return false;
}

bool cip_assembly_io_helper::append_side_band_tx(const DEVICE_SIDE_BAND_T &band) noexcept
{
	bool res = false;
	try
	{
		if(band.channel == DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_RAW &&
						(band.data_type & 0xFFFF) == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW && band.up_scale == band.down_scale &&
						band.index + _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)band.data_type) <= __process_tx_diag_data->info.input_size_in_byte)
		{
			_side_band_tx_vector.push_back(band);
			_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_RAW);
			res = true;
		}
		else if(band.channel == DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_BIT_AREA &&
						band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT &&
						band.index < __process_tx_diag_data->info.input_size_in_byte * 8)
		{
			_side_band_tx_vector.push_back(band);
			if(_bit_area_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_BIT_AREA, DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_RAW))
				_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_RAW);
			res = true;
		}
		else if(band.channel == DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_STATUS32 && band.up_scale == band.down_scale &&
						(band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::UINT || band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::INT) && band.index == 0)
		{
			_side_band_tx_vector.push_back(band);
			res = true;
		}
	}
	catch(std::exception&)
	{
		res = false;
	}
	return res;
}

bool cip_assembly_io_helper::append_side_band_rx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept{
	return false;
}

bool cip_assembly_io_helper::append_side_band_tx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept
{
	DEVICE_SIDE_BAND_T band;
	band.data_type = (uint32_t)data_type;
	band.index = index;
	band.up_scale = up;
	band.down_scale = down;
	band.data_ptr = data_ptr;
	if(strcmp(channel_name, "Raw") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_RAW;
		band.data_type = ((_data_type_size_in_byte(data_type) << 16) | (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW);
		return append_side_band_tx(band);
	}else if(strcmp(channel_name, "BitArea") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_BIT_AREA;
		band.bit_index = bit_index;
		return append_side_band_tx(band);
	}else if(strcmp(channel_name, "Status32") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::CIP_ASSEMBLY_IO_TX_STATUS32;
		return append_side_band_tx(band);
	}
	return false;
}




}
