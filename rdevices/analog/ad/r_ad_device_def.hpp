/*
 * r_ad_device_def.hpp
 *
 *  Created on: 2026年1月30日
 *      Author: r2h
 */

#ifndef RDEVICES_ANALOG_AD_R_AD_DEVICE_DEF_HPP_
#define RDEVICES_ANALOG_AD_R_AD_DEVICE_DEF_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/r_models.hpp"


using namespace orb_common;

namespace orb_devices
{
#define R_AD_DEV_BIT_SIZE									(16)
#define R_AD_DEV_MAX_NUM_OF_CHANNEL							(8)
#define R_AD_DEV_MAX_NUM_OF_INTERRUPT						(16)

#pragma pack(2)

typedef enum class R_AD_DEV_TYPE : uint32_t
{
	VOLTAGE_IN			= 0x01,
	CURRENT_IN			= 0x02,
	MIX_SIGNAL_IN		= 0x03,
}R_AD_DEV_TYPE_T;

typedef enum class R_AD_CH_FUNCTION_SWITCH : uint32_t
{
	ENABLE 				= 0,
	DISABLE 			= 1,
}R_AD_CH_FUNCTION_SWITCH_T;

typedef enum class R_AD_DEV_INTERRPUT_FACTOR_DETECTION : uint32_t
{
	OFF 				= 0,
	ON  				= 1,
}R_AD_DEV_INTERRPUT_FACTOR_DETECTION_T;

typedef enum class R_AD_DEV_INTERRPUT_FACTOR_MASK : uint32_t
{
	UNUSED 				= 0,
	USED 				= 1,
}R_AD_DEV_INTERRPUT_FACTOR_MASK_T;

typedef enum class R_AD_DEV_INTERRPUT_FACTOR_RESET : uint32_t
{
	NO_RST_RSQ 			= 0,
	RST_RSQ 			= 1,
}R_AD_DEV_INTERRPUT_FACTOR_RESET_T;

typedef enum class R_AD_DEV_INTERRPUT_FACTOR_GENERATION : uint32_t
{
	RESEND 				= 0,
	NO_RESEND 			= 1,
}R_AD_DEV_INTERRPUT_FACTOR_GENERATION_T;

typedef enum class R_AD_DEV_INTERRPUT_FACTOR_SOURCE : uint32_t
{
	DISABLE				= 0,
	ERR_FLAG			= 1,
	RPV_ALM				= 2,
	RATE_ALM			= 3,
	SIGNAL_ERR			= 4,
	CONV_OK				= 5,
	LOG_HOLD			= 6,
	LOG_READ			= 7,
}R_AD_DEV_INTERRPUT_FACTOR_SOURCE_T;

typedef enum class R_AD_DEV_INTERRPUT_FACTOR_SCOPE : uint32_t
{
	ALL					= 0,
	CH0 				= 1,
	RCH1 				= 2,
	CH2 				= 3,
	CH3 				= 4,
	CH4 				= 5,
	CH5 				= 6,
	CH6 				= 7,
	CH7 				= 8,

}R_AD_DEV_INTERRPUT_FACTOR_SCOPE_T;

typedef enum class R_AD_CH_DIFF_CONV_TRIGGER : uint32_t
{
	NO_RSQ				= 0,
	RSQ					= 1,
}R_AD_CH_DIFF_CONV_TRIGGER_T;

typedef enum class R_AD_CH_DIFF_CONV_STATUS : uint32_t
{
	NOT_CONVERTED		= 0,
	CONVERTED			= 1,
}R_AD_CH_DIFF_CONV_STATUS_T;

typedef enum class R_AD_CH_LOGGING_HOLD_STATUS : uint32_t
{
	ONGOING				= 0,
	HOLDING				= 1,
}R_AD_CH_LOGGING_HOLD_STATUS_T;

typedef enum class R_AD_CH_LOGGING_HOLD_REQUEST : uint32_t
{
	CMD_OFF				= 0,
	ON					= 1,
}R_AD_CH_LOGGING_HOLD_REQUEST_T;


typedef enum class R_AD_CH_SIGNAL_RANGE : uint32_t
{
	IN_4_20_MA 			= 0x0,
	IN_0_20_MA 			= 0x1,
	IN_1_5_V 			= 0x2,
	IN_0_5_V 			= 0x3,
	IN_10_10_V 			= 0x4,
	IN_0_10_V 			= 0x5,
	IN_4_20_MA_EXT 		= 0xA,
	IN_1_5_V_EXT 		= 0xB,
	IN_USER_RANGE 		= 0xF,
}R_AD_CH_SIGNAL_RANGE_T;

typedef enum class R_AD_CH_AVERAGE_METHOD : uint32_t
{
	SAMPLING_PROCESSING					= 0,
	TIME_AVERAGING_PROCESSING			= 1,
	COUNT_AVERAGING_PROCESSING			= 2,
	MOVING_AVERAGING_PROCESSING			= 3,
	PRIMARY_DELAY_FLITER				= 4,
}R_AD_CH_AVERAGE_METHOD_T;


#define R_AD_TIME_AVERAGE_DATA_MIN			(2)
#define R_AD_TIME_AVERAGE_DATA_MAX			(5000)
#define R_AD_COUNT_AVERAGE_DATA_MIN			(4)
#define R_AD_COUNT_AVERAGE_DATA_MAX			(62500)
#define R_AD_MOVING_AVERAGE_DATA_MIN		(2)
#define R_AD_MOVING_AVERAGE_DATA_MAX		(1000)
#define R_AD_FILTER_AVERAGE_DATA_MIN		(1)
#define R_AD_FILTER_AVERAGE_DATA_MAX		(500)
typedef union R_AD_CH_AVERAGE_METHOD_RELATED_DATA
{
	uint16_t		time_average;//2-5000ms
	uint16_t		count_average;//4-62500times
	uint16_t		moving_average;//2-1000times
	uint16_t		primary_delay_fliter;//1-500times
	uint16_t		average_constant;
}R_AD_CH_AVERAGE_METHOD_RELATED_DATA_T;

typedef struct R_AD_CH_CONV_METHOD_SETTING
{
	R_AD_CH_AVERAGE_METHOD_T				average_method;
	R_AD_CH_AVERAGE_METHOD_RELATED_DATA_T	data;
}R_AD_CH_CONV_METHOD_SETTING_T;

typedef struct R_AD_CH_CLIPPING_SETTING
{
	R_AD_CH_FUNCTION_SWITCH_T				clipping_enable;
}R_AD_CH_CLIPPING_SETTING_T;

#define R_AD_SCALE_UPPER_LIMIT				(+32000)
#define R_AD_SCALE_LOWER_LIMIT				(-32000)
/*
 * Set the scaling with the condition "Scaling upper limit value ¡Ù Scaling lower limit value".
 */
typedef struct R_AD_CH_SCALE_SETTING
{
	R_AD_CH_FUNCTION_SWITCH_T			scale_enable;
	int16_t								upper_scale;
	int16_t								lower_scale;
}R_AD_CH_SCALE_SETTING_T;


#define R_AD_RATE_ALARM_DETECTION_CYCLE_MIN	(1)
#define R_AD_RATE_ALARM_DETECTION_CYCLE_MAX	(32000)
typedef struct R_AD_CH_ALARM_SETTING
{
	/*
	 * Set values within the range satisfying the condition
	 * "Process alarm upper upper limit value ¡Ý Process alarm upper lower limit value ¡Ý Process alarm lower upper limit value ¡Ý Process alarm lower lower limit value".
	 * If a value out of the range is set, a process alarm upper lower limit value setting range error (error code: 1BH) occurs.
	 */
	struct
	{
		R_AD_CH_FUNCTION_SWITCH_T		alarm_enable;
		int16_t							alarm_upper_upper_limit;
		int16_t							alarm_upper_lower_limit;
		int16_t							alarm_lower_upper_limit;
		int16_t							alarm_lower_lower_limit;
	}process_alarm_setting;
	/*
	 * Set values within the range satisfying the condition "Rate alarm upper limit value > Rate alarm lower limit value".
	 * If a value out of the range is set, a rate alarm upper/lower limit setting value inversion error (error code: 1BAH) occurs.
	 */
	struct
	{
		R_AD_CH_FUNCTION_SWITCH_T		alarm_enable;
		/*
		 * The rate alarm alert detection cycle is the value calculated by multiplying the set value by the conversion cycle.
		 */
		int16_t							alarm_detection_cycle_in_times;//1-32000times In the channel where a value out of the range is set, a rate alarm alert detection cycle setting range error (error code: 1B9H) occurs.
		int16_t							alarm_upper_limit;
		int16_t							alarm_lower_limit;
	}rate_alarm_setting;
}R_AD_CH_ALARM_SETTING_T;

typedef enum class R_AD_CH_SIGNAL_ERROR_DETECTION_METHOD : uint32_t
{
	DISABLE								= 0,
	UPPER_LOWER_LIMIT					= 1,
	LOWER_LIMIT							= 2,
	UPPER_LIMIT							= 3,
	DISCONNECTION						= 4,//Used with extended mode
}R_AD_CH_SIGNAL_ERROR_DETECTION_METHOD_T;

#define R_AD_SIGNAL_ERROR_DETECTION_UP_LIMIT					(250)
#define R_AD_SIGNAL_ERROR_DETECTION_DOWN_LIMIT					(0)
typedef struct R_AD_CH_SIGNAL_ERROR_SETTING
{
	R_AD_CH_SIGNAL_ERROR_DETECTION_METHOD_T		method;
	//0.0-25.0% by 1(0.1%)
	int16_t										error_value;
}R_AD_CH_SIGNAL_ERROR_SETTING_T;

typedef enum class R_AD_CH_LOGGING_LEVEL_TRIGGER_CONDITION : uint32_t
{
	DISABLE			= 0,
	RISE			= 1,
	FULL			= 2,
	ANY				= 3,
}R_AD_CH_LOGGING_LEVEL_TRIGGER_CONDITION_T;

#define R_AD_LOGGING_POST_TRIGGER_POINTS_MAX				(10000)
#define R_AD_LOGGING_POST_TRIGGER_POINTS_MIN				(1)
#define R_AD_LOGGING_LEVEL_TRIGGER_DATA_POS_MIN				(0)
#define R_AD_LOGGING_LEVEL_TRIGGER_DATA_POS_MAX				(9999)

typedef struct R_AD_CH_LOGGING_HOLD_SETTING
{
	int16_t											post_trigger_logging_points;
	R_AD_CH_LOGGING_LEVEL_TRIGGER_CONDITION_T		trigger_condition;
	int16_t											level_trigger_data_pos;
	int16_t											level_trigger_data_value;
}R_AD_CH_LOGGING_HOLD_SETTING_T;

#define R_AD_LOGGING_READ_MAX_POINTS				(10000)
#define R_AD_LOGGING_READ_MIN_POINT					(10)
typedef struct R_AD_CH_LOGGING_READ_FUNC
{
	R_AD_CH_FUNCTION_SWITCH_T						read_func_enable;
	int16_t											read_points;
}R_AD_CH_LOGGING_READ_FUNC_T;

typedef enum class R_AD_CH_LOGGING_TARGET : uint32_t
{
	OUTPUT_VALUE				= 0,
	OPERATION_VALUE				= 1,
}R_AD_CH_LOGGING_TARGET_T;

#define R_AD_LOGGING_CYCLE_MIN_US							(80)
#define R_AD_LOGGING_CYCLE_MAX_US							(32767)
#define R_AD_LOGGING_CYCLE_MIN_MS							(1)
#define R_AD_LOGGING_CYCLE_MAX_MS							(32767)
#define R_AD_LOGGING_CYCLE_MIN_S							(1)
#define R_AD_LOGGING_CYCLE_MAX_S							(3600)
typedef enum class R_AD_CH_LOGGING_CYCLE_UNIT: uint32_t
{
	US				= 0,
	MS				= 1,
	S				= 2,
}R_AD_CH_LOGGING_CYCLE_UNIT_T;

typedef struct R_AD_CH_LOGGING_FUNC_SETTING
{
	R_AD_CH_FUNCTION_SWITCH_T					logging_enable;
	R_AD_CH_LOGGING_TARGET_T					logging_target;
	int16_t										logging_cycle_value;
	R_AD_CH_LOGGING_CYCLE_UNIT_T				logging_cycle_unit;
	R_AD_CH_LOGGING_HOLD_SETTING_T				logging_hold_setting;
	R_AD_CH_LOGGING_READ_FUNC_T					logging_read_func_setting;
}R_AD_CH_LOGGING_FUNC_SETTING_T;


typedef struct R_AD_CH_STARTUP_PARAM
{
	R_AD_CH_SIGNAL_RANGE_T						range;
	R_AD_CH_CONV_METHOD_SETTING_T				conv_method_setting;
	R_AD_CH_CLIPPING_SETTING_T					clipping_setting;
	R_AD_CH_SCALE_SETTING_T						scale_setting;
	R_AD_CH_ALARM_SETTING_T						alarm_setting;
	R_AD_CH_SIGNAL_ERROR_SETTING_T				signal_error_setting;
	R_AD_CH_LOGGING_FUNC_SETTING_T				logging_func_setting;
}R_AD_CH_STARTUP_PARAM_T;





#define R_AD_ERROR_HISTORY_SLOTS_CNT					(16)
#define R_AD_ERROR_HISTORY_SLOT_SIZE_IN_WORD			(10)
typedef struct R_AD_DEV_ERROR_HISTORY_DETAIL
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
}R_AD_DEV_ERROR_HISTORY_DETAIL_T;


#define R_AD_ALARM_HISTORY_SLOTS_CNT					(16)
#define R_AD_ALARM_HISTORY_SLOT_SIZE_IN_WORD			(10)
typedef struct R_AD_DEV_ALARM_HISTORY_DETAIL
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
}R_AD_DEV_ALARM_HISTORY_DETAIL_T;


#pragma pack()

}







#endif /* RDEVICES_ANALOG_AD_R_AD_DEVICE_DEF_HPP_ */
