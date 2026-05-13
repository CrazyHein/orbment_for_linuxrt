/*
 * r_ti_device_def.hpp
 *
 *  Created on: 2026年2月4日
 *      Author: r2h
 */

#ifndef RDEVICES_ANALOG_TI_R_TI_DEVICE_DEF_HPP_
#define RDEVICES_ANALOG_TI_R_TI_DEVICE_DEF_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/r_models.hpp"


using namespace orb_common;

namespace orb_devices
{
#pragma pack(2)

#define R_TI_DEV_MAX_NUM_OF_CHANNEL									(8)
#define R_TI_DEV_BIT_SIZE											(16)

typedef enum class R_TI_CH_FUNCTION_SWITCH : uint32_t
{
	ENABLE 								= 0,
	DISABLE 							= 1,
}R_TI_CH_FUNCTION_SWITCH_T;

typedef enum class R_TI_DEV_TYPE : uint32_t
{
	THERMOCOUPLE_IN						= 0x01,
	RTD_IN								= 0x02,
}R_TI_DEV_TYPE_T;

typedef enum class R_TI_DEV_COLD_JUNCTION : uint32_t
{
	WITH								= 0x00,
	WITHOUT								= 0x01,
}R_TI_DEV_COLD_JUNCTION_T;

typedef enum class R_TI_CH_CONVERSION_AT_DISCONNECTION : uint32_t
{
	UPSCALE								= 0x00,
	DOWNSCALE							= 0x01,
	ANY_VALUE							= 0x02,
	VALUE_BEFORE_DISCONNECTION			= 0x03,
}R_TI_CH_CONVERSION_AT_DISCONNECTION_T;

typedef enum class R_TI_CH_SIGNAL_RANGE : uint32_t
{
	THERMOCOUPLE_K 						= 0x0,
	THERMOCOUPLE_E 						= 0x1,
	THERMOCOUPLE_J 						= 0x2,
	THERMOCOUPLE_T 						= 0x3,
	THERMOCOUPLE_B 						= 0x4,
	THERMOCOUPLE_R 						= 0x5,
	THERMOCOUPLE_S 						= 0x6,
	THERMOCOUPLE_N 						= 0x7,

	RTD_PT100_N200_P850 				= 0x0,
	RTD_PT100_N20_P120 					= 0x1,
	RTD_JPT100_N180_P600 				= 0x2,
	RTD_JPT100_N20_P120 				= 0x3,
	RTD_PT100_0_P200 					= 0x4,
	RTD_JPT100_0_P200 					= 0x5,
	RTD_NI100_N60_P250 					= 0x8,
	RTD_PT50_N200_P650 					= 0x9,
}R_TI_CH_SIGNAL_RANGE_T;

typedef enum class R_TI_CH_AVERAGE_METHOD : uint32_t
{
	SAMPLING_PROCESSING					= 0,
	TIME_AVERAGING_PROCESSING			= 1,
	COUNT_AVERAGING_PROCESSING			= 2,
	MOVING_AVERAGING_PROCESSING			= 3,
	PRIMARY_DELAY_FLITER				= 4,
}R_TI_CH_AVERAGE_METHOD_T;

#define R_TI_TIME_AVERAGE_DATA_MIN			(40)
#define R_TI_TIME_AVERAGE_DATA_MAX			(5000)
#define R_TI_COUNT_AVERAGE_DATA_MIN			(4)
#define R_TI_COUNT_AVERAGE_DATA_MAX			(500)
#define R_TI_MOVING_AVERAGE_DATA_MIN		(2)
#define R_TI_MOVING_AVERAGE_DATA_MAX		(200)
#define R_TI_FILTER_AVERAGE_DATA_MIN		(1)
#define R_TI_FILTER_AVERAGE_DATA_MAX		(500)
typedef union R_TI_CH_AVERAGE_METHOD_RELATED_DATA
{
	uint16_t		time_average;//2-5000ms
	uint16_t		count_average;//4-62500times
	uint16_t		moving_average;//2-1000times
	uint16_t		primary_delay_fliter;//1-500times
	uint16_t		average_constant;
}R_TI_CH_AVERAGE_METHOD_RELATED_DATA_T;

typedef struct R_TI_CH_CONV_METHOD_SETTING
{
	R_TI_CH_AVERAGE_METHOD_T					method;
	R_TI_CH_AVERAGE_METHOD_RELATED_DATA_T		data;
}R_TI_CH_CONV_METHOD_SETTING_T;

typedef struct R_TI_CH_SCALE_SETTING
{
	R_TI_CH_FUNCTION_SWITCH_T		scale_enable;
	int16_t							scale_range_upper_scale;
	int16_t							scale_range_lower_scale;
	int16_t							scale_width_upper_scale;
	int16_t							scale_width_lower_scale;
}R_TI_CH_SCALE_SETTING_T;

#define R_TI_RATE_ALARM_DETECTION_CYCLE_MIN	(1)
#define R_TI_RATE_ALARM_DETECTION_CYCLE_MAX	(32000)
typedef struct R_TI_CH_ALARM_SETTING
{
	struct
	{
		R_TI_CH_FUNCTION_SWITCH_T	alarm_enable;
		int16_t						alarm_upper_upper_limit;
		int16_t						alarm_upper_lower_limit;
		int16_t						alarm_lower_upper_limit;
		int16_t						alarm_lower_lower_limit;
	}process_alarm_setting;
	struct
	{
		R_TI_CH_FUNCTION_SWITCH_T	alarm_enable;
		int16_t						alarm_detection_cycle_in_times;
		int16_t						alarm_upper_limit;
		int16_t						alarm_lower_limit;
	}rate_alarm_setting;
}R_TI_CH_ALARM_SETTING_T;

typedef struct R_TI_CH_DISCONNECTION_DETECTION_SETTING
{
	R_TI_CH_FUNCTION_SWITCH_T					detection_enable;
	R_TI_CH_CONVERSION_AT_DISCONNECTION_T		conversion_setting;
	int16_t										conversion_value;
}R_TI_CH_DISCONNECTION_DETECTION_SETTING_T;


typedef struct R_TI_CH_STARTUP_PARAM
{
	R_TI_CH_SIGNAL_RANGE_T						range;
	R_TI_CH_CONV_METHOD_SETTING_T				conv_method_setting;
	R_TI_CH_SCALE_SETTING_T						scale_setting;
	R_TI_CH_ALARM_SETTING_T						alarm_setting;
	R_TI_CH_DISCONNECTION_DETECTION_SETTING_T	disconnection_detection_setting;
}R_TI_CH_STARTUP_PARAM_T;

#define R_TI_ERROR_HISTORY_SLOTS_CNT					(16)
#define R_TI_ERROR_HISTORY_SLOT_SIZE_IN_WORD			(10)
typedef struct R_TI_DEV_ERROR_HISTORY_DETAIL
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
}R_TI_DEV_ERROR_HISTORY_DETAIL_T;


#define R_TI_ALARM_HISTORY_SLOTS_CNT					(16)
#define R_TI_ALARM_HISTORY_SLOT_SIZE_IN_WORD			(10)
typedef struct R_TI_DEV_ALARM_HISTORY_DETAIL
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
}R_TI_DEV_ALARM_HISTORY_DETAIL_T;

#pragma pack()
}
#endif /* RDEVICES_ANALOG_TI_R_TI_DEVICE_DEF_HPP_ */
