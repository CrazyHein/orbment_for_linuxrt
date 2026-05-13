/*
 * r_tc_device.cpp
 *
 *  Created on: 2026年3月24日
 *      Author: r2h
 */
#include <cstring>
#include <tools/tools.hpp>
#include <spdlog/fmt/fmt.h>
#include "r_tc_device.hpp"

namespace orb_devices
{
const uint32_t r_tc_device::R_TC_BUFC_CH_HOLD_CLEAR_SETTING[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_HOLD_CLEAR_SETTING, 200 + R_TC_BUFC_CH0_HOLD_CLEAR_SETTING, 400 + R_TC_BUFC_CH0_HOLD_CLEAR_SETTING, 600 + R_TC_BUFC_CH0_HOLD_CLEAR_SETTING
};
const uint32_t r_tc_device::R_TC_BUFC_CH_INPUT_RANGE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_INPUT_RANGE, 200 + R_TC_BUFC_CH0_INPUT_RANGE, 400 + R_TC_BUFC_CH0_INPUT_RANGE, 600 + R_TC_BUFC_CH0_INPUT_RANGE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_UNUSED_SETTING[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_UNUSED_SETTING, 200 + R_TC_BUFS_CH0_UNUSED_SETTING, 400 + R_TC_BUFS_CH0_UNUSED_SETTING, 600 + R_TC_BUFS_CH0_UNUSED_SETTING
};
const uint32_t r_tc_device::R_TC_BUFS_CH_STOP_MODE_SETTING[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_STOP_MODE_SETTING, 200 + R_TC_BUFS_CH0_STOP_MODE_SETTING, 400 + R_TC_BUFS_CH0_STOP_MODE_SETTING, 600 + R_TC_BUFS_CH0_STOP_MODE_SETTING
};
const uint32_t r_tc_device::R_TC_BUFS_CH_CONTROL_OUTPUT_PERIOD[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_CONTROL_OUTPUT_PERIOD, 200 + R_TC_BUFS_CH0_CONTROL_OUTPUT_PERIOD, 400 + R_TC_BUFS_CH0_CONTROL_OUTPUT_PERIOD, 600 + R_TC_BUFS_CH0_CONTROL_OUTPUT_PERIOD
};
const uint32_t r_tc_device::R_TC_BUFS_CH_CONTROL_RESPONSE_PARAM[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_CONTROL_RESPONSE_PARAM, 200 + R_TC_BUFC_CH0_INPUT_RANGE, 400 + R_TC_BUFC_CH0_INPUT_RANGE, 600 + R_TC_BUFC_CH0_INPUT_RANGE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_TEMP_RISE_COMPLETION_RANGE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_TEMP_RISE_COMPLETION_RANGE, 200 + R_TC_BUFC_CH0_INPUT_RANGE, 400 + R_TC_BUFC_CH0_INPUT_RANGE, 600 + R_TC_BUFC_CH0_INPUT_RANGE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_TEMP_RISE_COMPLETION_SOAK[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_TEMP_RISE_COMPLETION_SOAK, 200 + R_TC_BUFC_CH0_INPUT_RANGE, 400 + R_TC_BUFC_CH0_INPUT_RANGE, 600 + R_TC_BUFC_CH0_INPUT_RANGE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_MVH_UPPER_LIMITER[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_MVH_UPPER_LIMITER, 200 + R_TC_BUFC_CH0_INPUT_RANGE, 400 + R_TC_BUFC_CH0_INPUT_RANGE, 600 + R_TC_BUFC_CH0_INPUT_RANGE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_MV_LOWER_LIMITER[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_MV_LOWER_LIMITER, 200 + R_TC_BUFS_CH0_MV_LOWER_LIMITER, 400 + R_TC_BUFS_CH0_MV_LOWER_LIMITER, 600 + R_TC_BUFS_CH0_MV_LOWER_LIMITER
};
const uint32_t r_tc_device::R_TC_BUFS_CH_MV_VARIATION_AMOUNT_LIMITER[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_MV_VARIATION_AMOUNT_LIMITER, 200 + R_TC_BUFS_CH0_MV_VARIATION_AMOUNT_LIMITER, 400 + R_TC_BUFS_CH0_MV_VARIATION_AMOUNT_LIMITER, 600 + R_TC_BUFS_CH0_MV_VARIATION_AMOUNT_LIMITER
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SV_UPPER_LIMITER[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SV_UPPER_LIMITER, 200 + R_TC_BUFS_CH0_SV_UPPER_LIMITER, 400 + R_TC_BUFS_CH0_SV_UPPER_LIMITER, 600 + R_TC_BUFS_CH0_SV_UPPER_LIMITER
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SV_LOWER_LIMITER[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SV_LOWER_LIMITER, 200 + R_TC_BUFS_CH0_SV_LOWER_LIMITER, 400 + R_TC_BUFS_CH0_SV_LOWER_LIMITER, 600 + R_TC_BUFS_CH0_SV_LOWER_LIMITER
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SV_RISE_RATE_LIMITER[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SV_RISE_RATE_LIMITER, 200 + R_TC_BUFS_CH0_SV_RISE_RATE_LIMITER, 400 + R_TC_BUFS_CH0_SV_RISE_RATE_LIMITER, 600 + R_TC_BUFS_CH0_SV_RISE_RATE_LIMITER
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SV_DROP_RATE_LIMITER[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SV_DROP_RATE_LIMITER, 200 + R_TC_BUFS_CH0_SV_DROP_RATE_LIMITER, 400 + R_TC_BUFS_CH0_SV_DROP_RATE_LIMITER, 600 + R_TC_BUFS_CH0_SV_DROP_RATE_LIMITER
};
const uint32_t r_tc_device::R_TC_BUFS_CH_ACTION_MODE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_ACTION_MODE, 200 + R_TC_BUFS_CH0_ACTION_MODE, 400 + R_TC_BUFS_CH0_ACTION_MODE, 600 + R_TC_BUFS_CH0_ACTION_MODE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SV_ADJUSTMENT_DEAD_BAND[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SV_ADJUSTMENT_DEAD_BAND, 200 + R_TC_BUFS_CH0_SV_ADJUSTMENT_DEAD_BAND, 400 + R_TC_BUFS_CH0_SV_ADJUSTMENT_DEAD_BAND, 600 + R_TC_BUFS_CH0_SV_ADJUSTMENT_DEAD_BAND
};
const uint32_t r_tc_device::R_TC_BUFS_CH_MANUAL_RESET_AMOUNT[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_MANUAL_RESET_AMOUNT, 200 + R_TC_BUFS_CH0_MANUAL_RESET_AMOUNT, 400 + R_TC_BUFS_CH0_MANUAL_RESET_AMOUNT, 600 + R_TC_BUFS_CH0_MANUAL_RESET_AMOUNT
};
const uint32_t r_tc_device::R_TC_BUFS_CH_AUTO_MAN_MODE_SHIFT[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_AUTO_MAN_MODE_SHIFT, 200 + R_TC_BUFS_CH0_AUTO_MAN_MODE_SHIFT, 400 + R_TC_BUFS_CH0_AUTO_MAN_MODE_SHIFT, 600 + R_TC_BUFS_CH0_AUTO_MAN_MODE_SHIFT
};
const uint32_t r_tc_device::R_TC_BUFS_CH_MANUAL_MV_SETTING[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_MANUAL_MV_SETTING, 200 + R_TC_BUFS_CH0_MANUAL_MV_SETTING, 400 + R_TC_BUFS_CH0_MANUAL_MV_SETTING, 600 + R_TC_BUFS_CH0_MANUAL_MV_SETTING
};
const uint32_t r_tc_device::R_TC_BUFS_CH_TEMPERATURE_CONVERSION[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_TEMPERATURE_CONVERSION, 200 + R_TC_BUFS_CH0_TEMPERATURE_CONVERSION, 400 + R_TC_BUFS_CH0_TEMPERATURE_CONVERSION, 600 + R_TC_BUFS_CH0_TEMPERATURE_CONVERSION
};
const uint32_t r_tc_device::R_TC_BUFS_CH_MVC_UPPER_LIMITER[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_MVC_UPPER_LIMITER, 200 + R_TC_BUFS_CH0_MVC_UPPER_LIMITER, 400 + R_TC_BUFS_CH0_MVC_UPPER_LIMITER, 600 + R_TC_BUFS_CH0_MVC_UPPER_LIMITER
};
const uint32_t r_tc_device::R_TC_BUFS_CH_CONTROL_OUTPUT_PERIOD_C[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_CONTROL_OUTPUT_PERIOD_C, 200 + R_TC_BUFS_CH0_CONTROL_OUTPUT_PERIOD_C, 400 + R_TC_BUFS_CH0_CONTROL_OUTPUT_PERIOD_C, 600 + R_TC_BUFS_CH0_CONTROL_OUTPUT_PERIOD_C
};
const uint32_t r_tc_device::R_TC_BUFS_CH_COOLING_METHOD[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_COOLING_METHOD, 200 + R_TC_BUFS_CH0_COOLING_METHOD, 400 + R_TC_BUFS_CH0_COOLING_METHOD, 600 + R_TC_BUFS_CH0_COOLING_METHOD
};
const uint32_t r_tc_device::R_TC_BUFS_CH_HEATING_COOLING_OVERLAP_DEAD_BAND[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_HEATING_COOLING_OVERLAP_DEAD_BAND, 200 + R_TC_BUFS_CH0_HEATING_COOLING_OVERLAP_DEAD_BAND, 400 + R_TC_BUFS_CH0_HEATING_COOLING_OVERLAP_DEAD_BAND, 600 + R_TC_BUFS_CH0_HEATING_COOLING_OVERLAP_DEAD_BAND
};
const uint32_t r_tc_device::R_TC_BUFS_CH_DERIVATIVE_ACTION[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_DERIVATIVE_ACTION, 200 + R_TC_BUFS_CH0_DERIVATIVE_ACTION, 400 + R_TC_BUFS_CH0_DERIVATIVE_ACTION, 600 + R_TC_BUFS_CH0_DERIVATIVE_ACTION
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SV_VARIATION_RATE_LIMITER_UNIT_TIME[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SV_VARIATION_RATE_LIMITER_UNIT_TIME, 200 + R_TC_BUFS_CH0_SV_VARIATION_RATE_LIMITER_UNIT_TIME, 400 + R_TC_BUFS_CH0_SV_VARIATION_RATE_LIMITER_UNIT_TIME, 600 + R_TC_BUFS_CH0_SV_VARIATION_RATE_LIMITER_UNIT_TIME
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PP_CTL_OUTPUT_NEUTRAL_BAND[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PP_CTL_OUTPUT_NEUTRAL_BAND, 200 + R_TC_BUFS_CH0_PP_CTL_OUTPUT_NEUTRAL_BAND, 400 + R_TC_BUFS_CH0_PP_CTL_OUTPUT_NEUTRAL_BAND, 600 + R_TC_BUFS_CH0_PP_CTL_OUTPUT_NEUTRAL_BAND
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PP_CTL_MOTOR_TIME[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PP_CTL_MOTOR_TIME, 200 + R_TC_BUFS_CH0_PP_CTL_MOTOR_TIME, 400 + R_TC_BUFS_CH0_PP_CTL_MOTOR_TIME, 600 + R_TC_BUFS_CH0_PP_CTL_MOTOR_TIME
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PP_CTL_INTEGRATION_OUTPUT_LIMIT[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PP_CTL_INTEGRATION_OUTPUT_LIMIT, 200 + R_TC_BUFS_CH0_PP_CTL_INTEGRATION_OUTPUT_LIMIT, 400 + R_TC_BUFS_CH0_PP_CTL_INTEGRATION_OUTPUT_LIMIT, 600 + R_TC_BUFS_CH0_PP_CTL_INTEGRATION_OUTPUT_LIMIT
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PP_CTL_VALVE_OPERATION_AT_STOP[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PP_CTL_VALVE_OPERATION_AT_STOP, 200 + R_TC_BUFS_CH0_PP_CTL_VALVE_OPERATION_AT_STOP, 400 + R_TC_BUFS_CH0_PP_CTL_VALVE_OPERATION_AT_STOP, 600 + R_TC_BUFS_CH0_PP_CTL_VALVE_OPERATION_AT_STOP
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PV_ALERT_DEAD_BAND[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PV_ALERT_DEAD_BAND, 200 + R_TC_BUFS_CH0_PV_ALERT_DEAD_BAND, 400 + R_TC_BUFS_CH0_PV_ALERT_DEAD_BAND, 600 + R_TC_BUFS_CH0_PV_ALERT_DEAD_BAND
};
const uint32_t r_tc_device::R_TC_BUFS_CH_ALERT_DELAY[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_ALERT_DELAY, 200 + R_TC_BUFS_CH0_ALERT_DELAY, 400 + R_TC_BUFS_CH0_ALERT_DELAY, 600 + R_TC_BUFS_CH0_ALERT_DELAY
};
const uint32_t r_tc_device::R_TC_BUFS_CH_ALERT0_MODE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_ALERT0_MODE, 200 + R_TC_BUFS_CH0_ALERT0_MODE, 400 + R_TC_BUFS_CH0_ALERT0_MODE, 600 + R_TC_BUFS_CH0_ALERT0_MODE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_ALERT1_MODE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_ALERT1_MODE, 200 + R_TC_BUFS_CH0_ALERT1_MODE, 400 + R_TC_BUFS_CH0_ALERT1_MODE, 600 + R_TC_BUFS_CH0_ALERT1_MODE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_ALERT2_MODE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_ALERT2_MODE, 200 + R_TC_BUFS_CH0_ALERT2_MODE, 400 + R_TC_BUFS_CH0_ALERT2_MODE, 600 + R_TC_BUFS_CH0_ALERT2_MODE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_ALERT3_MODE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_ALERT3_MODE, 200 + R_TC_BUFS_CH0_ALERT3_MODE, 400 + R_TC_BUFS_CH0_ALERT3_MODE, 600 + R_TC_BUFS_CH0_ALERT3_MODE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_LOOP_DISCONNECTION_JUDGMEMT_TIME[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_LOOP_DISCONNECTION_JUDGMEMT_TIME, 200 + R_TC_BUFS_CH0_LOOP_DISCONNECTION_JUDGMEMT_TIME, 400 + R_TC_BUFS_CH0_LOOP_DISCONNECTION_JUDGMEMT_TIME, 600 + R_TC_BUFS_CH0_LOOP_DISCONNECTION_JUDGMEMT_TIME
};
const uint32_t r_tc_device::R_TC_BUFS_CH_LOOP_DISCONNECTION_DEAD_BAND[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_LOOP_DISCONNECTION_DEAD_BAND, 200 + R_TC_BUFS_CH0_LOOP_DISCONNECTION_DEAD_BAND, 400 + R_TC_BUFS_CH0_LOOP_DISCONNECTION_DEAD_BAND, 600 + R_TC_BUFS_CH0_LOOP_DISCONNECTION_DEAD_BAND
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PV_RATE_ALARM_SWITCH[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PV_RATE_ALARM_SWITCH, 200 + R_TC_BUFS_CH0_PV_RATE_ALARM_SWITCH, 400 + R_TC_BUFS_CH0_PV_RATE_ALARM_SWITCH, 600 + R_TC_BUFS_CH0_PV_RATE_ALARM_SWITCH
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PV_RATE_ALARM_CYCLE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PV_RATE_ALARM_CYCLE, 200 + R_TC_BUFS_CH0_PV_RATE_ALARM_CYCLE, 400 + R_TC_BUFS_CH0_PV_RATE_ALARM_CYCLE, 600 + R_TC_BUFS_CH0_PV_RATE_ALARM_CYCLE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PV_RATE_ALARM_UPPER[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PV_RATE_ALARM_UPPER, 200 + R_TC_BUFS_CH0_PV_RATE_ALARM_UPPER, 400 + R_TC_BUFS_CH0_PV_RATE_ALARM_UPPER, 600 + R_TC_BUFS_CH0_PV_RATE_ALARM_UPPER
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PV_RATE_ALARM_LOWER[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PV_RATE_ALARM_LOWER, 200 + R_TC_BUFS_CH0_PV_RATE_ALARM_LOWER, 400 + R_TC_BUFS_CH0_PV_RATE_ALARM_LOWER, 600 + R_TC_BUFS_CH0_PV_RATE_ALARM_LOWER
};
const uint32_t r_tc_device::R_TC_BUFS_CH_AT_MODE_SELECTION[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_AT_MODE_SELECTION, 200 + R_TC_BUFS_CH0_AT_MODE_SELECTION, 400 + R_TC_BUFS_CH0_AT_MODE_SELECTION, 600 + R_TC_BUFS_CH0_AT_MODE_SELECTION
};
const uint32_t r_tc_device::R_TC_BUFS_CH_AT_ERROR_JUDGMEMT_TIME[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_AT_ERROR_JUDGMEMT_TIME, 200 + R_TC_BUFS_CH0_AT_ERROR_JUDGMEMT_TIME, 400 + R_TC_BUFS_CH0_AT_ERROR_JUDGMEMT_TIME, 600 + R_TC_BUFS_CH0_AT_ERROR_JUDGMEMT_TIME
};
const uint32_t r_tc_device::R_TC_BUFS_CH_AT_LOOP_DISCONNECTION_DETECTION[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_AT_LOOP_DISCONNECTION_DETECTION, 200 + R_TC_BUFS_CH0_AT_LOOP_DISCONNECTION_DETECTION, 400 + R_TC_BUFS_CH0_AT_LOOP_DISCONNECTION_DETECTION, 600 + R_TC_BUFS_CH0_AT_LOOP_DISCONNECTION_DETECTION
};
const uint32_t r_tc_device::R_TC_BUFS_CH_AT_BIAS[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_AT_BIAS, 200 + R_TC_BUFS_CH0_AT_BIAS, 400 + R_TC_BUFS_CH0_AT_BIAS, 600 + R_TC_BUFS_CH0_AT_BIAS
};
const uint32_t r_tc_device::R_TC_BUFS_CH_AT_AUTOMATIC_BACKUP[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_AT_AUTOMATIC_BACKUP, 200 + R_TC_BUFS_CH0_AT_AUTOMATIC_BACKUP, 400 + R_TC_BUFS_CH0_AT_AUTOMATIC_BACKUP, 600 + R_TC_BUFS_CH0_AT_AUTOMATIC_BACKUP
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SELF_TUNING_MODE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SELF_TUNING_MODE, 200 + R_TC_BUFS_CH0_SELF_TUNING_MODE, 400 + R_TC_BUFS_CH0_SELF_TUNING_MODE, 600 + R_TC_BUFS_CH0_SELF_TUNING_MODE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PV_SCALING_FUNCTION_SWITCH[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PV_SCALING_FUNCTION_SWITCH, 200 + R_TC_BUFS_CH0_PV_SCALING_FUNCTION_SWITCH, 400 + R_TC_BUFS_CH0_PV_SCALING_FUNCTION_SWITCH, 600 + R_TC_BUFS_CH0_PV_SCALING_FUNCTION_SWITCH
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PV_SCALING_UPPER_LIMIT[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PV_SCALING_UPPER_LIMIT, 200 + R_TC_BUFS_CH0_PV_SCALING_UPPER_LIMIT, 400 + R_TC_BUFS_CH0_PV_SCALING_UPPER_LIMIT, 600 + R_TC_BUFS_CH0_PV_SCALING_UPPER_LIMIT
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PV_SCALING_LOWER_LIMIT[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PV_SCALING_LOWER_LIMIT, 200 + R_TC_BUFS_CH0_PV_SCALING_LOWER_LIMIT, 400 + R_TC_BUFS_CH0_PV_SCALING_LOWER_LIMIT, 600 + R_TC_BUFS_CH0_PV_SCALING_LOWER_LIMIT
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PEAK_CURRENT_SUPPRESSION_GROUP[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PEAK_CURRENT_SUPPRESSION_GROUP, 200 + R_TC_BUFS_CH0_PEAK_CURRENT_SUPPRESSION_GROUP, 400 + R_TC_BUFS_CH0_PEAK_CURRENT_SUPPRESSION_GROUP, 600 + R_TC_BUFS_CH0_PEAK_CURRENT_SUPPRESSION_GROUP
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SIMULTANEOUS_RISE_GROUP[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SIMULTANEOUS_RISE_GROUP, 200 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_GROUP, 400 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_GROUP, 600 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_GROUP
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SIMULTANEOUS_RISE_GRADIENT[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SIMULTANEOUS_RISE_GRADIENT, 200 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_GRADIENT, 400 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_GRADIENT, 600 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_GRADIENT
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SIMULTANEOUS_RISE_DEAD_TIME[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SIMULTANEOUS_RISE_DEAD_TIME, 200 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_DEAD_TIME, 400 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_DEAD_TIME, 600 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_DEAD_TIME
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SIMULTANEOUS_RISE_AT_MODE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SIMULTANEOUS_RISE_AT_MODE, 200 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_AT_MODE, 400 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_AT_MODE, 600 + R_TC_BUFS_CH0_SIMULTANEOUS_RISE_AT_MODE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_FF_CTL_DISTURBANCE_JUDGMENT[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_FF_CTL_DISTURBANCE_JUDGMENT, 200 + R_TC_BUFS_CH0_FF_CTL_DISTURBANCE_JUDGMENT, 400 + R_TC_BUFS_CH0_FF_CTL_DISTURBANCE_JUDGMENT, 600 + R_TC_BUFS_CH0_FF_CTL_DISTURBANCE_JUDGMENT
};
const uint32_t r_tc_device::R_TC_BUFS_CH_FF_CTL_SV_RETURN_ADJUSTMENT[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_FF_CTL_SV_RETURN_ADJUSTMENT, 200 + R_TC_BUFS_CH0_FF_CTL_SV_RETURN_ADJUSTMENT, 400 + R_TC_BUFS_CH0_FF_CTL_SV_RETURN_ADJUSTMENT, 600 + R_TC_BUFS_CH0_FF_CTL_SV_RETURN_ADJUSTMENT
};
const uint32_t r_tc_device::R_TC_BUFS_CH_FF_CTL_FORCED_START_SIGNAL[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_FF_CTL_FORCED_START_SIGNAL, 200 + R_TC_BUFS_CH0_FF_CTL_FORCED_START_SIGNAL, 400 + R_TC_BUFS_CH0_FF_CTL_FORCED_START_SIGNAL, 600 + R_TC_BUFS_CH0_FF_CTL_FORCED_START_SIGNAL
};
const uint32_t r_tc_device::R_TC_BUFS_CH_FF_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_FF_VALUE, 200 + R_TC_BUFS_CH0_FF_VALUE, 400 + R_TC_BUFS_CH0_FF_VALUE, 600 + R_TC_BUFS_CH0_FF_VALUE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_FEED_FORWARD_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_FEED_FORWARD_VALUE, 200 + R_TC_BUFS_CH0_FEED_FORWARD_VALUE, 400 + R_TC_BUFS_CH0_FEED_FORWARD_VALUE, 600 + R_TC_BUFS_CH0_FEED_FORWARD_VALUE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_FF_VALUE_TUNING_SELECTION[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_FF_VALUE_TUNING_SELECTION, 200 + R_TC_BUFS_CH0_FF_VALUE_TUNING_SELECTION, 400 + R_TC_BUFS_CH0_FF_VALUE_TUNING_SELECTION, 600 + R_TC_BUFS_CH0_FF_VALUE_TUNING_SELECTION
};
const uint32_t r_tc_device::R_TC_BUFS_CH_OVERSHOOT_SUPPRESSION_LEVEL[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_OVERSHOOT_SUPPRESSION_LEVEL, 200 + R_TC_BUFS_CH0_OVERSHOOT_SUPPRESSION_LEVEL, 400 + R_TC_BUFS_CH0_OVERSHOOT_SUPPRESSION_LEVEL, 600 + R_TC_BUFS_CH0_OVERSHOOT_SUPPRESSION_LEVEL
};
const uint32_t r_tc_device::R_TC_BUFS_CH_PV_PRIMARY_DELAY[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_PV_PRIMARY_DELAY, 200 + R_TC_BUFS_CH0_PV_PRIMARY_DELAY, 400 + R_TC_BUFS_CH0_PV_PRIMARY_DELAY, 600 + R_TC_BUFS_CH0_PV_PRIMARY_DELAY
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SENSOR_CORRECTION_METHOD[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SENSOR_CORRECTION_METHOD, 200 + R_TC_BUFS_CH0_SENSOR_CORRECTION_METHOD, 400 + R_TC_BUFS_CH0_SENSOR_CORRECTION_METHOD, 600 + R_TC_BUFS_CH0_SENSOR_CORRECTION_METHOD
};
const uint32_t r_tc_device::R_TC_BUFS_CH_SENSOR_CORRECTION_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_SENSOR_CORRECTION_VALUE, 200 + R_TC_BUFS_CH0_SENSOR_CORRECTION_VALUE, 400 + R_TC_BUFS_CH0_SENSOR_CORRECTION_VALUE, 600 + R_TC_BUFS_CH0_SENSOR_CORRECTION_VALUE
};
const uint32_t r_tc_device::R_TC_BUFS_CH_NUMBER_OF_MOVING_AVERAGING[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFS_CH0_NUMBER_OF_MOVING_AVERAGING, 200 + R_TC_BUFS_CH0_NUMBER_OF_MOVING_AVERAGING, 400 + R_TC_BUFS_CH0_NUMBER_OF_MOVING_AVERAGING, 600 + R_TC_BUFS_CH0_NUMBER_OF_MOVING_AVERAGING
};
const uint32_t r_tc_device::R_TC_BUFM_CH_DECIMAL_POINT_POSITION[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_DECIMAL_POINT_POSITION, 200 + R_TC_BUFM_CH0_DECIMAL_POINT_POSITION, 400 + R_TC_BUFM_CH0_DECIMAL_POINT_POSITION, 600 + R_TC_BUFM_CH0_DECIMAL_POINT_POSITION
};
const uint32_t r_tc_device::R_TC_BUFM_CH_ALERT_DEFINITION[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_ALERT_DEFINITION, 200 + R_TC_BUFM_CH0_ALERT_DEFINITION, 400 + R_TC_BUFM_CH0_ALERT_DEFINITION, 600 + R_TC_BUFM_CH0_ALERT_DEFINITION
};
const uint32_t r_tc_device::R_TC_BUFM_CH_TEMPERATURE_PROCESS_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_TEMPERATURE_PROCESS_VALUE, 200 + R_TC_BUFM_CH0_TEMPERATURE_PROCESS_VALUE, 400 + R_TC_BUFM_CH0_TEMPERATURE_PROCESS_VALUE, 600 + R_TC_BUFM_CH0_TEMPERATURE_PROCESS_VALUE
};
const uint32_t r_tc_device::R_TC_BUFM_CH_MANIPULATED_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_MANIPULATED_VALUE, 200 + R_TC_BUFM_CH0_MANIPULATED_VALUE, 400 + R_TC_BUFM_CH0_MANIPULATED_VALUE, 600 + R_TC_BUFM_CH0_MANIPULATED_VALUE
};
const uint32_t r_tc_device::R_TC_BUFM_CH_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_SET_VALUE, 200 + R_TC_BUFM_CH0_SET_VALUE, 400 + R_TC_BUFM_CH0_SET_VALUE, 600 + R_TC_BUFM_CH0_SET_VALUE
};
const uint32_t r_tc_device::R_TC_BUFM_CH_ANALOG_MANIPULATED_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_ANALOG_MANIPULATED_VALUE, 200 + R_TC_BUFM_CH0_ANALOG_MANIPULATED_VALUE, 400 + R_TC_BUFM_CH0_ANALOG_MANIPULATED_VALUE, 600 + R_TC_BUFM_CH0_ANALOG_MANIPULATED_VALUE
};
const uint32_t r_tc_device::R_TC_BUFM_CH_MANIPULATED_VALUE_C[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_MANIPULATED_VALUE_C, 200 + R_TC_BUFM_CH0_MANIPULATED_VALUE_C, 400 + R_TC_BUFM_CH0_MANIPULATED_VALUE_C, 600 + R_TC_BUFM_CH0_MANIPULATED_VALUE_C
};
const uint32_t r_tc_device::R_TC_BUFM_CH_ANALOG_MANIPULATED_VALUE_C[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_ANALOG_MANIPULATED_VALUE_C, 200 + R_TC_BUFM_CH0_ANALOG_MANIPULATED_VALUE_C, 400 + R_TC_BUFM_CH0_ANALOG_MANIPULATED_VALUE_C, 600 + R_TC_BUFM_CH0_ANALOG_MANIPULATED_VALUE_C
};
const uint32_t r_tc_device::R_TC_BUFM_CH_SELF_TUNING_FLAG[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_SELF_TUNING_FLAG, 200 + R_TC_BUFM_CH0_SELF_TUNING_FLAG, 400 + R_TC_BUFM_CH0_SELF_TUNING_FLAG, 600 + R_TC_BUFM_CH0_SELF_TUNING_FLAG
};
const uint32_t r_tc_device::R_TC_BUFM_CH_TEMPERATURE_PROCESS_SCALED_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_TEMPERATURE_PROCESS_SCALED_VALUE, 200 + R_TC_BUFM_CH0_TEMPERATURE_PROCESS_SCALED_VALUE, 400 + R_TC_BUFM_CH0_TEMPERATURE_PROCESS_SCALED_VALUE, 600 + R_TC_BUFM_CH0_TEMPERATURE_PROCESS_SCALED_VALUE
};
const uint32_t r_tc_device::R_TC_BUFM_CH_SIMULTANEOUS_RISE_PARAM_FLAG[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_SIMULTANEOUS_RISE_PARAM_FLAG, 200 + R_TC_BUFM_CH0_SIMULTANEOUS_RISE_PARAM_FLAG, 400 + R_TC_BUFM_CH0_SIMULTANEOUS_RISE_PARAM_FLAG, 600 + R_TC_BUFM_CH0_SIMULTANEOUS_RISE_PARAM_FLAG
};
const uint32_t r_tc_device::R_TC_BUFM_CH_SIMULTANEOUS_RISE_STATUS[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_SIMULTANEOUS_RISE_STATUS, 200 + R_TC_BUFM_CH0_SIMULTANEOUS_RISE_STATUS, 400 + R_TC_BUFM_CH0_SIMULTANEOUS_RISE_STATUS, 600 + R_TC_BUFM_CH0_SIMULTANEOUS_RISE_STATUS
};
const uint32_t r_tc_device::R_TC_BUFM_CH_FF_CTL_FORCED_START_STATUS[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_FF_CTL_FORCED_START_STATUS, 200 + R_TC_BUFM_CH0_FF_CTL_FORCED_START_STATUS, 400 + R_TC_BUFM_CH0_FF_CTL_FORCED_START_STATUS, 600 + R_TC_BUFM_CH0_FF_CTL_FORCED_START_STATUS
};
const uint32_t r_tc_device::R_TC_BUFM_CH_FF_VALUE_TUNING_FLAG[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_FF_VALUE_TUNING_FLAG, 200 + R_TC_BUFM_CH0_FF_VALUE_TUNING_FLAG, 400 + R_TC_BUFM_CH0_FF_VALUE_TUNING_FLAG, 600 + R_TC_BUFM_CH0_FF_VALUE_TUNING_FLAG
};
const uint32_t r_tc_device::R_TC_BUFM_CH_FF_CTL_READY_FLAG[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_FF_CTL_READY_FLAG, 200 + R_TC_BUFM_CH0_FF_CTL_READY_FLAG, 400 + R_TC_BUFM_CH0_FF_CTL_READY_FLAG, 600 + R_TC_BUFM_CH0_FF_CTL_READY_FLAG
};
const uint32_t r_tc_device::R_TC_BUFM_CH_FF_CTL_FORCED_START_READY_FLAG[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFM_CH0_FF_CTL_FORCED_START_READY_FLAG, 200 + R_TC_BUFM_CH0_FF_CTL_FORCED_START_READY_FLAG, 400 + R_TC_BUFM_CH0_FF_CTL_FORCED_START_READY_FLAG, 600 + R_TC_BUFM_CH0_FF_CTL_FORCED_START_READY_FLAG
};
const uint32_t r_tc_device::R_TC_BUFC_CH_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_SET_VALUE, 200 + R_TC_BUFC_CH0_SET_VALUE, 400 + R_TC_BUFC_CH0_SET_VALUE, 600 + R_TC_BUFC_CH0_SET_VALUE
};
const uint32_t r_tc_device::R_TC_BUFC_CH_PROPORTIONAL_BAND[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_PROPORTIONAL_BAND, 200 + R_TC_BUFC_CH0_PROPORTIONAL_BAND, 400 + R_TC_BUFC_CH0_PROPORTIONAL_BAND, 600 + R_TC_BUFC_CH0_PROPORTIONAL_BAND
};
const uint32_t r_tc_device::R_TC_BUFC_CH_INTEGRAL_TIME[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_INTEGRAL_TIME, 200 + R_TC_BUFC_CH0_INTEGRAL_TIME, 400 + R_TC_BUFC_CH0_INTEGRAL_TIME, 600 + R_TC_BUFC_CH0_INTEGRAL_TIME
};
const uint32_t r_tc_device::R_TC_BUFC_CH_DERIVATIVE_TIME[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_DERIVATIVE_TIME, 200 + R_TC_BUFC_CH0_DERIVATIVE_TIME, 400 + R_TC_BUFC_CH0_DERIVATIVE_TIME, 600 + R_TC_BUFC_CH0_DERIVATIVE_TIME
};
const uint32_t r_tc_device::R_TC_BUFC_CH_ALERT0_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_ALERT0_SET_VALUE, 200 + R_TC_BUFC_CH0_ALERT0_SET_VALUE, 400 + R_TC_BUFC_CH0_ALERT0_SET_VALUE, 600 + R_TC_BUFC_CH0_ALERT0_SET_VALUE
};
const uint32_t r_tc_device::R_TC_BUFC_CH_ALERT1_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_ALERT1_SET_VALUE, 200 + R_TC_BUFC_CH0_ALERT1_SET_VALUE, 400 + R_TC_BUFC_CH0_ALERT1_SET_VALUE, 600 + R_TC_BUFC_CH0_ALERT1_SET_VALUE
};
const uint32_t r_tc_device::R_TC_BUFC_CH_ALERT2_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_ALERT2_SET_VALUE, 200 + R_TC_BUFC_CH0_ALERT2_SET_VALUE, 400 + R_TC_BUFC_CH0_ALERT2_SET_VALUE, 600 + R_TC_BUFC_CH0_ALERT2_SET_VALUE
};
const uint32_t r_tc_device::R_TC_BUFC_CH_ALERT3_SET_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_ALERT3_SET_VALUE, 200 + R_TC_BUFC_CH0_ALERT3_SET_VALUE, 400 + R_TC_BUFC_CH0_ALERT3_SET_VALUE, 600 + R_TC_BUFC_CH0_ALERT3_SET_VALUE
};
const uint32_t r_tc_device::R_TC_BUFC_CH_ANALOG_PROCESS_VALUE[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_ANALOG_PROCESS_VALUE, 200 + R_TC_BUFC_CH0_ANALOG_PROCESS_VALUE, 400 + R_TC_BUFC_CH0_ANALOG_PROCESS_VALUE, 600 + R_TC_BUFC_CH0_ANALOG_PROCESS_VALUE
};
const uint32_t r_tc_device::R_TC_BUFC_CH_PROPORTIONAL_BAND_C[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_PROPORTIONAL_BAND_C, 200 + R_TC_BUFC_CH0_PROPORTIONAL_BAND_C, 400 + R_TC_BUFC_CH0_PROPORTIONAL_BAND_C, 600 + R_TC_BUFC_CH0_PROPORTIONAL_BAND_C
};
const uint32_t r_tc_device::R_TC_BUFC_CH_MEM_PID_CONSTANTS_READ_COMMAND[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_MEM_PID_CONSTANTS_READ_COMMAND, 200 + R_TC_BUFC_CH0_MEM_PID_CONSTANTS_READ_COMMAND, 400 + R_TC_BUFC_CH0_MEM_PID_CONSTANTS_READ_COMMAND, 600 + R_TC_BUFC_CH0_MEM_PID_CONSTANTS_READ_COMMAND
};
const uint32_t r_tc_device::R_TC_BUFC_CH_MEM_FF_VALUE_READ_COMMAND[R_TC_DEV_NUM_OF_CHANNEL]{
	R_TC_BUFC_CH0_MEM_FF_VALUE_READ_COMMAND, 200 + R_TC_BUFC_CH0_MEM_FF_VALUE_READ_COMMAND, 400 + R_TC_BUFC_CH0_MEM_FF_VALUE_READ_COMMAND, 600 + R_TC_BUFC_CH0_MEM_FF_VALUE_READ_COMMAND
};



std::shared_ptr<r_tc_device> r_tc_device::R60TCRT4(uint32_t base)
{
	return std::make_shared<r_tc_device>(base, R_TC_DEV_BIT_SIZE, R_MODEL_T::R60TCRT4, R_TC_DEV_TYPE_T::RT4);
}

std::shared_ptr<r_tc_device> r_tc_device::R60TCTRT2TT2(uint32_t base)
{
	return std::make_shared<r_tc_device>(base, R_TC_DEV_BIT_SIZE, R_MODEL_T::R60TCTRT2TT2, R_TC_DEV_TYPE_T::RT2_TT2);
}

r_tc_device::r_tc_device(uint32_t base, uint32_t size, R_MODEL_T id, R_TC_DEV_TYPE_T type): r_buf_device(base, size, id)
{
	__device_type = type;
	__device_control_output_cycle_unit = R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T::IN_SEC;
	default_startup_parameters(type, __device_control_output_cycle_unit, &__device_control_mode, __channel_parameters);

	startup_device(	R_TC_DEV_SAMPLE_CYCLE_T::AT_500, R_TC_DEV_AUTOMATIC_SETTING_T::DISABLE, R_TC_DEV_FUNCTION_SWITCH_T::ENABLE,
					R_TC_DEV_PID_CONTINUATION_FLAG_T::STOP, R_TC_DEV_COLD_JUNCTION_T::STANDARD_COLD_JUNCTION_COMPENSATION, 0, R_TC_DEV_MV_RESOLUTION_T::_4000);
}

r_tc_device::~r_tc_device()
{

}

void r_tc_device::default_startup_parameters(R_TC_DEV_TYPE_T device_type, R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T output_cycle_unit, R_TC_DEV_CONTROL_MODE_T *device_control_mode, R_TC_CH_STARTUP_PARAM_T *channel_param) noexcept
{
	if(device_control_mode != nullptr)
		*device_control_mode = R_TC_DEV_CONTROL_MODE_T::STANDARD_CONTROL;

	if(channel_param != nullptr)
	{
		for(auto idx = 0; idx < R_TC_DEV_NUM_OF_CHANNEL; ++idx)
		{
			memset(channel_param + idx, 0, sizeof(R_TC_CH_STARTUP_PARAM_T));

			channel_param[idx].control_basic_param.hold = R_TC_CH_HOLD_CLEAR_FUNCTION_T::CLEAR_FLAG;
			switch(device_type)
			{
			case R_TC_DEV_TYPE_T::RT4:
			case R_TC_DEV_TYPE_T::RT4_BW:
				channel_param[idx].control_basic_param.range = R_TC_CH_INPUT_RANGE_T::PT100_N200_600_DC;
				break;
			case R_TC_DEV_TYPE_T::RT2_TT2:
			case R_TC_DEV_TYPE_T::RT2_TT2_BW:
				channel_param[idx].control_basic_param.range = R_TC_CH_INPUT_RANGE_T::K_TC_0_1300_C;
				break;
			default:
				channel_param[idx].control_basic_param.range = R_TC_CH_INPUT_RANGE_T::PT100_N200_600_DC;
			}
			channel_param[idx].control_basic_param.control_response_param = R_TC_CH_CONTROL_RESPONSE_T::SLOW;
			switch(output_cycle_unit)
			{
			case R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T::IN_100MSEC:
				channel_param[idx].control_basic_param.control_output_period = 300;
				break;
			case R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T::IN_SEC:
				channel_param[idx].control_basic_param.control_output_period = 30;
				break;
			default:
				channel_param[idx].control_basic_param.control_output_period = 30;
			}
			channel_param[idx].control_basic_param.stop_mode = R_TC_CH_STOP_MODE_T::MONITOR;

			channel_param[idx].mv_action_mode = R_TC_CH_ACTION_MODE_T::REVERSE;

			switch(device_type)
			{
			case R_TC_DEV_TYPE_T::RT4:
			case R_TC_DEV_TYPE_T::RT4_BW:
				channel_param[idx].limiter.sv_upper_limiter = 6000;
				channel_param[idx].limiter.sv_lower_limiter = -2000;
				break;
			case R_TC_DEV_TYPE_T::RT2_TT2:
			case R_TC_DEV_TYPE_T::RT2_TT2_BW:
				channel_param[idx].limiter.sv_upper_limiter = 1300;
				channel_param[idx].limiter.sv_lower_limiter = 0;
				break;
			default:
				channel_param[idx].limiter.sv_upper_limiter = 6000;
				channel_param[idx].limiter.sv_lower_limiter = -2000;
			}
			channel_param[idx].limiter.sv_rise_rate_limiter = 0;
			channel_param[idx].limiter.sv_drop_rate_limiter = 0;
			channel_param[idx].limiter.sv_variation_limiter_unit_time = 0;
			channel_param[idx].limiter.mvh_upper_limiter = 1000;
			channel_param[idx].limiter.mv_lower_limiter = 0;
			channel_param[idx].limiter.mv_variation_counter_limit = 0;

			channel_param[idx].rise_completion.range = 1;
			channel_param[idx].rise_completion.soak = 0;

			channel_param[idx].sv_adjustment_dead_band = 5;

			channel_param[idx].pv_primary_delay = 0;

			channel_param[idx].sensor_correction.method = R_TC_CH_SENSOR_CORRECTION_METHOD_T::ONE_POINT_CORRECTION;
			channel_param[idx].sensor_correction.value = 0;

			channel_param[idx].alert_function.dead_band = 5;
			channel_param[idx].alert_function.delay = 0;
			channel_param[idx].alert_function.alert0_mode = R_TC_CH_ALERT_MODE_T::NO_ALERT;
			channel_param[idx].alert_function.alert1_mode = R_TC_CH_ALERT_MODE_T::NO_ALERT;
			channel_param[idx].alert_function.alert2_mode = R_TC_CH_ALERT_MODE_T::NO_ALERT;
			channel_param[idx].alert_function.alert3_mode = R_TC_CH_ALERT_MODE_T::NO_ALERT;
			channel_param[idx].alert_function.alert0_value = 0;
			channel_param[idx].alert_function.alert1_value = 0;
			channel_param[idx].alert_function.alert2_value = 0;
			channel_param[idx].alert_function.alert3_value = 0;

			channel_param[idx].derivative_action = R_TC_CH_DERIVATIVE_ACTION_T::MEASURED_VALUE;

			channel_param[idx].number_of_moving_averaging = 2;

			channel_param[idx].heating_cooling_control.mvc_upper_limiter = 1000;
			switch(output_cycle_unit)
			{
			case R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T::IN_100MSEC:
				channel_param[idx].heating_cooling_control.control_cool_output_period = 300;
				break;
			case R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T::IN_SEC:
				channel_param[idx].heating_cooling_control.control_cool_output_period = 30;
				break;
			default:
				channel_param[idx].heating_cooling_control.control_cool_output_period = 30;
			}
			channel_param[idx].heating_cooling_control.cooling_method = R_TC_CH_COOLING_METHOD_T::AIR;
			channel_param[idx].heating_cooling_control.temperature_conversion = R_TC_CH_TEMPERATURE_CONVERSION_T::NOT_USED;

			channel_param[idx].pv_scaling_function.enable = R_TC_CH_PV_SCALING_FUNCTION_SWITCH_T::DISABLE;
			channel_param[idx].pv_scaling_function.lower_limit = 0;
			channel_param[idx].pv_scaling_function.upper_limit = 0;

			channel_param[idx].selftuning_mode = R_TC_CH_SELF_TUNING_MODE_T::DO_NOT_RUN;

			channel_param[idx].pv_rate_alarm.enable = R_TC_CH_FUNCTION_SWITCH_T::DISABLE;
			channel_param[idx].pv_rate_alarm.cycle = 1;
			channel_param[idx].pv_rate_alarm.lower_limit = 0;
			channel_param[idx].pv_rate_alarm.upper_limit = 0;

			channel_param[idx].pp_control.neutral_band = 20;
			channel_param[idx].pp_control.motor_time = 10;
			channel_param[idx].pp_control.integration_limit = 1500;
			channel_param[idx].pp_control.stop_operation = R_TC_CH_PP_CONTROL_STOP_OPERATION_T::CLOSE_OFF_OPEN_OFF;

			channel_param[idx].loop_disconnection_detection.judgement_time = 480;
			channel_param[idx].loop_disconnection_detection.sv_dead_band = 0;

			channel_param[idx].auto_tuning.mode = R_TC_CH_AT_MODE_SELECTION_T::STANADARD_MODE;
			channel_param[idx].auto_tuning.error_judgement_time = 120;
			channel_param[idx].auto_tuning.detection_loop_disconnection = R_TC_CH_AT_LOOP_DISCONNECTION_T::DISABLE;
			channel_param[idx].auto_tuning.bias = 0;
			channel_param[idx].auto_tuning.auto_backup = R_TC_CH_AT_AUTO_PID_BACKUP_T::DISABLE;

			channel_param[idx].ff_control.disturbance_judgment_position = 0;
			channel_param[idx].ff_control.sv_return_adjustment = 0;

			channel_param[idx].simultaneous_rise.group = 0;
			channel_param[idx].simultaneous_rise.at_mode = R_TC_CH_SIMULTANEOUS_RISE_AT_MODE_T::NORMAL_AUTO_TUNING;

			channel_param[idx].overshoot_suppression_level = 0;

			channel_param[idx].peak_current_suppression_group = 0;
		}
	}
}

void r_tc_device::startup_device(R_TC_DEV_SAMPLE_CYCLE_T sample_cycle, R_TC_DEV_AUTOMATIC_SETTING_T automatic_setting, R_TC_DEV_FUNCTION_SWITCH_T  moving_average,
					R_TC_DEV_PID_CONTINUATION_FLAG_T pid_continuation_flag, R_TC_DEV_COLD_JUNCTION_T cold_junction_compensation,
					int16_t transistor_output_on_flag_delay, R_TC_DEV_MV_RESOLUTION_T mv_resolution)
{
	_device_write_lock(0);
	try
	{
		uint16_t flag = 0;
		//set module to operation mode to setting mode
		R_TC_DEV_OPERATION_MODE_T op = get_dev_operation_mode();
		set_dev_operation_mode(R_TC_DEV_OPERATION_MODE_T::SETTING_MODE);

		//copy parameters
		if(transistor_output_on_flag_delay < 0) transistor_output_on_flag_delay = 0;
		else if(transistor_output_on_flag_delay > 50) transistor_output_on_flag_delay = 50;

		write_buffer(R_TC_BUFS_CONTROL_MODE, 1, (uint16_t*)&__device_control_mode);
		write_buffer(R_TC_BUFS_SAMPLE_CYCLE, 1, (uint16_t*)&sample_cycle);
		write_buffer(R_TC_BUFS_AUTO_SETTING_AT_RANGE_CHANGE, 1, (uint16_t*)&automatic_setting);
		write_buffer(R_TC_BUFS_CONTROL_OUTPUT_CYCLE_UNIT, 1, (uint16_t*)&__device_control_output_cycle_unit);
		write_buffer(R_TC_BUFS_MOVING_AVG_PROCESSING, 1, (uint16_t*)&moving_average);
		write_buffer(R_TC_BUFS_PID_CONTINUATION_FLAG, 1, (uint16_t*)&pid_continuation_flag);
		write_buffer(R_TC_BUFS_COLD_JUNCTION_COMPENSATION, 1, (uint16_t*)&cold_junction_compensation);
		write_buffer(R_TC_BUFS_TRANSISTOR_ON_DELAY_TIME, 1, (uint16_t*)&transistor_output_on_flag_delay);
		write_buffer(R_TC_BUFS_MV_RESOLUTION_FOR_AO_MODULE, 1, (uint16_t*)&mv_resolution);
		flag = 1;
		write_buffer(R_TC_BUFS_SV_VAR_LIMITER, 1, (uint16_t*)&flag);

		for(auto i = 0; i < R_TC_DEV_NUM_OF_CHANNEL; ++i)
		{
			write_buffer(R_TC_BUFC_CH_HOLD_CLEAR_SETTING[i], 1, (uint16_t*)&__channel_parameters[i].control_basic_param.hold);
			write_buffer(R_TC_BUFC_CH_INPUT_RANGE[i], 1, (uint16_t*)&__channel_parameters[i].control_basic_param.range);
			flag = 0;
			write_buffer(R_TC_BUFS_CH_UNUSED_SETTING[i], 1, (uint16_t*)&flag);
			write_buffer(R_TC_BUFS_CH_CONTROL_OUTPUT_PERIOD[i], 1, (uint16_t*)&__channel_parameters[i].control_basic_param.control_output_period);
			write_buffer(R_TC_BUFS_CH_CONTROL_RESPONSE_PARAM[i], 1, (uint16_t*)&__channel_parameters[i].control_basic_param.control_response_param);
			write_buffer(R_TC_BUFS_CH_STOP_MODE_SETTING[i], 1, (uint16_t*)&__channel_parameters[i].control_basic_param.stop_mode);

			write_buffer(R_TC_BUFS_CH_TEMP_RISE_COMPLETION_RANGE[i], 1, (uint16_t*)&__channel_parameters[i].rise_completion.range);
			write_buffer(R_TC_BUFS_CH_TEMP_RISE_COMPLETION_SOAK[i], 1, (uint16_t*)&__channel_parameters[i].rise_completion.soak);

			write_buffer(R_TC_BUFS_CH_MVH_UPPER_LIMITER[i], 1, (uint16_t*)&__channel_parameters[i].limiter.mvh_upper_limiter);
			write_buffer(R_TC_BUFS_CH_MV_LOWER_LIMITER[i], 1, (uint16_t*)&__channel_parameters[i].limiter.mv_lower_limiter);
			write_buffer(R_TC_BUFS_CH_MV_VARIATION_AMOUNT_LIMITER[i], 1, (uint16_t*)&__channel_parameters[i].limiter.mv_variation_counter_limit);
			write_buffer(R_TC_BUFS_CH_SV_UPPER_LIMITER[i], 1, (uint16_t*)&__channel_parameters[i].limiter.sv_upper_limiter);
			write_buffer(R_TC_BUFS_CH_SV_LOWER_LIMITER[i], 1, (uint16_t*)&__channel_parameters[i].limiter.sv_lower_limiter);
			write_buffer(R_TC_BUFS_CH_SV_RISE_RATE_LIMITER[i], 1, (uint16_t*)&__channel_parameters[i].limiter.sv_rise_rate_limiter);
			write_buffer(R_TC_BUFS_CH_SV_DROP_RATE_LIMITER[i], 1, (uint16_t*)&__channel_parameters[i].limiter.sv_drop_rate_limiter);
			write_buffer(R_TC_BUFS_CH_SV_VARIATION_RATE_LIMITER_UNIT_TIME[i], 1, (uint16_t*)&__channel_parameters[i].limiter.sv_variation_limiter_unit_time);

			write_buffer(R_TC_BUFS_CH_ACTION_MODE[i], 1, (uint16_t*)&__channel_parameters[i].mv_action_mode);

			write_buffer(R_TC_BUFS_CH_SV_ADJUSTMENT_DEAD_BAND[i], 1, (uint16_t*)&__channel_parameters[i].sv_adjustment_dead_band);

			write_buffer(R_TC_BUFS_CH_PV_PRIMARY_DELAY[i], 1, (uint16_t*)&__channel_parameters[i].pv_primary_delay);

			write_buffer(R_TC_BUFS_CH_DERIVATIVE_ACTION[i], 1, (uint16_t*)&__channel_parameters[i].derivative_action);

			if(__channel_parameters[i].sensor_correction.enable == R_TC_CH_FUNCTION_SWITCH_T::ENABLE)
				write_buffer(R_TC_BUFS_CH_SENSOR_CORRECTION_METHOD[i], 1, (uint16_t*)&__channel_parameters[i].sensor_correction.method);
			write_buffer(R_TC_BUFS_CH_SENSOR_CORRECTION_VALUE[i], 1, (uint16_t*)&__channel_parameters[i].sensor_correction.value);

			write_buffer(R_TC_BUFS_CH_NUMBER_OF_MOVING_AVERAGING[i], 1, (uint16_t*)&__channel_parameters[i].number_of_moving_averaging);

			write_buffer(R_TC_BUFS_CH_TEMPERATURE_CONVERSION[i], 1, (uint16_t*)&__channel_parameters[i].heating_cooling_control.temperature_conversion);
			write_buffer(R_TC_BUFS_CH_MVC_UPPER_LIMITER[i], 1, (uint16_t*)&__channel_parameters[i].heating_cooling_control.mvc_upper_limiter);
			write_buffer(R_TC_BUFS_CH_CONTROL_OUTPUT_PERIOD_C[i], 1, (uint16_t*)&__channel_parameters[i].heating_cooling_control.control_cool_output_period);
			write_buffer(R_TC_BUFS_CH_COOLING_METHOD[i], 1, (uint16_t*)&__channel_parameters[i].heating_cooling_control.cooling_method);
			write_buffer(R_TC_BUFS_CH_HEATING_COOLING_OVERLAP_DEAD_BAND[i], 1, (uint16_t*)&__channel_parameters[i].heating_cooling_control.control_overlap_dead_band);

			write_buffer(R_TC_BUFS_CH_SELF_TUNING_MODE[i], 1, (uint16_t*)&__channel_parameters[i].selftuning_mode);

			write_buffer(R_TC_BUFS_CH_PV_SCALING_FUNCTION_SWITCH[i], 1, (uint16_t*)&__channel_parameters[i].pv_scaling_function.enable);
			write_buffer(R_TC_BUFS_CH_PV_SCALING_UPPER_LIMIT[i], 1, (uint16_t*)&__channel_parameters[i].pv_scaling_function.upper_limit);
			write_buffer(R_TC_BUFS_CH_PV_SCALING_LOWER_LIMIT[i], 1, (uint16_t*)&__channel_parameters[i].pv_scaling_function.lower_limit);

			write_buffer(R_TC_BUFS_CH_SIMULTANEOUS_RISE_AT_MODE[i], 1, (uint16_t*)&__channel_parameters[i].simultaneous_rise.at_mode);
			write_buffer(R_TC_BUFS_CH_SIMULTANEOUS_RISE_GROUP[i], 1, (uint16_t*)&__channel_parameters[i].simultaneous_rise.group);

			write_buffer(R_TC_BUFS_CH_PEAK_CURRENT_SUPPRESSION_GROUP[i], 1, (uint16_t*)&__channel_parameters[i].peak_current_suppression_group);

			write_buffer(R_TC_BUFS_CH_PP_CTL_OUTPUT_NEUTRAL_BAND[i], 1, (uint16_t*)&__channel_parameters[i].pp_control.neutral_band);
			write_buffer(R_TC_BUFS_CH_PP_CTL_MOTOR_TIME[i], 1, (uint16_t*)&__channel_parameters[i].pp_control.motor_time);
			write_buffer(R_TC_BUFS_CH_PP_CTL_INTEGRATION_OUTPUT_LIMIT[i], 1, (uint16_t*)&__channel_parameters[i].pp_control.integration_limit);
			write_buffer(R_TC_BUFS_CH_PP_CTL_VALVE_OPERATION_AT_STOP[i], 1, (uint16_t*)&__channel_parameters[i].pp_control.stop_operation);

			write_buffer(R_TC_BUFS_CH_ALERT0_MODE[i], 1, (uint16_t*)&__channel_parameters[i].alert_function.alert0_mode);
			write_buffer(R_TC_BUFS_CH_ALERT1_MODE[i], 1, (uint16_t*)&__channel_parameters[i].alert_function.alert1_mode);
			write_buffer(R_TC_BUFS_CH_ALERT2_MODE[i], 1, (uint16_t*)&__channel_parameters[i].alert_function.alert2_mode);
			write_buffer(R_TC_BUFS_CH_ALERT3_MODE[i], 1, (uint16_t*)&__channel_parameters[i].alert_function.alert3_mode);
			write_buffer(R_TC_BUFC_CH_ALERT0_SET_VALUE[i], 1, (uint16_t*)&__channel_parameters[i].alert_function.alert0_value);
			write_buffer(R_TC_BUFC_CH_ALERT1_SET_VALUE[i], 1, (uint16_t*)&__channel_parameters[i].alert_function.alert1_value);
			write_buffer(R_TC_BUFC_CH_ALERT2_SET_VALUE[i], 1, (uint16_t*)&__channel_parameters[i].alert_function.alert2_value);
			write_buffer(R_TC_BUFC_CH_ALERT3_SET_VALUE[i], 1, (uint16_t*)&__channel_parameters[i].alert_function.alert3_value);
			write_buffer(R_TC_BUFS_CH_PV_ALERT_DEAD_BAND[i], 1, (uint16_t*)&__channel_parameters[i].alert_function.dead_band);
			write_buffer(R_TC_BUFS_CH_ALERT_DELAY[i], 1, (uint16_t*)&__channel_parameters[i].alert_function.delay);

			write_buffer(R_TC_BUFS_CH_LOOP_DISCONNECTION_JUDGMEMT_TIME[i], 1, (uint16_t*)&__channel_parameters[i].loop_disconnection_detection.judgement_time);
			write_buffer(R_TC_BUFS_CH_LOOP_DISCONNECTION_DEAD_BAND[i], 1, (uint16_t*)&__channel_parameters[i].loop_disconnection_detection.sv_dead_band);

			write_buffer(R_TC_BUFS_CH_PV_RATE_ALARM_SWITCH[i], 1, (uint16_t*)&__channel_parameters[i].pv_rate_alarm.enable);
			write_buffer(R_TC_BUFS_CH_PV_RATE_ALARM_CYCLE[i], 1, (uint16_t*)&__channel_parameters[i].pv_rate_alarm.cycle);
			write_buffer(R_TC_BUFS_CH_PV_RATE_ALARM_UPPER[i], 1, (uint16_t*)&__channel_parameters[i].pv_rate_alarm.upper_limit);
			write_buffer(R_TC_BUFS_CH_PV_RATE_ALARM_LOWER[i], 1, (uint16_t*)&__channel_parameters[i].pv_rate_alarm.lower_limit);

			write_buffer(R_TC_BUFS_CH_AT_MODE_SELECTION[i], 1, (uint16_t*)&__channel_parameters[i].auto_tuning.mode);
			write_buffer(R_TC_BUFS_CH_AT_ERROR_JUDGMEMT_TIME[i], 1, (uint16_t*)&__channel_parameters[i].auto_tuning.error_judgement_time);
			write_buffer(R_TC_BUFS_CH_AT_LOOP_DISCONNECTION_DETECTION[i], 1, (uint16_t*)&__channel_parameters[i].auto_tuning.detection_loop_disconnection);
			write_buffer(R_TC_BUFS_CH_AT_BIAS[i], 1, (uint16_t*)&__channel_parameters[i].auto_tuning.bias);
			write_buffer(R_TC_BUFS_CH_AT_AUTOMATIC_BACKUP[i], 1, (uint16_t*)&__channel_parameters[i].auto_tuning.auto_backup);

			write_buffer(R_TC_BUFS_CH_OVERSHOOT_SUPPRESSION_LEVEL[i], 1, (uint16_t*)&__channel_parameters[i].overshoot_suppression_level);

			write_buffer(R_TC_BUFS_CH_FF_CTL_DISTURBANCE_JUDGMENT[i], 1, (uint16_t*)&__channel_parameters[i].ff_control.disturbance_judgment_position);
			write_buffer(R_TC_BUFS_CH_FF_CTL_SV_RETURN_ADJUSTMENT[i], 1, (uint16_t*)&__channel_parameters[i].ff_control.sv_return_adjustment);



			flag = 0;
			write_buffer(R_TC_BUFS_CH_MANUAL_RESET_AMOUNT[i], 1, (uint16_t*)&flag);
		}

		//Turning off and on 'Setting change command' (YB) in the setting mode ('Setting/operation mode status' (X1): Off)
		//reflects the value set in each buffer memory area to the controls.
		bool res = false;
		write_y(R_TC_Y_SETTING_CHANGE_COMMAND, false);
		do res = read_x(R_TC_X_SETTING_CHANGE_COMPLETION);
		while(res == true);

		write_y(R_TC_Y_SETTING_CHANGE_COMMAND, true);
		do res = read_x(R_TC_X_SETTING_CHANGE_COMPLETION);
		while(res == false);

		write_y(R_TC_Y_SETTING_CHANGE_COMMAND,0);
		do res = read_x(R_TC_X_SETTING_CHANGE_COMPLETION);
		while(res == true);

		//restore module operation mode
		set_dev_operation_mode(op);

		//save parameters
		__device_control_mode_in_use = __device_control_mode;
		__device_control_output_cycle_unit_in_use = __device_control_output_cycle_unit;
		for(auto i = 0; i < R_TC_DEV_NUM_OF_CHANNEL; ++i)
			__channel_control_mode_in_use[i] = __channel_control_mode(__device_control_mode_in_use, i);

		memcpy(__channel_parameters_in_use, __channel_parameters, sizeof(__channel_parameters));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_tc_device::set_startup_parameters(R_TC_DEV_CONTROL_MODE_T dev_mode, R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T output_cycle_unit, const R_TC_CH_STARTUP_PARAM_T *param)
{
	for(auto i = 0; i < R_TC_DEV_NUM_OF_CHANNEL; ++i)
	{
		auto info = __channel_input_info(param[i].control_basic_param.range);
		__check_channel_control_basic_parameter(i, &info, output_cycle_unit);
		__check_channel_limiter_setting(i, &info, __channel_control_mode(dev_mode, i));
		__check_channel_rise_completion_setting(i, &info);
		__check_channel_sv_adjustment_dead_band(i, &info);
		__check_channel_pv_primary_delay(i, &info);
		__check_channel_sensor_correction_setting(i, &info);
		__check_channel_alert_function_setting(i, &info);
		__check_channel_moving_averaging_setting(i, &info);
		__check_channel_heating_cooling_control_setting(i, &info, output_cycle_unit);
		__check_channel_pv_scaling_function_setting(i, &info);
		__check_channel_pv_rate_alarm_setting(i, &info);
		__check_channel_pp_control_setting(i, &info);
		__check_channel_loop_disconnection_setting(i, &info);
		__check_channel_auto_tuning_setting(i, &info);
		__check_channel_ff_control_setting(i, &info);
		__check_channel_simultaneous_rise_setting(i, &info, dev_mode, __channel_control_mode(dev_mode, i));
		__check_channel_overshot_suppression_level(i, &info);
		__check_channel_peak_current_suppression_group(i, &info);
	}

	__device_control_mode = dev_mode;
	__device_control_output_cycle_unit = output_cycle_unit;
	memcpy(__channel_parameters, param, sizeof(__channel_parameters));
}

void r_tc_device::get_startup_parameters(R_TC_DEV_CONTROL_MODE_T *dev_mode, R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T *output_cycle_unit, R_TC_CH_STARTUP_PARAM_T *param)
{
	if(dev_mode != nullptr)
		*dev_mode = __device_control_mode_in_use;
	if(output_cycle_unit != nullptr)
		*output_cycle_unit = __device_control_output_cycle_unit_in_use;
	if(param != nullptr)
		memcpy(param, __channel_parameters_in_use, sizeof(__channel_parameters));
}

void r_tc_device::set_dev_operation_mode(R_TC_DEV_OPERATION_MODE_T mode)
{
	bool command, flag;
	_device_write_lock(0);
	try
	{
		switch(mode)
		{
		case R_TC_DEV_OPERATION_MODE_T::SETTING_MODE:
			command = false;
			break;
		case R_TC_DEV_OPERATION_MODE_T::OPERATION_MODE:
			command = true;
			break;
		default:
			command = false;
		}

		write_y(R_TC_Y_OPERATION_MODE_COMMAND,command);
		do
			flag = read_x(R_TC_X_OPERATION_MODE_STATUS);
		while(flag != command);
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

R_TC_DEV_OPERATION_MODE_T r_tc_device::get_dev_operation_mode()
{
	auto ret = read_x(R_TC_X_OPERATION_MODE_STATUS);
	return ret == true ? R_TC_DEV_OPERATION_MODE_T::OPERATION_MODE : R_TC_DEV_OPERATION_MODE_T::SETTING_MODE;
}

R_TC_DEV_CONTROL_MODE_T r_tc_device::get_dev_control_mode()
{
	_device_read_lock(0);
	auto r =  __device_control_mode_in_use;
	_device_unlock();
	return r;
}

R_TC_CH_CONTROL_MODE_T r_tc_device::get_ch_control_mode(int32_t channel_index)
{
	__check_channel_index(channel_index);
	_device_read_lock(0);
	auto r = __channel_control_mode_in_use[channel_index];
	_device_unlock();
	return r;
}

void r_tc_device::set_alert_value(int32_t channel_index, int32_t alert_index, int16_t value)
{
//	std::stringstream temp;
	__check_channel_index(channel_index);
	__check_alert_index(alert_index);
	if(__channel_control_mode_in_use[channel_index] != R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
		write_buffer(R_TC_BUFC_CH_ALERT0_SET_VALUE[channel_index], 1, (uint16_t*)&value);
	else
	{
//		temp << "M" << std::hex << std::setw(4) << std::setfill('0') << (uint16_t)_model_identifier;
//		temp << "@" << std::hex << std::setw(8) << std::setfill('0') << _base ;
//		temp << "CH" << std::dec << std::setw(2) << std::setfill('0') << channel_index ;
//		temp << " is temperature input channel.";
//		throw orbment_ex(error_classification_t::orbment, TC_INVALID_OPERATION, temp.str());
	}
}

R_TC_CH_ALERT_DEFINITION_T r_tc_device::read_ch_alert_def(int32_t channel_index)
{
	R_TC_CH_ALERT_DEFINITION_T d{};
	__check_channel_index(channel_index);
	read_buffer(R_TC_BUFM_CH_ALERT_DEFINITION[channel_index], 1, (uint16_t*)&d);
	return d;
}

R_TC_DEV_X_STATUS_T r_tc_device::read_dev_x_status()
{
	R_TC_DEV_X_STATUS_T status{};
	read_x_in_word(0, 1,&(status.device_x_status));
	return status;
}

void r_tc_device::set_ch_mv_mode(int32_t channel_index, R_TC_CH_MV_MODE_T mode)
{
	__check_channel_index(channel_index);
	_device_write_lock(0);
	try
	{
		uint16_t flag;
		switch(mode)
		{
		case R_TC_CH_MV_MODE_T::AUTOMATIC_MV_MODE:
			flag = 0;
			write_buffer(R_TC_BUFS_CH_AUTO_MAN_MODE_SHIFT[channel_index], 1, &flag);
			//flag = 0xFFFF;
			do
				read_buffer(R_TC_BUFM_MANUAL_MODE_SHIFT_COMPLETION, 1, &flag);
			while((flag & (1<<channel_index)) != 0);

			break;
		case R_TC_CH_MV_MODE_T::MANUAL_MV_MODE:
			flag = 1;
			write_buffer(R_TC_BUFS_CH_AUTO_MAN_MODE_SHIFT[channel_index], 1, &flag);
			//flag = 0;
			do
				read_buffer(R_TC_BUFM_MANUAL_MODE_SHIFT_COMPLETION, 1, &flag);
			while((flag & (1<<channel_index)) == 0);

			break;
		default:
			break;
		}
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

R_TC_CH_MV_MODE_T r_tc_device::get_ch_mv_mode(int32_t channel_index)
{
	uint16_t mode;
	__check_channel_index(channel_index);
	read_buffer(R_TC_BUFM_MANUAL_MODE_SHIFT_COMPLETION, 1, &mode);
	return (mode & (1 << channel_index)) != 0 ? R_TC_CH_MV_MODE_T::MANUAL_MV_MODE : R_TC_CH_MV_MODE_T::AUTOMATIC_MV_MODE;
}

void r_tc_device::write_ch_manual_mv(int32_t channel_index, int16_t value)
{
//	std::stringstream temp;
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] != R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
	{
		switch(__channel_control_mode_in_use[channel_index])
		{
		case R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL:
			if(value > R_TC_STANDARD_CONTROL_MV_UP_LIMIT) value = R_TC_STANDARD_CONTROL_MV_UP_LIMIT;
			if(value < R_TC_STANDARD_CONTROL_MV_LOW_LIMIT) value = R_TC_STANDARD_CONTROL_MV_LOW_LIMIT;
			break;
		case R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL:
			if(value > R_TC_HEAT_COOL_CONTROL_MV_UP_LIMIT) value = R_TC_HEAT_COOL_CONTROL_MV_UP_LIMIT;
			if(value < R_TC_HEAT_COOL_CONTROL_MV_LOW_LIMIT) value = R_TC_HEAT_COOL_CONTROL_MV_LOW_LIMIT;
			break;
		default:
			break;
		}
		write_buffer(R_TC_BUFS_CH_MANUAL_MV_SETTING[channel_index], 1, (uint16_t*)&value);
	}
	else
	{
//		temp << "M" << std::hex << std::setw(4) << std::setfill('0') << (uint16_t)_model_identifier;
//		temp << "@" << std::hex << std::setw(8) << std::setfill('0') << _base ;
//		temp << "CH" << std::dec << std::setw(2) << std::setfill('0') << channel_index ;
//		temp << " is temperature input channel.";
//		throw orbment_ex(error_classification_t::orbment, TC_INVALID_OPERATION, temp.str());
	}
}

void r_tc_device::clear_dev_error(uint32_t timeout)
{
	bool flag = true;
	timespec counter0, counter1, delta;
	uint32_t t = 0;
	_device_write_lock(nullptr);
	try
	{
		flag = read_x(R_TC_X_ERROR_FLAG);
		if(flag == true)
		{
			write_y(R_TC_Y_ERROR_RESET_COMMAND,true);
			clock_gettime(CLOCK_MONOTONIC, &counter0);
			do
			{
				flag = read_x(R_TC_X_ERROR_FLAG);
				clock_gettime(CLOCK_MONOTONIC, &counter1);
				orb_utility::timespec_diff(&counter0, &counter1, &delta);
				t = orb_utility::timespec_to_ms(&delta);
			}while(flag == 1 && t <= timeout);
			write_y(R_TC_Y_ERROR_RESET_COMMAND, false);
		}

		if(flag == true)
		{
			auto temp = fmt::format("clear_device_error M0x{:04x}@0x{:08x}", (uint16_t)_model_identifier, _base);
			throw orbment_ex(error_classification_t::orbment, TC_OPERATION_TIMEOUT, temp);
		}
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_tc_device::read_dev_alarm_history(R_TC_DEV_ALARM_HISTORY_DETAIL_T* alarms, uint16_t &lastest_alarm_idx, int32_t slot_size)
{
	read_buffer(R_TC_BUFM_LATEST_ALARM_ADDRESS_OF_HISTORY, 1, &lastest_alarm_idx);

	int i = 0;
	while(i < R_TC_ALARM_HISTORY_SLOTS_CNT && i < slot_size)
	{
		read_buffer(R_TC_BUFM_ALARM_HISTORY_HEAD + R_TC_ALARM_HISTORY_SLOT_SIZE_IN_WORD * i, sizeof(R_TC_DEV_ALARM_HISTORY_DETAIL_T)/2, (uint16_t*)(alarms + i));
		i++;
	}
}

uint16_t r_tc_device::read_dev_alarm_info()
{
	uint16_t code;
	read_buffer(R_TC_BUFM_LATEST_ALARM_CODE, 1, &code);
	return code;
}

void r_tc_device::read_dev_error_history(R_TC_DEV_ERROR_HISTORY_DETAIL_T* errors, uint16_t &lastest_error_idx, int32_t slot_size)
{
	read_buffer(R_TC_BUFM_LATEST_ERROR_ADDRESS_OF_HISTORY, 1, &lastest_error_idx);

	int i = 0;
	while(i < R_TC_ERROR_HISTORY_SLOTS_CNT && i < slot_size)
	{
		read_buffer(R_TC_BUFM_ERROR_HISTORY_HEAD + R_TC_ERROR_HISTORY_SLOT_SIZE_IN_WORD * i, sizeof(R_TC_DEV_ERROR_HISTORY_DETAIL_T)/2, (uint16_t*)(errors + i));
		i++;
	}
}

std::tuple<uint16_t, uint16_t> r_tc_device::read_dev_error_info()
{
	uint16_t temp[2];
	read_buffer(R_TC_BUFM_LATEST_ERROR_CODE, 2, temp);
	return std::make_tuple(temp[0], temp[1]); // @suppress("Function cannot be instantiated")
}

void r_tc_device::backup_dev_settings(uint32_t timeout)
{
	bool ok, err0, err1;
	timespec counter0, counter1, delta;
	uint32_t t = 0;

	_device_write_lock(0);
	try
	{
		write_y(R_TC_Y_SETTING_BACKUP_COMMAND, false);
		do
			ok = read_x(R_TC_X_SETTING_BACKUP_OK);
		while(ok == true);

		err0 = read_x(R_TC_X_SETTING_BACKUP_ERROR);

		write_y(R_TC_Y_SETTING_BACKUP_COMMAND, true);
		clock_gettime(CLOCK_MONOTONIC, &counter0);
		do
		{
			ok = read_x(R_TC_X_SETTING_BACKUP_OK);
			if(ok)
				break;
			err1 = read_x(R_TC_X_SETTING_BACKUP_ERROR);
			if(err0 == false && err1 == true)
				break;
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
		}while(t <= timeout);

		int32_t ret;
		if(ok == true)
			ret = ORBMENT_OK;
		else if(err1 == 0 && ok == false)
			ret = TC_OPERATION_TIMEOUT;
		else
			ret = TC_OPERATION_FAILURE;

		write_y(R_TC_Y_SETTING_BACKUP_COMMAND, false);
		do
			ok = read_x(R_TC_X_SETTING_BACKUP_OK);
		while(ok == true);

		if(ret != ORBMENT_OK)
		{
			auto temp = fmt::format("backup_dev_settings M0x{:04x}@0x{:08x}", (uint16_t)_model_identifier, _base);
			throw orbment_ex(error_classification_t::orbment, ret, temp);
		}
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_tc_device::get_ch_storage_pid_constants(int32_t channel_index, uint32_t timeout, uint16_t& pb, uint16_t& pbc, uint16_t& it, uint16_t& dt, uint16_t& loop_judgment_time)
{
	timespec counter0, counter1, delta;
	uint32_t t = 0;
	uint16_t request = 0, status0 = 0xFFFF, status1 = 0;

	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} is temperature input channel.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_INVALID_OPERATION, temp);
	}

	_device_write_lock(0);
	try
	{
		write_buffer(R_TC_BUFC_CH_MEM_PID_CONSTANTS_READ_COMMAND[channel_index], 1, &request);
		do
			read_buffer(R_TC_BUFM_PID_CONSTANTS_READ_COMPLETION, 1, &status0);
		while((status0 & (1<<channel_index)) != 0);

		request = 1;
		write_buffer(R_TC_BUFC_CH_MEM_PID_CONSTANTS_READ_COMMAND[channel_index], 1, &request);
		clock_gettime(CLOCK_MONOTONIC, &counter0);
		do
		{
			read_buffer(R_TC_BUFM_PID_CONSTANTS_READ_COMPLETION, 1, &status1);
			if((status1 & (1<<channel_index)) != 0)
				break;
			else if((status0 & (1<<(channel_index+8))) == 0 && (status1 & (1<<(channel_index+8))) != 0)
				break;
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
		}while(t <= timeout);

		int32_t ret;
		if((status1 & (1<<channel_index)) != 0)
		{
			ret = ORBMENT_OK;
			//Read PID here
			get_ch_pid_constants(channel_index, pb, pbc, it, dt, loop_judgment_time);
		}else if((status1 & (1<<channel_index)) == 0 && (status1 & (1<<(channel_index+8))) == 0)
			ret = TC_OPERATION_TIMEOUT;
		else
			ret = TC_OPERATION_FAILURE;

		request = 0; //status0 = 0xFFFF;
		write_buffer(R_TC_BUFC_CH_MEM_PID_CONSTANTS_READ_COMMAND[channel_index], 1, &request);
		do
			read_buffer(R_TC_BUFM_PID_CONSTANTS_READ_COMPLETION, 1, &status0);
		while((status0 & (1<<channel_index)) != 0);

		if(ret != ORBMENT_OK)
		{
			auto temp = fmt::format("get_ch_storage_pid_constants M0x{:04x}@0x{:08x}CH{:02d}", (uint16_t)_model_identifier, _base, channel_index);
			throw orbment_ex(error_classification_t::orbment, ret, temp);
		}
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_tc_device::set_ch_pid_constants(int32_t channel_index, uint16_t pb, uint16_t pbc, uint16_t it, uint16_t dt, uint16_t loop_judgment_time)
{
	uint16_t data[3]{};
//	std::stringstream temp;
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
	{
//		temp << "M" << std::hex << std::setw(4) << std::setfill('0') << (uint16_t)_model_identifier;
//		temp << "@" << std::hex << std::setw(8) << std::setfill('0') << _base ;
//		temp << "CH" << std::dec << std::setw(2) << std::setfill('0') << channel_index ;
//		temp << " is temperature input channel.";
//		throw orbment_ex(error_classification_t::orbment, TC_INVALID_OPERATION, temp.str());
	}
	else
	{
		data[0] = pb;
		data[1] = it;
		data[2] = dt;
		write_buffer(R_TC_BUFC_CH_PROPORTIONAL_BAND[channel_index], 3, data);
	}

	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL)
		write_buffer(R_TC_BUFC_CH_PROPORTIONAL_BAND_C[channel_index], 1, &pbc);

	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL)
		write_buffer(R_TC_BUFS_CH_LOOP_DISCONNECTION_JUDGMEMT_TIME[channel_index], 1, &loop_judgment_time);
}

void r_tc_device::get_ch_pid_constants(int32_t channel_index, uint16_t& pb, uint16_t& pbc, uint16_t& it, uint16_t& dt, uint16_t& loop_judgment_time)
{
	uint16_t data[3]{};
//	std::stringstream temp;
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
	{
//		temp << "M" << std::hex << std::setw(4) << std::setfill('0') << (uint16_t)_model_identifier;
//		temp << "@" << std::hex << std::setw(8) << std::setfill('0') << _base ;
//		temp << "CH" << std::dec << std::setw(2) << std::setfill('0') << channel_index ;
//		temp << " is temperature input channel.";
//		throw orbment_ex(error_classification_t::orbment, TC_INVALID_OPERATION, temp.str());
	}
	else
	{
		read_buffer(R_TC_BUFC_CH_PROPORTIONAL_BAND[channel_index], 3, data);
	}
	pb = data[0];
	it = data[1];
	dt = data[2];

	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL)
		read_buffer(R_TC_BUFC_CH_PROPORTIONAL_BAND_C[channel_index], 1, &pbc);
	else
		pbc = 0;

	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL)
		read_buffer(R_TC_BUFS_CH_LOOP_DISCONNECTION_JUDGMEMT_TIME[channel_index], 1, &loop_judgment_time);
	else
		loop_judgment_time = 0;
}

int16_t r_tc_device::get_ch_storage_ff_value(int32_t channel_index, uint32_t timeout)
{
	timespec counter0, counter1, delta;
	uint32_t t = 0;
	uint16_t request = 0, status0 = 0xFFFF, status1 = 0;
	int16_t v{};

	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY || __channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::POS_PROPORTION_CONTROL)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} is temperature input channel or pos-proportion control channel.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_INVALID_OPERATION, temp);
	}

	_device_write_lock(0);
	try
	{
		write_buffer(R_TC_BUFC_CH_MEM_FF_VALUE_READ_COMMAND[channel_index], 1, &request);
		do
			read_buffer(R_TC_BUFM_FF_VALUE_READ_COMPLETION, 1, &status0);
		while((status0 & (1<<channel_index)) != 0);


		request = 1;
		write_buffer(R_TC_BUFC_CH_MEM_FF_VALUE_READ_COMMAND[channel_index], 1, &request);
		clock_gettime(CLOCK_MONOTONIC, &counter0);
		do
		{
			read_buffer(R_TC_BUFM_FF_VALUE_READ_COMPLETION, 1, &status1);
			if((status1 & (1<<channel_index)) != 0)
				break;
			else if((status0 & (1<<(channel_index+8))) == 0 && (status1 & (1<<(channel_index+8))) != 0)
				break;
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
		}while(t <= timeout);

		int32_t ret;
		if((status1 & (1<<channel_index)) != 0)
		{
			ret = ORBMENT_OK;
			//Read FF here
			v = get_ch_ff_value(channel_index);
		}else if((status1 & (1<<channel_index)) == 0 && (status1 & (1<<(channel_index+8))) == 0)
			ret = TC_OPERATION_TIMEOUT;
		else
			ret = TC_OPERATION_FAILURE;


		request = 0; //status0 = 0xFFFF;
		write_buffer(R_TC_BUFC_CH_MEM_FF_VALUE_READ_COMMAND[channel_index], 1, &request);
		do
			read_buffer(R_TC_BUFM_FF_VALUE_READ_COMPLETION, 1, &status0);
		while((status0 & (1<<channel_index)) != 0);

		if(ret != ORBMENT_OK)
		{
			auto temp = fmt::format("get_ch_storage_ff_value M0x{:04x}@0x{:08x}CH{:02d}", (uint16_t)_model_identifier, _base, channel_index);
			throw orbment_ex(error_classification_t::orbment, ret, temp);
		}
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
	return v;
}

int16_t r_tc_device::get_ch_ff_value(int32_t channel_index)
{
//	std::stringstream temp;
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY || __channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::POS_PROPORTION_CONTROL)
	{
//		temp << "M" << std::hex << std::setw(4) << std::setfill('0') << (uint16_t)_model_identifier;
//		temp << "@" << std::hex << std::setw(8) << std::setfill('0') << _base ;
//		temp << "CH" << std::dec << std::setw(2) << std::setfill('0') << channel_index ;
//		temp << " is temperature input channel or pos-proportion control channel.";
//		throw orbment_ex(error_classification_t::orbment, TC_INVALID_OPERATION, temp.str());
		return 0;
	}
	int16_t v;
	read_buffer(R_TC_BUFS_CH_FEED_FORWARD_VALUE[channel_index], 1, (uint16_t*)&v);
	return v;
}


void r_tc_device::set_ch_ff_value(int32_t channel_index, int16_t value)
{
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY || __channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::POS_PROPORTION_CONTROL)
	{

	}
	else
	{
		if(value > R_TC_FEED_FORWARD_VALUE_MAX) value = R_TC_FEED_FORWARD_VALUE_MAX;
		if(value > R_TC_FEED_FORWARD_VALUE_MIN) value = R_TC_FEED_FORWARD_VALUE_MIN;

		write_buffer(R_TC_BUFS_CH_FF_VALUE[channel_index], 1, (uint16_t*)&value);
	}
}

void r_tc_device::enable_ch_auto_tuning(int32_t channel_index)
{
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} is temperature input channel.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_INVALID_OPERATION, temp);
	}
	write_y(R_TC_Y_CH0_AT_COMMAND + channel_index, true);
}

void r_tc_device::enable_ch_auto_tuning(int32_t channel_index, R_TC_CH_AT_MODE_SELECTION_T mode, int16_t bias, uint16_t error_judgment_time)
{
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} is temperature input channel.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_INVALID_OPERATION, temp);
	}
	_device_write_lock(0);
	try
	{
		write_buffer(R_TC_BUFS_CH_AT_MODE_SELECTION[R_TC_Y_CH0_AT_COMMAND], 1, (uint16_t*)&mode);
		write_buffer(R_TC_BUFS_CH_AT_ERROR_JUDGMEMT_TIME[R_TC_Y_CH0_AT_COMMAND], 1, &error_judgment_time);
		write_buffer(R_TC_BUFS_CH_AT_BIAS[R_TC_Y_CH0_AT_COMMAND], 1, (uint16_t*)&bias);

		write_y(R_TC_Y_CH0_AT_COMMAND + R_TC_Y_CH0_AT_COMMAND, true);
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_tc_device::disable_ch_auto_tuning(int32_t channel_index)
{
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} is temperature input channel.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_INVALID_OPERATION, temp);
	}
	write_y(R_TC_Y_CH0_AT_COMMAND + channel_index, false);
}

R_TC_CH_AUTO_TUNING_STATUS_T r_tc_device::read_ch_auto_tuning_status(int32_t channel_index)
{
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] != R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
	{
		bool v = read_x(R_TC_X_CH0_AT_STATUS + channel_index);
		return v ? R_TC_CH_AUTO_TUNING_STATUS_T::EXECUTING : R_TC_CH_AUTO_TUNING_STATUS_T::NOT_EXECUTED;
	}
	else
		return R_TC_CH_AUTO_TUNING_STATUS_T::NOT_EXECUTED;
}

R_TC_CH_SELF_TUNING_FLAG_T r_tc_device::read_ch_self_tuning_status(int32_t channel_index)
{
	R_TC_CH_SELF_TUNING_FLAG_T flag;
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL)
		read_buffer(R_TC_BUFM_CH_SELF_TUNING_FLAG[channel_index], 1, (uint16_t*)&flag);
	else
		flag.slef_tuning_flag = 0;
	return flag;
}

std::tuple<R_TC_CH_SIMULTANEOUS_RISE_PARAM_FLAG_T, R_TC_CH_SIMULTANEOUS_RISE_STATUS_T> r_tc_device::read_ch_simultaneous_rise_status(int32_t channel_index)
{
	uint16_t data[2]{};
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL)
		read_buffer(R_TC_BUFM_CH_SIMULTANEOUS_RISE_PARAM_FLAG[channel_index], 2, data);
	R_TC_CH_SIMULTANEOUS_RISE_PARAM_FLAG_T f;
	f.simultaneous_rise_parameter_flag = data[0];
	R_TC_CH_SIMULTANEOUS_RISE_STATUS_T s = (R_TC_CH_SIMULTANEOUS_RISE_STATUS_T)data[1];
	return std::make_tuple(f, s); // @suppress("Function cannot be instantiated")
}

std::tuple<int16_t, int16_t> r_tc_device::get_ch_simultaneous_rise_param(int32_t channel_index)
{
	int16_t data[2]{};
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL)
		read_buffer(R_TC_BUFS_CH_SIMULTANEOUS_RISE_GRADIENT[channel_index], 2, (uint16_t*)data);
	return std::make_tuple(data[0], data[1]); // @suppress("Function cannot be instantiated")
}

void r_tc_device::set_ch_simultaneous_rise_param(int32_t channel_index, int16_t gradient,int16_t deadtime)
{
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL)
	{
		uint16_t data[2]{(uint16_t)gradient, (uint16_t)deadtime};
		write_buffer(R_TC_BUFS_CH_SIMULTANEOUS_RISE_GRADIENT[channel_index], 2, data);
	}
}

uint16_t r_tc_device::read_dev_tc_conversion_completed_flag()
{
	uint16_t v;
	read_buffer(R_TC_BUFM_TEMPERTURE_CONV_COMPLETION, 1, &v);
	return v;
}

int16_t	r_tc_device::read_dev_cold_junction_temperature()
{
	int16_t v = 0;
	if(__device_type == R_TC_DEV_TYPE_T::RT2_TT2 || __device_type == R_TC_DEV_TYPE_T::RT2_TT2_BW)
		read_buffer(R_TC_BUFM_COLD_JUNCTION_TEMPERATURE, 1, (uint16_t*)&v);
	return v;
}

void r_tc_device::read_ch_temperature(int32_t channel_index, R_TC_CH_DECIMAL_POINT_POSITION_T& decimal_point, int16_t& value, R_TC_CH_ALERT_DEFINITION_T* alert)
{
	__check_channel_index(channel_index);
	uint16_t temp[3];
	read_buffer(R_TC_BUFM_CH_DECIMAL_POINT_POSITION[channel_index], 3, temp);
	decimal_point = R_TC_CH_DECIMAL_POINT_POSITION_T(temp[0]);
	if(alert)
		alert->alert_definition_code = temp[1];
	value = (int16_t)temp[2];
}

int16_t	r_tc_device::read_ch_scaled_temperature(int32_t channel_index)
{
	__check_channel_index(channel_index);
	int16_t v = 0;
	if(__channel_control_mode_in_use[channel_index] != R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
		read_buffer(R_TC_BUFM_CH_TEMPERATURE_PROCESS_SCALED_VALUE[channel_index], 1, (uint16_t*)&v);
	return v;
}

void r_tc_device::read_ch_mv(int32_t channel_index, int16_t* mvh, int16_t* mvc, int16_t* mvh_analog,int16_t* mvc_analog)
{
	__check_channel_index(channel_index);
	if(mvh)
	{
		if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL || __channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL)
			read_buffer(R_TC_BUFM_CH_MANIPULATED_VALUE[channel_index], 1, (uint16_t*)mvh);
		else
			*mvh = 0;
	}
	if(mvc)
	{
		if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL)
			read_buffer(R_TC_BUFM_CH_MANIPULATED_VALUE_C[channel_index], 1, (uint16_t*)mvc);
		else
			*mvc = 0;
	}
	if(mvh_analog)
	{
		if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL || __channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL)
			read_buffer(R_TC_BUFM_CH_ANALOG_MANIPULATED_VALUE[channel_index], 1, (uint16_t*)mvh_analog);
		else
			*mvh_analog = 0;
	}
	if(mvc_analog)
	{
		if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL)
			read_buffer(R_TC_BUFM_CH_ANALOG_MANIPULATED_VALUE_C[channel_index], 1, (uint16_t*)mvc_analog);
		else
			*mvc_analog = 0;
	}
}

void r_tc_device::write_ch_sv(int32_t channel_index, int16_t sv)
{
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] != R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
		write_buffer(R_TC_BUFC_CH_SET_VALUE[channel_index], 1, (uint16_t*)&sv);
}

int16_t	r_tc_device::read_ch_sv(int32_t channel_index)
{
	__check_channel_index(channel_index);
	int16_t v = 0;
	if(__channel_control_mode_in_use[channel_index] != R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
		read_buffer(R_TC_BUFM_CH_SET_VALUE[channel_index], 1, (uint16_t*)&v);
	return v;
}

void r_tc_device::write_ch_analog_pv(int32_t channel_index, int16_t analog_pv)
{
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] != R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY)
		write_buffer(R_TC_BUFC_CH_ANALOG_PROCESS_VALUE[channel_index], 1, (uint16_t*)&analog_pv);
}

void r_tc_device::read_ch_ff_control_status(int32_t channel_index, uint16_t* control_ready, uint16_t* forced_start_ready, R_TC_CH_FF_CONTROL_FORCED_START_STATUS_T* forced_start_status, R_TC_CH_FF_VALUE_TUNING_FLAG_T* tuning)
{
	uint16_t temp[4]{};
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY || __channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::POS_PROPORTION_CONTROL)
	{

	}
	else
	{
		read_buffer(R_TC_BUFM_CH_FF_CTL_FORCED_START_STATUS[channel_index], 4, temp);
	}
	if(forced_start_status)
		*forced_start_status = R_TC_CH_FF_CONTROL_FORCED_START_STATUS_T(temp[0]);
	if(tuning)
		tuning->ff_value_tuning_flag = temp[1];
	if(control_ready)
		*control_ready = temp[2];
	if(forced_start_ready)
		*forced_start_ready = temp[3];
}

void r_tc_device::write_ch_ff_control_forced_start_signal(int32_t channel_index, R_TC_CH_FF_CONTROL_FORCED_START_SIGNAL_T signal)
{
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY || __channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::POS_PROPORTION_CONTROL)
	{

	}
	else
	{
		write_buffer(R_TC_BUFS_CH_FF_CTL_FORCED_START_SIGNAL[channel_index], 1, (uint16_t*)&signal);
	}
}

void r_tc_device::set_ch_ff_value_tuning_selection(int32_t channel_index, R_TC_CH_FF_TUNING_SELECTION_T selection)
{
	__check_channel_index(channel_index);
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY || __channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::POS_PROPORTION_CONTROL)
	{

	}
	else
	{
		write_buffer(R_TC_BUFS_CH_FF_VALUE_TUNING_SELECTION[channel_index], 1, (uint16_t*)&selection);
	}
}

R_TC_CH_FF_TUNING_SELECTION_T r_tc_device::get_ch_ff_value_tuning_selection(int32_t channel_index)
{
	__check_channel_index(channel_index);
	R_TC_CH_FF_TUNING_SELECTION_T selection = R_TC_CH_FF_TUNING_SELECTION_T::MANUAL_SETTING;
	if(__channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY || __channel_control_mode_in_use[channel_index] == R_TC_CH_CONTROL_MODE_T::POS_PROPORTION_CONTROL)
	{

	}
	else
	{
		read_buffer(R_TC_BUFS_CH_FF_VALUE_TUNING_SELECTION[channel_index], 1, (uint16_t*)selection);
	}
	return selection;
}

R_TC_CH_INPUT_RANGE_T r_tc_device::get_ch_input_range(int32_t channel_index)
{
	__check_channel_index(channel_index);
	_device_read_lock(0);
	auto r = __channel_parameters_in_use[channel_index].control_basic_param.range;
	_device_unlock();
	return r;
}

void r_tc_device::read_ch_basic_info(int32_t channel_index, R_TC_CH_DECIMAL_POINT_POSITION_T* decimal_point, R_TC_CH_ALERT_DEFINITION_T* alert, int16_t* pv,
		int16_t* mvh, int16_t* sv, int16_t* mvh_analog, int16_t* mvc, int16_t* mvc_analog, R_TC_CH_SELF_TUNING_FLAG_T* flag, int16_t* scaled_pv)
{
	uint16_t temp[13]{};
	__check_channel_index(channel_index);
	read_buffer(R_TC_BUFM_CH_DECIMAL_POINT_POSITION[channel_index], 13, temp);
	if(decimal_point)
		*decimal_point = R_TC_CH_DECIMAL_POINT_POSITION(temp[R_TC_BUFM_CH0_DECIMAL_POINT_POSITION - R_TC_BUFM_CH0_DECIMAL_POINT_POSITION]);
	if(alert)
		alert->alert_definition_code = temp[R_TC_BUFM_CH0_ALERT_DEFINITION - R_TC_BUFM_CH0_DECIMAL_POINT_POSITION];
	if(pv)
		*pv = (int16_t)temp[R_TC_BUFM_CH0_TEMPERATURE_PROCESS_VALUE - R_TC_BUFM_CH0_DECIMAL_POINT_POSITION];
	if(mvh)
		*mvh = (int16_t)temp[R_TC_BUFM_CH0_MANIPULATED_VALUE - R_TC_BUFM_CH0_DECIMAL_POINT_POSITION];
	if(sv)
		*sv = (int16_t)temp[R_TC_BUFM_CH0_SET_VALUE - R_TC_BUFM_CH0_DECIMAL_POINT_POSITION];
	if(mvh_analog)
		*mvh_analog = (int16_t)temp[R_TC_BUFM_CH0_ANALOG_MANIPULATED_VALUE - R_TC_BUFM_CH0_DECIMAL_POINT_POSITION];
	if(mvc)
		*mvc = (int16_t)temp[R_TC_BUFM_CH0_MANIPULATED_VALUE_C - R_TC_BUFM_CH0_DECIMAL_POINT_POSITION];
	if(mvc_analog)
		*mvc_analog = (int16_t)temp[R_TC_BUFM_CH0_ANALOG_MANIPULATED_VALUE_C - R_TC_BUFM_CH0_DECIMAL_POINT_POSITION];
	if(flag)
		flag->slef_tuning_flag = temp[R_TC_BUFM_CH0_SELF_TUNING_FLAG - R_TC_BUFM_CH0_DECIMAL_POINT_POSITION];
	if(scaled_pv)
		*scaled_pv = (int16_t)temp[R_TC_BUFM_CH0_TEMPERATURE_PROCESS_SCALED_VALUE - R_TC_BUFM_CH0_DECIMAL_POINT_POSITION];
}

void r_tc_device::__check_channel_index(int32_t channel_index) const
{
	if(channel_index >= R_TC_DEV_NUM_OF_CHANNEL || channel_index < 0)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} channel_index={} is out of range.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_INVALID_CHANNEL_INDEX, temp);
	}
}

void r_tc_device::__check_alert_index(int32_t alert_index) const
{
	if(alert_index >= 4 || alert_index < 0)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} alert_index={} is out of range.", (uint16_t)_model_identifier, _base, alert_index);
		throw orbment_ex(error_classification_t::orbment, TC_INVALID_ALERT_INDEX, temp);
	}
}

void r_tc_device::__check_channel_control_basic_parameter(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info, R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T cycle_unit) const
{
	bool ret = false;
	switch(cycle_unit)
	{
	case R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T::IN_100MSEC:
		if(__channel_parameters[channel_index].control_basic_param.control_output_period < 5 ||
				__channel_parameters[channel_index].control_basic_param.control_output_period > 1000)
			ret = true;
		break;
	case R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T::IN_SEC:
		if(__channel_parameters[channel_index].control_basic_param.control_output_period < 1 ||
				__channel_parameters[channel_index].control_basic_param.control_output_period > 100)
			ret = true;
		break;
	default:
		ret = true;
	}
	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} control output period={} with cycle unit={} is invalid.",
				(uint16_t)_model_identifier, _base, channel_index,
				__channel_parameters[channel_index].control_basic_param.control_output_period, (uint32_t)cycle_unit);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_limiter_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info, R_TC_CH_CONTROL_MODE_T mode) const
{
	bool ret = false;
	if(mode == R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL)
	{
		if(__channel_parameters[channel_index].limiter.sv_variation_limiter_unit_time < 0 ||
				__channel_parameters[channel_index].limiter.sv_variation_limiter_unit_time > 3600 ||
				__channel_parameters[channel_index].limiter.mv_variation_counter_limit < 0 ||
				__channel_parameters[channel_index].limiter.mv_variation_counter_limit > 1000 ||
				__channel_parameters[channel_index].limiter.mvh_upper_limiter < 0 ||
				__channel_parameters[channel_index].limiter.mvh_upper_limiter > 1050 ||
				__channel_parameters[channel_index].limiter.mv_lower_limiter != 0 ||
				__channel_parameters[channel_index].limiter.mvh_upper_limiter <= __channel_parameters[channel_index].limiter.mv_lower_limiter)
			ret = true;
	}
	else
	{
		if(__channel_parameters[channel_index].limiter.sv_variation_limiter_unit_time < 0 ||
				__channel_parameters[channel_index].limiter.sv_variation_limiter_unit_time > 3600 ||
				__channel_parameters[channel_index].limiter.mv_variation_counter_limit < 0 ||
				__channel_parameters[channel_index].limiter.mv_variation_counter_limit > 1000 ||
				__channel_parameters[channel_index].limiter.mvh_upper_limiter < -50 ||
				__channel_parameters[channel_index].limiter.mvh_upper_limiter > 1050 ||
				__channel_parameters[channel_index].limiter.mv_lower_limiter < -50 ||
				__channel_parameters[channel_index].limiter.mv_lower_limiter > 1050 ||
				__channel_parameters[channel_index].limiter.mvh_upper_limiter <= __channel_parameters[channel_index].limiter.mv_lower_limiter)
			ret = true;
	}
	if(ret == false)
	{
		if(__channel_parameters[channel_index].limiter.sv_upper_limiter > info->upper ||
				__channel_parameters[channel_index].limiter.sv_lower_limiter < info->lower ||
				__channel_parameters[channel_index].limiter.sv_rise_rate_limiter > info->p_scale || __channel_parameters[channel_index].limiter.sv_rise_rate_limiter < 0 ||
				__channel_parameters[channel_index].limiter.sv_drop_rate_limiter > info->p_scale || __channel_parameters[channel_index].limiter.sv_drop_rate_limiter < 0)
			ret = true;
	}
	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} R_TC_CH_LIMITER_SETTING_T.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_rise_completion_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].rise_completion.range < 1 ||
			__channel_parameters[channel_index].rise_completion.range > 100 ||
			__channel_parameters[channel_index].rise_completion.soak < 0 ||
			__channel_parameters[channel_index].rise_completion.soak > 3600)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} R_TC_CH_TEMP_RISE_COMPLETION_SETTING_T.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_sv_adjustment_dead_band(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].sv_adjustment_dead_band < 0 || __channel_parameters[channel_index].sv_adjustment_dead_band > info->p_scale)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} sv_adjustment_dead_band={} is invalid.",
				(uint16_t)_model_identifier, _base, channel_index,
				__channel_parameters[channel_index].sv_adjustment_dead_band);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_pv_primary_delay(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].pv_primary_delay < 0 || __channel_parameters[channel_index].pv_primary_delay > 100)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} pv_primary_delay={} is invalid.",
				(uint16_t)_model_identifier, _base, channel_index,
				__channel_parameters[channel_index].pv_primary_delay);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_sensor_correction_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].sensor_correction.value < info->n_scale ||
			__channel_parameters[channel_index].sensor_correction.value > info->p_scale)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} sensor_correction value={} is invalid.",
				(uint16_t)_model_identifier, _base, channel_index,
				__channel_parameters[channel_index].sensor_correction.value);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_alert_value(int32_t channel_index, int32_t idx, R_TC_CH_ALERT_MODE_T mode, int16_t value, const R_TC_CH_INPUT_INFO_T *info) const
{
	bool ret = false;
	switch(mode)
	{
	case R_TC_CH_ALERT_MODE_T::PV_UPPER_LIMIT_ALERT:
	case R_TC_CH_ALERT_MODE_T::PV_UPPER_LIMIT_ALERT_W:
	case R_TC_CH_ALERT_MODE_T::PV_LOWER_LIMIT_ALERT:
	case R_TC_CH_ALERT_MODE_T::PV_LOWER_LIMIT_ALERT_W:
		if(value < info->lower || value > info->upper)
			ret = true;
		break;
	case R_TC_CH_ALERT_MODE_T::PV_SVM_UPPER_LIMIT_ALERT:
	case R_TC_CH_ALERT_MODE_T::PV_SVM_LOWER_LIMIT_ALERT:
	case R_TC_CH_ALERT_MODE_T::PV_SVM_UPPER_LIMIT_ALERT_W:
	case R_TC_CH_ALERT_MODE_T::PV_SVM_LOWER_LIMIT_ALERT_W:
	case R_TC_CH_ALERT_MODE_T::PV_SVM_UPPER_LIMIT_ALERT_RW:
	case R_TC_CH_ALERT_MODE_T::PV_SVM_LOWER_LIMIT_ALERT_RW:
	case R_TC_CH_ALERT_MODE_T::PV_SV_UPPER_LIMIT_ALERT:
	case R_TC_CH_ALERT_MODE_T::PV_SV_LOWER_LIMIT_ALERT:
	case R_TC_CH_ALERT_MODE_T::PV_SV_UPPER_LIMIT_ALERT_W:
	case R_TC_CH_ALERT_MODE_T::PV_SV_LOWER_LIMIT_ALERT_W:
	case R_TC_CH_ALERT_MODE_T::PV_SV_UPPER_LIMIT_ALERT_RW:
	case R_TC_CH_ALERT_MODE_T::PV_SV_LOWER_LIMIT_ALERT_RW:
		if(value < info->n_scale || value > info->p_scale)
			ret = true;
		break;
	case R_TC_CH_ALERT_MODE_T::PV_SVM_UPPER_LOWER_LIMIT_ALERT:
	case R_TC_CH_ALERT_MODE_T::PV_SVM_WITHIN_RANGE_ALERT:
	case R_TC_CH_ALERT_MODE_T::PV_SVM_UPPER_LOWER_LIMIT_ALERT_W:
	case R_TC_CH_ALERT_MODE_T::PV_SVM_UPPER_LOWER_LIMIT_ALERT_RW:
	case R_TC_CH_ALERT_MODE_T::PV_SV_UPPER_LOWER_LIMIT_ALERT:
	case R_TC_CH_ALERT_MODE_T::PV_SV_WITHIN_RANGE_ALERT:
	case R_TC_CH_ALERT_MODE_T::PV_SV_UPPER_LOWER_LIMIT_ALERT_W:
	case R_TC_CH_ALERT_MODE_T::PV_SV_UPPER_LOWER_LIMIT_ALERT_RW://range 0-fullscale
		if(value < 0 || value > info->p_scale)
			ret = true;
		break;
	case R_TC_CH_ALERT_MODE_T::NO_ALERT:
		break;
	default:
		ret = true;
		break;
	}
	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} alert{} with mode={} is invalid.",
				(uint16_t)_model_identifier, _base, channel_index,
				idx, (uint32_t)mode);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_alert_function_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].alert_function.dead_band < 0 ||
			__channel_parameters[channel_index].alert_function.dead_band > info->p_scale ||
			__channel_parameters[channel_index].alert_function.delay < 0 || __channel_parameters[channel_index].alert_function.delay > 30000)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} alert dead_band={} delay={} is invalid.",
				(uint16_t)_model_identifier, _base, channel_index,
				__channel_parameters[channel_index].alert_function.dead_band, __channel_parameters[channel_index].alert_function.delay);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
	else
	{
		__check_channel_alert_value(channel_index, 0,
				__channel_parameters[channel_index].alert_function.alert0_mode, __channel_parameters[channel_index].alert_function.alert0_value, info);
		__check_channel_alert_value(channel_index, 1,
				__channel_parameters[channel_index].alert_function.alert1_mode, __channel_parameters[channel_index].alert_function.alert1_value, info);
		__check_channel_alert_value(channel_index, 2,
				__channel_parameters[channel_index].alert_function.alert2_mode, __channel_parameters[channel_index].alert_function.alert2_value, info);
		__check_channel_alert_value(channel_index, 3,
				__channel_parameters[channel_index].alert_function.alert3_mode, __channel_parameters[channel_index].alert_function.alert3_value, info);
	}
}

void r_tc_device::__check_channel_moving_averaging_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].number_of_moving_averaging < 2 || __channel_parameters[channel_index].number_of_moving_averaging > 10)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} number_of_moving_averaging={} is invalid.",
				(uint16_t)_model_identifier, _base, channel_index,
				__channel_parameters[channel_index].number_of_moving_averaging);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_heating_cooling_control_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info, R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T cycle_unit) const
{
	bool ret = false;
	switch(cycle_unit)
	{
	case R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T::IN_100MSEC:
		if(__channel_parameters[channel_index].heating_cooling_control.control_cool_output_period < 5 ||
				__channel_parameters[channel_index].heating_cooling_control.control_cool_output_period > 1000)
			ret = true;
		break;
	case R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T::IN_SEC:
		if(__channel_parameters[channel_index].heating_cooling_control.control_cool_output_period < 1 ||
				__channel_parameters[channel_index].heating_cooling_control.control_cool_output_period > 100)
			ret = true;
		break;
	default:
		ret = true;
	}
	if(ret == false)
	{
		if(__channel_parameters[channel_index].heating_cooling_control.mvc_upper_limiter < 0 ||
				__channel_parameters[channel_index].heating_cooling_control.mvc_upper_limiter > 1050 ||
				__channel_parameters[channel_index].heating_cooling_control.control_overlap_dead_band < info->n_scale ||
				__channel_parameters[channel_index].heating_cooling_control.control_overlap_dead_band > info->p_scale)
			ret = true;
	}
	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} R_TC_CH_HEATING_COOLING_CONTROL_SETTING_T.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_pv_scaling_function_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].pv_scaling_function.enable == R_TC_CH_PV_SCALING_FUNCTION_SWITCH_T::ENABLE)
	{
		if(__channel_parameters[channel_index].pv_scaling_function.lower_limit < -32000 ||
				__channel_parameters[channel_index].pv_scaling_function.upper_limit > 32000 ||
				__channel_parameters[channel_index].pv_scaling_function.upper_limit < -32000 ||
				__channel_parameters[channel_index].pv_scaling_function.upper_limit > 32000)
		{
			auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} R_TC_CH_PV_SCALING_SETTING_T.", (uint16_t)_model_identifier, _base, channel_index);
			throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
		}
	}
}

void r_tc_device::__check_channel_pv_rate_alarm_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].pv_rate_alarm.enable == R_TC_CH_FUNCTION_SWITCH_T::ENABLE)
	{
		if(__channel_parameters[channel_index].pv_rate_alarm.cycle < 1 || __channel_parameters[channel_index].pv_rate_alarm.cycle > 6000)
		{
			auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} pv_rate_alarm.cycle={} is invalid.",
							(uint16_t)_model_identifier, _base, channel_index,
							__channel_parameters[channel_index].pv_rate_alarm.cycle);
			throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
		}
	}
}

void r_tc_device::__check_channel_pp_control_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].pp_control.neutral_band < 1 ||
			__channel_parameters[channel_index].pp_control.neutral_band > 100 ||
			__channel_parameters[channel_index].pp_control.motor_time < 5 ||
			__channel_parameters[channel_index].pp_control.motor_time > 1000 ||
			__channel_parameters[channel_index].pp_control.integration_limit < 0 ||
			__channel_parameters[channel_index].pp_control.integration_limit > 2000)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} R_TC_CH_PP_CONTROL_SETTING_T.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_loop_disconnection_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].loop_disconnection_detection.judgement_time < 0 ||
			__channel_parameters[channel_index].loop_disconnection_detection.judgement_time > 7200 ||
			__channel_parameters[channel_index].loop_disconnection_detection.sv_dead_band < 0 ||
			__channel_parameters[channel_index].loop_disconnection_detection.sv_dead_band > info->p_scale)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} R_TC_CH_LOOP_DISCONNECTION_SETTING.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_auto_tuning_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].auto_tuning.error_judgement_time < 1 ||
			__channel_parameters[channel_index].auto_tuning.error_judgement_time > 120 ||
			__channel_parameters[channel_index].auto_tuning.bias < info->n_scale ||
			__channel_parameters[channel_index].auto_tuning.bias > info->p_scale)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} R_TC_CH_AUTO_TUNING_SETTING_T.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_ff_control_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].ff_control.sv_return_adjustment < 0 ||
			__channel_parameters[channel_index].ff_control.sv_return_adjustment > 10 ||
			__channel_parameters[channel_index].ff_control.disturbance_judgment_position < info->n_scale ||
			__channel_parameters[channel_index].ff_control.disturbance_judgment_position > info->p_scale)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} R_TC_CH_FF_CONTROL_SETTING_T.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_simultaneous_rise_setting(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info, R_TC_DEV_CONTROL_MODE_T dev_mode, R_TC_CH_CONTROL_MODE_T ch_mode) const
{
	bool ret = false;
	switch(dev_mode)
	{
	case R_TC_DEV_CONTROL_MODE_T::STANDARD_CONTROL:
		if(__channel_parameters[channel_index].simultaneous_rise.group < 0 ||
				__channel_parameters[channel_index].simultaneous_rise.group > 2)
			ret = true;
		break;
	case R_TC_DEV_CONTROL_MODE_T::NORMAL_MIX_CONTROL:
		if(ch_mode == R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL && (__channel_parameters[channel_index].simultaneous_rise.group < 0 || __channel_parameters[channel_index].simultaneous_rise.group > 1))
			ret = true;
		else if(ch_mode != R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL && __channel_parameters[channel_index].simultaneous_rise.group != 0)
			ret = true;
		break;
	default:
		if(__channel_parameters[channel_index].simultaneous_rise.group != 0)
			ret = true;
	}
	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} R_TC_CH_SIMULTANEOUS_RISE_SETTING_T.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_overshot_suppression_level(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].overshoot_suppression_level < 0 || __channel_parameters[channel_index].overshoot_suppression_level > 4)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} overshoot_suppression_level={} is invalid.",
						(uint16_t)_model_identifier, _base, channel_index,
						__channel_parameters[channel_index].overshoot_suppression_level);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

void r_tc_device::__check_channel_peak_current_suppression_group(int32_t channel_index, const R_TC_CH_INPUT_INFO_T *info) const
{
	if(__channel_parameters[channel_index].peak_current_suppression_group < 0 || __channel_parameters[channel_index].peak_current_suppression_group > 4)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} peak_current_suppression_group={} is invalid.",
						(uint16_t)_model_identifier, _base, channel_index,
						__channel_parameters[channel_index].peak_current_suppression_group);
		throw orbment_ex(error_classification_t::orbment, TC_PARAMETERS_ERROR, temp);
	}
}

R_TC_CH_INPUT_INFO_T r_tc_device::__channel_input_info(R_TC_CH_INPUT_RANGE_T range)
{
	R_TC_CH_INPUT_INFO_T info;
	switch(range)
	{
	case R_TC_CH_INPUT_RANGE_T::R_TC_0_1700_C: info.lower = 0; info.upper = 1700; break;
	case R_TC_CH_INPUT_RANGE_T::R_TC_0_3000_F: info.lower = 0; info.upper = 3000; break;

	case R_TC_CH_INPUT_RANGE_T::K_TC_0_1300_C: info.lower = 0; info.upper = 1300; break;
	case R_TC_CH_INPUT_RANGE_T::K_TC_0_500_C: info.lower = 0; info.upper = 500; break;
	case R_TC_CH_INPUT_RANGE_T::K_TC_0_800_C: info.lower = 0; info.upper = 800; break;
	case R_TC_CH_INPUT_RANGE_T::K_TC_0_400_DC: info.lower = 0; info.upper = 4000; break;
	case R_TC_CH_INPUT_RANGE_T::K_TC_N200_400_DC: info.lower = -2000; info.upper = 4000; break;
	case R_TC_CH_INPUT_RANGE_T::K_TC_0_500_DC: info.lower = 0; info.upper = 5000; break;
	case R_TC_CH_INPUT_RANGE_T::K_TC_0_800_DC: info.lower = 0; info.upper = 8000; break;
	case R_TC_CH_INPUT_RANGE_T::K_TC_N200_1300_DC: info.lower = -2000; info.upper = 13000; break;
	case R_TC_CH_INPUT_RANGE_T::K_TC_0_1000_F: info.lower = 0; info.upper = 1000; break;
	case R_TC_CH_INPUT_RANGE_T::K_TC_0_2400_F: info.lower = 0; info.upper = 2400; break;
	case R_TC_CH_INPUT_RANGE_T::K_TC_0_1000_DF: info.lower = 0; info.upper = 10000; break;

	case R_TC_CH_INPUT_RANGE_T::J_TC_0_1200_C: info.lower = 0; info.upper = 1200; break;
	case R_TC_CH_INPUT_RANGE_T::J_TC_0_500_C: info.lower = 0; info.upper = 500; break;
	case R_TC_CH_INPUT_RANGE_T::J_TC_0_800_C: info.lower = 0; info.upper = 800; break;
	case R_TC_CH_INPUT_RANGE_T::J_TC_0_400_DC: info.lower = 0; info.upper = 4000; break;
	case R_TC_CH_INPUT_RANGE_T::J_TC_0_500_DC: info.lower = 0; info.upper = 5000; break;
	case R_TC_CH_INPUT_RANGE_T::J_TC_0_800_DC: info.lower = 0; info.upper = 8000; break;
	case R_TC_CH_INPUT_RANGE_T::J_TC_N200_1000_DC: info.lower = -2000; info.upper = 10000; break;
	case R_TC_CH_INPUT_RANGE_T::J_TC_0_1000_F: info.lower = 0; info.upper = 1000; break;
	case R_TC_CH_INPUT_RANGE_T::J_TC_0_1600_F: info.lower = 0; info.upper = 1600; break;
	case R_TC_CH_INPUT_RANGE_T::J_TC_0_2100_F: info.lower = 0; info.upper = 2100; break;
	case R_TC_CH_INPUT_RANGE_T::J_TC_0_1000_DF: info.lower = 0; info.upper = 10000; break;

	case R_TC_CH_INPUT_RANGE_T::T_TC_N200_400_C: info.lower = -200; info.upper = 400; break;
	case R_TC_CH_INPUT_RANGE_T::T_TC_0_200_C: info.lower = 0; info.upper = 200; break;
	case R_TC_CH_INPUT_RANGE_T::T_TC_0_400_C: info.lower = 0; info.upper = 400; break;
	case R_TC_CH_INPUT_RANGE_T::T_TC_N200_200_C: info.lower = -200; info.upper = 200; break;
	case R_TC_CH_INPUT_RANGE_T::T_TC_N200_400_DC: info.lower = -2000; info.upper = 4000; break;
	case R_TC_CH_INPUT_RANGE_T::T_TC_0_400_DC: info.lower = 0; info.upper = 4000; break;
	case R_TC_CH_INPUT_RANGE_T::T_TC_N300_400_F: info.lower = -300; info.upper = 400; break;
	case R_TC_CH_INPUT_RANGE_T::T_TC_0_700_F: info.lower = 0; info.upper = 700; break;
	case R_TC_CH_INPUT_RANGE_T::T_TC_0_700_DF: info.lower = 0; info.upper = 7000; break;

	case R_TC_CH_INPUT_RANGE_T::S_TC_0_1700_C: info.lower = 0; info.upper = 1700; break;
	case R_TC_CH_INPUT_RANGE_T::S_TC_0_3000_F: info.lower = 0; info.upper = 3000; break;

	case R_TC_CH_INPUT_RANGE_T::B_TC_0_1800_C: info.lower = 0; info.upper = 1800; break;
	case R_TC_CH_INPUT_RANGE_T::B_TC_0_3000_F: info.lower = 0; info.upper = 3000; break;

	case R_TC_CH_INPUT_RANGE_T::E_TC_0_400_C: info.lower = 0; info.upper = 400; break;
	case R_TC_CH_INPUT_RANGE_T::E_TC_0_1000_C: info.lower = 0; info.upper = 1000; break;
	case R_TC_CH_INPUT_RANGE_T::E_TC_0_700_DC: info.lower = 0; info.upper = 7000; break;
	case R_TC_CH_INPUT_RANGE_T::E_TC_N200_1000_DC: info.lower = -2000; info.upper = 10000; break;
	case R_TC_CH_INPUT_RANGE_T::E_TC_0_1800_F: info.lower = 0; info.upper = 1800; break;

	case R_TC_CH_INPUT_RANGE_T::N_TC_0_1300_C: info.lower = 0; info.upper = 1300; break;
	case R_TC_CH_INPUT_RANGE_T::N_TC_0_1000_DC: info.lower = 0; info.upper = 10000; break;
	case R_TC_CH_INPUT_RANGE_T::N_TC_0_2300_F: info.lower = 0; info.upper = 2300; break;

	case R_TC_CH_INPUT_RANGE_T::U_TC_N200_200_C: info.lower = -200; info.upper = 200; break;
	case R_TC_CH_INPUT_RANGE_T::U_TC_0_400_C: info.lower = 0; info.upper = 400; break;
	case R_TC_CH_INPUT_RANGE_T::U_TC_0_600_DC: info.lower = 0; info.upper = 6000; break;
	case R_TC_CH_INPUT_RANGE_T::U_TC_N300_400_F: info.lower = -300; info.upper = 400; break;
	case R_TC_CH_INPUT_RANGE_T::U_TC_0_700_F: info.lower = 0; info.upper = 700; break;

	case R_TC_CH_INPUT_RANGE_T::L_TC_0_400_C: info.lower = 0; info.upper = 400; break;
	case R_TC_CH_INPUT_RANGE_T::L_TC_0_400_DC: info.lower = 0; info.upper = 4000; break;
	case R_TC_CH_INPUT_RANGE_T::L_TC_0_900_C: info.lower = 0; info.upper = 900; break;
	case R_TC_CH_INPUT_RANGE_T::L_TC_0_900_DC: info.lower = 0; info.upper = 9000; break;
	case R_TC_CH_INPUT_RANGE_T::L_TC_0_800_F: info.lower = 0; info.upper = 800; break;
	case R_TC_CH_INPUT_RANGE_T::L_TC_0_1600_F: info.lower = 0; info.upper = 1600; break;

	case R_TC_CH_INPUT_RANGE_T::PL_TC_0_1200_C: info.lower = 0; info.upper = 1200; break;
	case R_TC_CH_INPUT_RANGE_T::PL_TC_0_2300_F: info.lower = 0; info.upper = 2300; break;

	case R_TC_CH_INPUT_RANGE_T::WR_TC_0_2300_C: info.lower = 0; info.upper = 2300; break;
	case R_TC_CH_INPUT_RANGE_T::WR_TC_0_3000_F: info.lower = 0; info.upper = 3000; break;

	case R_TC_CH_INPUT_RANGE_T::PT100_N200_600_DC: info.lower = -2000; info.upper = 6000; break;
	case R_TC_CH_INPUT_RANGE_T::PT100_N200_200_DC: info.lower = -2000; info.upper = 2000; break;
	case R_TC_CH_INPUT_RANGE_T::PT100_N200_850_DC: info.lower = -2000; info.upper = 8500; break;
	case R_TC_CH_INPUT_RANGE_T::PT100_N300_1100_F: info.lower = -300; info.upper = 1100; break;
	case R_TC_CH_INPUT_RANGE_T::PT100_N300_300_DF: info.lower = -3000; info.upper = 3000; break;

	case R_TC_CH_INPUT_RANGE_T::JPT100_N200_500_DC: info.lower = -2000; info.upper = 5000; break;
	case R_TC_CH_INPUT_RANGE_T::JPT100_N200_200_DC: info.lower = -2000; info.upper = 2000; break;
	case R_TC_CH_INPUT_RANGE_T::JPT100_N200_640_DC: info.lower = -2000; info.upper = 6400; break;
	case R_TC_CH_INPUT_RANGE_T::JPT100_N300_900_F: info.lower = -300; info.upper = 900; break;
	case R_TC_CH_INPUT_RANGE_T::JPT100_N300_300_DF: info.lower = -3000; info.upper = 3000; break;

	case R_TC_CH_INPUT_RANGE_T::AI_0_4000: info.lower = 0; info.upper = 4000; break;
	case R_TC_CH_INPUT_RANGE_T::AI_0_12000: info.lower = 0; info.upper = 12000; break;
	case R_TC_CH_INPUT_RANGE_T::AI_0_16000: info.lower = 0; info.upper = 16000; break;
	case R_TC_CH_INPUT_RANGE_T::AI_0_20000: info.lower = 0; info.upper = 20000; break;
	case R_TC_CH_INPUT_RANGE_T::AI_0_32000: info.lower = 0; info.upper = 32000; break;
	default: info.lower = 0; info.upper = 0;
	}
	info.n_scale = info.lower - info.upper; info.p_scale = info.upper - info.lower;
	return info;
}

R_TC_CH_CONTROL_MODE_T r_tc_device::__channel_control_mode(R_TC_DEV_CONTROL_MODE_T device, int32_t channel_index)
{
	R_TC_CH_CONTROL_MODE_T res;
	switch(device)
	{
	case R_TC_DEV_CONTROL_MODE_T::STANDARD_CONTROL:
		res = R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL;
		break;
	case R_TC_DEV_CONTROL_MODE_T::NORMAL_HEAT_COOL_CONTROL:
		if(channel_index < 2)
			res = R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL;
		else
			res =R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY;
		break;
	case R_TC_DEV_CONTROL_MODE_T::EXPAND_HEAT_COOL_CONTROL:
		res = R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL;
		break;
	case R_TC_DEV_CONTROL_MODE_T::NORMAL_MIX_CONTROL:
		if(channel_index == 0)
			res =R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL;
		else if(channel_index == 1)
			res = R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY;
		else
			res = R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL;
		break;
	case R_TC_DEV_CONTROL_MODE_T::EXPAND_MIX_CONTROL:
		if(channel_index < 2)
			res = R_TC_CH_CONTROL_MODE_T::HEAT_COOL_CONTROL;
		else
			res = R_TC_CH_CONTROL_MODE_T::STANDARD_CONTROL;
		break;
	case R_TC_DEV_CONTROL_MODE_T::NORMAL_POS_PROPORTION_CONTROL:
		if(channel_index < 2)
			res = R_TC_CH_CONTROL_MODE_T::POS_PROPORTION_CONTROL;
		else
			res = R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY;
		break;
	case R_TC_DEV_CONTROL_MODE_T::EXPAND_POS_PROPORTION_CONTROL:
		res = R_TC_CH_CONTROL_MODE_T::POS_PROPORTION_CONTROL;
		break;
	default:
		res = R_TC_CH_CONTROL_MODE_T::TEMPERATURE_INPUT_ONLY;
	}
	return res;
}

bool r_tc_device::ready_flag()
{
	return read_x(R_TC_X_READY_FLAG);
}

}
