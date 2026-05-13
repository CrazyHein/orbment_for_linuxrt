/*
 * r_ec92_device_helper.cpp
 *
 *  Created on: 2026年3月19日
 *      Author: r2h
 */
#include <cstring>
#include "r_ec92_device_helper.hpp"

namespace orb_main
{
r_ec92_device_helper::r_ec92_device_helper(const std::shared_ptr<orb_devices::r_ec92_device> &device_ptr, R_EC92_DEVICE_PROCESS_IN_DATA_T *local_process_in_data):
		__process_in_data{local_process_in_data}, __device_io_status{}, __control_in_data{}, __control_out_data{}
{
	memset(__process_in_data, 0, sizeof(R_EC92_DEVICE_PROCESS_IN_DATA_T));
	__device_ptr = device_ptr;

	std::tie(__base, __bits) = device_ptr->get_address();
	__num_of_slaves = device_ptr->number_of_slaves_registered();
	__rx_size_in_word = device_ptr->rx_size_in_word();
	__tx_size_in_word = device_ptr->tx_size_in_word();

	_dlink_device_io_attribute.id = (uint16_t)device_ptr->device_model_identifier();
	_dlink_device_io_attribute.type = (uint16_t)DEVICE_TYPE_T::ETHERCAT_IO_MASTER;
	_dlink_device_io_attribute.io_address = 0;
	_dlink_device_io_attribute.memory_address = __base;
	_dlink_device_io_attribute.process_in_size = sizeof(R_EC92_DEVICE_PROCESS_IN_DATA_T);
	_dlink_device_io_attribute.process_out_size = sizeof(R_EC92_DEVICE_PROCESS_OUT_DATA_T);
	_dlink_device_io_attribute.control_out_size = sizeof(R_EC92_DEVICE_CONTROL_OUT_DATA_T);
	_dlink_device_io_attribute.control_in_size = sizeof(R_EC92_DEVICE_CONTROL_IN_DATA_T);
}

r_ec92_device_helper::~r_ec92_device_helper(){}

void r_ec92_device_helper::exchange_process_data(const timespec& time, void *param, bool refresh_diagnostic, bool refresh_process_in, bool refresh_process_out, void* local_process_out_data_ptr)
{
	orb_dlink::DEVICE_IO_REGION_MASK ioMask;
	if(refresh_process_in)
	{
		__device_ptr->read_master_diagnostic_info(&__process_in_data->diagnostic_info);
		__device_ptr->read_slaves_error_code(0, __num_of_slaves, nullptr, __process_in_data->slave_error_status);
		__process_in_data->master_state_machine = __device_ptr->current_master_sm();
		__device_ptr->current_slave_sm(0, __num_of_slaves, __process_in_data->slave_state_machine);

		for(uint16_t i = 0; i < __num_of_slaves; ++i)
		{
			if(__process_in_data->diagnostic_info.configuration_state == R_EC92_CFG_COMPLETE &&
					__process_in_data->slave_state_machine[i] == R_EC92_ESM_OP &&
					__process_in_data->slave_error_status[i] == 0)
				*(__process_in_data->slave_io_com + i/8) |= (1 << (i % 8));
			else
				*(__process_in_data->slave_io_com + i/8) &= ~(1 << (i % 8));
		}

		__device_ptr->read_slave_pdo(0, 0, __tx_size_in_word, __process_in_data->tx_pdo_data);

		ioMask.io_mask = 0;ioMask.process_in = 1;
		_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
				 (intptr_t)(((R_EC92_DEVICE_PROCESS_IN_DATA_T*)(0))->rx_pdo_data) + __rx_size_in_word* sizeof(uint16_t),
				 (uint8_t*)__process_in_data);

		__device_io_status.i_refresh_nsec = time.tv_nsec;
		__device_io_status.i_refresh_sec = time.tv_sec;

//		if(_side_band_tx_rwlock)
//		{
//			pthread_mutex_lock(_side_band_tx_rwlock);
			for(auto iter = _side_band_tx_vector.begin(); iter !=  _side_band_tx_vector.end(); ++ iter)
			{
				switch(iter->channel)
				{
				case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RAW:
					memcpy(iter->data_ptr, (uint8_t*)(__process_in_data->tx_pdo_data) + iter->index,
							_data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)iter->data_type));
					break;
				case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_SLV:
					*((uint16_t*)iter->data_ptr) = __process_in_data->diagnostic_info.number_of_slaves_registered;
					break;
				case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_CFG:
					*((uint16_t*)iter->data_ptr) = __process_in_data->diagnostic_info.configuration_state;
					break;
				case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_IO_COM:
					*((uint16_t*)iter->data_ptr) = __process_in_data->diagnostic_info.communication_state;
					break;
				case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_INFO:
					*((uint32_t*)iter->data_ptr) = __process_in_data->diagnostic_info.master_error.raw +
													(__process_in_data->diagnostic_info.cable_error.raw << 16);
					break;
				case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_SLV_INFO:
					*(uint16_t*)iter->data_ptr =
							__process_in_data->diagnostic_info.configuration_state == R_EC92_CFG_COMPLETE ?
									__process_in_data->slave_error_status[iter->index] : 0xFFFF;
					break;
				case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_SLV_IO_COM:
					if((*(__process_in_data->slave_io_com +  iter->index/8)&(1<<((iter->index)%8))) != 0)
						*(uint16_t*)(iter->data_ptr) |= 1<<(iter->bit_index);
					else
						*(uint16_t*)(iter->data_ptr) &= ~(1<<(iter->bit_index));
					break;
				case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_SLV_IO_COM_RAW:
					memcpy(iter->data_ptr, __process_in_data->slave_io_com + iter->index, _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)iter->data_type));
					break;
				case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_BIT_AREA:
					if((*(__process_in_data->tx_pdo_data +  iter->index/16)&(1<<((iter->index)%16))) != 0)
						*(uint16_t*)(iter->data_ptr) |= 1<<(iter->bit_index);
					else
						*(uint16_t*)(iter->data_ptr) &= ~(1<<(iter->bit_index));
					break;
				case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_RAW:
					memcpy(iter->data_ptr, (uint8_t*)(__process_in_data->rx_pdo_data) + iter->index, _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)iter->data_type));
					break;
				case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_BIT_AREA:
					if((*(__process_in_data->rx_pdo_data +  iter->index/16)&(1<<((iter->index)%16))) != 0)
						*(uint16_t*)(iter->data_ptr) |= 1<<(iter->bit_index);
					else
						*(uint16_t*)(iter->data_ptr) &= ~(1<<(iter->bit_index));
					break;
				default:
					break;
				}
			}
//			pthread_mutex_unlock(_side_band_tx_rwlock);
//		}
	}
	if(refresh_process_out)
	{
		R_EC92_DEVICE_PROCESS_OUT_DATA_T * pProcessOutData = (R_EC92_DEVICE_PROCESS_OUT_DATA_T*)local_process_out_data_ptr;
		if(!pProcessOutData)
		{
			ioMask.io_mask = 0; ioMask.process_out = 1;
			_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
					(intptr_t)(((R_EC92_DEVICE_PROCESS_OUT_DATA_T*)(0))->rx_pdo_data) + __rx_size_in_word * sizeof(uint16_t),
					(uint8_t*)&__process_out_data);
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
					case DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_RAW:
						memcpy((uint8_t*)(pProcessOutData->rx_pdo_data) + iter->index,
								iter->data_ptr, _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)iter->data_type));
						break;
					case DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_BIT_AREA:
						if((*(uint16_t*)(iter->data_ptr) & (1<<(iter->bit_index))) != 0)
							*(pProcessOutData->rx_pdo_data + iter->index/16) |= (1<<((iter->index)%16));
						else
							*(pProcessOutData->rx_pdo_data + iter->index/16) &= ~(1<<((iter->index)%16));
						break;
					default:
						break;
					}
				}
//				pthread_mutex_unlock(_side_band_rx_rwlock);
//			}
		}
		auto writeSize = __device_ptr->write_slave_pdo(0, 0,__rx_size_in_word, pProcessOutData->rx_pdo_data);
		memcpy(__process_in_data->rx_pdo_data, pProcessOutData->rx_pdo_data, writeSize*2);

		__device_io_status.o_refresh_nsec = time.tv_nsec;
		__device_io_status.o_refresh_sec = time.tv_sec;
	}
	ioMask.io_mask = 0;ioMask.status = 1;
	_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(orb_dlink::SEGMENT_DEVICE_IO_STATUS_T), (uint8_t*) &__device_io_status);
}

void r_ec92_device_helper::exchange_control_data(void *param)
{
	uint8_t deviceHandShakeByte;
	orb_dlink::DEVICE_IO_REGION_MASK ioMask;
	ioMask.io_mask = 0;ioMask.control_in = 1;
	_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(R_EC92_DEVICE_CONTROL_IN_DATA), (uint8_t*) &__control_in_data);
	ioMask.io_mask = 0; ioMask.control_out = 1;
	_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(__control_out_data.device_handshake_byte), &deviceHandShakeByte);

	if (__control_in_data.host_handshake_byte != deviceHandShakeByte)
	{
		try
		{
			__control_out_data.control_result = ORBMENT_OK;
			switch (__control_in_data.control_command)
			{
			case R_EC92_CONTROL_COMMAND_T::UPLOAD_SDO:
				__control_out_data.upload_sdo.sdo.slave_address = __control_in_data.upload_sdo.slave_address;
				__control_out_data.upload_sdo.sdo.object_index = __control_in_data.upload_sdo.object_index;
				__control_out_data.upload_sdo.sdo.object_sub_index = __control_in_data.upload_sdo.object_sub_index;
				__control_out_data.upload_sdo.sdo.data_size_in_byte = 0;
				__control_out_data.upload_sdo.error = __device_ptr->sdo_upload(__control_in_data.upload_sdo.timeout, &__control_out_data.upload_sdo.sdo);
				break;
			case R_EC92_CONTROL_COMMAND_T::DOWNLOAD_SDO:
				__control_out_data.download_sdo.error = __device_ptr->sdo_download(__control_in_data.download_sdo.timeout, &__control_in_data.download_sdo.sdo);
				break;
			case R_EC92_CONTROL_COMMAND_T::READ_PDO_INFO:
				__control_out_data.read_slave_pdo_info.slave_node_index = __device_ptr->slave_addr_to_idx(__control_in_data.read_slave_index.slave_node_address);
				__device_ptr->read_slave_node_pdo_info(__control_in_data.read_slave_pdo_info.slave_node_address,
						&__control_out_data.read_slave_pdo_info.slave_node_tx_pdo_info,
						&__control_out_data.read_slave_pdo_info.slave_node_rx_pdo_info);
				break;
			case R_EC92_CONTROL_COMMAND_T::READ_EVENT_HISTORY:
				__control_out_data.read_event_history.count = __device_ptr->event_history(__control_in_data.read_event_history.count, __control_out_data.read_event_history.event_historys);
				break;
			case R_EC92_CONTROL_COMMAND_T::REQUEST_MASTER_ESM:
				__control_out_data.request_master_esm.error = __device_ptr->request_master_sm(
						__control_in_data.request_master_esm.timeout, __control_in_data.request_master_esm.esm);
				break;
			case R_EC92_CONTROL_COMMAND_T::REQUEST_SLAVE_ESM:
				__control_in_data.request_slave_esm.slave_node_address = __device_ptr->slave_addr_to_idx(__control_in_data.request_slave_esm.slave_node_address);
				__control_out_data.request_slave_esm.error = __device_ptr->request_slave_sm(
						__control_in_data.request_slave_esm.timeout, __control_in_data.request_slave_esm.slave_node_address,
						__control_in_data.request_slave_esm.esm, true);
				break;
			case R_EC92_CONTROL_COMMAND_T::READ_SLAVE_INDEX:
				__control_out_data.read_slave_index.slave_node_index = __device_ptr->slave_addr_to_idx(__control_in_data.read_slave_index.slave_node_address);
				break;
			case R_EC92_CONTROL_COMMAND_T::READ_SLAVE_ADDRESS:
				__control_out_data.read_slave_address.slave_node_address = __device_ptr->slave_idx_to_addr(__control_in_data.read_slave_address.slave_node_index);
				break;
			case R_EC92_CONTROL_COMMAND_T::STOP_COMMUNICATION:
				__device_ptr->stop_communication(__control_in_data.stop_communication.timeout);
				break;
			case R_EC92_CONTROL_COMMAND_T::RESTART_COMMUNICATION:
				__device_ptr->restart_communication(__control_in_data.restart_communication.timeout);
				break;
			default:
				__control_out_data.control_result = IOCTRL_UNKNOWN_DEV_CTRL_CMD;
			}
		}
		catch(orbment_ex &e)
		{
			__control_out_data.control_result = e.integrated_errorno();
		}
		__control_out_data.device_handshake_byte = __control_in_data.host_handshake_byte;

		ioMask.io_mask = 0;ioMask.control_out = 1;
		_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index,ioMask),
				sizeof(R_EC92_DEVICE_CONTROL_OUT_DATA),(uint8_t*) &__control_out_data);
	}
}

void r_ec92_device_helper::process_out_data_migration(void *param, bool local_to_remote, void* local_process_out_data_ptr)
{
	if(_dlink_memory_device_io)
	{
		orb_dlink::DEVICE_IO_REGION_MASK ioMask;
		ioMask.io_mask = 0; ioMask.process_out = 1;
		int32_t length = (intptr_t)(((R_EC92_DEVICE_PROCESS_OUT_DATA_T*)(0))->rx_pdo_data) + __rx_size_in_word * sizeof(uint16_t);

		if(local_to_remote)
			_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),length, (uint8_t*)local_process_out_data_ptr);
		else
			_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask), length, (uint8_t*)local_process_out_data_ptr);
	}
}

void r_ec92_device_helper::safe_state(void *param) noexcept
{
	try
	{
		__device_ptr->request_master_sm(10000, R_EC92_ESM_SAFEOP);
	}
	catch(...)
	{

	}
}

bool r_ec92_device_helper::append_side_band_rx(const DEVICE_SIDE_BAND_T &band) noexcept
{
	bool res = false;
	try
	{
		if(band.channel == DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_RAW &&
				(band.data_type & 0xFFFF) == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW && band.up_scale == band.down_scale &&
				band.index + _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)band.data_type) <= 2*R_EC92_OUTPUT_DATA_SIZE_IN_WORD
				)
		{
			_side_band_rx_vector.push_back(band);
			_raw_data_merge(_side_band_rx_vector, DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_RAW);
			res = true;
		}
		else if(band.channel == DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_BIT_AREA && band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT &&
				band.index < 2*8*R_EC92_OUTPUT_DATA_SIZE_IN_WORD)
		{
			_side_band_rx_vector.push_back(band);
			if(_bit_area_data_merge(_side_band_rx_vector, DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_BIT_AREA, DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_RAW))
				_raw_data_merge(_side_band_rx_vector, DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_RAW);
			res = true;
		}
	}
	catch(...)
	{
		res = false;
	}
	return res;
}

bool r_ec92_device_helper::append_side_band_tx(const DEVICE_SIDE_BAND_T &band) noexcept
{
	bool res = false;
	try
	{
		switch(band.channel)
		{
		case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RAW:
			if((band.data_type & 0xFFFF) == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW && band.up_scale == band.down_scale &&
					band.index + _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)band.data_type) <= 2*R_EC92_INPUT_DATA_SIZE_IN_WORD)
			{
				_side_band_tx_vector.push_back(band);
				_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RAW);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_RAW:
			if((band.data_type & 0xFFFF) == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW && band.up_scale == band.down_scale &&
					band.index + _data_type_size_in_byte((DEVICE_SIDE_DATA_TYPE_T)band.data_type) <= 2*R_EC92_OUTPUT_DATA_SIZE_IN_WORD)
			{
				_side_band_tx_vector.push_back(band);
				_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_RAW);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_SLV:
			if(band.up_scale == band.down_scale && band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::USHORT && band.index == 0)
			{
				_side_band_tx_vector.push_back(band);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_CFG:
			if(band.up_scale == band.down_scale && band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::USHORT && band.index == 0)
			{
				_side_band_tx_vector.push_back(band);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_INFO:
			if(band.up_scale == band.down_scale && band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::UINT && band.index == 0)
			{
				_side_band_tx_vector.push_back(band);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_IO_COM:
			if(band.up_scale == band.down_scale && band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::USHORT && band.index == 0)
			{
				_side_band_tx_vector.push_back(band);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_SLV_INFO:
			if(band.up_scale == band.down_scale && band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::USHORT && band.index < R_EC92_SALVES_CAPACITY)
			{
				_side_band_tx_vector.push_back(band);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_SLV_IO_COM:
			if(band.up_scale == band.down_scale && band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT && band.index < R_EC92_SALVES_CAPACITY)
			{
				_side_band_tx_vector.push_back(band);
				if(_bit_area_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_SLV_IO_COM, DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_SLV_IO_COM_RAW))
					_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_SLV_IO_COM_RAW);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_BIT_AREA:
			if(band.up_scale == band.down_scale && band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT && band.index < 2*8*R_EC92_INPUT_DATA_SIZE_IN_WORD)
			{
				_side_band_tx_vector.push_back(band);
				if(_bit_area_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_BIT_AREA, DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RAW))
					_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RAW);
				res = true;
			}
			break;
		case DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_BIT_AREA:
			if(band.up_scale == band.down_scale && band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::BIT && band.index < 2*8*R_EC92_OUTPUT_DATA_SIZE_IN_WORD)
			{
				_side_band_tx_vector.push_back(band);
				if(_bit_area_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_BIT_AREA, DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_RAW))
					_raw_data_merge(_side_band_tx_vector, DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_RAW);
				res = true;
			}
			break;
		default:
			break;
		}
	}
	catch(std::exception&)
	{
		res = false;
	}
	return res;
}

bool r_ec92_device_helper::append_side_band_rx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept
{
	DEVICE_SIDE_BAND_T band;
	R_EC92_SLAVE_PDO_INFO_T pdoInfo;
	band.data_type = (uint32_t)data_type;
	band.index = index;
	band.up_scale = up;
	band.down_scale = down;
	band.data_ptr = data_ptr;
	if(strcmp(channel_name, "Raw") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_RAW;
		band.data_type = (_data_type_size_in_byte(data_type) << 16) | (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW;
		return append_side_band_rx(band);
	}else if(strcmp(channel_name, "BitArea") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_BIT_AREA;
		band.bit_index = bit_index;
		return append_side_band_rx(band);
	}else if(strcmp(channel_name, "BitIndex") == 0)
	{
		try
		{
			__device_ptr->read_slave_node_pdo_info(index/10000, nullptr, &pdoInfo);
			band.index = pdoInfo.slave_data_offset_in_word * 16 + index % 10000;
			band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_BIT_AREA;
			band.bit_index = bit_index;
			return append_side_band_rx(band);
		}
		catch(...)
		{
			return false;
		}
	}else if(strcmp(channel_name, "ByteIndex") == 0)
	{
		try
		{
			__device_ptr->read_slave_node_pdo_info(index/10000, nullptr, &pdoInfo);
			band.index = pdoInfo.slave_data_offset_in_word * 2 + index % 10000;
			band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_RX_RAW;
			band.data_type = (_data_type_size_in_byte(data_type) << 16) | (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW;
			return append_side_band_rx(band);
		}
		catch(...)
		{
			return false;
		}
	}
	return false;
}

bool r_ec92_device_helper::append_side_band_tx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept
{
	DEVICE_SIDE_BAND_T band;
	R_EC92_SLAVE_PDO_INFO_T pdoInfo;
	band.data_type = (uint32_t)data_type;
	band.index = index;
	band.up_scale = up;
	band.down_scale = down;
	band.data_ptr = data_ptr;
	if(strcmp(channel_name, "Raw") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RAW;
		band.data_type = (_data_type_size_in_byte(data_type) << 16) | (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "RawReadback") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_RAW;
		band.data_type = (_data_type_size_in_byte(data_type) << 16) | (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "NetSLV") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_SLV;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "NetCFG") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_CFG;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "NetIOCOM") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_IO_COM;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "NetInfo") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_NET_INFO;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "NodeInfo") == 0)
	{
		try
		{
			band.index = __device_ptr->slave_addr_to_idx(band.index);
			band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_SLV_INFO;
			return append_side_band_tx(band);
		}
		catch(...)
		{
			return false;
		}
	}
	else if(strcmp(channel_name, "NodeIOCOM") == 0)
	{
		try
		{
			band.index = __device_ptr->slave_addr_to_idx(band.index);
			band.bit_index = bit_index;
			band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_SLV_IO_COM;
			return append_side_band_tx(band);
		}
		catch(...)
		{
			return false;
		}
	}
	else if(strcmp(channel_name, "BitArea") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_BIT_AREA;
		band.bit_index = bit_index;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "BitAreaReadback") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_BIT_AREA;
		band.bit_index = bit_index;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "BitIndex") == 0)
	{
		try
		{
			__device_ptr->read_slave_node_pdo_info(index/10000, &pdoInfo, nullptr);
			band.index = pdoInfo.slave_data_offset_in_word * 16 + index % 10000;
			band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_BIT_AREA;
			band.bit_index = bit_index;
			return append_side_band_tx(band);
		}
		catch(...)
		{
			return false;
		}
	}
	else if(strcmp(channel_name, "BitIndexReadback") == 0)
	{
		try
		{
			__device_ptr->read_slave_node_pdo_info(index/10000, nullptr, &pdoInfo);
			band.index = pdoInfo.slave_data_offset_in_word * 16 + index % 10000;
			band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_BIT_AREA;
			band.bit_index = bit_index;
			return append_side_band_tx(band);
		}
		catch(...)
		{
			return false;
		}
	}
	else if(strcmp(channel_name, "ByteIndex") == 0)
	{
		try
		{
			__device_ptr->read_slave_node_pdo_info(index/10000,  &pdoInfo, nullptr);
			band.index = pdoInfo.slave_data_offset_in_word * 2 + index % 10000;
			band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RAW;
			band.data_type = (_data_type_size_in_byte(data_type) << 16) | (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW;
			return append_side_band_tx(band);
		}
		catch(...)
		{
			return false;
		}
	}
	else if(strcmp(channel_name, "ByteIndexReadback") == 0)
	{
		try
		{
			__device_ptr->read_slave_node_pdo_info(index/10000,  nullptr, &pdoInfo);
			band.index = pdoInfo.slave_data_offset_in_word * 2 + index % 10000;
			band.channel = DEVICE_SIDE_CHANNEL_T::ECAT_IO_TX_RXRB_RAW;
			band.data_type = (_data_type_size_in_byte(data_type) << 16) | (uint32_t)DEVICE_SIDE_DATA_TYPE_T::RAW;
			return append_side_band_tx(band);
		}
		catch(...)
		{
			return false;
		}
	}

	return false;
}


}
