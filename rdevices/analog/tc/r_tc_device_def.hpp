/*
 * r_tc_device_def.hpp
 *
 *  Created on: 2026年3月24日
 *      Author: r2h
 */

#ifndef RDEVICES_ANALOG_TC_R_TC_DEVICE_DEF_HPP_
#define RDEVICES_ANALOG_TC_R_TC_DEVICE_DEF_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/r_models.hpp"


using namespace orb_common;

namespace orb_devices
{
#define R_TC_DEV_NUM_OF_CHANNEL										(4)
#define R_TC_DEV_BIT_SIZE											(16)

#pragma pack(2)

typedef enum class R_TC_DEV_FUNCTION_SWITCH : uint32_t
{
	ENABLE 								= 0,
	DISABLE 							= 1,
}R_TC_DEV_FUNCTION_SWITCH_T;

typedef enum class R_TC_CH_FUNCTION_SWITCH : uint32_t
{
	ENABLE 								= 0,
	DISABLE 							= 1,
}R_TC_CH_FUNCTION_SWITCH_T;

typedef union R_TC_DEV_X_STATUS
{
	uint16_t 		device_x_status;
	struct
	{
		uint16_t 	module_ready_flag				: 1;
		uint16_t 	operation_mode					: 1;
		uint16_t 	error_flag						: 1;
		uint16_t 	hardware_error_flag				: 1;
		uint16_t 	ch0_auto_tuning_status			: 1;
		uint16_t 	ch1_auto_tuning_status			: 1;
		uint16_t 	ch2_auto_tuning_status			: 1;
		uint16_t 	ch3_auto_tuning_status			: 1;
		uint16_t 	setting_value_backup_completion	: 1;
		uint16_t 	default_vaule_write_completion	: 1;
		uint16_t 	setting_value_backup_failure	: 1;
		uint16_t 	setting_change_completion		: 1;
		uint16_t 	ch0_alert_flag					: 1;
		uint16_t 	ch1_alert_flag					: 1;
		uint16_t 	ch2_alert_flag					: 1;
		uint16_t 	ch3_alert_flag					: 1;
	};
}R_TC_DEV_X_STATUS_T;

typedef union R_TC_CH_ALERT_DEFINITION
{
	uint16_t 		alert_definition_code;
	struct
	{
		uint16_t	input_range_upper_limit 			: 1;
		uint16_t	input_range_lower_limit 			: 1;
		uint16_t	dummy_bit2 							: 1;
		uint16_t	dummy_bit3 							: 1;
		uint16_t	rate_alarm_upper_limit 				: 1;
		uint16_t	rate_alarm_lower_limit 				: 1;
		uint16_t	dummy_bit6 							: 1;
		uint16_t	dummy_bit7 							: 1;
		uint16_t	alert1 								: 1;
		uint16_t	alert2 								: 1;
		uint16_t	alert3 								: 1;
		uint16_t	alert4 								: 1;
		uint16_t	heater_disconnection 				: 1;
		uint16_t	loop_disconnection 					: 1;
		uint16_t	output_off_time_current_error 		: 1;
		uint16_t	dummy_bit15 						: 1;
	};
}R_TC_CH_ALERT_DEFINITION_T;

typedef union R_TC_CH_SELF_TUNING_FLAG
{
	uint16_t 		slef_tuning_flag;
	struct
	{
		uint16_t	pid_parameter_auto_correction 						: 1;
		uint16_t	simultaneous_rise_parameter_correction 				: 1;
		uint16_t	dummy_bit2 											: 1;
		uint16_t	dummy_bit3 											: 1;
		uint16_t	dummy_bit4 											: 1;
		uint16_t	dummy_bit5 											: 1;
		uint16_t	dummy_bit6 											: 1;
		uint16_t	dummy_bit7 											: 1;
		uint16_t	self_tuning_disable_status 							: 1;
		uint16_t	simultaneous_rise_parameter_correction_error 		: 1;
		uint16_t	self_tuning_error 									: 1;
		uint16_t	dummy_bit11 										: 1;
		uint16_t	dummy_bit12 										: 1;
		uint16_t	dummy_bit13 										: 1;
		uint16_t	dummy_bit14 										: 1;
		uint16_t	dummy_bit15 										: 1;
	};
}R_TC_CH_SELF_TUNING_FLAG_T;

typedef union R_TC_CH_SIMULTANEOUS_RISE_PARAM_FLAG
{
	uint16_t 		simultaneous_rise_parameter_flag;
	struct
	{
		uint16_t	simultaneous_rise_parameter_calculation_completion 					: 1;
		uint16_t	simultaneous_rise_parameter_calculation_error 						: 1;
		uint16_t	simultaneous_rise_parameter_calculation_disable 					: 1;
		uint16_t	dummy_bit3 															: 1;
		uint16_t	dummy_bit4 															: 1;
		uint16_t	dummy_bit5 															: 1;
		uint16_t	dummy_bit6 															: 1;
		uint16_t	dummy_bit7 															: 1;
		uint16_t	dummy_bit8 															: 1;
		uint16_t	dummy_bit9 															: 1;
		uint16_t	dummy_bit10 														: 1;
		uint16_t	dummy_bit11 														: 1;
		uint16_t	dummy_bit12 														: 1;
		uint16_t	dummy_bit13 														: 1;
		uint16_t	dummy_bit14 														: 1;
		uint16_t	dummy_bit15 														: 1;
	};
}R_TC_CH_SIMULTANEOUS_RISE_PARAM_FLAG_T;


typedef union R_TC_CH_FF_VALUE_TUNING_FLAG
{
	uint16_t 		ff_value_tuning_flag;
	struct
	{
		uint16_t	ff_value_is_automatically_set 	: 1;
		uint16_t	ff_value_tuning_start 			: 1;
		uint16_t	dummy_bit2 						: 1;
		uint16_t	dummy_bit3 						: 1;
		uint16_t	dummy_bit4 						: 1;
		uint16_t	dummy_bit5 						: 1;
		uint16_t	dummy_bit6 						: 1;
		uint16_t	dummy_bit7 						: 1;
		uint16_t	ff_value_tuning_error 			: 1;
		uint16_t	dummy_bit9 						: 1;
		uint16_t	dummy_bit10 					: 1;
		uint16_t	dummy_bit11 					: 1;
		uint16_t	dummy_bit12 					: 1;
		uint16_t	dummy_bit13 					: 1;
		uint16_t	dummy_bit14 					: 1;
		uint16_t	dummy_bit15 					: 1;
	};
}R_TC_CH_FF_VALUE_TUNING_FLAG_T;

typedef union R_TC_DEV_CHANNEL_ENABLE_MASK
{
	struct
	{
		uint8_t	enable_channel_0 : 1;
		uint8_t	enable_channel_1 : 1;
		uint8_t	enable_channel_2 : 1;
		uint8_t	enable_channel_3 : 1;
	};
	uint8_t enable_mask_value;
}R_TC_DEV_CHANNEL_ENABLE_MASK_T;


typedef enum class R_TC_CH_INPUT_RANGE : uint32_t
{
	R_TC_0_1700_C					= 1,
	R_TC_0_3000_F					= 105,

	K_TC_0_1300_C					= 2,
	K_TC_0_500_C					= 11,
	K_TC_0_800_C					= 12,
	K_TC_0_400_DC					= 36,
	K_TC_N200_400_DC				= 38,
	K_TC_0_500_DC					= 40,
	K_TC_0_800_DC					= 41,
	K_TC_N200_1300_DC				= 49,
	K_TC_0_1000_F					= 100,
	K_TC_0_2400_F					= 101,
	K_TC_0_1000_DF					= 130,

	J_TC_0_1200_C					= 3,
	J_TC_0_500_C					= 13,
	J_TC_0_800_C					= 14,
	J_TC_0_400_DC					= 37,
	J_TC_0_500_DC					= 42,
	J_TC_0_800_DC					= 43,
	J_TC_N200_1000_DC				= 50,
	J_TC_0_1000_F					= 102,
	J_TC_0_1600_F					= 103,
	J_TC_0_2100_F					= 104,
	J_TC_0_1000_DF					= 131,

	T_TC_N200_400_C					= 4,
	T_TC_0_200_C					= 19,
	T_TC_0_400_C					= 20,
	T_TC_N200_200_C					= 21,
	T_TC_N200_400_DC				= 39,
	T_TC_0_400_DC					= 45,
	T_TC_N300_400_F					= 110,
	T_TC_0_700_F					= 109,
	T_TC_0_700_DF					= 132,

	S_TC_0_1700_C					= 15,
	S_TC_0_3000_F					= 106,

	B_TC_0_1800_C					= 16,
	B_TC_0_3000_F					= 107,

	E_TC_0_400_C					= 17,
	E_TC_0_1000_C					= 18,
	E_TC_0_700_DC					= 44,
	E_TC_N200_1000_DC				= 51,
	E_TC_0_1800_F					= 108,

	N_TC_0_1300_C					= 22,
	N_TC_0_1000_DC					= 52,
	N_TC_0_2300_F					= 111,

	U_TC_N200_200_C					= 26,
	U_TC_0_400_C					= 25,
	U_TC_0_600_DC					= 46,
	U_TC_N300_400_F					= 115,
	U_TC_0_700_F					= 114,

	L_TC_0_400_C					= 27,
	L_TC_0_400_DC					= 47,
	L_TC_0_900_C					= 28,
	L_TC_0_900_DC					= 48,
	L_TC_0_800_F					= 116,
	L_TC_0_1600_F					= 117,

	PL_TC_0_1200_C					= 23,
	PL_TC_0_2300_F					= 112,

	WR_TC_0_2300_C					= 24,
	WR_TC_0_3000_F					= 113,

	PT100_N200_600_DC				= 7,
	PT100_N200_200_DC				= 8,
	PT100_N200_850_DC				= 54,
	PT100_N300_1100_F				= 141,
	PT100_N300_300_DF				= 143,

	JPT100_N200_500_DC				= 5,
	JPT100_N200_200_DC				= 6,
	JPT100_N200_640_DC				= 53,
	JPT100_N300_900_F				= 140,
	JPT100_N300_300_DF				= 142,



	AI_0_4000						= 201,
	AI_0_12000						= 202,
	AI_0_16000						= 203,
	AI_0_20000						= 204,
	AI_0_32000						= 205,

	INVALID_INPUT_RANGE				= 0x10000000
}R_TC_CH_INPUT_RANGE_T;

typedef struct R_TC_CH_INPUT_INFO
{
	int16_t										lower;
	int16_t										upper;
	int16_t										n_scale;
	int16_t										p_scale;
}R_TC_CH_INPUT_INFO_T;

typedef enum class R_TC_CH_AT_MODE_SELECTION : uint32_t
{
	STANADARD_MODE 				= 0x00,
	HIGH_RESPONSE_MODE 			= 0x01
}R_TC_CH_AT_MODE_SELECTION_T;

typedef enum class R_TC_CHA_SIMULTANEOUS_RISE_STATUS : uint32_t
{
	IN_PROCESS					= 0x01,
	NOT_IN_PROCESS				= 0x00
}R_TC_CH_SIMULTANEOUS_RISE_STATUS_T;

typedef enum class R_TC_CH_FF_CONTROL_FORCED_START_STATUS : uint32_t
{
	STOP						= 0x00,
	IN_PROGRESS					= 0x01
}R_TC_CH_FF_CONTROL_FORCED_START_STATUS_T;

typedef enum class R_TC_CH_FF_CONTROL_FORCED_START_SIGNAL : uint32_t
{
	DISABLE						= 0x00,
	ENABLE						= 0x01,
}R_TC_CH_FF_CONTROL_FORCED_START_SIGNAL_T;

#define R_TC_FEED_FORWARD_VALUE_MAX							(+1000)
#define R_TC_FEED_FORWARD_VALUE_MIN							(-1000)

typedef enum class R_TC_CH_FF_TUNING_SELECTION : uint32_t
{
	MANUAL_SETTING				= 0x00,
	AUTO_SETTING				= 0x01,
}R_TC_CH_FF_TUNING_SELECTION_T;

typedef enum class R_TC_DEV_TYPE : uint32_t
{
	RT4 						= 0x01,
	RT4_BW						= 0x02,
	RT2_TT2 					= 0x03,
	RT2_TT2_BW					= 0x04
}R_TC_DEV_TYPE_T;

typedef enum class R_TC_DEV_CONTROL_MODE : uint32_t
{
	STANDARD_CONTROL					= 0x00,
	NORMAL_HEAT_COOL_CONTROL			= 0x01,
	EXPAND_HEAT_COOL_CONTROL			= 0x02,
	NORMAL_MIX_CONTROL					= 0x03,
	EXPAND_MIX_CONTROL					= 0x04,
	NORMAL_POS_PROPORTION_CONTROL		= 0x05,
	EXPAND_POS_PROPORTION_CONTROL		= 0x06,

	INVALID_CONTROL_MODE				= 0xFF,

}R_TC_DEV_CONTROL_MODE_T;

typedef enum class R_TC_CH_CONTROL_MODE : uint32_t
{
	STANDARD_CONTROL					= 0x00,
	HEAT_COOL_CONTROL					= 0x01,
	POS_PROPORTION_CONTROL				= 0x02,
	TEMPERATURE_INPUT_ONLY				= 0x80,

	INVALID_CONTROL_MODE					= 0xFF,
}R_TC_CH_CONTROL_MODE_T;

typedef enum class R_TC_DEV_SAMPLE_CYCLE : uint32_t
{
	AT_500 								= 0x00,
	AT_250 								= 0x01,
}R_TC_DEV_SAMPLE_CYCLE_T;


typedef enum class R_TC_DEV_OPERATION_MODE : uint32_t
{
	SETTING_MODE						= 0x00,
	OPERATION_MODE						= 0x01,
}R_TC_DEV_OPERATION_MODE_T;


typedef enum class R_TC_CH_MV_MODE : uint32_t
{
	AUTOMATIC_MV_MODE					= 0x00,
	MANUAL_MV_MODE						= 0x01,
}R_TC_CH_MV_MODE_T;

#define R_TC_STANDARD_CONTROL_MV_UP_LIMIT				(1050)
#define R_TC_STANDARD_CONTROL_MV_LOW_LIMIT				(-50)
#define R_TC_HEAT_COOL_CONTROL_MV_UP_LIMIT				(1050)
#define R_TC_HEAT_COOL_CONTROL_MV_LOW_LIMIT				(-1050)

typedef enum class R_TC_CH_AUTO_TUNING_STATUS : uint32_t
{
	EXECUTING							= 0x01,
	NOT_EXECUTED						= 0x00,
}R_TC_CH_AUTO_TUNING_STATUS_T;

typedef enum class R_TC_CH_DECIMAL_POINT_POSITION : uint32_t
{
	NO_DECIMAL_POINT					= 0x00,
	FIRST_DECIMAL_POINT					= 0x01,

}R_TC_CH_DECIMAL_POINT_POSITION_T;

#define R_TC_ERROR_HISTORY_SLOTS_CNT					(16)
#define R_TC_ERROR_HISTORY_SLOT_SIZE_IN_WORD			(10)
typedef struct R_TC_DEV_ERROR_HISTORY_DETAIL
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
}R_TC_DEV_ERROR_HISTORY_DETAIL_T;


#define R_TC_ALARM_HISTORY_SLOTS_CNT					(16)
#define R_TC_ALARM_HISTORY_SLOT_SIZE_IN_WORD			(10)
typedef struct R_TC_DEV_ALARM_HISTORY_DETAIL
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
}R_TC_DEV_ALARM_HISTORY_DETAIL_T;

typedef enum class R_TC_DEV_COLD_JUNCTION : uint32_t
{
	STANDARD_COLD_JUNCTION_COMPENSATION				= 0x00,
	CONVERTER_COLD_JUNCTION_COMPENSATION			= 0x01,
	WITHOUT_COLD_JUNCTION_COMPENSATION				= 0x02,
}R_TC_DEV_COLD_JUNCTION_T;

#define R_TC_CONTROL_OUTPUT_CYCLE_MIN					(0.5)
#define R_TC_CONTROL_OUTPUT_CYCLE_MAX					(100.0)

typedef enum class R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT : uint32_t
{
	IN_SEC											= 0x00,
	IN_100MSEC										= 0x01,
}R_TC_DEV_CONTROL_OUTPUT_CYCLE_UNIT_T;

typedef enum class R_TC_CH_CONTROL_RESPONSE : uint32_t
{
	SLOW											= 0x00,
	NORMAL											= 0x01,
	FAST											= 0x02,
}R_TC_CH_CONTROL_RESPONSE_T;

typedef enum class R_TC_CH_STOP_MODE : uint32_t
{
	STOP											= 0x00,
	MONITOR											= 0x01,
	ALERT											= 0x02,
}R_TC_CH_STOP_MODE_T;


typedef enum class R_TC_CH_HOLD_CLEAR_FUNCTION : uint32_t
{
	HOLD_FLAG										= 0x01,
	CLEAR_FLAG										= 0x00,
}R_TC_CH_HOLD_CLEAR_FUNCTION_T;

typedef struct R_TC_CH_CONTROL_BASIC_PARAM
{
	R_TC_CH_HOLD_CLEAR_FUNCTION_T					hold;
	R_TC_CH_INPUT_RANGE_T							range;
	int16_t											control_output_period; //default 30.0s range 0.5s-100.0s
	R_TC_CH_CONTROL_RESPONSE_T						control_response_param;
	R_TC_CH_STOP_MODE_T								stop_mode;
}R_TC_CH_CONTROL_BASIC_PARAM_T;

typedef enum class R_TC_CH_ACTION_MODE : uint32_t
{
	DIRECT											= 0x00,
	REVERSE											= 0x01,
}R_TC_CH_ACTION_MODE_T;

typedef struct R_TC_CH_LIMITER_SETTING
{
	int16_t											sv_upper_limiter; //default tc1300/rtd6000
	int16_t											sv_lower_limiter; //default tc0/rtd-2000
	int16_t											sv_rise_rate_limiter; //default Disable(0) range 0-full scale
	int16_t											sv_drop_rate_limiter; //default Disable(0) range 0-full scale
	int16_t											sv_variation_limiter_unit_time; //default 0(60s) range 1-3600
	int16_t											mvh_upper_limiter; //default 1000 range -50-1050/0-1050 mv_upper_limiter > mv_lower_limiter
	int16_t											mv_lower_limiter; //default 0 range -50-1050 mv_upper_limiter > mv_lower_limiter when heating cooling == 0

	int16_t											mv_variation_counter_limit; //default 0 range 0-1000
}R_TC_CH_LIMITER_SETTING_T;

typedef struct R_TC_CH_TEMP_RISE_COMPLETION_SETTING
{
	int16_t											range; //default 1 range 1-100
	int16_t 										soak; //defalut 0(min) range 0-3600(min)
}R_TC_CH_TEMP_RISE_COMPLETION_SETTING_T;

typedef enum class R_TC_CH_SENSOR_CORRECTION_METHOD : uint32_t
{
	ONE_POINT_CORRECTION 							= 0x00,
	//WO_POINT_CORRECTION			= 0x01, //Not support yet
}R_TC_CH_SENSOR_CORRECTION_METHOD_T;

typedef struct R_TC_CH_SENSOR_CORRECTION_SETTING
{
	R_TC_CH_FUNCTION_SWITCH_T						enable;
	R_TC_CH_SENSOR_CORRECTION_METHOD_T 				method;
	int16_t											value; //default 0 range -full scale-full scale
}R_TC_CH_SENSOR_CORRECTION_SETTING_T;

typedef enum class R_TC_CH_ALERT_MODE : uint32_t
{
	NO_ALERT						 				= 0x00,

	PV_UPPER_LIMIT_ALERT							= 0x01,//value within the temperature measuring range of input range
	PV_LOWER_LIMIT_ALERT							= 0x02,//value within the temperature measuring range of input range
	PV_SVM_UPPER_LIMIT_ALERT						= 0x03,//range -full scale-full scale
	PV_SVM_LOWER_LIMIT_ALERT						= 0x04,//range -full scale-full scale
	PV_SVM_UPPER_LOWER_LIMIT_ALERT					= 0x05,//range 0-fullscale
	PV_SVM_WITHIN_RANGE_ALERT						= 0x06,//range 0-fullscale

	PV_UPPER_LIMIT_ALERT_W							= 0x07,//value within the temperature measuring range of input range
	PV_LOWER_LIMIT_ALERT_W							= 0x08,//value within the temperature measuring range of input range
	PV_SVM_UPPER_LIMIT_ALERT_W						= 0x09,//range -full scale-full scale
	PV_SVM_LOWER_LIMIT_ALERT_W						= 0x0A,//range -full scale-full scale
	PV_SVM_UPPER_LOWER_LIMIT_ALERT_W				= 0x0B,//range 0-fullscale

	PV_SVM_UPPER_LIMIT_ALERT_RW						= 0x0C,//range -full scale-full scale
	PV_SVM_LOWER_LIMIT_ALERT_RW						= 0x0D,//range -full scale-full scale
	PV_SVM_UPPER_LOWER_LIMIT_ALERT_RW				= 0x0E,//range 0-fullscale

	PV_SV_UPPER_LIMIT_ALERT							= 0x0F,//range -full scale-full scale
	PV_SV_LOWER_LIMIT_ALERT							= 0x10,//range -full scale-full scale
	PV_SV_UPPER_LOWER_LIMIT_ALERT					= 0x11,//range 0-fullscale
	PV_SV_WITHIN_RANGE_ALERT						= 0x12,//range 0-fullscale

	PV_SV_UPPER_LIMIT_ALERT_W						= 0x13,//range -full scale-full scale
	PV_SV_LOWER_LIMIT_ALERT_W						= 0x14,//range -full scale-full scale
	PV_SV_UPPER_LOWER_LIMIT_ALERT_W					= 0x15,//range 0-fullscale

	PV_SV_UPPER_LIMIT_ALERT_RW						= 0x16,//range -full scale-full scale
	PV_SV_LOWER_LIMIT_ALERT_RW						= 0x17,//range -full scale-full scale
	PV_SV_UPPER_LOWER_LIMIT_ALERT_RW				= 0x18,//range 0-fullscale


}R_TC_CH_ALERT_MODE_T;

typedef struct R_TC_CH_ALERT_FUNCTION_SETTING
{
	int16_t											dead_band; //default 5 range 0-full scale
	int16_t											delay; //default 0 range 0-30000(times)
	R_TC_CH_ALERT_MODE_T							alert0_mode; //default R_TC_CH_NO_ALERT
	R_TC_CH_ALERT_MODE_T							alert1_mode;
	R_TC_CH_ALERT_MODE_T							alert2_mode;
	R_TC_CH_ALERT_MODE_T							alert3_mode;
	int16_t											alert0_value;
	int16_t											alert1_value;
	int16_t											alert2_value;
	int16_t											alert3_value;
}R_TC_CH_ALERT_FUNCTION_SETTING_T;

typedef enum class R_TC_CH_DERIVATIVE_ACTION : uint32_t
{
	MEASURED_VALUE									= 0x00,
	DEVIATION										= 0x01,
}R_TC_CH_DERIVATIVE_ACTION_T;

typedef enum class R_TC_CH_TEMPERATURE_CONVERSION : uint32_t
{
	NOT_USED										= 0x00,
	RUSED											= 0x01,
}R_TC_CH_TEMPERATURE_CONVERSION_T;

typedef enum class R_TC_CH_COOLING_METHOD : uint32_t
{
	AIR												= 0x00,
	WATER											= 0x01,
	LINEAR											= 0x03,
}R_TC_CH_COOLING_METHOD_T;

typedef struct R_TC_CH_HEATING_COOLING_CONTROL_SETTING
{
	R_TC_CH_TEMPERATURE_CONVERSION_T				temperature_conversion; //default R_TC_CH_TEMPERATURE_CONVERSION_NOT_USED
	uint16_t										control_cool_output_period; //default 30.0s range 0.5s-100.0s
	int16_t											mvc_upper_limiter; //default 1000 range 0-1050
	R_TC_CH_COOLING_METHOD_T						cooling_method; //default R_TC_CH_COOLING_METHOD_AIR
	int16_t 										control_overlap_dead_band; //default 0 range -full scale-full scale
}R_TC_CH_HEATING_COOLING_CONTROL_SETTING_T;

typedef enum class R_TC_CH_PV_SCALING_FUNCTION_SWITCH : uint32_t
{
	ENABLE											= 0x01,
	DISABLE											= 0x00,
}R_TC_CH_PV_SCALING_FUNCTION_SWITCH_T;

typedef struct R_TC_CH_PV_SCALING_SETTING
{
	R_TC_CH_PV_SCALING_FUNCTION_SWITCH_T			enable;
	int16_t											upper_limit; //default 0 range -32000-32000
	int16_t											lower_limit; //default 0 range -32000-32000
}R_TC_CH_PV_SCALING_SETTING_T;

typedef enum class R_TC_CH_SELF_TUNING_MODE : uint32_t
{
	DO_NOT_RUN										= 0x00,
	PID_ONLY										= 0x01,
	STR_ONLY										= 0x02,
	PID_STR											= 0x03,
	PID_VIBRATION									= 0x04,
}R_TC_CH_SELF_TUNING_MODE_T;

typedef struct R_TC_CH_PV_RATE_ALARM_SETTING
{
	R_TC_CH_FUNCTION_SWITCH_T						enable;
	int16_t											cycle; //default 1 range 1-6000
	int16_t											upper_limit; //default 0
	int16_t											lower_limit; //default 0
}R_TC_CH_PV_RATE_ALARM_SETTING_T;

typedef enum class R_TC_CH_PP_CONTROL_STOP_OPERATION : uint32_t
{
	CLOSE_OFF_OPEN_OFF								= 0x00,
	CLOSE_ON_OPEN_OFF								= 0x01,
	CLOSE_OFF_OPEN_ON								= 0x02,
}R_TC_CH_PP_CONTROL_STOP_OPERATION_T;

typedef struct R_TC_CH_PP_CONTROL_SETTING
{
	int16_t											neutral_band; //default 20 range 1-100(0.1-10.0%)
	int16_t											motor_time; //default 10 range 5-1000(s)
	int16_t											integration_limit; //default 1500 range 0-2000(0.0 to 200.0%)
	R_TC_CH_PP_CONTROL_STOP_OPERATION_T				stop_operation; //default R_TC_CH_PP_CONTROL_STOP_CLOSE_OFF_OPEN_OFF
}R_TC_CH_PP_CONTROL_SETTING_T;

typedef struct R_TC_CH_LOOP_DISCONNECTION_SETTING
{
	int16_t											sv_dead_band;//default 0 range 0-full scale
	int16_t											judgement_time;//default 480s range 0-7200s
}R_TC_CH_LOOP_DISCONNECTION_SETTING_T;

typedef enum class R_TC_CH_AT_LOOP_DISCONNECTION : uint32_t
{
	DISABLE											= 0x00,
	ENABLE											= 0x01,
}R_TC_CH_AT_LOOP_DISCONNECTION_T;

typedef enum class R_TC_CH_AT_AUTO_PID_BACKUP : uint32_t
{
	DISABLE											= 0x00,
	ENABLE											= 0x01,
}R_TC_CH_AT_AUTO_PID_BACKUP_T;

typedef struct R_TC_CH_AUTO_TUNING_SETTING
{
	R_TC_CH_AT_MODE_SELECTION_T						mode;//default R_TC_CH_AT_STANADARD_MODE
	int16_t											error_judgement_time;//defalut 120 range 1-120min
	R_TC_CH_AT_LOOP_DISCONNECTION_T					detection_loop_disconnection; //default R_TC_CH_AT_LOOP_DISCONNECTION_DISABLE
	int16_t											bias; //default 0 range -full scale-full scale
	R_TC_CH_AT_AUTO_PID_BACKUP_T					auto_backup;//default R_TC_CH_AT_AUTO_PID_BACKUP_DISABLE
}R_TC_CH_AUTO_TUNING_SETTING_T;

typedef struct R_TC_CH_FF_CONTROL_SETTING
{
	int16_t											disturbance_judgment_position;//default 0 range -full scale-full scale
	int16_t											sv_return_adjustment;//default 0 range 0-10
}R_TC_CH_FF_CONTROL_SETTING_T;


typedef enum class R_TC_CH_SIMULTANEOUS_RISE_AT_MODE : uint32_t
{
	NORMAL_AUTO_TUNING								= 0x00,
	SIMULTANEOUS_RISE_AT							= 0x01,
}R_TC_CH_SIMULTANEOUS_RISE_AT_MODE_T;

typedef struct R_TC_CH_SIMULTANEOUS_RISE_SETTING
{
	R_TC_CH_SIMULTANEOUS_RISE_AT_MODE_T				at_mode; //default R_TC_CH_NORMAL_AUTO_TUNING
	int16_t											group;//default 0
}R_TC_CH_SIMULTANEOUS_RISE_SETTING_T;

typedef struct R_TC_CH_STARTUP_PARAM
{
	R_TC_CH_CONTROL_BASIC_PARAM_T					control_basic_param;
	R_TC_CH_ACTION_MODE_T							mv_action_mode;
	R_TC_CH_LIMITER_SETTING_T						limiter;
	R_TC_CH_TEMP_RISE_COMPLETION_SETTING_T			rise_completion;
	int16_t											sv_adjustment_dead_band; // default 5 range 0-full scale
	int16_t											pv_primary_delay; //default 0 range 0-100
	R_TC_CH_SENSOR_CORRECTION_SETTING_T				sensor_correction;
	R_TC_CH_ALERT_FUNCTION_SETTING_T				alert_function;
	R_TC_CH_DERIVATIVE_ACTION_T						derivative_action; // default Measured value derivation
	int16_t											number_of_moving_averaging; // default 2 range 2-10(times)
	R_TC_CH_HEATING_COOLING_CONTROL_SETTING_T		heating_cooling_control;
	R_TC_CH_PV_SCALING_SETTING_T					pv_scaling_function;
	R_TC_CH_SELF_TUNING_MODE_T						selftuning_mode;
	R_TC_CH_PV_RATE_ALARM_SETTING_T					pv_rate_alarm;
	R_TC_CH_PP_CONTROL_SETTING_T					pp_control;
	R_TC_CH_LOOP_DISCONNECTION_SETTING				loop_disconnection_detection;
	R_TC_CH_AUTO_TUNING_SETTING_T					auto_tuning;
	R_TC_CH_FF_CONTROL_SETTING_T					ff_control;
	R_TC_CH_SIMULTANEOUS_RISE_SETTING_T				simultaneous_rise;
	int16_t											overshoot_suppression_level;//default 0 range 0-4
	int16_t											peak_current_suppression_group;// default 0 range 0-4
}R_TC_CH_STARTUP_PARAM_T;

typedef enum class R_TC_DEV_AUTOMATIC_SETTING : uint32_t
{
	DISABLE											= 0x00,
	ENABLE											= 0x01,
}R_TC_DEV_AUTOMATIC_SETTING_T;

typedef enum class R_TC_DEV_PID_CONTINUATION_FLAG : uint32_t
{
	STOP											= 0x00,
	CONTINUE										= 0x01,
}R_TC_DEV_PID_CONTINUATION_FLAG_T;

typedef enum class R_TC_DEV_MV_RESOLUTION : uint32_t
{
	_4000											= 0x00,
	_12000											= 0x01,
	_16000											= 0x02,
	_20000											= 0x03,
	_32000											= 0x04,

}R_TC_DEV_MV_RESOLUTION_T;

#pragma pack()
}
#endif /* RDEVICES_ANALOG_TC_R_TC_DEVICE_DEF_HPP_ */
