/*
 * r_da_device.cpp
 *
 *  Created on: 2026年2月3日
 *      Author: r2h
 */
#include <string.h>
#include <time.h>

#include <tools/tools.hpp>
#include <spdlog/fmt/fmt.h>

#include "r_da_device.hpp"

namespace orb_devices
{

const uint32_t r_da_device::R_DA_BUFM_CH_SETTING_VALUE_CHECK_CODE[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFM_CH0_SETTING_VALUE_CHECK_CODE + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFM_CH0_SETTING_VALUE_CHECK_CODE + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFM_CH0_SETTING_VALUE_CHECK_CODE + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFM_CH0_SETTING_VALUE_CHECK_CODE + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFM_CH0_SETTING_VALUE_CHECK_CODE + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFM_CH0_SETTING_VALUE_CHECK_CODE + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFM_CH0_SETTING_VALUE_CHECK_CODE + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFM_CH0_SETTING_VALUE_CHECK_CODE + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(400)

const uint32_t r_da_device::R_DA_BUFC_CH_DIGITAL_INPUT_VALUE[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFC_CH0_DIGITAL_INPUT_VALUE + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFC_CH0_DIGITAL_INPUT_VALUE + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFC_CH0_DIGITAL_INPUT_VALUE + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFC_CH0_DIGITAL_INPUT_VALUE + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFC_CH0_DIGITAL_INPUT_VALUE + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFC_CH0_DIGITAL_INPUT_VALUE + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFC_CH0_DIGITAL_INPUT_VALUE + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFC_CH0_DIGITAL_INPUT_VALUE + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(460)

const uint32_t r_da_device::R_DA_BUFC_CH_SHIFT_VALUE[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFC_CH0_SHIFT_VALUE + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFC_CH0_SHIFT_VALUE + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFC_CH0_SHIFT_VALUE + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFC_CH0_SHIFT_VALUE + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFC_CH0_SHIFT_VALUE + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFC_CH0_SHIFT_VALUE + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFC_CH0_SHIFT_VALUE + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFC_CH0_SHIFT_VALUE + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(480)

const uint32_t r_da_device::R_DA_BUFS_CH_CONV_ENABLE[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFS_CH0_CONV_ENABLE + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_CONV_ENABLE + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_CONV_ENABLE + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_CONV_ENABLE + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_CONV_ENABLE + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_CONV_ENABLE + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_CONV_ENABLE + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_CONV_ENABLE + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(500)

const uint32_t r_da_device::R_DA_BUFS_CH_SCALE_ENABLE[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFS_CH0_SCALE_ENABLE + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_ENABLE + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_SCALE_ENABLE + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_ENABLE + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_SCALE_ENABLE + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_ENABLE + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_SCALE_ENABLE + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_ENABLE + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(502)

const uint32_t r_da_device::R_DA_BUFS_CH_SCALE_UPPER_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFS_CH0_SCALE_UPPER_LIMIT + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_UPPER_LIMIT + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_SCALE_UPPER_LIMIT + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_UPPER_LIMIT + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_SCALE_UPPER_LIMIT + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_UPPER_LIMIT + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_SCALE_UPPER_LIMIT + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_UPPER_LIMIT + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(504)

const uint32_t r_da_device::R_DA_BUFS_CH_SCALE_LOWER_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFS_CH0_SCALE_LOWER_LIMIT + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_LOWER_LIMIT + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_SCALE_LOWER_LIMIT + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_LOWER_LIMIT + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_SCALE_LOWER_LIMIT + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_LOWER_LIMIT + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_SCALE_LOWER_LIMIT + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_SCALE_LOWER_LIMIT + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(506)

const uint32_t r_da_device::R_DA_BUFS_CH_ALERT_OUTPUT_FUNC[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFS_CH0_ALERT_OUTPUT_FUNC + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_FUNC + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_ALERT_OUTPUT_FUNC + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_FUNC + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_ALERT_OUTPUT_FUNC + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_FUNC + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_ALERT_OUTPUT_FUNC + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_FUNC + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(508)

const uint32_t r_da_device::R_DA_BUFS_CH_RATE_CONTROL_FUNC[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFS_CH0_RATE_CONTROL_FUNC + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_RATE_CONTROL_FUNC + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_RATE_CONTROL_FUNC + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_RATE_CONTROL_FUNC + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_RATE_CONTROL_FUNC + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_RATE_CONTROL_FUNC + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_RATE_CONTROL_FUNC + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_RATE_CONTROL_FUNC + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(509)

const uint32_t r_da_device::R_DA_BUFS_CH_ALERT_OUTPUT_UPPER_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFS_CH0_ALERT_OUTPUT_UPPER_LIMIT + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_UPPER_LIMIT + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_ALERT_OUTPUT_UPPER_LIMIT + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_UPPER_LIMIT + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_ALERT_OUTPUT_UPPER_LIMIT + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_UPPER_LIMIT + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_ALERT_OUTPUT_UPPER_LIMIT + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_UPPER_LIMIT + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(510)

const uint32_t r_da_device::R_DA_BUFS_CH_ALERT_OUTPUT_LOWER_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFS_CH0_ALERT_OUTPUT_LOWER_LIMIT + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_LOWER_LIMIT + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_ALERT_OUTPUT_LOWER_LIMIT + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_LOWER_LIMIT + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_ALERT_OUTPUT_LOWER_LIMIT + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_LOWER_LIMIT + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_ALERT_OUTPUT_LOWER_LIMIT + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_ALERT_OUTPUT_LOWER_LIMIT + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(512)

const uint32_t r_da_device::R_DA_BUFS_CH_INCREASE_DIGITAL_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFS_CH0_INCREASE_DIGITAL_LIMIT + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_INCREASE_DIGITAL_LIMIT + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_INCREASE_DIGITAL_LIMIT + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_INCREASE_DIGITAL_LIMIT + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_INCREASE_DIGITAL_LIMIT + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_INCREASE_DIGITAL_LIMIT + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_INCREASE_DIGITAL_LIMIT + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_INCREASE_DIGITAL_LIMIT + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(514)

const uint32_t r_da_device::R_DA_BUFS_CH_DECREASE_DIGITAL_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFS_CH0_DECREASE_DIGITAL_LIMIT + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_DECREASE_DIGITAL_LIMIT + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_DECREASE_DIGITAL_LIMIT + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_DECREASE_DIGITAL_LIMIT + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_DECREASE_DIGITAL_LIMIT + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_DECREASE_DIGITAL_LIMIT + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_DECREASE_DIGITAL_LIMIT + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_DECREASE_DIGITAL_LIMIT + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(516)

const uint32_t r_da_device::R_DA_BUFS_CH_RANGE_SETTING[R_DA_DEV_MAX_NUM_OF_CHANNEL] = {
		R_DA_BUFS_CH0_RANGE_SETTING + 0 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_RANGE_SETTING + 1 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_RANGE_SETTING + 2 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_RANGE_SETTING + 3 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_RANGE_SETTING + 4 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_RANGE_SETTING + 5 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_DA_BUFS_CH0_RANGE_SETTING + 6 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD, R_DA_BUFS_CH0_RANGE_SETTING + 7 * R_DA_CHANNEL_BUFFER_SIZE_IN_WORD};//(598)

std::shared_ptr<r_da_device> r_da_device::R60DA4(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask)
{
	return std::make_shared<r_da_device>(base, R_DA_DEV_BIT_SIZE, R_MODEL_T::R60DA4, R_DA_DEV_TYPE_T::MIX_SIGNAL_OUT, 4, mask, 80);
}
std::shared_ptr<r_da_device> r_da_device::R60DAV8(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask)
{
	return std::make_shared<r_da_device>(base, R_DA_DEV_BIT_SIZE, R_MODEL_T::R60DAV8, R_DA_DEV_TYPE_T::VOLTAGE_OUT, 8, mask, 80);
}
std::shared_ptr<r_da_device> r_da_device::R60DAI8(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask)
{
	return std::make_shared<r_da_device>(base, R_DA_DEV_BIT_SIZE, R_MODEL_T::R60DAI8, R_DA_DEV_TYPE_T::CURRENT_OUT, 8, mask, 80);
}

r_da_device::r_da_device(uint32_t base, uint32_t size, R_MODEL_T id, R_DA_DEV_TYPE_T type, int32_t num_of_channels, R_A_DEV_CHANNEL_MASK_T mask, int32_t speed):
		r_buf_device(base, size, id), __device_type(type), __num_of_channels(num_of_channels),
		__channel_enable_mask(mask), __channel_conversion_speed(speed)
{
	if(num_of_channels > R_DA_DEV_MAX_NUM_OF_CHANNEL || num_of_channels <= 0)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} num_of_channels={} is out of range.", (uint16_t)id, base, num_of_channels);
		throw orbment_ex(error_classification_t::orbment, DA_NUM_OF_CHANNELS, temp);
	}

	__num_of_enabled_channels = 0;
	int32_t i = 0;
	while(i < num_of_channels)
	{
		__reset_channel_startup_parameters(i);
		if(((mask.mask_value) & (1<<i)) != 0)
			__num_of_enabled_channels++;
		i++;
	}

	__da_conv_cycle = __num_of_enabled_channels * __channel_conversion_speed;

	startup_device();
}

r_da_device::~r_da_device(){}

void r_da_device::set_channel_startup_parameters(int32_t channel_index, const R_DA_CH_STARTUP_PARAM_T &param)
{
	_device_write_lock(nullptr);
	try
	{
		__check_channel_index(channel_index);
		__check_channel_range_parameter(channel_index, param.range);
		__check_channel_scale_parameter(channel_index, param.scale_setting);
		__check_channel_alert_output_parameter(channel_index, param.alert_output_setting);
		__check_channel_rate_control_parameter(channel_index, param.rate_control_setting);
		memcpy(__channel_parameters + channel_index, &param, sizeof(R_DA_CH_STARTUP_PARAM_T));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_da_device::get_channel_startup_parameters(int32_t channel_index, R_DA_CH_STARTUP_PARAM_T* param)
{
	__check_channel_index(channel_index);
	_device_write_lock(nullptr);
	memcpy(param, __channel_parameters_in_use + channel_index, sizeof(R_DA_CH_STARTUP_PARAM_T));
	_device_unlock();
}

R_DA_CH_SIGNAL_RANGE_T r_da_device::get_channel_signal_range(int32_t channel_index)
{
	__check_channel_index(channel_index);
	_device_read_lock(nullptr);
	auto ret = (__channel_parameters_in_use + channel_index)->range;
	_device_unlock();
	return ret;
}

void r_da_device::set_channel_signal_range(int32_t channel_index, R_DA_CH_SIGNAL_RANGE_T range)
{
	_device_write_lock(nullptr);
	try
	{
		__check_channel_index(channel_index);
		__check_channel_range_parameter(channel_index, range);
		__channel_parameters[channel_index].range = range;
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_da_device::get_channel_scale(int32_t channel_index, R_DA_CH_SCALE_SETTING_T* setting)
{
	__check_channel_index(channel_index);
	_device_write_lock(nullptr);
	*setting = (__channel_parameters_in_use + channel_index)->scale_setting;
	_device_unlock();
}

void r_da_device::set_channel_scale(int32_t channel_index, const R_DA_CH_SCALE_SETTING_T &setting)
{
	_device_write_lock(nullptr);
	try
	{
		__check_channel_index(channel_index);
		__check_channel_scale_parameter(channel_index, setting);
		memcpy(&(__channel_parameters[channel_index].scale_setting), &setting, sizeof(R_DA_CH_SCALE_SETTING_T));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_da_device::set_channel_alert_output(int32_t channel_index, const R_DA_CH_ALERT_OUTPUT_SETTING_T &setting)
{
	_device_write_lock(nullptr);
	try
	{
		__check_channel_index(channel_index);
		__check_channel_alert_output_parameter(channel_index, setting);
		memcpy(&(__channel_parameters[channel_index].alert_output_setting), &setting, sizeof(R_DA_CH_ALERT_OUTPUT_SETTING_T));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_da_device::set_channel_rate_control(int32_t channel_index, const R_DA_CH_RATE_CONTROL_SETTING_T &setting)
{
	_device_write_lock(nullptr);
	try
	{
		__check_channel_index(channel_index);
		__check_channel_rate_control_parameter(channel_index, setting);
		memcpy(&(__channel_parameters[channel_index].rate_control_setting), &setting, sizeof(R_DA_CH_RATE_CONTROL_SETTING_T));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_da_device::set_channel_conversion_shift(int32_t channel_index, int16_t shift_value)
{
	__check_channel_index(channel_index);
	write_buffer(R_DA_BUFC_CH_SHIFT_VALUE[channel_index], 1, (uint16_t*)&shift_value);
}

void r_da_device::set_channel_conversion_shift(R_A_DEV_CHANNEL_MASK_T mask, const int16_t* shift_values)
{
	int32_t i = 0;
	while(i < __num_of_channels)
	{
		if(((mask.mask_value) & (1<<i)) != 0)
			write_buffer(R_DA_BUFC_CH_SHIFT_VALUE[i], 1, (uint16_t*)(shift_values + i));
		i++;
	}
}

int32_t r_da_device::read_device_alarm_history(R_DA_DEV_ALARM_HISTORY_DETAIL_T* alarm_history, uint16_t &lastest_alarm_idx, int32_t buffer_size_in_slot)
{
	read_buffer(R_DA_BUFM_LATEST_ALARM_ADDRESS_OF_HISTORY, 1, &lastest_alarm_idx);

	int32_t i = 0;
	while(i < R_DA_ALARM_HISTORY_SLOTS_CNT && i < buffer_size_in_slot)
	{
		read_buffer(R_DA_BUFM_ALARM_HISTORY_HEAD + R_DA_ALARM_HISTORY_SLOT_SIZE_IN_WORD * i,
				sizeof(R_DA_DEV_ALARM_HISTORY_DETAIL_T)/2, (uint16_t*)(alarm_history + i));
		i++;
	}
	return i;
}

void r_da_device::read_device_alarm_info(uint16_t &digital_input_upper_limit_alarm, uint16_t &digital_input_lower_limit_alarm, uint16_t &latest_alarm_code)
{
	read_buffer(R_DA_BUFM_CH0_ALERT_OUTPUT_UPPER_LIMIT_FLAG, 1, &digital_input_upper_limit_alarm);
	read_buffer(R_DA_BUFM_CH0_ALERT_OUTPUT_LOWER_LIMIT_FLAG, 1, &digital_input_lower_limit_alarm);
	read_buffer(R_DA_BUFM_LATEST_ALARM_CODE, 1, &latest_alarm_code);
}

void r_da_device::read_device_alarm_info(uint16_t *digital_input_upper_limit_alarm, uint16_t *digital_input_lower_limit_alarm, uint16_t *latest_alarm_code)
{
	if(digital_input_upper_limit_alarm != nullptr)
		read_buffer(R_DA_BUFM_CH0_ALERT_OUTPUT_UPPER_LIMIT_FLAG, 1, digital_input_upper_limit_alarm);
	if(digital_input_lower_limit_alarm != nullptr)
		read_buffer(R_DA_BUFM_CH0_ALERT_OUTPUT_LOWER_LIMIT_FLAG, 1, digital_input_lower_limit_alarm);
	if(latest_alarm_code != nullptr)
		read_buffer(R_DA_BUFM_LATEST_ALARM_CODE, 1, latest_alarm_code);
}

int32_t	r_da_device::read_device_error_history(R_DA_DEV_ERROR_HISTORY_DETAIL_T* error_history, uint16_t &lastest_error_idx, int32_t buffer_size_in_slot)
{
	int32_t i = 0;
	read_buffer(R_DA_BUFM_LATEST_ERROR_ADDRESS_OF_HISTORY, 1, &lastest_error_idx);

	while(i < R_DA_ERROR_HISTORY_SLOTS_CNT && i < buffer_size_in_slot)
	{
		read_buffer(R_DA_BUFM_ERROR_HISTORY_HEAD + R_DA_ERROR_HISTORY_SLOT_SIZE_IN_WORD * i,
				sizeof(R_DA_DEV_ERROR_HISTORY_DETAIL_T)/2, (uint16_t*)(error_history + i));
		i++;
	}
	return i;
}

void r_da_device::read_device_error_info(uint16_t *channel_sv_check_codes, uint16_t &disconnection_detection_flag, uint16_t &latest_error_code)
{
	int32_t i = 0;
	if(channel_sv_check_codes != nullptr)
	{
		while(i < __num_of_channels)
		{
			read_buffer(R_DA_BUFM_CH_SETTING_VALUE_CHECK_CODE[i], 1, (uint16_t*)(channel_sv_check_codes + i));
			i++;
		}
	}

	read_buffer(R_DA_BUFM_CH0_DISCONNECTION_DETECTION_FLAG, 1, &disconnection_detection_flag);
	read_buffer(R_DA_BUFM_LATEST_ERROR_CODE, 1, &latest_error_code);
}

void r_da_device::read_device_error_info(uint16_t *channel_sv_check_codes, uint16_t *disconnection_detection_flag, uint16_t *latest_error_code)
{
	int32_t i = 0;
	if(channel_sv_check_codes != nullptr)
	{
		while(i < __num_of_channels)
		{
			read_buffer(R_DA_BUFM_CH_SETTING_VALUE_CHECK_CODE[i], 1, (uint16_t*)(channel_sv_check_codes + i));
			i++;
		}
	}

	if(disconnection_detection_flag != nullptr)
		read_buffer(R_DA_BUFM_CH0_DISCONNECTION_DETECTION_FLAG, 1, disconnection_detection_flag);
	if(latest_error_code != nullptr)
		read_buffer(R_DA_BUFM_LATEST_ERROR_CODE, 1, latest_error_code);
}

void r_da_device::clear_device_error(uint32_t timeout)
{
	bool flag = true;
	timespec counter0, counter1, delta;
	uint32_t t = 0;
	_device_write_lock(nullptr);
	try
	{
		flag = read_x(R_DA_X_ERROR_FLAG);
		if(flag == true)
		{
			write_y(R_DA_Y_ERROR_CLR_REQ,true);
			clock_gettime(CLOCK_MONOTONIC, &counter0);
			do
			{
				flag = read_x(R_DA_X_ERROR_FLAG);
				clock_gettime(CLOCK_MONOTONIC, &counter1);
				orb_utility::timespec_diff(&counter0, &counter1, &delta);
				t = orb_utility::timespec_to_ms(&delta);
			}while(flag == 1 && t <= timeout);
			write_y(R_DA_Y_ERROR_CLR_REQ, false);
		}

		if(flag == true)
		{
			auto temp = fmt::format("clear_device_error M0x{:04x}@0x{:08x}", (uint16_t)_model_identifier, _base);
			throw orbment_ex(error_classification_t::orbment, DA_OPERATION_TIMEOUT, temp);
		}
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_da_device::clear_device_alarm(uint32_t timeout)
{
	bool flag = true;
	timespec counter0, counter1, delta;
	uint32_t t = 0;
	_device_write_lock(nullptr);
	try
	{
		flag = read_x(R_DA_X_ALERT_FLAG);
		if(flag == true)
		{
			write_y(R_DA_Y_ALERT_CLR_REQ,true);
			clock_gettime(CLOCK_MONOTONIC, &counter0);
			do
			{
				flag = read_x(R_DA_X_ALERT_FLAG);
				clock_gettime(CLOCK_MONOTONIC, &counter1);
				orb_utility::timespec_diff(&counter0, &counter1, &delta);
				t = orb_utility::timespec_to_ms(&delta);
			}while(flag == 1 && t <= timeout);
			write_y(R_DA_Y_ALERT_CLR_REQ, false);
		}

		if(flag == true)
		{
			auto temp = fmt::format("clear_device_alarm M0x{:04x}@0x{:08x}", (uint16_t)_model_identifier, _base);
			throw orbment_ex(error_classification_t::orbment, DA_OPERATION_TIMEOUT, temp);
		}
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_da_device::startup_device()
{
	//Sync Parameter
	int32_t i = 0;
	uint16_t channelEnabled = (uint16_t)R_DA_CH_FUNCTION_SWITCH_T::ENABLE;
	uint16_t channelDisabled = (uint16_t)R_DA_CH_FUNCTION_SWITCH_T::DISABLE;

	R_A_DEV_CHANNEL_MASK_T mask;
	mask.mask_value = 0x00;

	_device_write_lock(nullptr);
	try
	{
		while(i < __num_of_channels)
		{
			if(((__channel_enable_mask.mask_value) & (1<<i)) != 0)
			{
				write_buffer(R_DA_BUFS_CH_CONV_ENABLE[i], 1, &channelEnabled);

				//range
				write_buffer(R_DA_BUFS_CH_RANGE_SETTING[i], 1, (uint16_t*)&(__channel_parameters[i].range));

				//scale
				write_buffer(R_DA_BUFS_CH_SCALE_ENABLE[i], 1, (uint16_t*)&(__channel_parameters[i].scale_setting.scale_enable));
				if(__channel_parameters[i].scale_setting.scale_enable == R_DA_CH_FUNCTION_SWITCH_T::ENABLE)
				{
					write_buffer(R_DA_BUFS_CH_SCALE_UPPER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].scale_setting.upper_scale));
					write_buffer(R_DA_BUFS_CH_SCALE_LOWER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].scale_setting.lower_scale));
				}

				//alert output
				write_buffer(R_DA_BUFS_CH_ALERT_OUTPUT_FUNC[i], 1, (uint16_t*)&(__channel_parameters[i].alert_output_setting.alert_output_enable));
				if(__channel_parameters[i].alert_output_setting.alert_output_enable == R_DA_CH_FUNCTION_SWITCH_T::ENABLE)
				{
					write_buffer(R_DA_BUFS_CH_ALERT_OUTPUT_UPPER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].alert_output_setting.upper_limit_value));
					write_buffer(R_DA_BUFS_CH_ALERT_OUTPUT_LOWER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].alert_output_setting.lower_limit_value));
				}
				//rate control
				write_buffer(R_DA_BUFS_CH_RATE_CONTROL_FUNC[i], 1, (uint16_t*)&(__channel_parameters[i].rate_control_setting.rate_control_enable));
				if(__channel_parameters[i].rate_control_setting.rate_control_enable == R_DA_CH_FUNCTION_SWITCH_T::ENABLE)
				{
					write_buffer(R_DA_BUFS_CH_INCREASE_DIGITAL_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].rate_control_setting.increase_limit_value));
					write_buffer(R_DA_BUFS_CH_DECREASE_DIGITAL_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].rate_control_setting.decrease_limit_value));
				}
				mask.mask_value |= (1<<i);
			}
			else
				write_buffer(R_DA_BUFS_CH_CONV_ENABLE[i], 1, &channelDisabled);
			i++;
		}

		bool flag = false;
		write_y(R_DA_Y_OP_CONDITION_SET_REQ, false);
		do
			flag = read_x(R_DA_X_OP_CONDITION_SET_OK);
		while(flag == false);

		write_y(R_DA_Y_OP_CONDITION_SET_REQ, true);
		do
			flag = read_x(R_DA_X_OP_CONDITION_SET_OK);
		while(flag == true);

		write_y(R_DA_Y_OP_CONDITION_SET_REQ, false);
		do
			flag = read_x(R_DA_X_OP_CONDITION_SET_OK);
		while(flag == false);

		enable_channel_output(mask);

		memcpy(__channel_parameters_in_use, __channel_parameters, sizeof(__channel_parameters));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_da_device::enable_channel_output(R_A_DEV_CHANNEL_MASK_T mask)
{
	int32_t i = 0;
	while(i < __num_of_channels)
	{
		if(((mask.mask_value) & (1<<i)) != 0)
			write_y(R_DA_Y_CH0_OUTPUT_ENABLE_FLAG + i, true);
		else
			write_y(R_DA_Y_CH0_OUTPUT_ENABLE_FLAG + i, false);
		i++;
	}
}

void r_da_device::write_channel_digital_input_value(R_A_DEV_CHANNEL_MASK_T mask, const int16_t* values)
{
	int32_t i = 0;
	while(i < __num_of_channels)
	{
		if(((mask.mask_value) & (1<<i)) != 0)
			write_buffer(R_DA_BUFC_CH_DIGITAL_INPUT_VALUE[i], 1, (uint16_t*)(values+i));
		i++;
	}
}

void r_da_device::write_channel_digital_input_value(int32_t channel_index, int16_t value)
{
	__check_channel_index(channel_index);
	write_buffer(R_DA_BUFC_CH_DIGITAL_INPUT_VALUE[channel_index], 1, (uint16_t*)(&value));
}

void r_da_device::read_channel_digital_input_value(R_A_DEV_CHANNEL_MASK_T mask, int16_t* values)
{
	int32_t i = 0;
	while(i < __num_of_channels)
	{
		if(((mask.mask_value) & (1<<i)) != 0)
			read_buffer(R_DA_BUFC_CH_DIGITAL_INPUT_VALUE[i], 1, (uint16_t*)(values+i));
		i++;
	}
}

int16_t r_da_device::read_channel_digital_input_value(int32_t channel_index)
{
	int16_t ret = 0;
	__check_channel_index(channel_index);
	read_buffer(R_DA_BUFC_CH_DIGITAL_INPUT_VALUE[channel_index], 1, (uint16_t*)&(ret));
	return ret;
}

bool r_da_device::ready_flag()
{
	return read_x(R_DA_X_READY_FLAG);
}

uint32_t r_da_device::get_device_switch()
{
	uint32_t sw = 0;
	_device_read_lock(nullptr);
	for(int i = 0; i < __num_of_channels; ++i)
	{
		uint8_t r = static_cast<uint8_t>((__channel_parameters_in_use + i)->range);
		sw += (r << 4*i);
	}
	_device_unlock();
	return sw;
}

void r_da_device::set_device_switch(uint32_t sw)
{
	_device_write_lock(nullptr);
	try
	{
		for(int i = 0; i < __num_of_channels; ++i)
			__check_channel_range_parameter(i, (R_DA_CH_SIGNAL_RANGE_T)((sw >> 4*i) & 0xF));

		for(int i = 0; i < __num_of_channels; ++i)
			set_channel_signal_range(i, (R_DA_CH_SIGNAL_RANGE_T)((sw >> 4*i) & 0xF));
		startup_device();
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}



void r_da_device::__reset_channel_startup_parameters(int32_t channel_index) noexcept
{
	memset(__channel_parameters + channel_index, 0, sizeof(R_DA_CH_STARTUP_PARAM_T));
	switch(__device_type)
	{
	case R_DA_DEV_TYPE_T::VOLTAGE_OUT:
		__channel_parameters[channel_index].range = R_DA_CH_SIGNAL_RANGE_T::OUT_10_10_V;
		break;
	case R_DA_DEV_TYPE_T::CURRENT_OUT:
		__channel_parameters[channel_index].range = R_DA_CH_SIGNAL_RANGE_T::OUT_4_20_MA;
		break;
	case R_DA_DEV_TYPE_T::MIX_SIGNAL_OUT:
		__channel_parameters[channel_index].range = R_DA_CH_SIGNAL_RANGE_T::OUT_10_10_V;
		break;
	default:
		__channel_parameters[channel_index].range = R_DA_CH_SIGNAL_RANGE_T::OUT_10_10_V;
	}

	__channel_parameters[channel_index].scale_setting.scale_enable = R_DA_CH_FUNCTION_SWITCH_T::DISABLE;

	__channel_parameters[channel_index].alert_output_setting.alert_output_enable = R_DA_CH_FUNCTION_SWITCH_T::DISABLE;

	__channel_parameters[channel_index].rate_control_setting.rate_control_enable = R_DA_CH_FUNCTION_SWITCH_T::DISABLE;

	__channel_parameters_in_use[channel_index] = __channel_parameters[channel_index];
}

void r_da_device::__check_channel_index(int32_t channel_index) const
{
	if(channel_index >= __num_of_channels || channel_index < 0)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} channel_index={} is out of range.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, DA_INVALID_CHANNEL_INDEX, temp);
	}
}

void r_da_device::__check_channel_range_parameter(int32_t channel_index, R_DA_CH_SIGNAL_RANGE_T range) const
{
	bool ret = false;
	if(__device_type == R_DA_DEV_TYPE_T::VOLTAGE_OUT)
	{
		switch(range)
		{
		case R_DA_CH_SIGNAL_RANGE_T::OUT_1_5_V:
		case R_DA_CH_SIGNAL_RANGE_T::OUT_0_5_V:
		case R_DA_CH_SIGNAL_RANGE_T::OUT_10_10_V:
		case R_DA_CH_SIGNAL_RANGE_T::OUT_USER_RANGE_VOLTAGE:
			break;
		default:
			ret = true;
		}
	}else if(__device_type == R_DA_DEV_TYPE_T::CURRENT_OUT)
	{
		switch(range)
		{
		case R_DA_CH_SIGNAL_RANGE_T::OUT_4_20_MA:
		case R_DA_CH_SIGNAL_RANGE_T::OUT_0_20_MA:
		case R_DA_CH_SIGNAL_RANGE_T::OUT_USER_RANGE_CURRENT:
			break;
		default:
			ret = true;
		}
	}else if(__device_type == R_DA_DEV_TYPE_T::MIX_SIGNAL_OUT)
	{
		switch(range)
		{
		case R_DA_CH_SIGNAL_RANGE_T::OUT_1_5_V:
		case R_DA_CH_SIGNAL_RANGE_T::OUT_0_5_V:
		case R_DA_CH_SIGNAL_RANGE_T::OUT_10_10_V:
		case R_DA_CH_SIGNAL_RANGE_T::OUT_USER_RANGE_VOLTAGE:
		case R_DA_CH_SIGNAL_RANGE_T::OUT_4_20_MA:
		case R_DA_CH_SIGNAL_RANGE_T::OUT_0_20_MA:
		case R_DA_CH_SIGNAL_RANGE_T::OUT_USER_RANGE_CURRENT:
			break;
		default:
			ret = true;
		}
	}else
		ret = true;

	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} signal_range={} is invalid.", (uint16_t)_model_identifier, _base, channel_index, (uint32_t)range);
		throw orbment_ex(error_classification_t::orbment, DA_RANGE_VALUE_ERROR, temp);
	}
}

void r_da_device::__check_channel_scale_parameter(int32_t channel_index, const R_DA_CH_SCALE_SETTING_T &setting) const
{
	bool ret = false;
	if(setting.scale_enable == R_DA_CH_FUNCTION_SWITCH_T::ENABLE)
	{
		if(setting.lower_scale < R_DA_SCALE_LOWER_LIMIT ||
				setting.upper_scale > R_DA_SCALE_UPPER_LIMIT ||
				setting.lower_scale == setting.upper_scale)
			ret = true;
	}
	else if(setting.scale_enable != R_DA_CH_FUNCTION_SWITCH_T::DISABLE)
		ret = true;

	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} scale_setting is invalid.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, DA_SCALE_SETTING_ERROR, temp);
	}
}

void r_da_device::__check_channel_alert_output_parameter(int32_t channel_index, const R_DA_CH_ALERT_OUTPUT_SETTING_T &setting) const
{
	bool ret = false;
	if(setting.alert_output_enable == R_DA_CH_FUNCTION_SWITCH_T::ENABLE)
	{
		if(setting.upper_limit_value <= setting.lower_limit_value)
			ret = true;
	}
	else if(setting.alert_output_enable != R_DA_CH_FUNCTION_SWITCH_T::DISABLE)
		ret = true;

	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} alert_output_setting is invalid.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, DA_ALERT_OUTPUT_SETTING_ERROR, temp);
	}
}

void r_da_device::__check_channel_rate_control_parameter(int32_t channel_index, const R_DA_CH_RATE_CONTROL_SETTING_T &setting) const
{
	bool ret = false;
	if(setting.rate_control_enable == R_DA_CH_FUNCTION_SWITCH_T::ENABLE)
	{
		if(setting.increase_limit_value > R_DA_RATE_CONTROL_INCREASE_MAX || setting.decrease_limit_value > R_DA_RATE_CONTROL_DECREASE_MAX)
			ret = true;
	}
	else if(setting.rate_control_enable != R_DA_CH_FUNCTION_SWITCH_T::DISABLE)
		ret = true;

	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} rate_control_setting is invalid.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, DA_RATE_CONTROL_SETTING_ERROR, temp);
	}
}


}
