/*
 * r_ti_device_helper_def.hpp
 *
 *  Created on: 2026年3月6日
 *      Author: r2h
 */

#ifndef MAIN_DEVICE_HELPER_ANALOG_TI_R_TI_DEVICE_HELPER_DEF_HPP_
#define MAIN_DEVICE_HELPER_ANALOG_TI_R_TI_DEVICE_HELPER_DEF_HPP_

#include "../../../../rdevices/analog/r_analog_device_def.hpp"
#include "../../../../rdevices/analog/ti/r_ti_device_def.hpp"

#include "../../../../common/error_code.hpp"
#include "../../../../common/exception.hpp"
#include "../../../../common/r_models.hpp"


using namespace orb_common;

namespace orb_main
{
#pragma pack(2)

typedef struct alignas(2) R_TI_DEVICE_PROCESS_IN_DATA
{
	uint16_t 			latest_error_code;
	uint16_t 			latest_alarm_code;
	int16_t				channel_measured_value[8];
	int16_t				channel_scaling_value[8];
}R_TI_DEVICE_PROCESS_IN_DATA_T;

typedef enum class R_TI_DEVICE_CONTROL_COMMAND: uint32_t
{
	READ_STARTUP_PARAM		= 0x00000001,
	READ_ALARM_INFO			= 0x00000002,
	READ_ERROR_INFO			= 0x00000003,
	CLEAR_DEVICE_ERROR		= 0x00000004,

}R_TI_DEVICE_CONTROL_COMMAND_T;

typedef struct	R_TI_DEVICE_CONTROL_OUT_DATA
{
	uint8_t 									device_handshake_byte;
	int32_t										control_result;
	union
	{
		struct
		{
			orb_devices::R_TI_CH_STARTUP_PARAM_T channel_startup_param;
		}startup_param;
		struct
		{
			uint16_t 							process_upper_limit_alarm;
			uint16_t 							process_lower_limit_alarm;
			uint16_t 							rate_upper_limit_alarm;
			uint16_t 							rate_lower_limit_alarm;
			uint16_t 							disconnection_detection_flag;
			uint16_t 							latest_alarm_code;
		}device_alarm_info;
		struct
		{
			uint16_t 							latest_error_code;
		}device_error_info;
	};
}R_TI_DEVICE_CONTROL_OUT_DATA_T;


typedef struct R_TI_DEVICE_CONTROL_IN_DATA
{
	uint8_t 									host_handshake_byte;
	R_TI_DEVICE_CONTROL_COMMAND_T				control_command;
	union
	{
		struct
		{
			int32_t								channel_index;
		}read_startup_parameter;
		struct
		{
			uint32_t							clear_timeout;
		}clear_device_error;
	};
}R_TI_DEVICE_CONTROL_IN_DATA_T;

#pragma pack()
}





#endif /* MAIN_DEVICE_HELPER_ANALOG_TI_R_TI_DEVICE_HELPER_DEF_HPP_ */
