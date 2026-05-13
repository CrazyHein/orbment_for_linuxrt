/*
 * r_ti_device.hpp
 *
 *  Created on: 2026年2月4日
 *      Author: r2h
 */

#ifndef RDEVICES_ANALOG_TI_R_TI_DEVICE_HPP_
#define RDEVICES_ANALOG_TI_R_TI_DEVICE_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/r_models.hpp"

#include "../../buf/r_buffer_device.hpp"

#include "../r_analog_device_def.hpp"
#include "r_ti_device_address.hpp"
#include "r_ti_device_def.hpp"

using namespace orb_common;

namespace orb_devices
{
class r_ti_device: public r_buf_device
{
public:
	static std::shared_ptr<r_ti_device> R60TD8_G(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask);
	static std::shared_ptr<r_ti_device> R60RD8_G(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask);

	r_ti_device(uint32_t base, uint32_t size, R_MODEL_T id, R_TI_DEV_TYPE_T type, int32_t num_of_channels, R_A_DEV_CHANNEL_MASK_T mask, int32_t speed);
	virtual ~r_ti_device();
	std::tuple<R_TI_DEV_TYPE_T, int32_t, R_A_DEV_CHANNEL_MASK_T, int32_t> get_hardward_features() const noexcept;

	void startup_device(R_TI_CH_FUNCTION_SWITCH_T disconnectionDetectionAutoClr = R_TI_CH_FUNCTION_SWITCH_T::DISABLE,
			R_TI_DEV_COLD_JUNCTION_T coldJunctionCompensation = R_TI_DEV_COLD_JUNCTION_T::WITHOUT);//Sync Parameter
	uint16_t read_ti_conversion_completed_flag();

	void set_channel_startup_parameters(int32_t channel_index, const R_TI_CH_STARTUP_PARAM_T &param);
	void get_channel_startup_parameters(int32_t channel_index, R_TI_CH_STARTUP_PARAM_T* param);
	void set_channel_signal_range(int32_t channel_index, R_TI_CH_SIGNAL_RANGE_T range);
	void set_channel_conv_method(int32_t channel_index, const R_TI_CH_CONV_METHOD_SETTING_T &setting);
	void set_channel_scale(int32_t channel_index, const R_TI_CH_SCALE_SETTING_T &setting);
	void set_channel_alarm(int32_t channel_index, const R_TI_CH_ALARM_SETTING_T &setting);
	void set_channel_disconnection_detection(int32_t channel_index, const R_TI_CH_DISCONNECTION_DETECTION_SETTING_T &setting);

	void clear_device_error(uint32_t timeout);

	void read_channel_measured_temperature_value(R_A_DEV_CHANNEL_MASK_T mask, int16_t* values);
	int16_t read_channel_measured_temperature_value(int32_t channel_index);
	void read_channel_scaling_value(R_A_DEV_CHANNEL_MASK_T mask, int16_t* values);
	int16_t read_channel_scaling_value(int32_t channel_index);

	int32_t read_device_alarm_history(R_TI_DEV_ALARM_HISTORY_DETAIL_T* alarm_histroy,uint16_t &lastest_alarm_idx, int32_t buffer_size_in_slot);
	void read_device_alarm_info(uint16_t &process_upper_limit_alarm, uint16_t &process_lower_limit_alarm, uint16_t &rate_upper_limit_alarm,
			uint16_t &rate_lower_limit_alarm, uint16_t &disconnection_detection_flag, uint16_t &latest_alarm_code);
	void read_device_alarm_info(uint16_t *process_upper_limit_alarm, uint16_t *process_lower_limit_alarm, uint16_t *rate_upper_limit_alarm,
				uint16_t *rate_lower_limit_alarm, uint16_t *disconnection_detection_flag, uint16_t *latest_alarm_code);
	int32_t read_device_error_history(R_TI_DEV_ERROR_HISTORY_DETAIL_T* error_history, uint16_t &lastest_error_idx, int32_t buffer_size_in_slot);
	uint16_t read_device_error_info();

	virtual	bool ready_flag() override;
	virtual uint32_t get_device_switch() override;
	virtual void set_device_switch(uint32_t sw) override;

private:
	R_TI_DEV_TYPE_T								__device_type;
	int32_t										__num_of_channels;
	R_A_DEV_CHANNEL_MASK_T						__channel_enable_mask;
	int32_t										__num_of_enabled_channels;
	int32_t										__ad_conv_cycle;
	int32_t 									__channel_conversion_speed;

	R_TI_CH_STARTUP_PARAM_T						__channel_parameters[R_TI_DEV_MAX_NUM_OF_CHANNEL];
	R_TI_CH_STARTUP_PARAM_T						__channel_parameters_in_use[R_TI_DEV_MAX_NUM_OF_CHANNEL];

	void 										__reset_channel_startup_parameters(int32_t channel_index) noexcept;
	void										__check_channel_index(int32_t channel_index) const;
	void 										__check_channel_range_parameter(int32_t channel_index, R_TI_CH_SIGNAL_RANGE_T range) const;
	void 										__check_channel_conv_method_parameter(int32_t channel_index, const R_TI_CH_CONV_METHOD_SETTING_T &setting) const;
	void										__check_channel_scale_parameter(int32_t channel_index, const R_TI_CH_SCALE_SETTING_T &setting) const;
	void										__check_channel_alarm_parameter(int32_t channel_index, R_TI_CH_SIGNAL_RANGE_T range, const R_TI_CH_ALARM_SETTING_T &setting) const;
	void										__check_channel_disconnection_detection_parameter(int32_t channel_index, const R_TI_CH_DISCONNECTION_DETECTION_SETTING_T &setting) const;

public:
	const static uint32_t R_TI_BUFM_CH_MEASURED_VALUE[R_TI_DEV_MAX_NUM_OF_CHANNEL];//						(400)
	const static uint32_t R_TI_BUFM_CH_SCALING_VALUE[R_TI_DEV_MAX_NUM_OF_CHANNEL];//						(402)
	const static uint32_t R_TI_BUFS_CH_CONV_ENABLE[R_TI_DEV_MAX_NUM_OF_CHANNEL];//							(500)
	const static uint32_t R_TI_BUFS_CH_AVERAGE_METHOD_SPEC[R_TI_DEV_MAX_NUM_OF_CHANNEL];//					(501)
	const static uint32_t R_TI_BUFS_CH_AVERAGE_METHOD_DATA[R_TI_DEV_MAX_NUM_OF_CHANNEL];//					(502)
	const static uint32_t R_TI_BUFS_CH_PV_ALARM_FUNCTION[R_TI_DEV_MAX_NUM_OF_CHANNEL];//					(512)
	const static uint32_t R_TI_BUFS_CH_RATE_ALARM_FUNCTION[R_TI_DEV_MAX_NUM_OF_CHANNEL];//					(513)
	const static uint32_t R_TI_BUFS_CH_PV_ALARM_UPPER_UPPER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL];//			(514)
	const static uint32_t R_TI_BUFS_CH_PV_ALARM_UPPER_LOWER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL];//			(516)
	const static uint32_t R_TI_BUFS_CH_PV_ALARM_LOWER_UPPER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL];//			(518)
	const static uint32_t R_TI_BUFS_CH_PV_ALARM_LOWER_LOWER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL];//			(520)
	const static uint32_t R_TI_BUFS_CH_RATE_ALARM_DETECTION_CYCLE[R_TI_DEV_MAX_NUM_OF_CHANNEL];//			(522)
	const static uint32_t R_TI_BUFS_CH_RATE_ALARM_UPPER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL];//				(524)
	const static uint32_t R_TI_BUFS_CH_RATE_ALARM_LOWER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL];//				(526)
	const static uint32_t R_TI_BUFS_CH_DISCONNECTION_DETECTION[R_TI_DEV_MAX_NUM_OF_CHANNEL];//				(530)
	const static uint32_t R_TI_BUFS_CH_CONVERSION_AT_DISCONNECTION[R_TI_DEV_MAX_NUM_OF_CHANNEL];//			(531)
	const static uint32_t R_TI_BUFS_CH_CONVERSION_VALUE_AT_DISCONNECTION[R_TI_DEV_MAX_NUM_OF_CHANNEL];//	(532)
	const static uint32_t R_TI_BUFS_CH_SCALE_ENABLE[R_TI_DEV_MAX_NUM_OF_CHANNEL];//							(546)
	const static uint32_t R_TI_BUFS_CH_SCALE_RANGE_UPPER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL];//				(548)
	const static uint32_t R_TI_BUFS_CH_SCALE_RANGE_LOWER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL];//				(550)
	const static uint32_t R_TI_BUFS_CH_SCALE_WIDTH_UPPER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL];//				(552)
	const static uint32_t R_TI_BUFS_CH_SCALE_WIDTH_LOWER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL];//				(554)
	const static uint32_t R_TI_BUFS_CH_RANGE_SETTING[R_TI_DEV_MAX_NUM_OF_CHANNEL];//						(598)

	const static int16_t R_TI_THERMOCOUPLE_INPUT_SETTING_RANGE[8][2];
	const static int16_t R_TI_RTD_INPUT_SETTING_RANGE[10][2];

};

inline std::tuple<R_TI_DEV_TYPE_T, int32_t, R_A_DEV_CHANNEL_MASK_T, int32_t> r_ti_device::get_hardward_features() const noexcept
{
	return std::make_tuple(__device_type, __num_of_channels, __channel_enable_mask, __channel_conversion_speed); // @suppress("Function cannot be instantiated")
}

}


#endif /* RDEVICES_ANALOG_TI_R_TI_DEVICE_HPP_ */
