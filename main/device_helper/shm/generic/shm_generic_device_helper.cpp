/*
 * shm_generic_device_helper.cpp
 *
 *  Created on: 2026年6月29日
 *      Author: r2h
 */
#include <cstring>
#include "shm_generic_device_helper.hpp"


namespace orb_main
{
shm_generic_device_helper::shm_generic_device_helper(const std::shared_ptr<orb_devices::r_shm_device> &device_ptr, SHM_GENERIC_DEVICE_PROCESS_IN_DATA_T *local_process_in_data):
		__device_ptr{device_ptr}, __process_in_data{local_process_in_data}
{
	std::tie(__rx_size, __tx_size) = device_ptr->size(0);
	std::tie(__base, __bits) = device_ptr->get_address();


	_dlink_device_io_attribute.id = (uint16_t)device_ptr->device_model_identifier();

	_dlink_device_io_attribute.type = (uint16_t)DEVICE_TYPE_T::SHM_GENERIC;
	_dlink_device_io_attribute.io_address = 0;
	_dlink_device_io_attribute.memory_address = __base;
	_dlink_device_io_attribute.process_in_size = __tx_size + __rx_size;
	_dlink_device_io_attribute.process_out_size = __rx_size;
	_dlink_device_io_attribute.control_out_size = 0;
	_dlink_device_io_attribute.control_in_size = 0;
}

shm_generic_device_helper::~shm_generic_device_helper()
{

}


void shm_generic_device_helper::exchange_process_data(const timespec& time, void *param, bool refresh_diagnostic, bool refresh_process_in, bool refresh_process_out, void* local_process_out_data_ptr)
{
	orb_dlink::DEVICE_IO_REGION_MASK ioMask;
	uint8_t *ptr;

	if(refresh_process_in && _dlink_device_io_attribute.process_in_size != 0)
	{
		__device_ptr->read_tx_data(0, 0, __tx_size, (uint8_t*)__process_in_data, 0);
		__device_ptr->read_rx_data(0, 0, __rx_size, (uint8_t*)__process_in_data + __tx_size, 0);

		__device_io_status.i_refresh_nsec = time.tv_nsec;
		__device_io_status.i_refresh_sec = time.tv_sec;
		ioMask.io_mask = 0; ioMask.process_in = 1;

		_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
				_dlink_device_io_attribute.process_in_size, (uint8_t*) __process_in_data);

		for(auto iter = _side_band_tx_vector.begin(); iter !=  _side_band_tx_vector.end(); ++ iter)
		{
			switch(iter->channel)
			{
			case DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RAW:
				memcpy(iter->data_ptr,
						(uint8_t*)__process_in_data + iter->index,
						_data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)(iter->data_type)));
				break;
			case DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_BIT_AREA:
				if((*((uint16_t*)__process_in_data + iter->index/16)&(1<<((iter->index)%16))) != 0)
					*(uint16_t*)(iter->data_ptr) |= 1<<(iter->bit_index);
				else
					*(uint16_t*)(iter->data_ptr) &= ~(1<<(iter->bit_index));
				break;
			case DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RXRB_RAW:
				memcpy(iter->data_ptr,
						(uint8_t*)__process_in_data + __tx_size + iter->index,
						_data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)(iter->data_type)));
				break;
			case DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RXRB_BIT_AREA:
				ptr = (uint8_t*)__process_in_data + __tx_size;
				if((*((uint16_t*)ptr + iter->index/16)&(1<<((iter->index)%16))) != 0)
					*(uint16_t*)(iter->data_ptr) |= 1<<(iter->bit_index);
				else
					*(uint16_t*)(iter->data_ptr) &= ~(1<<(iter->bit_index));
				break;
			default:
				break;
			}
		}
	}
	if(refresh_process_out && _dlink_device_io_attribute.process_out_size != 0)
	{
		SHM_GENERIC_DEVICE_PROCESS_OUT_DATA_T *pProcessOutData = (SHM_GENERIC_DEVICE_PROCESS_OUT_DATA_T*)local_process_out_data_ptr;
		if(!pProcessOutData)
		{
			ioMask.io_mask = 0; ioMask.process_out = 1;
			_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
					_dlink_device_io_attribute.process_out_size, (uint8_t*) &__process_out_data);
			pProcessOutData = &__process_out_data;
		}
		else
		{
			for(auto iter = _side_band_rx_vector.begin(); iter !=  _side_band_rx_vector.end(); ++ iter)
			{
				switch(iter->channel)
				{
				case DEVICE_SIDE_CHANNEL_T::SHM_IO_RX_RAW:
					memcpy((uint8_t*)pProcessOutData + iter->index,
							iter->data_ptr, _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)(iter->data_type)));
					break;
				case DEVICE_SIDE_CHANNEL_T::SHM_IO_RX_BIT_AREA:
					if((*(uint16_t*)(iter->data_ptr) & (1<<(iter->bit_index))) != 0)
						*((uint16_t*)pProcessOutData + iter->index/16) |= (1<<((iter->index)%16));
					else
						*((uint16_t*)pProcessOutData + iter->index/16) &= ~(1<<((iter->index)%16));
					break;
				default:
					break;
				}
			}
		}
		__device_ptr->write_rx_data(0, 0, __rx_size, (uint8_t*)pProcessOutData, 0);
		__device_io_status.o_refresh_nsec = time.tv_nsec;
		__device_io_status.o_refresh_sec = time.tv_sec;
	}

	ioMask.io_mask = 0; ioMask.status = 1;
	_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(orb_dlink::SEGMENT_DEVICE_IO_STATUS_T), (uint8_t*) &__device_io_status);
}

void shm_generic_device_helper::exchange_control_data(void *param) {}

void shm_generic_device_helper::process_out_data_migration(void *param, bool local_to_remote, void* local_process_out_data_ptr)
{
	if(_dlink_memory_device_io && __rx_size != 0)
	{
		orb_dlink::DEVICE_IO_REGION_MASK ioMask;
		ioMask.io_mask = 0; ioMask.process_out = 1;

		if(local_to_remote)
			_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask), __rx_size, (uint8_t*)local_process_out_data_ptr);
		else
			_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask), __rx_size, (uint8_t*)local_process_out_data_ptr);
	}
}

void shm_generic_device_helper::safe_state(void *param) noexcept
{
	__device_ptr->clear_rx_data(0, 0, __rx_size, 0);
}

bool shm_generic_device_helper::append_side_band_rx(const DEVICE_SIDE_BAND_T &band) noexcept
{
	bool res = false;
	try
	{
		if(band.channel == DEVICE_SIDE_CHANNEL_T::SHM_IO_RX_RAW &&
						(band.data_type & 0xFFFF) == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW && band.up_scale == band.down_scale &&
						band.index + _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)band.data_type) <= __rx_size)
		{
			_side_band_rx_vector.push_back(band);
			_raw_data_merge(_side_band_rx_vector, DEVICE_SIDE_CHANNEL_T::SHM_IO_RX_RAW);
			res = true;
		}
		else if(band.channel == DEVICE_SIDE_CHANNEL_T::SHM_IO_RX_BIT_AREA &&
						band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT &&
						band.index < __rx_size * 8)
		{
			_side_band_rx_vector.push_back(band);
			if(_bit_area_data_merge(_side_band_rx_vector, DEVICE_SIDE_CHANNEL_T::SHM_IO_RX_BIT_AREA, DEVICE_SIDE_CHANNEL_T::SHM_IO_RX_RAW))
				_raw_data_merge(_side_band_rx_vector, DEVICE_SIDE_CHANNEL_T::SHM_IO_RX_RAW);
			res = true;
		}
	}
	catch(...)
	{
		res = false;
	}
	return res;
}

bool shm_generic_device_helper::append_side_band_tx(const DEVICE_SIDE_BAND_T &band) noexcept
{
	bool res = false;
	try
	{
		switch(band.channel)
		{
		case DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RAW:
			if((band.data_type & 0xFFFF) == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW && band.up_scale == band.down_scale &&
					band.index + _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)band.data_type) <= __tx_size)
			{
				_side_band_tx_vector.push_back(band);
				_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RAW);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RXRB_RAW:
			if((band.data_type & 0xFFFF) == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW && band.up_scale == band.down_scale &&
					band.index + _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)band.data_type) <= __rx_size)
			{
				_side_band_tx_vector.push_back(band);
				_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RXRB_RAW);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_BIT_AREA:
			if(band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT && band.index < __tx_size * 8)
			{
				_side_band_tx_vector.push_back(band);
				if(_bit_area_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_BIT_AREA, DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RAW))
					_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RAW);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RXRB_BIT_AREA:
			if(band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT && band.index < __rx_size * 8)
			{
				_side_band_tx_vector.push_back(band);
				if(_bit_area_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RXRB_BIT_AREA, DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RXRB_RAW))
					_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RXRB_RAW);
				res = true;
			}
			break;
		default:
			break;
		}
	}
	catch(...)
	{
		res = false;
	}
	return res;
}

bool shm_generic_device_helper::append_side_band_rx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept
{
	DEVICE_SIDE_BAND_T band;
	band.data_type = (uint32_t)data_type;
	band.index = index;
	band.up_scale = up;
	band.down_scale = down;
	band.data_ptr = data_ptr;
	if(strcmp(channel_name, "Raw") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::SHM_IO_RX_RAW;
		band.data_type = ((_data_type_size_in_byte(data_type) << 16) | (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW);
		return append_side_band_rx(band);
	}else if(strcmp(channel_name, "BitArea") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::SHM_IO_RX_BIT_AREA;
		band.bit_index = bit_index;
		return append_side_band_rx(band);
	}
	return false;
}

bool shm_generic_device_helper::append_side_band_tx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept
{
	DEVICE_SIDE_BAND_T band;
	band.data_type = (uint32_t)data_type;
	band.index = index;
	band.up_scale = up;
	band.down_scale = down;
	band.data_ptr = data_ptr;
	if(strcmp(channel_name, "Raw") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RAW;
		band.data_type = ((_data_type_size_in_byte(data_type) << 16) | (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW);
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "RawReadback") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RXRB_RAW;
		band.data_type = (_data_type_size_in_byte(data_type) << 16) | (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "BitArea") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_BIT_AREA;
		band.bit_index = bit_index;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "BitAreaReadback") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::SHM_IO_TX_RXRB_BIT_AREA;
		band.bit_index = bit_index;
		return append_side_band_tx(band);
	}

	return false;
}




}
