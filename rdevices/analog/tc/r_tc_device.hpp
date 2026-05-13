/*
 * r_tc_device.hpp
 *
 *  Created on: 2026年3月24日
 *      Author: r2h
 */

#ifndef RDEVICES_ANALOG_TC_R_TC_DEVICE_HPP_
#define RDEVICES_ANALOG_TC_R_TC_DEVICE_HPP_

#include "../../buf/r_buffer_device.hpp"
#include "../r_analog_device_def.hpp"
#include "r_tc_device_address.hpp"
#include "r_tc_device_def.hpp"

namespace orb_devices
{

class r_tc_device: public r_buf_device
{
public:
	static std::shared_ptr<r_tc_device> R60TCRT4(uint32_t base);
	static std::shared_ptr<r_tc_device> R60TCTRT2TT2(uint32_t base);

	r_tc_device(uint32_t base, uint32_t size, R_MODEL_T id, R_TC_DEV_TYPE_T type);
	virtual ~r_tc_device();

	static void	default_startup_parameters(R_TC_DEV_TYPE_T device_type, R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T output_cycle_unit,
											R_TC_DEV_CONTROL_MODE_T *device_control_mode, R_TC_CH_STARTUP_PARAM_T *channel_param) noexcept;
	void startup_device(R_TC_DEV_SAMPLE_CYCLE_T sample_cycle, R_TC_DEV_AUTOMATIC_SETTING_T automatic_setting, R_TC_DEV_FUNCTION_SWITCH_T  moving_average,
						R_TC_DEV_PID_CONTINUATION_FLAG_T pid_continuation_flag, R_TC_DEV_COLD_JUNCTION_T cold_junction_compensation,
						int16_t transistor_output_on_flag_delay, R_TC_DEV_MV_RESOLUTION_T mv_resolution);
	void set_startup_parameters(R_TC_DEV_CONTROL_MODE_T dev_mode, R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T output_cycle_unit, const R_TC_CH_STARTUP_PARAM_T *param);
	void get_startup_parameters(R_TC_DEV_CONTROL_MODE_T *dev_mode, R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T *output_cycle_unit, R_TC_CH_STARTUP_PARAM_T *param);
	void set_dev_operation_mode(R_TC_DEV_OPERATION_MODE_T mode);
	R_TC_DEV_OPERATION_MODE_T get_dev_operation_mode();
	R_TC_DEV_CONTROL_MODE_T get_dev_control_mode();
	R_TC_CH_CONTROL_MODE_T get_ch_control_mode(int32_t channel_index);

	void set_alert_value(int32_t channel_index, int32_t alert_index, int16_t value);//see settings range
	R_TC_CH_ALERT_DEFINITION_T read_ch_alert_def(int32_t channel_index);

	R_TC_DEV_X_STATUS_T read_dev_x_status();

	void set_ch_mv_mode(int32_t channel_index, R_TC_CH_MV_MODE_T mode);
	R_TC_CH_MV_MODE_T get_ch_mv_mode(int32_t channel_index);
	void write_ch_manual_mv(int32_t channel_index, int16_t value);

	void clear_dev_error(uint32_t timeout);
	void read_dev_alarm_history(R_TC_DEV_ALARM_HISTORY_DETAIL_T* alarms, uint16_t &lastest_alarm_idx, int32_t slot_size);
	uint16_t read_dev_alarm_info();
	void read_dev_error_history(R_TC_DEV_ERROR_HISTORY_DETAIL_T* errors, uint16_t &lastest_error_idx, int32_t slot_size);
	std::tuple<uint16_t, uint16_t> read_dev_error_info();

	void backup_dev_settings(uint32_t timeout);

	void get_ch_storage_pid_constants(int32_t channel_index, uint32_t timeout, uint16_t& pb, uint16_t& pbc, uint16_t& it, uint16_t& dt, uint16_t& loop_judgment_time);
	void set_ch_pid_constants(int32_t channel_index, uint16_t pb, uint16_t pbc, uint16_t it, uint16_t dt, uint16_t loop_judgment_time);
	void get_ch_pid_constants(int32_t channel_index, uint16_t& pb, uint16_t& pbc, uint16_t& it, uint16_t& dt, uint16_t& loop_judgment_time);

	int16_t get_ch_storage_ff_value(int32_t channel_index, uint32_t timeout);
	int16_t get_ch_ff_value(int32_t channel_index);
	void set_ch_ff_value(int32_t channel_index, int16_t value);

	void enable_ch_auto_tuning(int32_t channel_index);
	void enable_ch_auto_tuning(int32_t channel_index, R_TC_CH_AT_MODE_SELECTION_T mode, int16_t bias, uint16_t error_judgment_time);
	void disable_ch_auto_tuning(int32_t channel_index);
	R_TC_CH_AUTO_TUNING_STATUS_T read_ch_auto_tuning_status(int32_t channel_index);

	R_TC_CH_SELF_TUNING_FLAG_T read_ch_self_tuning_status(int32_t channel_index);
	std::tuple<R_TC_CH_SIMULTANEOUS_RISE_PARAM_FLAG_T, R_TC_CH_SIMULTANEOUS_RISE_STATUS_T> read_ch_simultaneous_rise_status(int32_t channel_index);
	std::tuple<int16_t, int16_t> get_ch_simultaneous_rise_param(int32_t channel_index);
	void set_ch_simultaneous_rise_param(int32_t channel_index, int16_t gradient,int16_t deadtime);

	uint16_t read_dev_tc_conversion_completed_flag();
	int16_t	read_dev_cold_junction_temperature();
	void read_ch_temperature(int32_t channel_index, R_TC_CH_DECIMAL_POINT_POSITION_T& decimal_point, int16_t& value, R_TC_CH_ALERT_DEFINITION_T* alert);
	int16_t	read_ch_scaled_temperature(int32_t channel_index);

	void read_ch_mv(int32_t channel_index, int16_t* mvh, int16_t* mvc, int16_t* mvh_analog,int16_t* mvc_analog);
	void write_ch_sv(int32_t channel_index, int16_t sv);
	int16_t	read_ch_sv(int32_t channel_index);
	void write_ch_analog_pv(int32_t channel_index, int16_t analog_pv);

	void read_ch_ff_control_status(int32_t channel_index, uint16_t* control_ready, uint16_t* forced_start_ready, R_TC_CH_FF_CONTROL_FORCED_START_STATUS_T* forced_start_status, R_TC_CH_FF_VALUE_TUNING_FLAG_T* tuning);
	void write_ch_ff_control_forced_start_signal(int32_t channel_index, R_TC_CH_FF_CONTROL_FORCED_START_SIGNAL_T signal);

	void set_ch_ff_value_tuning_selection(int32_t channel_index, R_TC_CH_FF_TUNING_SELECTION_T selection);
	R_TC_CH_FF_TUNING_SELECTION_T get_ch_ff_value_tuning_selection(int32_t channel_index);

	R_TC_CH_INPUT_RANGE_T get_ch_input_range(int32_t channel_index);

	void read_ch_basic_info(int32_t channel_index, R_TC_CH_DECIMAL_POINT_POSITION_T* decimal_point, R_TC_CH_ALERT_DEFINITION_T* alert, int16_t* pv,
			int16_t* mvh, int16_t* sv, int16_t* mvh_analog,int16_t* mvc, int16_t* mvc_analog, R_TC_CH_SELF_TUNING_FLAG_T* flag, int16_t* scaled_pv);

	R_TC_DEV_TYPE_T device_type() const noexcept{
		return __device_type;
	}

	virtual	bool ready_flag() override;

private:
	void __check_channel_index(int32_t channel_index) const;
	void __check_alert_index(int32_t alert_index) const;
	void __check_channel_control_basic_parameter(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info, R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T cycle_unit) const;
	void __check_channel_limiter_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info, R_TC_CH_CONTROL_MODE_T mode) const;
	void __check_channel_rise_completion_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_sv_adjustment_dead_band(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_pv_primary_delay(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_sensor_correction_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_alert_value(int32_t channel_index, int32_t idx, R_TC_CH_ALERT_MODE_T mode, int16_t value, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_alert_function_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_moving_averaging_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_heating_cooling_control_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info, R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T cycle_unit) const;
	void __check_channel_pv_scaling_function_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_pv_rate_alarm_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_pp_control_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_loop_disconnection_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_auto_tuning_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_ff_control_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_simultaneous_rise_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info, R_TC_DEV_CONTROL_MODE_T dev_mode, R_TC_CH_CONTROL_MODE_T ch_mode) const;
	void __check_channel_overshot_suppression_level(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;
	void __check_channel_peak_current_suppression_group(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const;

	static R_TC_CH_INPUT_INFO_T	__channel_input_info(R_TC_CH_INPUT_RANGE_T range);
	static R_TC_CH_CONTROL_MODE_T __channel_control_mode(R_TC_DEV_CONTROL_MODE_T device, int32_t channel_index);

	R_TC_DEV_TYPE_T								__device_type;
	R_TC_DEV_CONTROL_MODE_T						__device_control_mode;
	R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T		__device_control_output_cycle_unit;
	R_TC_CH_STARTUP_PARAM_T						__channel_parameters[R_TC_DEV_NUM_OF_CHANNEL];
	R_TC_CH_STARTUP_PARAM_T						__channel_parameters_in_use[R_TC_DEV_NUM_OF_CHANNEL];

	R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T		__device_control_output_cycle_unit_in_use;

	R_TC_DEV_CONTROL_MODE_T						__device_control_mode_in_use;
	R_TC_CH_CONTROL_MODE_T						__channel_control_mode_in_use[R_TC_DEV_NUM_OF_CHANNEL];

public:
	const static uint32_t R_TC_BUFC_CH_HOLD_CLEAR_SETTING[R_TC_DEV_NUM_OF_CHANNEL];//						(500)
	const static uint32_t R_TC_BUFC_CH_INPUT_RANGE[R_TC_DEV_NUM_OF_CHANNEL];//									(501)
	const static uint32_t R_TC_BUFS_CH_UNUSED_SETTING[R_TC_DEV_NUM_OF_CHANNEL];//							(502)
	const static uint32_t R_TC_BUFS_CH_STOP_MODE_SETTING[R_TC_DEV_NUM_OF_CHANNEL];//						(503)
	const static uint32_t R_TC_BUFS_CH_CONTROL_OUTPUT_PERIOD[R_TC_DEV_NUM_OF_CHANNEL];//					(504)
	const static uint32_t R_TC_BUFS_CH_CONTROL_RESPONSE_PARAM[R_TC_DEV_NUM_OF_CHANNEL];//					(505)
	const static uint32_t R_TC_BUFS_CH_TEMP_RISE_COMPLETION_RANGE[R_TC_DEV_NUM_OF_CHANNEL];//				(506)
	const static uint32_t R_TC_BUFS_CH_TEMP_RISE_COMPLETION_SOAK[R_TC_DEV_NUM_OF_CHANNEL];//				(507)
	const static uint32_t R_TC_BUFS_CH_MVH_UPPER_LIMITER[R_TC_DEV_NUM_OF_CHANNEL];//						(508)
	const static uint32_t R_TC_BUFS_CH_MV_LOWER_LIMITER[R_TC_DEV_NUM_OF_CHANNEL];//							(509)
	const static uint32_t R_TC_BUFS_CH_MV_VARIATION_AMOUNT_LIMITER[R_TC_DEV_NUM_OF_CHANNEL];//				(510)
	const static uint32_t R_TC_BUFS_CH_SV_UPPER_LIMITER[R_TC_DEV_NUM_OF_CHANNEL];//							(511)
	const static uint32_t R_TC_BUFS_CH_SV_LOWER_LIMITER[R_TC_DEV_NUM_OF_CHANNEL];//							(512)
	const static uint32_t R_TC_BUFS_CH_SV_RISE_RATE_LIMITER[R_TC_DEV_NUM_OF_CHANNEL];//						(513)
	const static uint32_t R_TC_BUFS_CH_SV_DROP_RATE_LIMITER[R_TC_DEV_NUM_OF_CHANNEL];//						(514)
	const static uint32_t R_TC_BUFS_CH_ACTION_MODE[R_TC_DEV_NUM_OF_CHANNEL];//								(515)
	const static uint32_t R_TC_BUFS_CH_SV_ADJUSTMENT_DEAD_BAND[R_TC_DEV_NUM_OF_CHANNEL];//					(516)
	const static uint32_t R_TC_BUFS_CH_MANUAL_RESET_AMOUNT[R_TC_DEV_NUM_OF_CHANNEL];//						(517)
	const static uint32_t R_TC_BUFS_CH_AUTO_MAN_MODE_SHIFT[R_TC_DEV_NUM_OF_CHANNEL];//						(518)
	const static uint32_t R_TC_BUFS_CH_MANUAL_MV_SETTING[R_TC_DEV_NUM_OF_CHANNEL];//						(519)
	const static uint32_t R_TC_BUFS_CH_TEMPERATURE_CONVERSION[R_TC_DEV_NUM_OF_CHANNEL];//					(520)
	const static uint32_t R_TC_BUFS_CH_MVC_UPPER_LIMITER[R_TC_DEV_NUM_OF_CHANNEL];//						(521)
	const static uint32_t R_TC_BUFS_CH_CONTROL_OUTPUT_PERIOD_C[R_TC_DEV_NUM_OF_CHANNEL];//					(522)
	const static uint32_t R_TC_BUFS_CH_COOLING_METHOD[R_TC_DEV_NUM_OF_CHANNEL];//							(523)
	const static uint32_t R_TC_BUFS_CH_HEATING_COOLING_OVERLAP_DEAD_BAND[R_TC_DEV_NUM_OF_CHANNEL];//		(524)
	const static uint32_t R_TC_BUFS_CH_DERIVATIVE_ACTION[R_TC_DEV_NUM_OF_CHANNEL];//						(525)
	const static uint32_t R_TC_BUFS_CH_SV_VARIATION_RATE_LIMITER_UNIT_TIME[R_TC_DEV_NUM_OF_CHANNEL];//		(526)
	const static uint32_t R_TC_BUFS_CH_PP_CTL_OUTPUT_NEUTRAL_BAND[R_TC_DEV_NUM_OF_CHANNEL];//				(527)
	const static uint32_t R_TC_BUFS_CH_PP_CTL_MOTOR_TIME[R_TC_DEV_NUM_OF_CHANNEL];//						(528)
	const static uint32_t R_TC_BUFS_CH_PP_CTL_INTEGRATION_OUTPUT_LIMIT[R_TC_DEV_NUM_OF_CHANNEL];//			(529)
	const static uint32_t R_TC_BUFS_CH_PP_CTL_VALVE_OPERATION_AT_STOP[R_TC_DEV_NUM_OF_CHANNEL];//			(530)
	const static uint32_t R_TC_BUFS_CH_PV_ALERT_DEAD_BAND[R_TC_DEV_NUM_OF_CHANNEL];//						(531)
	const static uint32_t R_TC_BUFS_CH_ALERT_DELAY[R_TC_DEV_NUM_OF_CHANNEL];//								(532)
	const static uint32_t R_TC_BUFS_CH_ALERT0_MODE[R_TC_DEV_NUM_OF_CHANNEL];//								(533)
	const static uint32_t R_TC_BUFS_CH_ALERT1_MODE[R_TC_DEV_NUM_OF_CHANNEL];//								(534)
	const static uint32_t R_TC_BUFS_CH_ALERT2_MODE[R_TC_DEV_NUM_OF_CHANNEL];//								(535)
	const static uint32_t R_TC_BUFS_CH_ALERT3_MODE[R_TC_DEV_NUM_OF_CHANNEL];//								(536)
	const static uint32_t R_TC_BUFS_CH_LOOP_DISCONNECTION_JUDGMEMT_TIME[R_TC_DEV_NUM_OF_CHANNEL];//			(537)
	const static uint32_t R_TC_BUFS_CH_LOOP_DISCONNECTION_DEAD_BAND[R_TC_DEV_NUM_OF_CHANNEL];//				(538)
	const static uint32_t R_TC_BUFS_CH_PV_RATE_ALARM_SWITCH[R_TC_DEV_NUM_OF_CHANNEL];//						(539)
	const static uint32_t R_TC_BUFS_CH_PV_RATE_ALARM_CYCLE[R_TC_DEV_NUM_OF_CHANNEL];//						(540)
	const static uint32_t R_TC_BUFS_CH_PV_RATE_ALARM_UPPER[R_TC_DEV_NUM_OF_CHANNEL];//						(541)
	const static uint32_t R_TC_BUFS_CH_PV_RATE_ALARM_LOWER[R_TC_DEV_NUM_OF_CHANNEL];//						(542)
	const static uint32_t R_TC_BUFS_CH_AT_MODE_SELECTION[R_TC_DEV_NUM_OF_CHANNEL];//						(543)
	const static uint32_t R_TC_BUFS_CH_AT_ERROR_JUDGMEMT_TIME[R_TC_DEV_NUM_OF_CHANNEL];//					(544)
	const static uint32_t R_TC_BUFS_CH_AT_LOOP_DISCONNECTION_DETECTION[R_TC_DEV_NUM_OF_CHANNEL];//			(545)
	const static uint32_t R_TC_BUFS_CH_AT_BIAS[R_TC_DEV_NUM_OF_CHANNEL];//									(546)
	const static uint32_t R_TC_BUFS_CH_AT_AUTOMATIC_BACKUP[R_TC_DEV_NUM_OF_CHANNEL];//						(547)
	const static uint32_t R_TC_BUFS_CH_SELF_TUNING_MODE[R_TC_DEV_NUM_OF_CHANNEL];//							(548)
	const static uint32_t R_TC_BUFS_CH_PV_SCALING_FUNCTION_SWITCH[R_TC_DEV_NUM_OF_CHANNEL];//				(549)
	const static uint32_t R_TC_BUFS_CH_PV_SCALING_UPPER_LIMIT[R_TC_DEV_NUM_OF_CHANNEL];//					(550)
	const static uint32_t R_TC_BUFS_CH_PV_SCALING_LOWER_LIMIT[R_TC_DEV_NUM_OF_CHANNEL];//					(551)
	const static uint32_t R_TC_BUFS_CH_PEAK_CURRENT_SUPPRESSION_GROUP[R_TC_DEV_NUM_OF_CHANNEL];//			(552)
	const static uint32_t R_TC_BUFS_CH_SIMULTANEOUS_RISE_GROUP[R_TC_DEV_NUM_OF_CHANNEL];//					(553)
	const static uint32_t R_TC_BUFS_CH_SIMULTANEOUS_RISE_GRADIENT[R_TC_DEV_NUM_OF_CHANNEL];//				(554)
	const static uint32_t R_TC_BUFS_CH_SIMULTANEOUS_RISE_DEAD_TIME[R_TC_DEV_NUM_OF_CHANNEL];//				(555)
	const static uint32_t R_TC_BUFS_CH_SIMULTANEOUS_RISE_AT_MODE[R_TC_DEV_NUM_OF_CHANNEL];//				(556)
	const static uint32_t R_TC_BUFS_CH_FF_CTL_DISTURBANCE_JUDGMENT[R_TC_DEV_NUM_OF_CHANNEL];//				(557)
	const static uint32_t R_TC_BUFS_CH_FF_CTL_SV_RETURN_ADJUSTMENT[R_TC_DEV_NUM_OF_CHANNEL];//				(558)
	const static uint32_t R_TC_BUFS_CH_FF_CTL_FORCED_START_SIGNAL[R_TC_DEV_NUM_OF_CHANNEL];//				(559)
	const static uint32_t R_TC_BUFS_CH_FF_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//									(560)
	const static uint32_t R_TC_BUFS_CH_FEED_FORWARD_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//						(560)
	const static uint32_t R_TC_BUFS_CH_FF_VALUE_TUNING_SELECTION[R_TC_DEV_NUM_OF_CHANNEL];//				(561)
	const static uint32_t R_TC_BUFS_CH_OVERSHOOT_SUPPRESSION_LEVEL[R_TC_DEV_NUM_OF_CHANNEL];//				(562)
	const static uint32_t R_TC_BUFS_CH_PV_PRIMARY_DELAY[R_TC_DEV_NUM_OF_CHANNEL];//							(563)
	const static uint32_t R_TC_BUFS_CH_SENSOR_CORRECTION_METHOD[R_TC_DEV_NUM_OF_CHANNEL];//					(564)
	const static uint32_t R_TC_BUFS_CH_SENSOR_CORRECTION_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//					(565)
	const static uint32_t R_TC_BUFS_CH_NUMBER_OF_MOVING_AVERAGING[R_TC_DEV_NUM_OF_CHANNEL];//				(572)
	const static uint32_t R_TC_BUFM_CH_DECIMAL_POINT_POSITION[R_TC_DEV_NUM_OF_CHANNEL];//					(400)
	const static uint32_t R_TC_BUFM_CH_ALERT_DEFINITION[R_TC_DEV_NUM_OF_CHANNEL];//							(401)
	const static uint32_t R_TC_BUFM_CH_TEMPERATURE_PROCESS_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//				(402)
	const static uint32_t R_TC_BUFM_CH_MANIPULATED_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//						(403)
	const static uint32_t R_TC_BUFM_CH_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//								(406)
	const static uint32_t R_TC_BUFM_CH_ANALOG_MANIPULATED_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//					(407)
	const static uint32_t R_TC_BUFM_CH_MANIPULATED_VALUE_C[R_TC_DEV_NUM_OF_CHANNEL];//						(408)
	const static uint32_t R_TC_BUFM_CH_ANALOG_MANIPULATED_VALUE_C[R_TC_DEV_NUM_OF_CHANNEL];//				(409)
	const static uint32_t R_TC_BUFM_CH_SELF_TUNING_FLAG[R_TC_DEV_NUM_OF_CHANNEL];//							(411)
	const static uint32_t R_TC_BUFM_CH_TEMPERATURE_PROCESS_SCALED_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//			(412)
	const static uint32_t R_TC_BUFM_CH_SIMULTANEOUS_RISE_PARAM_FLAG[R_TC_DEV_NUM_OF_CHANNEL];//				(413)
	const static uint32_t R_TC_BUFM_CH_SIMULTANEOUS_RISE_STATUS[R_TC_DEV_NUM_OF_CHANNEL];//					(414)
	const static uint32_t R_TC_BUFM_CH_FF_CTL_FORCED_START_STATUS[R_TC_DEV_NUM_OF_CHANNEL];//				(415)
	const static uint32_t R_TC_BUFM_CH_FF_VALUE_TUNING_FLAG[R_TC_DEV_NUM_OF_CHANNEL];//						(416)
	const static uint32_t R_TC_BUFM_CH_FF_CTL_READY_FLAG[R_TC_DEV_NUM_OF_CHANNEL];//						(417)
	const static uint32_t R_TC_BUFM_CH_FF_CTL_FORCED_START_READY_FLAG[R_TC_DEV_NUM_OF_CHANNEL];//			(418)
	const static uint32_t R_TC_BUFC_CH_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//								(430)
	const static uint32_t R_TC_BUFC_CH_PROPORTIONAL_BAND[R_TC_DEV_NUM_OF_CHANNEL];//						(431)
	const static uint32_t R_TC_BUFC_CH_INTEGRAL_TIME[R_TC_DEV_NUM_OF_CHANNEL];//							(432)
	const static uint32_t R_TC_BUFC_CH_DERIVATIVE_TIME[R_TC_DEV_NUM_OF_CHANNEL];//							(433)
	const static uint32_t R_TC_BUFC_CH_ALERT0_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//							(434)
	const static uint32_t R_TC_BUFC_CH_ALERT1_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//							(435)
	const static uint32_t R_TC_BUFC_CH_ALERT2_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//							(436)
	const static uint32_t R_TC_BUFC_CH_ALERT3_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//							(437)
	const static uint32_t R_TC_BUFC_CH_ANALOG_PROCESS_VALUE[R_TC_DEV_NUM_OF_CHANNEL];//						(438)
	const static uint32_t R_TC_BUFC_CH_PROPORTIONAL_BAND_C[R_TC_DEV_NUM_OF_CHANNEL];//						(439)
	const static uint32_t R_TC_BUFC_CH_MEM_PID_CONSTANTS_READ_COMMAND[R_TC_DEV_NUM_OF_CHANNEL];//			(440)
	const static uint32_t R_TC_BUFC_CH_MEM_FF_VALUE_READ_COMMAND[R_TC_DEV_NUM_OF_CHANNEL];//				(441)
};



}
#endif /* RDEVICES_ANALOG_TC_R_TC_DEVICE_HPP_ */
