/*
 * r_tc_device_helper_def.hpp
 *
 *  Created on: 2026年3月26日
 *      Author: r2h
 */

#ifndef MAIN_DEVICE_HELPER_ANALOG_TC_R_TC_DEVICE_HELPER_DEF_HPP_
#define MAIN_DEVICE_HELPER_ANALOG_TC_R_TC_DEVICE_HELPER_DEF_HPP_

#include "../../../../rdevices/analog/r_analog_device_def.hpp"
#include "../../../../rdevices/analog/tc/r_tc_device_def.hpp"

#include "../../../../common/error_code.hpp"
#include "../../../../common/exception.hpp"
#include "../../../../common/r_models.hpp"


using namespace orb_common;

namespace orb_main
{
#pragma pack(2)

typedef struct R_TC_DEVICE_CH_BASIC_INFO
{
	orb_devices::R_TC_CH_ALERT_DEFINITION_T					alert;//R2H_TC_CHANNEL_ALERT_DEFINITION_T
	orb_devices::R_TC_CH_MV_MODE_T							mv_mode;
	int16_t 												sv;
	int16_t													measured_temperature;
	orb_devices::R_TC_CH_DECIMAL_POINT_POSITION_T			measured_temperature_decimal_point;//R2H_TC_CHANNEL_DECIMAL_POINT_POSITION_T
	int16_t													scaling_temperature;
	int16_t													mv_for_heating;
	int16_t													mv_for_coolinging;
	int16_t													analog_mv_for_heating;
	int16_t													analog_mv_for_colling;
}R_TC_DEVICE_CH_BASIC_INFO_T;

typedef struct R_TC_DEVICE_CH_AT_INFO
{
	orb_devices::R_TC_CH_AUTO_TUNING_STATUS_T				at_status;
	uint16_t												proportional_band;
	uint16_t												proportional_bandc;
	uint16_t 												integral_time;
	uint16_t												derivative_time;
	uint16_t												loop_disconnection_judgment_time;
}R_TC_DEVICE_CH_AT_INFO_T;

typedef struct R_TC_DEVICE_CH_ST_INFO
{
	orb_devices::R_TC_CH_SELF_TUNING_FLAG_T					st_flag;
}R_TC_DEVICE_CH_ST_INFO_T;

typedef struct R_TC_DEVICE_CH_SRISE_INFO
{
	orb_devices::R_TC_CH_SIMULTANEOUS_RISE_STATUS_T			simultaneous_rise_status;
	orb_devices::R_TC_CH_SIMULTANEOUS_RISE_PARAM_FLAG_T		simultaneous_rise_param_flag;
	int16_t 												gradient;
	int16_t 												dead_time;
}R_TC_DEVICE_CH_SRISE_INFO_T;

typedef struct R_TC_DEVICE_CH_FF_INFO
{
	int16_t													feed_forward_value;
	orb_devices::R_TC_CH_FF_TUNING_SELECTION_T				ff_value_tuning_selection;
	orb_devices::R_TC_CH_FF_VALUE_TUNING_FLAG_T				ff_vaule_tuning_flag;
	uint16_t 												ff_control_ready_flag;
	uint16_t												ff_control_forced_start_ready_flag;
	orb_devices::R_TC_CH_FF_CONTROL_FORCED_START_STATUS_T	ff_control_forced_start_status;
}R_TC_DEVICE_CH_FF_INFO_T;

typedef union  R_TC_DEVICE_CH_AREA_T
{
	uint8_t													area_mask;
	struct
	{
		uint8_t												basic_info_area		:1;
		uint8_t												at_info_area		:1;
		uint8_t												st_info_area		:1;
		uint8_t												srise_info_area		:1;
		uint8_t												ff_control_info		:1;
		uint8_t												sv					:1;
		uint8_t												manual_mv			:1;
		uint8_t												analog_pv			:1;
	};
}R_TC_DEVICE_CH_AREA_T;

typedef union  R_TC_DEVICE_CH_INDEX_T
{
	uint8_t													index_mask;
	struct
	{
		uint8_t												channel0			:1;
		uint8_t												channel1			:1;
		uint8_t												channel2			:1;
		uint8_t												channel3			:1;
	};
}R_TC_DEVICE_CH_INDEX_T;

typedef struct R_TC_DEVICE_PROCESS_IN_DATA
{
	R_TC_DEVICE_CH_INDEX_T									channel_in_index_mask;
	R_TC_DEVICE_CH_AREA_T									channel_in_area_mask[R_TC_DEV_NUM_OF_CHANNEL];
	struct
	{
		uint16_t 											latest_error_code;
		uint16_t 											latest_alarm_code;
		orb_devices::R_TC_DEV_OPERATION_MODE_T				operation_mode;
		int16_t												cold_junction_temperature;
		orb_devices::R_TC_DEV_X_STATUS_T					x_status;
	}device_basic_info;
	struct
	{
		R_TC_DEVICE_CH_BASIC_INFO_T 						basic_info;
		R_TC_DEVICE_CH_AT_INFO_T							at_info;
		R_TC_DEVICE_CH_ST_INFO_T							st_info;
		R_TC_DEVICE_CH_SRISE_INFO_T							srise_info;
		R_TC_DEVICE_CH_FF_INFO_T							ff_control_info;
	}channel_info[4];
}R_TC_DEVICE_PROCESS_IN_DATA_T;

typedef struct R_TC_DEVICE_PROCESS_OUT_DATA
{
	R_TC_DEVICE_CH_INDEX_T									channel_out_index_mask;
	R_TC_DEVICE_CH_AREA_T									channel_out_area_mask[R_TC_DEV_NUM_OF_CHANNEL];
	struct
	{
		int16_t												sv;
		int16_t												manual_mv;
		int16_t												analog_pv;
	}channel_out_data[4];
}R_TC_DEVICE_PROCESS_OUT_DATA_T;

typedef struct R_TC_DEVICE_CONTROL_OUT_DATA
{
	uint8_t 												device_handshake_byte;
	int32_t													control_result;
	union
	{
		struct
		{
			uint16_t 										latest_alarm_code;
		}device_alarm_info;
		struct
		{
			uint16_t 										latest_error_code;
			uint16_t										error_address;
		}device_error_info;
		struct
		{
			int32_t 										channel_index;
			uint16_t 										proportional_band;
			uint16_t 										proportional_bandc;
			uint16_t 										integral_time;
			uint16_t 										derivative_time;
			uint16_t 										loop_disconnection_judgment_time;
		}channel_storage_pid_constants;
		struct
		{
			int32_t 										channel_index;
			int16_t											feed_forward_value;
		}channel_storage_ff_value;
		struct
		{
			int32_t 										channel_index;
			uint16_t 										proportional_band;
			uint16_t 										proportional_bandc;
			uint16_t 										integral_time;
			uint16_t 										derivative_time;
			uint16_t 										loop_disconnection_judgment_time;
		}channel_pid_constants;
		struct
		{
			int32_t 										channel_index;
			int16_t											feed_forward_value;
		}channel_ff_value;
		struct
		{
			int32_t 										channel_index;
			int16_t 										gradient;
			int16_t 										dead_time;
		}channel_srise_param;
		struct
		{
			orb_devices::R_TC_DEV_CONTROL_MODE_T			control_mode;
		}device_control_mode;
		struct
		{
			orb_devices::R_TC_CH_CONTROL_MODE_T				control_mode[R_TC_DEV_NUM_OF_CHANNEL];
		}channel_control_mode;
		struct
		{
			orb_devices::R_TC_CH_INPUT_RANGE_T				input_range[R_TC_DEV_NUM_OF_CHANNEL];
		}channel_input_range;
	};

}R_TC_DEVICE_CONTROL_OUT_DATA_T;

typedef enum class R_TC_DEVICE_CONTROL_COMMAND : uint32_t
{
	SWITCH_DEVICE_OPT_MODE									= 0x00000001,
	SWITCH_CHANNEL_MV_MODE									= 0x00000002,
	READ_ALARM_INFO											= 0x00000003,
	READ_ERROR_INFO											= 0x00000004,
	CLEAR_DEVICE_ERROR										= 0x00000005,
	BACKUP_SETTINGS											= 0x00000006,

	ENABLE_AUTO_TUNING										= 0x00000007,
	DISABLE_AUTO_TUNING										= 0x00000008,

	READ_CHANNEL_STORAGE_PID								= 0x00000009,
	WRITE_CHANNEL_PID										= 0x0000000A,


	READ_CHANNEL_STORAGE_FF									= 0x0000000B,
	WRITE_CHANNEL_FF										= 0x0000000C,
	WRITE_CHANNEL_FF_FORCED_START_SIGNAL					= 0x0000000D,
	WRITE_CHANNEL_FF_VALUE_TUNING_SELECTION					= 0x0000000E,

	WRITE_CHANNEL_SRISE_PARAM								= 0x0000000F,

	READ_DEVICE_CONTROL_MODE								= 0x00000010,
	READ_CHANNEL_CONTROL_MODE								= 0x00000011,
	READ_CHANNEL_INPUT_RANGE								= 0x00000012,

	READ_CHANNEL_PID										= 0x00000013,
	READ_CHANNEL_FF											= 0x00000014,
	READ_CHANNEL_SRISE_PARAM								= 0x00000015,

}R_TC_DEVICE_CONTROL_COMMAND_T;

typedef struct R_TC_DEVICE_CONTROL_IN_DATA
{
	uint8_t 												host_handshake_byte;
	R_TC_DEVICE_CONTROL_COMMAND_T							control_command;
	union
	{
		struct
		{
			orb_devices::R_TC_DEV_OPERATION_MODE_T			mode;
		}sw_device_opt_mode;
		struct
		{
			int32_t 										channelIndex;
			orb_devices::R_TC_CH_MV_MODE_T					mode;
		}sw_channel_mv_mode;
		struct
		{
			uint32_t										clear_timeout;
		}clear_device_error;
		struct
		{
			uint32_t										backup_timeout;
		}backup_device_settings;
		struct
		{
			int32_t 										channel_index;
			orb_devices::R_TC_CH_AT_MODE_SELECTION_T 		mode;
			int16_t 										bias;
			uint16_t 										error_judgment_time;
		}enable_channel_auto_tuning;
		struct
		{
			int32_t 										channel_index;
		}disable_channel_auto_tuning;
		struct
		{
			int32_t 										channel_index;
			uint32_t 										timeout;
		}read_channel_storage_pid_constants;
		struct
		{
			int32_t 										channel_index;
			uint16_t 										proportional_band;
			uint16_t 										proportional_bandc;
			uint16_t 										integral_time;
			uint16_t 										derivative_time;
			uint16_t 										loop_disconnection_judgment_time;
		}write_channel_pid_constants;
		struct
		{
			int32_t 										channel_index;
			uint32_t 										timeout;
		}read_channel_storage_ff_value;
		struct
		{
			int32_t 										channel_index;
			int16_t											feed_forward_value;
		}write_channel_ff_value;
		struct
		{
			int32_t 										channel_index;
			orb_devices::R_TC_CH_FF_CONTROL_FORCED_START_SIGNAL_T signal;
		}write_channel_ff_control_forced_start_signal;
		struct
		{
			int32_t 										channel_index;
			orb_devices::R_TC_CH_FF_TUNING_SELECTION_T 		selection;
		}write_channel_ff_value_tuning_selection;
		struct
		{
			int32_t 										channel_index;
			int16_t 										gradient;
			int16_t 										dead_time;
		}write_channel_srise_param;
		struct
		{
			int32_t 										channel_index;
		}read_channel_pid_constants;
		struct
		{
			int32_t 										channel_index;
		}read_channel_ff_value;
		struct
		{
			int32_t 										channel_index;
		}read_channel_srise_param;
		struct
		{
			R_TC_DEVICE_CH_INDEX_T							channel_index_mask;
		}read_channel_control_mode;
		struct
		{
			R_TC_DEVICE_CH_INDEX_T							channel_index_mask;
		}read_channel_input_range;
	};
}R_TC_DEVICE_CONTROL_IN_DATA_T;

#pragma pack()


}


#endif /* MAIN_DEVICE_HELPER_ANALOG_TC_R_TC_DEVICE_HELPER_DEF_HPP_ */
