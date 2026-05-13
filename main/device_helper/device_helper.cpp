/*
 * device_helper.cpp
 *
 *  Created on: 2026年2月10日
 *      Author: r2h
 */
#include "device_helper.hpp"

namespace orb_main
{
device_io_helper::device_io_helper(): _device_io_index(0), _dlink_memory_device_io{}, _dlink_memory_task_info{},
		_dlink_device_io_attribute{},
		_side_band_rx_rwlock{nullptr}, _side_band_tx_rwlock{nullptr}
{
}

device_io_helper::~device_io_helper(){}

void device_io_helper::bind_to_dlink_memory_object(const std::shared_ptr<orb_dlink::device_io> &device_io, const std::shared_ptr<orb_dlink::task_info> &task_info)
{
	_dlink_memory_task_info = task_info;
	device_io->add_device_io_image(_dlink_device_io_attribute);
	_device_io_index = device_io->quantity_of_io_images() - 1;
	_dlink_memory_device_io = device_io;
}


void device_io_helper::clear_side_band_rx()
{
	_side_band_rx_vector.clear();
	_side_band_rx_vector.shrink_to_fit();
}
void device_io_helper::clear_side_band_tx()
{
	_side_band_tx_vector.clear();
	_side_band_tx_vector.shrink_to_fit();
}

void device_io_helper::set_side_band_rw_lock(pthread_mutex_t* txLock, pthread_mutex_t* rxLock)
{
	_side_band_tx_rwlock = txLock;
	_side_band_rx_rwlock = rxLock;
}

void device_io_helper::_raw_data_merge(std::vector<DEVICE_SIDE_BAND_T> &v, DEVICE_SIDE_CHANNEL_T raw_channel)
{
	if (v.size() < 2) return;
	uint32_t bytes = ((uint32_t)(v.rbegin()->data_type) >> 16) + ((uint32_t)((v.rbegin() + 1)->data_type) >> 16);
	if (v.rbegin()->channel != (v.rbegin() + 1)->channel || v.rbegin()->channel != raw_channel) return;
	if (v.rbegin()->index != (v.rbegin() + 1)->index + (int32_t)_data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)(v.rbegin() + 1)->data_type)) return;
	if ((v.rbegin()->data_type & 0xFFFF) != ((v.rbegin() + 1)->data_type & 0xFFFF)) return;
	if ((v.rbegin()->data_type & 0xFFFF) != (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW) return;
	if (bytes > 65535) return;

	uintptr_t a0 = (uintptr_t)v.rbegin()->data_ptr;
	uintptr_t a1 = (uintptr_t)(v.rbegin() + 1)->data_ptr;
	if(a0 - a1 != (uintptr_t)_data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)(v.rbegin() + 1) ->data_type)) return;

	DEVICE_SIDE_BAND_T band{};
	band.data_ptr = (void*)a1;
	band.index = (v.rbegin() + 1)->index;
	band.channel = v.rbegin()->channel;
	band.data_type = (bytes << 16) | (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW;

	v.erase(v.end() - 2, v.end());
	v.push_back(band);
}

bool device_io_helper::_bit_area_data_merge(std::vector<DEVICE_SIDE_BAND_T> &v,  DEVICE_SIDE_CHANNEL_T bit_channel, DEVICE_SIDE_CHANNEL_T byte_channel)
{
	bool group = false;
	std::vector<DEVICE_SIDE_BAND_T>::reverse_iterator iter;
	DEVICE_SIDE_BAND_T band{};

	if(v.rbegin()->channel != bit_channel) return false;

	if ((v.rbegin()->index) % 8 == 7 &&
			((v.rbegin()->bit_index) == 15 || (v.rbegin()->bit_index) == 7))
	{
		for (iter = v.rbegin(); iter != v.rend() - 1; ++iter)
		{

			if (iter->index == (iter + 1)->index + 1 &&
				iter->bit_index == (iter + 1)->bit_index + 1 &&
				iter->channel == (iter + 1)->channel &&
				iter->data_ptr == (iter + 1)->data_ptr)
			{
				if ((iter->bit_index == 1 && v.rbegin()->bit_index == 7) ||
						(iter->bit_index == 9 && v.rbegin()->bit_index == 15))
				{
					group = true;
					break;
				}
				else
					continue;
			}
			else
				break;
		}
		if (group)
		{
			band.channel = byte_channel;
			band.data_type = (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW | 0x00010000;
			band.index = v.rbegin()->index / 8;
			band.data_ptr = ((uint8_t*)v.rbegin()->data_ptr) + ((v.rbegin()->bit_index) == 15 ? 1 : 0);
			v.erase(v.end() - 8, v.end());
			v.push_back(band);
		}
	}
	return group;
}
}
