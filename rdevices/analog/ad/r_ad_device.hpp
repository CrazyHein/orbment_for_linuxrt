/*
 * r_ad_device.hpp
 *
 *  Created on: 2026年2月2日
 *      Author: r2h
 */

#ifndef RDEVICES_ANALOG_AD_R_AD_DEVICE_HPP_
#define RDEVICES_ANALOG_AD_R_AD_DEVICE_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/r_models.hpp"

#include "../../buf/r_buffer_device.hpp"

#include "../r_analog_device_def.hpp"
#include "r_ad_device_address.hpp"
#include "r_ad_device_def.hpp"

using namespace orb_common;

namespace orb_devices
{
class r_ad_device: public r_buf_device
{
public:
	static std::shared_ptr<r_ad_device> R60AD4(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask);
	static std::shared_ptr<r_ad_device> R60ADV8(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask);
	static std::shared_ptr<r_ad_device> R60ADI8(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask);

	r_ad_device(uint32_t base, uint32_t size, R_MODEL_T id, R_AD_DEV_TYPE_T type, int32_t num_of_channels, R_A_DEV_CHANNEL_MASK_T mask, int32_t speed);
	virtual ~r_ad_device();
	std::tuple<R_AD_DEV_TYPE_T, int32_t, R_A_DEV_CHANNEL_MASK_T, int32_t> get_hardward_features() const noexcept;

	void set_channel_startup_parameters(int32_t channel_index, const R_AD_CH_STARTUP_PARAM_T& param);
	void get_channel_startup_parameters(int32_t channel_index, R_AD_CH_STARTUP_PARAM_T* param);

	void startup_device();

	R_AD_CH_SIGNAL_RANGE_T get_channel_signal_range(int32_t channelIndex);
	void set_channel_signal_range(int32_t channel_index, R_AD_CH_SIGNAL_RANGE_T range);
	void set_channel_conv_method(int32_t channel_index, const R_AD_CH_CONV_METHOD_SETTING_T &setting);
	void set_channel_scale(int32_t channel_index, const R_AD_CH_SCALE_SETTING_T &setting);
	void set_channel_digital_clipping(int32_t channel_index, const R_AD_CH_CLIPPING_SETTING_T &setting);
	void set_channel_alarm(int32_t channel_index, const R_AD_CH_ALARM_SETTING_T &setting);
	void set_channel_error_signal_detection(int32_t channel_index, const R_AD_CH_SIGNAL_ERROR_SETTING_T &setting);
	void set_channel_logging_function(int32_t channel_index, const R_AD_CH_LOGGING_FUNC_SETTING_T &setting);

	void clear_device_error(uint32_t timeout);

	int32_t read_device_alarm_history(R_AD_DEV_ALARM_HISTORY_DETAIL_T* alarm_histroy, uint16_t &lastest_alarm_idx, int32_t buffer_size_in_slot);
	void read_device_alarm_info(uint16_t &process_upper_limit_alarm, uint16_t &process_lower_limit_alarm,
			uint16_t &rate_upper_limit_alarm, uint16_t &rate_lower_limit_alarm,
			uint16_t &signal_error_detection_flag, uint16_t &latest_alarm_code);
	void read_device_alarm_info(uint16_t *process_upper_limit_alarm, uint16_t *process_lower_limit_alarm,
			uint16_t *rate_upper_limit_alarm, uint16_t *rate_lower_limit_alarm,
			uint16_t *signal_error_detection_flag, uint16_t *latest_alarm_code);
	int32_t read_device_error_history(R_AD_DEV_ERROR_HISTORY_DETAIL_T* error_history, uint16_t &lastest_error_idx, int32_t buffer_size_in_slot);
	uint16_t read_device_error_info();

	uint16_t read_device_ad_conv_completed_flag();
	void read_chananel_digital_output_value(R_A_DEV_CHANNEL_MASK_T mask, int16_t* values);
	int16_t read_chananel_digital_output_value(int32_t channel_index);
	void read_chananel_digital_operation_value(R_A_DEV_CHANNEL_MASK_T mask, int16_t* values);
	int16_t read_chananel_digital_operation_value(int32_t channel_index);

	int32_t read_channel_holding_logging_data(int32_t channel_index, int32_t head, int32_t lastest, int32_t read_size, int16_t* buffer);

	void set_channel_diff_conv(R_A_DEV_CHANNEL_MASK_T set_mask, R_A_DEV_CHANNEL_MASK_T clr_mask);
	void set_channel_diff_conv(int32_t channel_index, R_AD_CH_DIFF_CONV_TRIGGER_T trigger);
	void get_channel_diff_conv_status(R_A_DEV_CHANNEL_MASK_T mask, R_AD_CH_DIFF_CONV_STATUS_T* status);
	R_AD_CH_DIFF_CONV_STATUS_T get_channel_diff_conv_status(int32_t channel_index);

	void set_channel_conv_shift(int32_t channel_index, int16_t shift_value);
	void set_channel_conv_shift(R_A_DEV_CHANNEL_MASK_T mask, const int16_t* shift_values);

	R_AD_CH_LOGGING_HOLD_STATUS_T read_channel_logging_hold_status(int32_t channel_index);
	void read_channel_logging_hold_status(R_A_DEV_CHANNEL_MASK_T mask, R_AD_CH_LOGGING_HOLD_STATUS_T* status);
	std::tuple<uint16_t, uint16_t, uint16_t> get_logging_cycle_value(int32_t channel_index);

	void post_channel_logging_hold_request(int32_t channel_index);
	void resume_channel_data_logging(int32_t channel_index);

	virtual	bool ready_flag() override;
	virtual uint32_t get_device_switch() override;
	virtual void set_device_switch(uint32_t sw) override;

private:
	R_AD_DEV_TYPE_T							__device_type;
	int32_t									__num_of_channels;
	R_A_DEV_CHANNEL_MASK_T					__channel_enable_mask;
	int32_t									__num_of_enabled_channels;
	int32_t									__ad_conv_cycle;
	int32_t 								__channel_conversion_speed;

	R_AD_CH_STARTUP_PARAM_T					__channel_parameters[R_AD_DEV_MAX_NUM_OF_CHANNEL];
	R_AD_CH_STARTUP_PARAM_T					__channel_parameters_in_use[R_AD_DEV_MAX_NUM_OF_CHANNEL];

	void 									__reset_channel_startup_parameters(int32_t channel_index) noexcept;
	void									__check_channel_index(int32_t channel_index) const;
	void 									__check_channel_range_parameter(int32_t channel_index, R_AD_CH_SIGNAL_RANGE_T range) const;
	void 									__check_channel_conv_method_parameter(int32_t channel_index, const R_AD_CH_CONV_METHOD_SETTING_T &setting) const;
	void									__check_channel_clipping_parameter(int32_t channel_index, const R_AD_CH_CLIPPING_SETTING_T &setting) const;
	void									__check_channel_scale_parameter(int32_t channel_index, const R_AD_CH_SCALE_SETTING_T &setting) const;
	void									__check_channel_alarm_parameter(int32_t channel_index, const R_AD_CH_ALARM_SETTING_T &setting) const;
	void									__check_channel_signal_error_parameter(int32_t channel_index, R_AD_CH_SIGNAL_RANGE_T range, const R_AD_CH_SIGNAL_ERROR_SETTING_T &setting) const;
	void									__check_channel_logging_func_parameter(int32_t channel_index, const R_AD_CH_CONV_METHOD_SETTING_T &convsetting, const R_AD_CH_LOGGING_FUNC_SETTING_T &logsetting) const;

public:
	//Device Internal Buffer Address
	const static uint32_t R_AD_BUFM_CH_OUTPUT_VALUE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(400)
	const static uint32_t R_AD_BUFM_CH_OPERATION_VALUE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(402)
	const static uint32_t R_AD_BUFM_CH_MAX_OPERATION_VALUE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(404)
	const static uint32_t R_AD_BUFM_CH_MIN_OPERATION_VALUE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(406)
	const static uint32_t R_AD_BUFM_CH_DIFF_CONV_STATUS[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(408)
	const static uint32_t R_AD_BUFM_CH_LOGGING_HOLD_FLAG[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(409)
	const static uint32_t R_AD_BUFM_CH_RANGE_MONITOR[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(430)
	const static uint32_t R_AD_BUFM_CH_DIFF_CONV_REF[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(432)
	const static uint32_t R_AD_BUFM_CH_OLDEST_LOGGING_OFFSET[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(434)
	const static uint32_t R_AD_BUFM_CH_LATEST_LOGGING_OFFSET[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(435)
	const static uint32_t R_AD_BUFM_CH_NUM_OF_LOGGING[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(436)
	const static uint32_t R_AD_BUFM_CH_TRIGGER_LOGGING_OFFSET[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(437)
	const static uint32_t R_AD_BUFM_CH_LOGGING_CUR_READ_OFFSET[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(438)
	const static uint32_t R_AD_BUFM_CH_LOGGING_PRE_READ_OFFSET[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(439)
	const static uint32_t R_AD_BUFM_CH_LOGGING_READ_POINTS[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(440)
	const static uint32_t R_AD_BUFM_CH_LOGGING_CYCLE_IN_SEC[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(441)
	const static uint32_t R_AD_BUFM_CH_LOGGING_CYCLE_IN_MSEC[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(442)
	const static uint32_t R_AD_BUFM_CH_LOGGING_CYCLE_IN_USEC[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(443)
	const static uint32_t R_AD_BUFM_CH_LOGGING_HOLD_TRIGGER_TIME0[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(444)
	const static uint32_t R_AD_BUFM_CH_LOGGING_HOLD_TRIGGER_TIME1[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(445)
	const static uint32_t R_AD_BUFM_CH_LOGGING_HOLD_TRIGGER_TIME2[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(446)
	const static uint32_t R_AD_BUFM_CH_LOGGING_HOLD_TRIGGER_TIME4[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(447)
	const static uint32_t R_AD_BUFM_CH_LOGGING_HOLD_TRIGGER_TIME5[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(448)
	const static uint32_t R_AD_BUFC_CH_DIFF_CONV_TRIGGER[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(470)
	const static uint32_t R_AD_BUFC_CH_LOGGING_HOLD_RSQ[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(471)
	const static uint32_t R_AD_BUFC_CH_SHIFT_VALUE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(472)
	const static uint32_t R_AD_BUFS_CH_CONV_ENABLE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(500)
	const static uint32_t R_AD_BUFS_CH_AVERAGE_METHOD_SPEC[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(501)
	const static uint32_t R_AD_BUFS_CH_AVERAGE_METHOD_DATA[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(502)
	const static uint32_t R_AD_BUFS_CH_SCALE_ENABLE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(504)
	const static uint32_t R_AD_BUFS_CH_SCALE_UPPER_LIMIT[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(506)
	const static uint32_t R_AD_BUFS_CH_SCALE_LOWER_LIMIT[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(508)
	const static uint32_t R_AD_BUFS_CH_CLIPPING_FUNCTION[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(510)
	const static uint32_t R_AD_BUFS_CH_PV_ALARM_FUNCTION[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(512)
	const static uint32_t R_AD_BUFS_CH_RATE_ALARM_FUNCTION[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(513)
	const static uint32_t R_AD_BUFS_CH_PV_ALARM_UPPER_UPPER_LIMIT[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(514)
	const static uint32_t R_AD_BUFS_CH_PV_ALARM_UPPER_LOWER_LIMIT[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(516)
	const static uint32_t R_AD_BUFS_CH_PV_ALARM_LOWER_UPPER_LIMIT[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(518)
	const static uint32_t R_AD_BUFS_CH_PV_ALARM_LOWER_LOWER_LIMIT[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(520)
	const static uint32_t R_AD_BUFS_CH_RATE_ALARM_DETECTION_CYCLE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(522)
	const static uint32_t R_AD_BUFS_CH_RATE_ALARM_UPPER_LIMIT[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(524)
	const static uint32_t R_AD_BUFS_CH_RATE_ALARM_LOWER_LIMIT[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(526)
	const static uint32_t R_AD_BUFS_CH_ERROR_DETECTION_METHOD[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(528)
	const static uint32_t R_AD_BUFS_CH_ERROR_DETECTION_VALUE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(529)
	const static uint32_t R_AD_BUFS_CH_LOGGING_ENABLE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(535)
	const static uint32_t R_AD_BUFS_CH_LOGGING_DATA_TARGET[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(536)
	const static uint32_t R_AD_BUFS_CH_LOGGING_CYCLE_VAULE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(537)
	const static uint32_t R_AD_BUFS_CH_LOGGING_CYCLE_UNIT[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(538)
	const static uint32_t R_AD_BUFS_CH_LOGGING_POST_TRIGGER_POINTS[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(539)
	const static uint32_t R_AD_BUFS_CH_LOGGING_LEVEL_TRIGGER_CONDITION[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(540)
	const static uint32_t R_AD_BUFS_CH_LOGGING_LEVEL_TRIGGER_DATA_POS[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(541)
	const static uint32_t R_AD_BUFS_CH_LOGGING_LEVEL_TRIGGER_DATA_VALUE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(542)
	const static uint32_t R_AD_BUFS_CH_LOGGING_READ_INTERRUPT_ENABLE[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(544)
	const static uint32_t R_AD_BUFS_CH_LOGGING_READ_INTERRUPT_POINTS[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(545)
	const static uint32_t R_AD_BUFS_CH_RANGE_SETTING[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(598)
	const static uint32_t R_AD_BUFM_CH_LOGGING_DATA[R_AD_DEV_MAX_NUM_OF_CHANNEL]; //(10000)
};


inline std::tuple<R_AD_DEV_TYPE_T, int32_t, R_A_DEV_CHANNEL_MASK_T, int32_t> r_ad_device::get_hardward_features() const noexcept
{
	return std::make_tuple(__device_type, __num_of_channels, __channel_enable_mask, __channel_conversion_speed); // @suppress("Function cannot be instantiated")
}
}



#endif /* RDEVICES_ANALOG_AD_R_AD_DEVICE_HPP_ */
