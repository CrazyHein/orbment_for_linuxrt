/*
 * r_xy_device_helper.cpp
 *
 *  Created on: 2026年2月11日
 *      Author: r2h
 */
#include <cstring>
#include "r_xy_device_helper.hpp"

using orb_devices::r_xy_access_mode_t;

namespace orb_main
{
r_xy_device_helper::r_xy_device_helper(const std::shared_ptr<orb_devices::r_xy_device> &device_ptr, R_XY_DEVICE_PROCESS_IN_DATA_T *local_process_in_data):
		__process_in_data{local_process_in_data}, __process_out_data{}, __device_io_status{}
{
	memset(__process_in_data, 0, sizeof(R_XY_DEVICE_PROCESS_IN_DATA_T));

	__device_ptr = device_ptr;

	__mode = device_ptr->access_mode();
	std::tie(__base, __bits) = device_ptr->get_address();
	_dlink_device_io_attribute.id = (uint16_t)device_ptr->device_model_identifier();
	if(__mode == r_xy_access_mode_t::x_only)
	{
		_dlink_device_io_attribute.type = (uint16_t)DEVICE_TYPE_T::DISCRETE_IN;
		_dlink_device_io_attribute.process_in_size = __bits/8;
		_dlink_device_io_attribute.process_out_size = 0;
	}else if(__mode == r_xy_access_mode_t::y_only)
	{
		_dlink_device_io_attribute.type = (uint16_t)DEVICE_TYPE_T::DISCRETE_OUT;
		_dlink_device_io_attribute.process_out_size = __bits/8;
		_dlink_device_io_attribute.process_in_size = __bits/8;
	}else if(__mode == r_xy_access_mode_t::xy)
	{
		_dlink_device_io_attribute.type = (uint16_t)DEVICE_TYPE_T::DISCRETE_MIX;
		_dlink_device_io_attribute.process_out_size = __bits/8;
		_dlink_device_io_attribute.process_in_size = (__bits/8)*2;
	}else
	{
		_dlink_device_io_attribute.type = (uint16_t)DEVICE_TYPE_T::UNKNOWN_DEVICE_TYPE;
		_dlink_device_io_attribute.process_out_size = 0;
		_dlink_device_io_attribute.process_in_size = 0;
	}

	_dlink_device_io_attribute.io_address = 0;
	_dlink_device_io_attribute.memory_address = __base;
	_dlink_device_io_attribute.control_in_size = 0;
	_dlink_device_io_attribute.control_out_size = 0;
}

r_xy_device_helper::~r_xy_device_helper(){}

void r_xy_device_helper::exchange_process_data(const timespec& time, void *param, bool refresh_diagnostic, bool refresh_process_in, bool refresh_process_out, void* local_process_out_data_ptr)
{
	orb_dlink::DEVICE_IO_REGION_MASK ioMask;

	if(refresh_process_in && _dlink_device_io_attribute.process_in_size != 0)
	{
		if(__mode == r_xy_access_mode_t::x_only)
			__device_ptr->read_x_in_word(0, _dlink_device_io_attribute.process_in_size/2, __process_in_data->x16_device.input_data);
		else if(__mode == r_xy_access_mode_t::y_only)
			__device_ptr->read_y_in_word(0, _dlink_device_io_attribute.process_in_size/2, __process_in_data->y16_device.output_data_readback);
		else if(__mode == r_xy_access_mode_t::xy)
		{
			__device_ptr->read_x_in_word(0,
					_dlink_device_io_attribute.process_in_size/4, __process_in_data->xy16_device.input_data);
			__device_ptr->read_y_in_word(0,
					_dlink_device_io_attribute.process_in_size/4, __process_in_data->xy16_device.input_data + _dlink_device_io_attribute.process_in_size/4);
		}
		__device_io_status.i_refresh_nsec = time.tv_nsec;
		__device_io_status.i_refresh_sec = time.tv_sec;
		ioMask.io_mask = 0; ioMask.process_in = 1;

		_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
				_dlink_device_io_attribute.process_in_size, (uint8_t*) __process_in_data->xy16_device.input_data);

//		if(_side_band_tx_rwlock)
//		{
//			pthread_mutex_lock(_side_band_tx_rwlock);
			for(auto iter = _side_band_tx_vector.begin(); iter !=  _side_band_tx_vector.end(); ++ iter)
			{
				switch(iter->channel)
				{
				case DEVICE_SIDE_CHANNEL_T::DISCRETE_IN_TX_RAW:
					memcpy(iter->data_ptr,
							(uint8_t*)(__process_in_data->x16_device.input_data) + iter->index,
							_data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)(iter->data_type)));
					break;
				case DEVICE_SIDE_CHANNEL_T::DISCRETE_IN_TX_BIT:
					if((*(__process_in_data->x16_device.input_data + iter->index/16)&(1<<((iter->index)%16))) != 0)
						*(uint16_t*)(iter->data_ptr) |= 1<<(iter->bit_index);
					else
						*(uint16_t*)(iter->data_ptr) &= ~(1<<(iter->bit_index));
					break;
				case DEVICE_SIDE_CHANNEL_T::DISCRETE_IN_TX_WORD:
					*(uint16_t*)(iter->data_ptr) = *(__process_in_data->x16_device.input_data + iter->index);
					break;
				default:
					break;
				}
			}
//			pthread_mutex_unlock(_side_band_tx_rwlock);
//		}
	}
	if(refresh_process_out && _dlink_device_io_attribute.process_out_size != 0)
	{
		R_XY_DEVICE_PROCESS_OUT_DATA_T *pProcessOutData = (R_XY_DEVICE_PROCESS_OUT_DATA_T*)local_process_out_data_ptr;
		if(!pProcessOutData)
		{
			ioMask.io_mask = 0; ioMask.process_out = 1;
			_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
					_dlink_device_io_attribute.process_out_size, (uint8_t*) __process_out_data.xy16_device.output_data);
			pProcessOutData = &__process_out_data;
		}
		else
		{
//			if(_side_band_rx_rwlock)
//			{
//				pthread_mutex_lock(_side_band_rx_rwlock);
				for(auto iter = _side_band_rx_vector.begin(); iter !=  _side_band_rx_vector.end(); ++ iter)
				{
					switch(iter->channel)
					{
					case DEVICE_SIDE_CHANNEL_T::DISCRETE_OUT_RX_RAW:
						memcpy((uint8_t*)(pProcessOutData->y16_device.output_data) + iter->index,
								iter->data_ptr, _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)(iter->data_type)));
						break;
					case DEVICE_SIDE_CHANNEL_T::DISCRETE_OUT_RX_BIT:
						if((*(uint16_t*)(iter->data_ptr) & (1<<(iter->bit_index))) != 0)
							*(pProcessOutData->y16_device.output_data + iter->index/16) |= (1<<((iter->index)%16));
						else
							*(pProcessOutData->y16_device.output_data + iter->index/16) &= ~(1<<((iter->index)%16));
						break;
					case DEVICE_SIDE_CHANNEL_T::DISCRETE_OUT_RX_WORD:
						*(pProcessOutData->y16_device.output_data + iter->index) = *(uint16_t*)(iter->data_ptr);
						break;
					default:
						break;
					}
				}
//				pthread_mutex_unlock(_side_band_rx_rwlock);
//			}
		}
		__device_ptr->write_y_in_word(0, _dlink_device_io_attribute.process_out_size/2, pProcessOutData->xy16_device.output_data);
		__device_io_status.o_refresh_nsec = time.tv_nsec;
		__device_io_status.o_refresh_sec = time.tv_sec;
	}

	ioMask.io_mask = 0; ioMask.status = 1;
	_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(orb_dlink::SEGMENT_DEVICE_IO_STATUS_T), (uint8_t*) &__device_io_status);
}

void r_xy_device_helper::exchange_control_data(void *param)
{

}

void r_xy_device_helper::process_out_data_migration(void *param, bool local_to_remote, void* local_process_out_data_ptr)
{
	if(((uint8_t)__mode & (uint8_t)r_xy_access_mode_t::y_only) != 0)
	{
		orb_dlink::DEVICE_IO_REGION_MASK ioMask;
		ioMask.io_mask = 0; ioMask.process_out = 1;
		if(local_to_remote)
			_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
					 sizeof(R_XY_DEVICE_PROCESS_OUT_DATA_T), (uint8_t*)local_process_out_data_ptr);
		else
			_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
					 sizeof(R_XY_DEVICE_PROCESS_OUT_DATA_T), (uint8_t*)local_process_out_data_ptr);
	}
}

void r_xy_device_helper::safe_state(void *param) noexcept
{
	uint32_t wordSize = _dlink_device_io_attribute.process_out_size / 2;
	uint16_t out = 0;

	for(uint32_t index = 0; index < wordSize; ++index)
	{
		try
		{
			__device_ptr->write_y_in_word(index, 1, &out);
		}
		catch(...)
		{

		}
	}
}

bool r_xy_device_helper::append_side_band_rx(const DEVICE_SIDE_BAND_T &band) noexcept
{
	bool res = false;
	//bool group = false;
	switch((DEVICE_TYPE_T)_dlink_device_io_attribute.type)
	{
	case DEVICE_TYPE_T::DISCRETE_OUT:
		if(band.index < (_dlink_device_io_attribute.process_out_size * 8) &&
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT &&
				band.channel == DEVICE_SIDE_CHANNEL_T::DISCRETE_OUT_RX_BIT)
			res = true;
		break;
	case DEVICE_TYPE_T::DISCRETE_MIX:
		if(band.index < (_dlink_device_io_attribute.process_out_size * 8) &&
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT  &&
				band.channel == DEVICE_SIDE_CHANNEL_T::DISCRETE_OUT_RX_BIT)
			res = true;
		break;
	default:
		res = false;
	}
	try
	{
		if(res == true)
		{
			_side_band_rx_vector.push_back(band);

			if(_bit_area_data_merge(_side_band_rx_vector, DEVICE_SIDE_CHANNEL_T::DISCRETE_OUT_RX_BIT, DEVICE_SIDE_CHANNEL_T::DISCRETE_OUT_RX_RAW))
				_raw_data_merge(_side_band_rx_vector, DEVICE_SIDE_CHANNEL_T::DISCRETE_OUT_RX_RAW);
		}
	}
	catch(...)
	{
		res = false;
	}

	return res;
}

bool r_xy_device_helper::append_side_band_tx(const DEVICE_SIDE_BAND_T &band) noexcept
{
	bool res = false;
	//bool group = false;
	switch((DEVICE_TYPE_T)_dlink_device_io_attribute.type)
	{
	case DEVICE_TYPE_T::DISCRETE_MIX:
		if(band.index < (_dlink_device_io_attribute.process_in_size * 8) &&
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT &&
				band.channel == DEVICE_SIDE_CHANNEL_T::DISCRETE_IN_TX_BIT)
			res = true;
		break;
	case DEVICE_TYPE_T::DISCRETE_IN:
		if(band.index < (_dlink_device_io_attribute.process_in_size * 8) &&
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT &&
				band.channel == DEVICE_SIDE_CHANNEL_T::DISCRETE_IN_TX_BIT)
			res = true;
		break;
	case DEVICE_TYPE_T::DISCRETE_OUT:
		if(band.index < (_dlink_device_io_attribute.process_in_size * 8) &&
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT &&
				band.channel == DEVICE_SIDE_CHANNEL_T::DISCRETE_IN_TX_BIT)
			res = true;
		break;
	default:
		res = false;
	}
	try
	{
		if(res == true)
		{
			_side_band_tx_vector.push_back(band);

			if(_bit_area_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::DISCRETE_IN_TX_BIT, DEVICE_SIDE_CHANNEL_T::DISCRETE_IN_TX_RAW))
				_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::DISCRETE_IN_TX_RAW);

		}
	}
	catch(...)
	{
		res = false;
	}

	return res;
}

bool r_xy_device_helper::append_side_band_rx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept
{
	if(strcmp(channel_name, "Bit") == 0)
	{
		DEVICE_SIDE_BAND_T band;
		band.channel = DEVICE_SIDE_CHANNEL_T::DISCRETE_OUT_RX_BIT;
		band.data_type = (uint32_t)data_type;
		band.index = index;
		band.bit_index = bit_index;
		band.data_ptr = data_ptr;
		return append_side_band_rx(band);
	}
	return false;
}

bool r_xy_device_helper::append_side_band_tx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept
{
	if(strcmp(channel_name, "Bit") == 0)
	{
		DEVICE_SIDE_BAND_T band;
		band.channel = DEVICE_SIDE_CHANNEL_T::DISCRETE_IN_TX_BIT;
		band.data_type = (uint32_t)data_type;
		band.index = index;
		band.bit_index = bit_index;
		band.data_ptr = data_ptr;
		return append_side_band_tx(band);
	}
	return false;
}
}
