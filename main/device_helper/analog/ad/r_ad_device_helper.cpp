/*
 * r_ad_device_helper.cpp
 *
 *  Created on: 2026年3月2日
 *      Author: r2h
 */
#include <cstring>
#include "r_ad_device_helper.hpp"

namespace orb_main
{
r_ad_device_helper::r_ad_device_helper(const std::shared_ptr<orb_devices::r_ad_device> &device_ptr, R_AD_DEVICE_PROCESS_IN_DATA_T *local_process_in_data):
		__process_in_data{local_process_in_data}, __device_io_status{}, __control_in_data{}, __control_out_data{}
{
	memset(__process_in_data, 0, sizeof(R_AD_DEVICE_PROCESS_IN_DATA_T));
	__device_ptr = device_ptr;

	std::tie(__device_type, __num_of_channels, __channel_mask, __channel_conversion_speed) = device_ptr->get_hardward_features();
	std::tie(__base, __bits) = device_ptr->get_address();

	_dlink_device_io_attribute.id = (uint16_t)device_ptr->device_model_identifier();
	_dlink_device_io_attribute.type = (uint16_t)DEVICE_TYPE_T::ANALOG_IN;
	_dlink_device_io_attribute.io_address = 0;
	_dlink_device_io_attribute.memory_address = __base;
	_dlink_device_io_attribute.process_in_size = sizeof(R_AD_DEVICE_PROCESS_IN_DATA_T);
	_dlink_device_io_attribute.control_out_size = sizeof(R_AD_DEVICE_CONTROL_OUT_DATA_T);
	_dlink_device_io_attribute.control_in_size = sizeof(R_AD_DEVICE_CONTROL_IN_DATA_T);
}

r_ad_device_helper::~r_ad_device_helper(){}


void r_ad_device_helper::exchange_process_data(const timespec& time, void *param, bool refresh_diagnostic, bool refresh_process_in, bool refresh_process_out, void* local_process_out_data_ptr)
{
	uint16_t devError = 0;
	uint16_t devAlarm = 0;
	orb_dlink::DEVICE_IO_REGION_MASK ioMask;

	if(refresh_diagnostic)
	{
		devError = __device_ptr->read_device_error_info();
		__device_ptr->read_device_alarm_info(nullptr, nullptr, nullptr, nullptr, nullptr, &devAlarm);
		__device_io_status.error_code = devError + (devAlarm << 16);
	}

	if(refresh_process_in)
	{
		__device_ptr->read_chananel_digital_output_value(__channel_mask, __process_in_data->channel_raw_value);
		__device_ptr->read_chananel_digital_operation_value(__channel_mask,__process_in_data->channel_operation_value);
		if(refresh_diagnostic)
		{
			__process_in_data->latest_error_code = devError;
			__process_in_data->latest_alarm_code = devAlarm;
		}
		else
		{
			__device_ptr->read_device_alarm_info(nullptr, nullptr, nullptr, nullptr, nullptr, &__process_in_data->latest_alarm_code);
			__process_in_data->latest_error_code = __device_ptr->read_device_error_info();
		}

		__device_io_status.i_refresh_nsec = time.tv_nsec;
		__device_io_status.i_refresh_sec = time.tv_sec;

		ioMask.io_mask = 0;ioMask.process_in = 1;
		_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
				sizeof(R_AD_DEVICE_PROCESS_IN_DATA_T), (uint8_t*) __process_in_data);

//		if(_side_band_tx_rwlock)
//		{
//			pthread_mutex_lock(_side_band_tx_rwlock);
			for(auto iter = _side_band_tx_vector.begin(); iter !=  _side_band_tx_vector.end(); ++ iter)
			{
				if(iter->up_scale != iter->down_scale)
				{
					switch((DEVICE_SIDE_DATA_TYPE_T)iter->data_type)
					{
					case DEVICE_SIDE_DATA_TYPE_T::SHORT:
						*(int16_t*)(iter->data_ptr) = (int16_t)__channel_scaled_process_value(iter->index, iter->up_scale, iter->down_scale);
						break;
					case DEVICE_SIDE_DATA_TYPE_T::INT:
						*(int32_t*)(iter->data_ptr) = (int32_t)__channel_scaled_process_value(iter->index, iter->up_scale, iter->down_scale);
						break;
					case DEVICE_SIDE_DATA_TYPE_T::FLOAT:
						*(float*)(iter->data_ptr) = (float)__channel_scaled_process_value(iter->index, iter->up_scale, iter->down_scale);
						break;
					case DEVICE_SIDE_DATA_TYPE_T::DOUBLE:
						*(double*)(iter->data_ptr) = (double)__channel_scaled_process_value(iter->index, iter->up_scale, iter->down_scale);
						break;
					default:
						break;
					}
				}
				else
				{
					switch((DEVICE_SIDE_DATA_TYPE_T)iter->data_type)
					{
					case DEVICE_SIDE_DATA_TYPE_T::SHORT:
						*(int16_t*)(iter->data_ptr) = (int16_t)__process_in_data->channel_raw_value[iter->index];
						break;
					case DEVICE_SIDE_DATA_TYPE_T::INT:
						*(int32_t*)(iter->data_ptr) = (int32_t)__process_in_data->channel_raw_value[iter->index];
						break;
					case DEVICE_SIDE_DATA_TYPE_T::FLOAT:
						*(float*)(iter->data_ptr) = (float)__process_in_data->channel_raw_value[iter->index];
						break;
					case DEVICE_SIDE_DATA_TYPE_T::DOUBLE:
						*(double*)(iter->data_ptr) = (double)__process_in_data->channel_raw_value[iter->index];
						break;
					default:
						break;
					}
				}
			}
//			pthread_mutex_unlock(_side_band_tx_rwlock);
//		}
	}
	ioMask.io_mask = 0;ioMask.status = 1;
	_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(orb_dlink::SEGMENT_DEVICE_IO_STATUS_T), (uint8_t*) &__device_io_status);
}

void r_ad_device_helper::exchange_control_data(void *param)
{
	uint8_t deviceHandShakeByte;
	orb_dlink::DEVICE_IO_REGION_MASK ioMask;
	ioMask.io_mask = 0;ioMask.control_in = 1;
	_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(R_AD_DEVICE_CONTROL_IN_DATA_T), (uint8_t*) &__control_in_data);

	ioMask.io_mask = 0;ioMask.control_out = 1;
	_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(__control_out_data.device_handshake_byte), &deviceHandShakeByte);

	if (__control_in_data.host_handshake_byte != deviceHandShakeByte)
	{
		try
		{
			__control_out_data.control_result = ORBMENT_OK;
			switch (__control_in_data.control_command)
			{
			case R_AD_DEVICE_CONTROL_COMMAND_T::READ_STARTUP_PARAM:
				__device_ptr->get_channel_startup_parameters(__control_in_data.read_startup_parameter.channel_index,
																&__control_out_data.startup_param.channel_startup_param);
				break;
			case R_AD_DEVICE_CONTROL_COMMAND_T::READ_ALARM_INFO:
				__device_ptr->read_device_alarm_info(&__control_out_data.device_alarm_info.process_upper_limit_alarm,
													&__control_out_data.device_alarm_info.process_lower_limit_alarm,
													&__control_out_data.device_alarm_info.rate_upper_limit_alarm,
													&__control_out_data.device_alarm_info.rate_lower_limit_alarm,
													&__control_out_data.device_alarm_info.signal_error_detection_flag,
													&__control_out_data.device_alarm_info.latest_alarm_code);
				break;
			case R_AD_DEVICE_CONTROL_COMMAND_T::READ_ERROR_INFO:
				__control_out_data.device_error_info.latest_error_code = __device_ptr->read_device_error_info();
				break;
			case R_AD_DEVICE_CONTROL_COMMAND_T::CLEAR_DEVICE_ERROR:
				__device_ptr->clear_device_error(__control_in_data.clear_device_error.clear_timeout);
				break;
			default:
				__control_out_data.control_result =	IOCTRL_UNKNOWN_DEV_CTRL_CMD;
			}
		}
		catch(orbment_ex &e)
		{
			__control_out_data.control_result = e.integrated_errorno();
		}
		__control_out_data.device_handshake_byte = __control_in_data.host_handshake_byte;

		ioMask.io_mask = 0;ioMask.control_out = 1;
		_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index,ioMask),
				sizeof(R_AD_DEVICE_CONTROL_OUT_DATA_T), (uint8_t*) &__control_out_data);
	}
}

void r_ad_device_helper::process_out_data_migration(void *param, bool local_to_remote, void* local_process_out_data_ptr)
{

}
void r_ad_device_helper::safe_state(void *param) noexcept
{

}

bool r_ad_device_helper::append_side_band_rx(const DEVICE_SIDE_BAND_T &band) noexcept
{
	return false;
}
bool r_ad_device_helper::append_side_band_tx(const DEVICE_SIDE_BAND_T &band) noexcept
{
	bool res = false;
	try
	{
		if(band.channel == DEVICE_SIDE_CHANNEL_T::ANALOG_IN_TX_CHANNEL &&
				band.index < (uint32_t)__num_of_channels &&
				(band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::SHORT ||
						band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::INT ||
						band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::FLOAT ||
						band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::DOUBLE ))
		{
			_side_band_tx_vector.push_back(band);
			res = true;
		}
	}
	catch(...)
	{
		res = false;
	}
	return res;
}
bool r_ad_device_helper::append_side_band_rx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept
{
	return false;
}
bool r_ad_device_helper::append_side_band_tx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept
{
	if(strcmp(channel_name, "Channel") == 0)
	{
		DEVICE_SIDE_BAND_T band;
		band.channel = DEVICE_SIDE_CHANNEL_T::ANALOG_IN_TX_CHANNEL;
		band.data_type = (uint32_t)data_type;
		band.index = index;
		band.up_scale = up;
		band.down_scale = down;
		band.data_ptr = data_ptr;
		return append_side_band_tx(band);
	}
	return false;
}


double r_ad_device_helper::__channel_scaled_process_value(int32_t channel_index, double up_scale, double down_scale)
{
	orb_devices::R_AD_CH_SIGNAL_RANGE_T range;
	range = __device_ptr->get_channel_signal_range(channel_index);
	switch(range)
	{
	case orb_devices::R_AD_CH_SIGNAL_RANGE_T::IN_10_10_V:
		return (__process_in_data->channel_raw_value[channel_index] * ((up_scale - down_scale)/64000.0)) + (up_scale + down_scale)/2.0;
	default:
		return (__process_in_data->channel_raw_value[channel_index] * ((up_scale - down_scale)/32000.0)) + (double)down_scale;
	}
}


}
