/*
 * r_tc_device_helper.cpp
 *
 *  Created on: 2026年3月26日
 *      Author: r2h
 */
#include <cstring>
#include "r_tc_device_helper.hpp"
namespace orb_main
{
r_tc_device_helper::r_tc_device_helper(const std::shared_ptr<orb_devices::r_tc_device> &device_ptr, R_TC_DEVICE_PROCESS_IN_DATA_T *local_process_in_data):
		__process_in_data{local_process_in_data}, __process_out_data{}, __device_io_status{}, __control_in_data{}, __control_out_data{}
{
	memset(__process_in_data, 0, sizeof(R_TC_DEVICE_PROCESS_IN_DATA_T));
	__device_ptr = device_ptr;

	__device_type = device_ptr->device_type();
	std::tie(__base, __bits) = device_ptr->get_address();

	_dlink_device_io_attribute.id = (uint16_t)device_ptr->device_model_identifier();
	_dlink_device_io_attribute.type = (uint16_t)DEVICE_TYPE_T::TEMPERATURE_CTL;
	_dlink_device_io_attribute.io_address = 0;
	_dlink_device_io_attribute.memory_address = __base;
	_dlink_device_io_attribute.process_in_size = sizeof(R_TC_DEVICE_PROCESS_IN_DATA_T);
	_dlink_device_io_attribute.process_out_size = sizeof(R_TC_DEVICE_PROCESS_OUT_DATA_T);
	_dlink_device_io_attribute.control_out_size = sizeof(R_TC_DEVICE_CONTROL_OUT_DATA_T);
	_dlink_device_io_attribute.control_in_size = sizeof(R_TC_DEVICE_CONTROL_IN_DATA_T);

}

r_tc_device_helper::~r_tc_device_helper(){}

void r_tc_device_helper::exchange_process_data(const timespec& time, void *param, bool refresh_diagnostic, bool refresh_process_in, bool refresh_process_out, void* local_process_out_data_ptr)
{
	uint16_t devErrorCode = 0, devErrorAddr;
	uint16_t devAlarmCode = 0;
	orb_dlink::DEVICE_IO_REGION_MASK ioMask;
	int32_t idx = 0;

	if(refresh_diagnostic)
	{
		std::tie(devErrorCode, devErrorAddr) = __device_ptr->read_dev_error_info();
		devAlarmCode = __device_ptr->read_dev_alarm_info();
		__device_io_status.error_code = devErrorCode + (devAlarmCode << 16);
	}

	if(refresh_process_in)
	{
		__process_in_data->device_basic_info.operation_mode = __device_ptr->get_dev_operation_mode();
		__process_in_data->device_basic_info.cold_junction_temperature = __device_ptr->read_dev_cold_junction_temperature();
		__process_in_data->device_basic_info.x_status = __device_ptr->read_dev_x_status();
		if(refresh_diagnostic)
		{
			__process_in_data->device_basic_info.latest_alarm_code = devAlarmCode;
			__process_in_data->device_basic_info.latest_error_code = devErrorCode;
		}
		else
		{
			std::tie(__process_in_data->device_basic_info.latest_error_code, devErrorAddr) = __device_ptr->read_dev_error_info();
			__process_in_data->device_basic_info.latest_alarm_code = __device_ptr->read_dev_alarm_info();
		}

		idx = 0;
		while(idx < R_TC_DEV_NUM_OF_CHANNEL)
		{
			//channel info
			if((__process_in_data->channel_in_index_mask.index_mask & (1<<idx)) != 0)
			{
				if(__process_in_data->channel_in_area_mask[idx].basic_info_area == 1)
				{
					__device_ptr->read_ch_basic_info(idx,
							&(__process_in_data->channel_info[idx].basic_info.measured_temperature_decimal_point),
							&(__process_in_data->channel_info[idx].basic_info.alert),
							&(__process_in_data->channel_info[idx].basic_info.measured_temperature),
							&(__process_in_data->channel_info[idx].basic_info.mv_for_heating),
							&(__process_in_data->channel_info[idx].basic_info.sv),
							&(__process_in_data->channel_info[idx].basic_info.analog_mv_for_heating),
							&(__process_in_data->channel_info[idx].basic_info.mv_for_coolinging),
							&(__process_in_data->channel_info[idx].basic_info.analog_mv_for_colling),
							0,
							&(__process_in_data->channel_info[idx].basic_info.scaling_temperature));
					__process_in_data->channel_info[idx].basic_info.mv_mode = __device_ptr->get_ch_mv_mode(idx);
				}
				if(__process_in_data->channel_in_area_mask[idx].at_info_area == 1)
				{
					__process_in_data->channel_info[idx].at_info.at_status = __device_ptr->read_ch_auto_tuning_status(idx);
					__device_ptr->get_ch_pid_constants(idx,
							__process_in_data->channel_info[idx].at_info.proportional_band,
							__process_in_data->channel_info[idx].at_info.proportional_bandc,
							__process_in_data->channel_info[idx].at_info.integral_time,
							__process_in_data->channel_info[idx].at_info.derivative_time,
							__process_in_data->channel_info[idx].at_info.loop_disconnection_judgment_time);
				}
				if(__process_in_data->channel_in_area_mask[idx].st_info_area == 1)
				{
					__process_in_data->channel_info[idx].st_info.st_flag = __device_ptr->read_ch_self_tuning_status(idx);
				}
				if(__process_in_data->channel_in_area_mask[idx].srise_info_area == 1)
				{
					std::tie(__process_in_data->channel_info[idx].srise_info.simultaneous_rise_param_flag,
							__process_in_data->channel_info[idx].srise_info.simultaneous_rise_status) = __device_ptr->read_ch_simultaneous_rise_status(idx);
					std::tie(__process_in_data->channel_info[idx].srise_info.gradient,
							__process_in_data->channel_info[idx].srise_info.dead_time) = __device_ptr->get_ch_simultaneous_rise_param(idx);
				}
				if(__process_in_data->channel_in_area_mask[idx].ff_control_info == 1)
				{
					__process_in_data->channel_info[idx].ff_control_info.feed_forward_value = __device_ptr->get_ch_ff_value(idx);
					__process_in_data->channel_info[idx].ff_control_info.ff_value_tuning_selection = __device_ptr->get_ch_ff_value_tuning_selection(idx);
					__device_ptr->read_ch_ff_control_status(idx,
							&(__process_in_data->channel_info[idx].ff_control_info.ff_control_ready_flag),
							&(__process_in_data->channel_info[idx].ff_control_info.ff_control_forced_start_ready_flag),
							&(__process_in_data->channel_info[idx].ff_control_info.ff_control_forced_start_status),
							&(__process_in_data->channel_info[idx].ff_control_info.ff_vaule_tuning_flag));
				}
			}
			idx++;
		}

		ioMask.io_mask = 0;ioMask.process_in = 1;
		_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
				sizeof(R_TC_DEVICE_PROCESS_IN_DATA_T), (uint8_t*)__process_in_data);

		__device_io_status.i_refresh_nsec = time.tv_nsec;
		__device_io_status.i_refresh_sec = time.tv_sec;

//		if(_side_band_tx_rwlock)
//		{
//			pthread_mutex_lock(_side_band_tx_rwlock);
			for(auto iter = _side_band_tx_vector.begin(); iter !=  _side_band_tx_vector.end(); ++ iter)
			{
				int16_t value = 0;
				switch(iter->channel)
				{
				case DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_PV:
					if(__process_in_data->channel_info[iter->index].basic_info.measured_temperature_decimal_point ==
							orb_devices::R_TC_CH_DECIMAL_POINT_POSITION_T::NO_DECIMAL_POINT)
						value = __process_in_data->channel_info[iter->index].basic_info.measured_temperature*10;
					else
						value = __process_in_data->channel_info[iter->index].basic_info.measured_temperature;
					break;
				case DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_MVh:
					value = __process_in_data->channel_info[iter->index].basic_info.mv_for_heating;
					break;
				case DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_MVc:
					value = __process_in_data->channel_info[iter->index].basic_info.mv_for_coolinging;
					break;
				case DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_SV:
					if(__process_in_data->channel_info[iter->index].basic_info.measured_temperature_decimal_point ==
							orb_devices::R_TC_CH_DECIMAL_POINT_POSITION_T::NO_DECIMAL_POINT)
						value = __process_in_data->channel_info[iter->index].basic_info.sv*10;
					else
						value = __process_in_data->channel_info[iter->index].basic_info.sv;
					break;
				default:
					break;
				}
				switch((DEVICE_SIDE_DATA_TYPE_T)iter->data_type)
				{
				case DEVICE_SIDE_DATA_TYPE_T::SHORT:
					*(int16_t*)(iter->data_ptr) = (int16_t)(value/10);
					break;
				case DEVICE_SIDE_DATA_TYPE_T::INT:
					*(int32_t*)(iter->data_ptr) = (int32_t)(value/10);
					break;
				case DEVICE_SIDE_DATA_TYPE_T::FLOAT:
					*(float*)(iter->data_ptr) = (float)(value/10.0);
					break;
				case DEVICE_SIDE_DATA_TYPE_T::DOUBLE:
					*(double*)(iter->data_ptr) = (double)(value/10.0);
					break;
				case DEVICE_SIDE_DATA_TYPE_T::FP3201:
					*(int32_t*)(iter->data_ptr) = (int32_t)(value);
					break;
				case DEVICE_SIDE_DATA_TYPE_T::FP3202:
					*(int32_t*)(iter->data_ptr) = (int32_t)(value*10);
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
		R_TC_DEVICE_PROCESS_OUT_DATA_T * pProcessOutData = (R_TC_DEVICE_PROCESS_OUT_DATA_T*)local_process_out_data_ptr;
		if(!pProcessOutData)
		{
			ioMask.io_mask = 0; ioMask.process_out = 1;
			_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
					sizeof(R_TC_DEVICE_PROCESS_OUT_DATA_T), (uint8_t*) &__process_out_data);
			pProcessOutData = &__process_out_data;
		}
		else
		{
			pProcessOutData->channel_out_index_mask.index_mask |=  __channel_default_index_mask.index_mask;
			for(idx = 0; idx < R_TC_DEV_NUM_OF_CHANNEL; ++idx)
				pProcessOutData->channel_out_area_mask[idx].area_mask |=  __channel_default_area_mask[idx].area_mask;

//			if(_side_band_rx_rwlock)
//			{
//				pthread_mutex_lock(_side_band_rx_rwlock);
				for(auto iter = _side_band_rx_vector.begin(); iter !=  _side_band_rx_vector.end(); ++ iter)
				{
					switch(iter->channel)
					{
					case DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_RX_SV:
						switch((DEVICE_SIDE_DATA_TYPE_T)iter->data_type)
						{
						case DEVICE_SIDE_DATA_TYPE_T::SHORT:
							if(__process_in_data->channel_info[iter->index].basic_info.measured_temperature_decimal_point ==
									orb_devices::R_TC_CH_DECIMAL_POINT_POSITION_T::NO_DECIMAL_POINT)
								pProcessOutData->channel_out_data[iter->index].sv = *((int16_t*)(iter->data_ptr));
							else
								pProcessOutData->channel_out_data[iter->index].sv = 10*(*((int16_t*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::INT:
							if(__process_in_data->channel_info[iter->index].basic_info.measured_temperature_decimal_point ==
									orb_devices::R_TC_CH_DECIMAL_POINT_POSITION_T::NO_DECIMAL_POINT)
								pProcessOutData->channel_out_data[iter->index].sv = *((int32_t*)(iter->data_ptr));
							else
								pProcessOutData->channel_out_data[iter->index].sv = 10*(*((int32_t*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::FLOAT:
							if(__process_in_data->channel_info[iter->index].basic_info.measured_temperature_decimal_point ==
									orb_devices::R_TC_CH_DECIMAL_POINT_POSITION_T::NO_DECIMAL_POINT)
								pProcessOutData->channel_out_data[iter->index].sv = *((float*)(iter->data_ptr));
							else
								pProcessOutData->channel_out_data[iter->index].sv = 10*(*((float*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::DOUBLE:
							if(__process_in_data->channel_info[iter->index].basic_info.measured_temperature_decimal_point ==
									orb_devices::R_TC_CH_DECIMAL_POINT_POSITION_T::NO_DECIMAL_POINT)
								pProcessOutData->channel_out_data[iter->index].sv = *((double*)(iter->data_ptr));
							else
								pProcessOutData->channel_out_data[iter->index].sv = 10*(*((double*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::FP3201:
							if(__process_in_data->channel_info[iter->index].basic_info.measured_temperature_decimal_point ==
									orb_devices::R_TC_CH_DECIMAL_POINT_POSITION_T::NO_DECIMAL_POINT)
								pProcessOutData->channel_out_data[iter->index].sv = (*((int32_t*)(iter->data_ptr)))/10;
							else
								pProcessOutData->channel_out_data[iter->index].sv = (*((int32_t*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::FP3202:
							if(__process_in_data->channel_info[iter->index].basic_info.measured_temperature_decimal_point ==
									orb_devices::R_TC_CH_DECIMAL_POINT_POSITION_T::NO_DECIMAL_POINT)
								pProcessOutData->channel_out_data[iter->index].sv = (*((int32_t*)(iter->data_ptr)))/100;
							else
								pProcessOutData->channel_out_data[iter->index].sv = (*((int32_t*)(iter->data_ptr)))/10;
							break;
						default:
							break;
						}
						break;
					case DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_RX_MANUAL_MV:
						switch((DEVICE_SIDE_DATA_TYPE_T)iter->data_type)
						{
						case DEVICE_SIDE_DATA_TYPE_T::SHORT:
							pProcessOutData->channel_out_data[iter->index].manual_mv = 10*(*((int16_t*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::INT:
							pProcessOutData->channel_out_data[iter->index].manual_mv = 10*(*((int32_t*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::FLOAT:
							pProcessOutData->channel_out_data[iter->index].manual_mv = 10*(*((float*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::DOUBLE:
							pProcessOutData->channel_out_data[iter->index].manual_mv = 10*(*((double*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::FP3201:
							pProcessOutData->channel_out_data[iter->index].manual_mv = (*((int32_t*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::FP3202:
							pProcessOutData->channel_out_data[iter->index].manual_mv = (*((int32_t*)(iter->data_ptr)))/10;
							break;
						default:
							break;
						}
						break;
					case DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_RX_ANALOG_PV:
						switch((DEVICE_SIDE_DATA_TYPE_T)iter->data_type)
						{
						case DEVICE_SIDE_DATA_TYPE_T::SHORT:
							pProcessOutData->channel_out_data[iter->index].analog_pv = (*((int16_t*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::INT:
							pProcessOutData->channel_out_data[iter->index].analog_pv = (*((int32_t*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::FLOAT:
							pProcessOutData->channel_out_data[iter->index].analog_pv = (*((float*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::DOUBLE:
							pProcessOutData->channel_out_data[iter->index].analog_pv = (*((double*)(iter->data_ptr)));
							break;
						case DEVICE_SIDE_DATA_TYPE_T::FP3201:
							pProcessOutData->channel_out_data[iter->index].analog_pv = (*((int32_t*)(iter->data_ptr)))/10;
							break;
						case DEVICE_SIDE_DATA_TYPE_T::FP3202:
							pProcessOutData->channel_out_data[iter->index].analog_pv = (*((int32_t*)(iter->data_ptr)))/100;
							break;
						default:
							break;
						}
						break;
					default:
						break;
					}
				}
//				pthread_mutex_unlock(_side_band_rx_rwlock);
//			}
		}
		__process_in_data->channel_in_index_mask = pProcessOutData->channel_out_index_mask;
		memcpy(__process_in_data->channel_in_area_mask, pProcessOutData->channel_out_area_mask, sizeof(pProcessOutData->channel_out_area_mask));

		idx = 0;
		while(idx < R_TC_DEV_NUM_OF_CHANNEL)
		{
			if(((pProcessOutData->channel_out_index_mask.index_mask) & (1<<idx)) != 0)
			{
				if(pProcessOutData->channel_out_area_mask[idx].sv == 1)
					__device_ptr->write_ch_sv(idx, pProcessOutData->channel_out_data[idx].sv);
				if(pProcessOutData->channel_out_area_mask[idx].manual_mv == 1)
					__device_ptr->write_ch_manual_mv(idx, pProcessOutData->channel_out_data[idx].manual_mv);
				if(pProcessOutData->channel_out_area_mask[idx].analog_pv == 1)
					__device_ptr->write_ch_analog_pv(idx, pProcessOutData->channel_out_data[idx].analog_pv);
			}
			idx++;
		}
		__device_io_status.o_refresh_nsec = time.tv_nsec;
		__device_io_status.o_refresh_sec = time.tv_sec;
	}
	ioMask.io_mask = 0; ioMask.status = 1;
	_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(orb_dlink::SEGMENT_DEVICE_IO_STATUS_T), (uint8_t*) &__device_io_status);
}

void r_tc_device_helper::exchange_control_data(void *param)
{
	uint8_t deviceHandShakeByte;
	orb_dlink::DEVICE_IO_REGION_MASK ioMask;
	ioMask.io_mask = 0;ioMask.control_in = 1;
	_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(R_TC_DEVICE_CONTROL_IN_DATA_T), (uint8_t*) &__control_in_data);

	ioMask.io_mask = 0;ioMask.control_out = 1;
	_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
			sizeof(__control_out_data.device_handshake_byte), &deviceHandShakeByte);

	int32_t idx;
	if (__control_in_data.host_handshake_byte != deviceHandShakeByte)
	{
		try
		{
			__control_out_data.control_result = ORBMENT_OK;
			switch (__control_in_data.control_command)
			{
			case R_TC_DEVICE_CONTROL_COMMAND_T::SWITCH_DEVICE_OPT_MODE:
				__device_ptr->set_dev_operation_mode(__control_in_data.sw_device_opt_mode.mode);
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::SWITCH_CHANNEL_MV_MODE:
				__device_ptr->set_ch_mv_mode(__control_in_data.sw_channel_mv_mode.channelIndex, __control_in_data.sw_channel_mv_mode.mode);
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::READ_ALARM_INFO:
				__control_out_data.device_alarm_info.latest_alarm_code = __device_ptr->read_dev_alarm_info();
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::READ_ERROR_INFO:
				std::tie(__control_out_data.device_error_info.latest_error_code,
						__control_out_data.device_error_info.error_address) = __device_ptr->read_dev_error_info();
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::CLEAR_DEVICE_ERROR:
				__device_ptr->clear_dev_error(__control_in_data.clear_device_error.clear_timeout);
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::BACKUP_SETTINGS:
				__device_ptr->backup_dev_settings(__control_in_data.backup_device_settings.backup_timeout);
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::ENABLE_AUTO_TUNING:
				__device_ptr->enable_ch_auto_tuning(
						__control_in_data.enable_channel_auto_tuning.channel_index,
						__control_in_data.enable_channel_auto_tuning.mode,
						__control_in_data.enable_channel_auto_tuning.bias,
						__control_in_data.enable_channel_auto_tuning.error_judgment_time);
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::DISABLE_AUTO_TUNING:
				__device_ptr->disable_ch_auto_tuning(__control_in_data.disable_channel_auto_tuning.channel_index);
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::READ_CHANNEL_STORAGE_PID:
				__device_ptr->get_ch_storage_pid_constants(
						__control_in_data.read_channel_storage_pid_constants.channel_index,
						__control_in_data.read_channel_storage_pid_constants.timeout,
						(__control_out_data.channel_storage_pid_constants.proportional_band),
						(__control_out_data.channel_storage_pid_constants.proportional_bandc),
						(__control_out_data.channel_storage_pid_constants.integral_time),
						(__control_out_data.channel_storage_pid_constants.derivative_time),
						(__control_out_data.channel_storage_pid_constants.loop_disconnection_judgment_time));
				__control_out_data.channel_storage_pid_constants.channel_index = __control_in_data.read_channel_storage_pid_constants.channel_index;
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::WRITE_CHANNEL_PID:
				__device_ptr->set_ch_pid_constants(
						__control_in_data.write_channel_pid_constants.channel_index,
						__control_in_data.write_channel_pid_constants.proportional_band,
						__control_in_data.write_channel_pid_constants.proportional_bandc,
						__control_in_data.write_channel_pid_constants.integral_time,
						__control_in_data.write_channel_pid_constants.derivative_time,
						__control_in_data.write_channel_pid_constants.loop_disconnection_judgment_time);
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::READ_CHANNEL_STORAGE_FF:
				__control_out_data.channel_storage_ff_value.feed_forward_value =
						__device_ptr->get_ch_storage_ff_value(__control_in_data.read_channel_storage_ff_value.channel_index, __control_in_data.read_channel_storage_ff_value.timeout);
				__control_out_data.channel_storage_ff_value.channel_index = __control_in_data.read_channel_storage_ff_value.channel_index;
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::WRITE_CHANNEL_FF:
				__device_ptr->set_ch_ff_value(
						__control_in_data.write_channel_ff_value.channel_index,
						__control_in_data.write_channel_ff_value.feed_forward_value);
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::WRITE_CHANNEL_FF_FORCED_START_SIGNAL:
				__device_ptr->write_ch_ff_control_forced_start_signal(
						__control_in_data.write_channel_ff_control_forced_start_signal.channel_index,
						__control_in_data.write_channel_ff_control_forced_start_signal.signal);
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::WRITE_CHANNEL_FF_VALUE_TUNING_SELECTION:
				__device_ptr->set_ch_ff_value_tuning_selection(
						__control_in_data.write_channel_ff_value_tuning_selection.channel_index,
						__control_in_data.write_channel_ff_value_tuning_selection.selection);
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::WRITE_CHANNEL_SRISE_PARAM:
				__device_ptr->set_ch_simultaneous_rise_param(
						__control_in_data.write_channel_srise_param.channel_index,
						__control_in_data.write_channel_srise_param.gradient,
						__control_in_data.write_channel_srise_param.dead_time);
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::READ_CHANNEL_PID:
				__device_ptr->get_ch_pid_constants(
						__control_in_data.read_channel_pid_constants.channel_index,
						(__control_out_data.channel_pid_constants.proportional_band),
						(__control_out_data.channel_pid_constants.proportional_bandc),
						(__control_out_data.channel_pid_constants.integral_time),
						(__control_out_data.channel_pid_constants.derivative_time),
						(__control_out_data.channel_pid_constants.loop_disconnection_judgment_time));
				__control_out_data.channel_pid_constants.channel_index = __control_in_data.read_channel_pid_constants.channel_index;
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::READ_CHANNEL_FF:
				__control_out_data.channel_ff_value.feed_forward_value =
						__device_ptr->get_ch_ff_value(__control_in_data.read_channel_ff_value.channel_index);
				__control_out_data.channel_ff_value.channel_index = __control_in_data.read_channel_ff_value.channel_index;
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::READ_CHANNEL_SRISE_PARAM:
				std::tie(__control_out_data.channel_srise_param.gradient, __control_out_data.channel_srise_param.dead_time) =
						__device_ptr->get_ch_simultaneous_rise_param(__control_in_data.read_channel_srise_param.channel_index);
				__control_out_data.channel_srise_param.channel_index = __control_in_data.read_channel_srise_param.channel_index;
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::READ_DEVICE_CONTROL_MODE:
				__control_out_data.device_control_mode.control_mode = __device_ptr->get_dev_control_mode();
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::READ_CHANNEL_CONTROL_MODE:
				idx = 0;
				while(idx < R_TC_DEV_NUM_OF_CHANNEL)
				{
					if((__control_in_data.read_channel_control_mode.channel_index_mask.index_mask & (1<<idx)) != 0)
						__control_out_data.channel_control_mode.control_mode[idx] = __device_ptr->get_ch_control_mode(idx);
					else
						__control_out_data.channel_control_mode.control_mode[idx] = orb_devices::R_TC_CH_CONTROL_MODE_T::INVALID_CONTROL_MODE;
					idx++;
				}
				break;
			case R_TC_DEVICE_CONTROL_COMMAND_T::READ_CHANNEL_INPUT_RANGE:
				idx = 0;
				while(idx < R_TC_DEV_NUM_OF_CHANNEL)
				{
					if((__control_in_data.read_channel_input_range.channel_index_mask.index_mask & (1<<idx)) != 0)
						__control_out_data.channel_input_range.input_range[idx] = __device_ptr->get_ch_input_range(idx);
					else
						__control_out_data.channel_input_range.input_range[idx] = orb_devices::R_TC_CH_INPUT_RANGE_T::INVALID_INPUT_RANGE;
					idx++;
				}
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
						sizeof(R_TC_DEVICE_CONTROL_OUT_DATA_T), (uint8_t*) &__control_out_data);

	}
}

void r_tc_device_helper::process_out_data_migration(void *param, bool local_to_remote, void* local_process_out_data_ptr)
{
	orb_dlink::DEVICE_IO_REGION_MASK ioMask;
	ioMask.io_mask = 0; ioMask.process_out = 1;

	if(_dlink_memory_device_io)
	{
		if(local_to_remote)
			_dlink_memory_device_io->device_write(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
					sizeof(R_TC_DEVICE_PROCESS_OUT_DATA_T), (uint8_t*)local_process_out_data_ptr);
		else
			_dlink_memory_device_io->device_read(MAKE_DEVICE_IO_ADDR(_device_io_index, ioMask),
					sizeof(R_TC_DEVICE_PROCESS_OUT_DATA_T), (uint8_t*)local_process_out_data_ptr);
	}
}

void r_tc_device_helper::safe_state(void *param) noexcept
{
	try
	{
		for(auto i = 0; i < R_TC_DEV_NUM_OF_CHANNEL; ++i)
		{
			__device_ptr->set_ch_mv_mode(i, orb_devices::R_TC_CH_MV_MODE_T::MANUAL_MV_MODE);
			__device_ptr->write_ch_manual_mv(i, 0);
		}
	}
	catch(...)
	{

	}
}

bool r_tc_device_helper::append_side_band_rx(const DEVICE_SIDE_BAND_T &band) noexcept
{
	bool res = false;
	try
	{
		if(band.index < R_TC_DEV_NUM_OF_CHANNEL && band.up_scale == band.down_scale &&
				(band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::SHORT ||
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::INT ||
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::FLOAT ||
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::DOUBLE ||
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::FP3201 ||
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::FP3202))
		{
			_side_band_rx_vector.push_back(band);
			__channel_default_index_mask.index_mask |= (1<<band.index);
			switch(band.channel)
			{
			case DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_RX_MANUAL_MV:
				__channel_default_area_mask[band.index].manual_mv = 1;
				if(__device_ptr)
					__device_ptr->set_ch_mv_mode(band.index, orb_devices::R_TC_CH_MV_MODE_T::MANUAL_MV_MODE);
				res = true;
				break;
			case DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_RX_SV:
				__channel_default_area_mask[band.index].sv = 1;
				if(__device_ptr)
					__device_ptr->set_ch_mv_mode(band.index, orb_devices::R_TC_CH_MV_MODE_T::AUTOMATIC_MV_MODE);
				res = true;
				break;
			case DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_RX_ANALOG_PV:
				__channel_default_area_mask[band.index].analog_pv = 1;
				if(__device_ptr)
					__device_ptr->set_ch_mv_mode(band.index, orb_devices::R_TC_CH_MV_MODE_T::AUTOMATIC_MV_MODE);
				res = true;
				break;
			default:
				break;
			}
		}
	}
	catch(...)
	{
		res = false;
	}
	return res;
}

bool r_tc_device_helper::append_side_band_tx(const DEVICE_SIDE_BAND_T &band) noexcept
{
	bool res = false;
	try
	{
		if((band.channel == DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_PV || band.channel == DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_MVc ||
				band.channel == DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_MVh || band.channel == DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_SV) &&
				band.index < R_TC_DEV_NUM_OF_CHANNEL && band.up_scale == band.down_scale &&
				(band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::SHORT ||
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::INT ||
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::FLOAT ||
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::DOUBLE ||
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::FP3201 ||
				band.data_type == (uint32_t)DEVICE_SIDE_DATA_TYPE_T::FP3202))
		{
			_side_band_tx_vector.push_back(band);
			__channel_default_index_mask.index_mask |= (1<<band.index);
			__channel_default_area_mask[band.index].basic_info_area = 1;
			res = true;
		}
	}
	catch(...)
	{
		res = false;
	}
	return res;
}

bool r_tc_device_helper::append_side_band_rx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept
{
	DEVICE_SIDE_BAND_T band;
	band.data_type = (uint32_t)data_type;
	band.index = index;
	band.up_scale = up;
	band.down_scale = down;
	band.data_ptr = data_ptr;

	if(strcmp(channel_name, "ManualMV") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_RX_MANUAL_MV;
		return append_side_band_rx(band);
	}
	else if(strcmp(channel_name, "SV") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_RX_SV;
		return append_side_band_rx(band);
	}
	else if(strcmp(channel_name, "AnalogPV") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_RX_ANALOG_PV;
		return append_side_band_rx(band);
	}
	return false;
}

bool r_tc_device_helper::append_side_band_tx(const char* channel_name, DEVICE_SIDE_DATA_TYPE_T data_type, uint32_t index, uint32_t bit_index, double up, double down, void* data_ptr) noexcept
{
	DEVICE_SIDE_BAND_T band;
	band.data_type = (uint32_t)data_type;
	band.index = index;
	band.up_scale = up;
	band.down_scale = down;
	band.data_ptr = data_ptr;

	if(strcmp(channel_name, "PV") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_PV;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "MVh") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_MVh;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "MVc") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_MVc;
		return append_side_band_tx(band);
	}
	else if(strcmp(channel_name, "SV") == 0)
	{
		band.channel = DEVICE_SIDE_CHANNEL_T::TEMPERATURE_CTL_TX_SV;
		return append_side_band_tx(band);
	}
	return false;
}

void r_tc_device_helper::clear_side_band_rx()
{
	device_io_helper::clear_side_band_rx();
	for(auto i = 0; i < R_TC_DEV_NUM_OF_CHANNEL; ++i)
	{
		__channel_default_area_mask[i].manual_mv = 0;
		__channel_default_area_mask[i].sv = 0;
		__channel_default_area_mask[i].analog_pv = 0;
	}
}

void r_tc_device_helper::clear_side_band_tx()
{
	device_io_helper::clear_side_band_tx();
	for(auto i = 0; i < R_TC_DEV_NUM_OF_CHANNEL; ++i)
		__channel_default_area_mask[i].basic_info_area = 0;
}
}
