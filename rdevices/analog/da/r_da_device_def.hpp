/*
 * r_da_device_def.hpp
 *
 *  Created on: 2026年2月3日
 *      Author: r2h
 */

#ifndef RDEVICES_ANALOG_DA_R_DA_DEVICE_DEF_HPP_
#define RDEVICES_ANALOG_DA_R_DA_DEVICE_DEF_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/r_models.hpp"


using namespace orb_common;

namespace orb_devices
{
#define R_DA_DEV_BIT_SIZE										(16)
#define R_DA_DEV_MAX_NUM_OF_CHANNEL								(8)
#define R_DA_DEV_MAX_NUM_OF_INTERRUPT							(16)

#pragma pack(2)

typedef enum class R_DA_DEV_TYPE: uint32_t
{
	VOLTAGE_OUT						= 0x01,
	CURRENT_OUT						= 0x02,
	MIX_SIGNAL_OUT					= 0x03,
}R_DA_DEV_TYPE_T;

typedef enum R_DA_CH_FUNCTION_SWITCH: uint32_t
{
	ENABLE 							= 0,
	DISABLE 						= 1,
}R_DA_CH_FUNCTION_SWITCH_T;

typedef enum R_DA_CH_SIGNAL_RANGE: uint32_t
{
	OUT_4_20_MA 					= 0x0,
	OUT_0_20_MA 					= 0x1,
	OUT_1_5_V 						= 0x2,
	OUT_0_5_V 						= 0x3,
	OUT_10_10_V 					= 0x4,
	OUT_USER_RANGE_VOLTAGE 			= 0xE,
	OUT_USER_RANGE_CURRENT 			= 0xF,
}R_DA_CH_SIGNAL_RANGE_T;

#define R_DA_SCALE_UPPER_LIMIT						(+32000)
#define R_DA_SCALE_LOWER_LIMIT						(-32000)
/*
 * Set the scaling with the condition "Scaling upper limit value ¡Ù Scaling lower limit value".
 */
typedef struct R_DA_CH_SCALE_SETTING
{
	R_DA_CH_FUNCTION_SWITCH_T						scale_enable;
	int16_t											upper_scale;
	int16_t											lower_scale;
}R_DA_CH_SCALE_SETTING_T;

typedef struct R_DA_CH_ALERT_OUTPUT_SETTING
{
	R_DA_CH_FUNCTION_SWITCH_T						alert_output_enable;
	int16_t											upper_limit_value;
	int16_t											lower_limit_value;
}R_DA_CH_ALERT_OUTPUT_SETTING_T;

#define R_DA_RATE_CONTROL_INCREASE_MAX				(+64000)
#define R_DA_RATE_CONTROL_DECREASE_MAX				(+64000)
typedef struct R_DA_CH_RATE_CONTROL_SETTING
{
	R_DA_CH_FUNCTION_SWITCH_T						rate_control_enable;
	uint16_t										increase_limit_value;
	uint16_t										decrease_limit_value;
}R_DA_CH_RATE_CONTROL_SETTING_T;

typedef struct R_DA_CH_STARTUP_PARAM
{
	R_DA_CH_SIGNAL_RANGE_T							range;
	R_DA_CH_SCALE_SETTING_T							scale_setting;
	R_DA_CH_ALERT_OUTPUT_SETTING_T					alert_output_setting;
	R_DA_CH_RATE_CONTROL_SETTING_T					rate_control_setting;
}R_DA_CH_STARTUP_PARAM_T;


#define R_DA_ERROR_HISTORY_SLOTS_CNT				(16)
#define R_DA_ERROR_HISTORY_SLOT_SIZE_IN_WORD		(10)
typedef struct R_DA_DEV_ERROR_HISTORY_DETAIL
{
	uint16_t					error_code;
	uint16_t					year;
	uint8_t						day;
	uint8_t						month;
	uint8_t						minute;
	uint8_t						hour;
	uint8_t						day_of_the_week;
	uint8_t						second;
	uint16_t					millisecond;
}R_DA_DEV_ERROR_HISTORY_DETAIL_T;


#define R_DA_ALARM_HISTORY_SLOTS_CNT					(16)
#define R_DA_ALARM_HISTORY_SLOT_SIZE_IN_WORD			(10)
typedef struct R_DA_DEV_ALARM_HISTORY_DETAIL
{
	uint16_t					alarm_code;
	uint16_t					year;
	uint8_t						day;
	uint8_t						month;
	uint8_t						minute;
	uint8_t						hour;
	uint8_t						day_of_the_week;
	uint8_t						second;
	uint16_t					millisecond;
}R_DA_DEV_ALARM_HISTORY_DETAIL_T;

#pragma pack()
}


#endif /* RDEVICES_ANALOG_DA_R_DA_DEVICE_DEF_HPP_ */
