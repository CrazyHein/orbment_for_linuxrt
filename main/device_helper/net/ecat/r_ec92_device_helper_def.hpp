/*
 * r_ec92_device_helper_def.hpp
 *
 *  Created on: 2026年3月19日
 *      Author: r2h
 */

#ifndef MAIN_DEVICE_HELPER_NET_ECAT_R_EC92_DEVICE_HELPER_DEF_HPP_
#define MAIN_DEVICE_HELPER_NET_ECAT_R_EC92_DEVICE_HELPER_DEF_HPP_

#include "../../../../common/error_code.hpp"
#include "../../../../common/exception.hpp"
#include "../../../../common/r_models.hpp"

#include "../../../../rdevices/net/ecat_io_master/r_ec92_device.hpp"

using namespace orb_common;
using namespace orb_devices;

namespace orb_main
{
#pragma pack(2)

typedef enum class R_EC92_CONTROL_COMMAND: uint32_t
{
	UPLOAD_SDO					= 0x00000001,
	DOWNLOAD_SDO 				= 0x00000002,
	READ_PDO_INFO		 		= 0x00000003,
	READ_EVENT_HISTORY		 	= 0x00000004,
	REQUEST_MASTER_ESM		 	= 0x00000005,
	REQUEST_SLAVE_ESM		 	= 0x00000006,
	READ_SLAVE_INDEX		 	= 0x00000007,
	READ_SLAVE_ADDRESS		 	= 0x00000008,
	STOP_COMMUNICATION		 	= 0x00000009,
	RESTART_COMMUNICATION		= 0x0000000A,
}R_EC92_CONTROL_COMMAND_T;

typedef struct R_EC92_DEVICE_CONTROL_IN_DATA
{
	uint8_t 											host_handshake_byte;
	R_EC92_CONTROL_COMMAND_T							control_command;
	union
	{
		struct
		{
			uint32_t 									timeout;
			uint16_t									slave_address;
			uint16_t									object_index;
			uint16_t									object_sub_index;
		}upload_sdo;
		struct
		{
			uint32_t 									timeout;
			R_EC92_SDO_OBJECT_T							sdo;
		}download_sdo;
		struct
		{
			uint16_t 									slave_node_address;
		}read_slave_pdo_info;
		struct
		{
			uint32_t									count;
		}read_event_history;
		struct
		{
			uint32_t 									timeout;
			uint16_t 									esm;
		}request_master_esm;
		struct
		{
			uint32_t 									timeout;
			uint16_t 									slave_node_address;
			uint16_t 									esm;
		}request_slave_esm;
		struct
		{
			uint16_t 									slave_node_address;
		}read_slave_index;
		struct
		{
			uint16_t 									slave_node_index;
		}read_slave_address;
		struct
		{
			uint32_t 									timeout;
		}stop_communication;
		struct
		{
			uint32_t 									timeout;
		}restart_communication;
	};
}R_EC92_DEVICE_CONTROL_IN_DATA_T;

typedef struct R_EC92_DEVICE_CONTROL_OUT_DATA
{
	uint8_t 											device_handshake_byte;
	int32_t												control_result;
	union
	{
		struct
		{
			uint32_t 									error;
			R_EC92_SDO_OBJECT_T							sdo;
		}upload_sdo;
		struct
		{
			uint32_t 									error;
		}download_sdo;
		struct
		{
			uint16_t 									slave_node_index;
			R_EC92_SLAVE_PDO_INFO_T 					slave_node_tx_pdo_info;
			R_EC92_SLAVE_PDO_INFO_T 					slave_node_rx_pdo_info;
		}read_slave_pdo_info;
		struct
		{
			uint32_t									count;
			R_EC92_EVENT_T								event_historys[R_EC92_SLAVES_CAPACITY];
		}read_event_history;
		struct
		{
			uint16_t 									slave_node_index;
		}read_slave_index;
		struct
		{
			uint16_t 									slave_node_address;
		}read_slave_address;
		struct
		{
			uint16_t 									error;
		}request_master_esm;
		struct
		{
			uint16_t 									error;
		}request_slave_esm;
	};
}R_EC92_DEVICE_CONTROL_OUT_DATA_T;

//typedef struct R_EC92_DEVICE_PROCESS_IN_DATA
//{
//	R_EC92_MASTER_DIAG_INFO_T							diagnostic_info;
//	uint8_t												slave_io_com[R_EC92_SALVES_CAPACITY / 8];
//	uint16_t											slave_error_status[R_EC92_SALVES_CAPACITY];
//	uint16_t											master_state_machine;
//	uint16_t											slave_state_machine[R_EC92_SALVES_CAPACITY];
//	uint16_t 											tx_pdo_data[R_EC92_INPUT_DATA_SIZE_IN_WORD];
//	uint16_t 											rx_pdo_data[R_EC92_OUTPUT_DATA_SIZE_IN_WORD];
//}R_EC92_DEVICE_PROCESS_IN_DATA_T;
//
//typedef struct R_EC92_DEVICE_PROCESS_OUT_DATA
//{
//	uint16_t 											rx_pdo_data[R_EC92_OUTPUT_DATA_SIZE_IN_WORD];
//}R_EC92_DEVICE_PROCESS_OUT_DATA_T;

#pragma pack()

typedef struct R_EC92_DEVICE_PROCESS_IN_DATA
{
	R_EC92_MASTER_DIAG_INFO_T							diagnostic_info;
	uint16_t											master_state_machine;
	alignas(16) uint8_t									slave_io_com[R_EC92_SLAVES_CAPACITY / 8];
	alignas(16) uint16_t								slave_error_status[R_EC92_SLAVES_CAPACITY];
	alignas(16) uint16_t								slave_state_machine[R_EC92_SLAVES_CAPACITY];
	alignas(16) uint16_t 								tx_pdo_data[R_EC92_INPUT_DATA_SIZE_IN_WORD];
	alignas(16) uint16_t 								rx_pdo_data[R_EC92_OUTPUT_DATA_SIZE_IN_WORD];
}R_EC92_DEVICE_PROCESS_IN_DATA_T;

typedef struct R_EC92_DEVICE_PROCESS_OUT_DATA
{
	alignas(16) uint16_t 								rx_pdo_data[R_EC92_OUTPUT_DATA_SIZE_IN_WORD];
}R_EC92_DEVICE_PROCESS_OUT_DATA_T;

}
#endif /* MAIN_DEVICE_HELPER_NET_ECAT_R_EC92_DEVICE_HELPER_DEF_HPP_ */
