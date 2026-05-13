/*
 * r_da_device.hpp
 *
 *  Created on: 2026年2月3日
 *      Author: r2h
 */

#ifndef RDEVICES_ANALOG_DA_R_DA_DEVICE_HPP_
#define RDEVICES_ANALOG_DA_R_DA_DEVICE_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/r_models.hpp"

#include "../../buf/r_buffer_device.hpp"

#include "../r_analog_device_def.hpp"
#include "r_da_device_address.hpp"
#include "r_da_device_def.hpp"

using namespace orb_common;

namespace orb_devices
{
class r_da_device: public r_buf_device
{
public:
	static std::shared_ptr<r_da_device> R60DA4(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask);
	static std::shared_ptr<r_da_device> R60DAV8(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask);
	static std::shared_ptr<r_da_device> R60DAI8(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask);

	r_da_device(uint32_t base, uint32_t size, R_MODEL_T id, R_DA_DEV_TYPE_T type, int32_t num_of_channels, R_A_DEV_CHANNEL_MASK_T mask, int32_t speed);
	virtual ~r_da_device();
	std::tuple<R_DA_DEV_TYPE_T, int32_t, R_A_DEV_CHANNEL_MASK_T, int32_t> get_hardward_features() const noexcept;

	void set_channel_startup_parameters(int32_t channel_index, const R_DA_CH_STARTUP_PARAM_T &param);
	void get_channel_startup_parameters(int32_t channel_index, R_DA_CH_STARTUP_PARAM_T* param);
	R_DA_CH_SIGNAL_RANGE_T get_channel_signal_range(int32_t channel_index);
	void set_channel_signal_range(int32_t channel_index, R_DA_CH_SIGNAL_RANGE_T range);
	void get_channel_scale(int32_t channel_index, R_DA_CH_SCALE_SETTING_T* setting);
	void set_channel_scale(int32_t channel_index, const R_DA_CH_SCALE_SETTING_T &setting);
	void set_channel_alert_output(int32_t channel_index, const R_DA_CH_ALERT_OUTPUT_SETTING_T &setting);
	void set_channel_rate_control(int32_t channel_index, const R_DA_CH_RATE_CONTROL_SETTING_T &setting);

	void set_channel_conversion_shift(int32_t channel_index, int16_t shift_value);
	void set_channel_conversion_shift(R_A_DEV_CHANNEL_MASK_T mask, const int16_t* shift_values);

	int32_t read_device_alarm_history(R_DA_DEV_ALARM_HISTORY_DETAIL_T* alarm_history, uint16_t &lastest_alarm_idx, int32_t buffer_size_in_slot);
	void read_device_alarm_info(uint16_t &digital_input_upper_limit_alarm, uint16_t &digital_input_lower_limit_alarm, uint16_t &latest_alarm_code);
	void read_device_alarm_info(uint16_t *digital_input_upper_limit_alarm, uint16_t *digital_input_lower_limit_alarm, uint16_t *latest_alarm_code);
	int32_t	read_device_error_history(R_DA_DEV_ERROR_HISTORY_DETAIL_T* error_history, uint16_t &lastest_error_idx, int32_t buffer_size_in_slot);
	void read_device_error_info(uint16_t *channel_sv_check_codes, uint16_t &disconnection_detection_flag, uint16_t &latest_error_code);
	void read_device_error_info(uint16_t *channel_sv_check_codes, uint16_t *disconnection_detection_flag, uint16_t *latest_error_code);

	void clear_device_error(uint32_t timeout);
	void clear_device_alarm(uint32_t timeout);

	void startup_device();//Sync Parameter
	void enable_channel_output(R_A_DEV_CHANNEL_MASK_T mask);
	void write_channel_digital_input_value(R_A_DEV_CHANNEL_MASK_T mask, const int16_t* values);
	void write_channel_digital_input_value(int32_t channel_index, int16_t value);
	void read_channel_digital_input_value(R_A_DEV_CHANNEL_MASK_T mask, int16_t* values);
	int16_t read_channel_digital_input_value(int32_t channel_index);

	virtual	bool ready_flag() override;
	virtual uint32_t get_device_switch() override;
	virtual void set_device_switch(uint32_t sw) override;

private:
	R_DA_DEV_TYPE_T								__device_type;
	int32_t										__num_of_channels;
	R_A_DEV_CHANNEL_MASK_T						__channel_enable_mask;
	int32_t										__num_of_enabled_channels;
	int32_t										__da_conv_cycle;
	int32_t 									__channel_conversion_speed;

	R_DA_CH_STARTUP_PARAM_T						__channel_parameters[R_DA_DEV_MAX_NUM_OF_CHANNEL];
	R_DA_CH_STARTUP_PARAM_T						__channel_parameters_in_use[R_DA_DEV_MAX_NUM_OF_CHANNEL];

	void 										__reset_channel_startup_parameters(int32_t channel_index) noexcept;
	void										__check_channel_index(int32_t channel_index) const;
	void 										__check_channel_range_parameter(int32_t channel_index, R_DA_CH_SIGNAL_RANGE_T range) const;
	void										__check_channel_scale_parameter(int32_t channel_index, const R_DA_CH_SCALE_SETTING_T &setting) const;
	void										__check_channel_alert_output_parameter(int32_t channel_index, const R_DA_CH_ALERT_OUTPUT_SETTING_T &setting) const;
	void										__check_channel_rate_control_parameter(int32_t channel_index, const R_DA_CH_RATE_CONTROL_SETTING_T &setting) const;
public:
	const static uint32_t R_DA_BUFM_CH_SETTING_VALUE_CHECK_CODE[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(400)
	const static uint32_t R_DA_BUFC_CH_DIGITAL_INPUT_VALUE[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(460)
	const static uint32_t R_DA_BUFC_CH_SHIFT_VALUE[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(480)
	const static uint32_t R_DA_BUFS_CH_CONV_ENABLE[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(500)
	const static uint32_t R_DA_BUFS_CH_SCALE_ENABLE[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(502)
	const static uint32_t R_DA_BUFS_CH_SCALE_UPPER_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(504)
	const static uint32_t R_DA_BUFS_CH_SCALE_LOWER_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(506)
	const static uint32_t R_DA_BUFS_CH_ALERT_OUTPUT_FUNC[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(508)
	const static uint32_t R_DA_BUFS_CH_RATE_CONTROL_FUNC[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(509)
	const static uint32_t R_DA_BUFS_CH_ALERT_OUTPUT_UPPER_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(510)
	const static uint32_t R_DA_BUFS_CH_ALERT_OUTPUT_LOWER_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(512)
	const static uint32_t R_DA_BUFS_CH_INCREASE_DIGITAL_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(514)
	const static uint32_t R_DA_BUFS_CH_DECREASE_DIGITAL_LIMIT[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(516)
	const static uint32_t R_DA_BUFS_CH_RANGE_SETTING[R_DA_DEV_MAX_NUM_OF_CHANNEL];//(598)
};

inline std::tuple<R_DA_DEV_TYPE_T, int32_t, R_A_DEV_CHANNEL_MASK_T, int32_t> r_da_device::get_hardward_features() const noexcept
{
	return std::make_tuple(__device_type, __num_of_channels, __channel_enable_mask, __channel_conversion_speed); // @suppress("Function cannot be instantiated")
}
}






#endif /* RDEVICES_ANALOG_DA_R_DA_DEVICE_HPP_ */
