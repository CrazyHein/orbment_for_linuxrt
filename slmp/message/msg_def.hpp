/*
 * msg_def.hpp
 *
 *  Created on: 2026年3月19日
 *      Author: r2h
 */

#ifndef SLMP_MESSAGE_MSG_DEF_HPP_
#define SLMP_MESSAGE_MSG_DEF_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"

using namespace orb_common;

namespace orb_slmp
{
typedef enum class MESSAGE_FRAME_TYPE
{
	MC_3E,
	MC_4E,
	STATION_NUM_EXTENSION
}MESSAGE_FRAME_TYPE_T;

typedef enum class MESSAGE_SUBHEADER : uint16_t
{
	MC_3E_REQ 							= 0x0050,
	MC_4E_REQ							= 0x0054,
	STATION_NUM_EXTENSION_REQ			= 0x0068,

	MC_3E_RSP							= 0x00D0
}MESSAGE_SUBHEADER_T;

typedef enum class MESSAGE_DATA_CODE : uint16_t
{
    ASCII									= 0x0001,
    BINARY									= 0x0002
}MESSAGE_DATA_CODE_T;

typedef enum class REQUEST_DESTINATION_NETWORK : uint8_t
{
    CONNECTED_NETWORK                       = 0x00,
}REQUEST_DESTINATION_NETWORK_T;

typedef enum class REQUEST_DESTINATION_STATION : uint8_t
{
    CONNECTED_STATION                       = 0xFF,
    STATION_NUMBER_EXTENSION_FRAME          = 0x7C,
    ASSIGNED_CONTROL_MASTER_STATION         = 0x7D,
    PRESENT_CONTROL_MASTER_STATION          = 0x7E,
}REQUEST_DESTINATION_STATION_T;

typedef enum class REQUEST_DESTINATION_EXTENSION_STATION : uint16_t
{
    AS_DESTINATION_STATION                  = 0x0000,
    ASSIGNED_CONTROL_MASTER_STATION         = 0x0000,
    CONNECTED_STATION                       = 0xFFFF,
}REQUEST_DESTINATION_EXTENSION_STATION_T;

typedef enum class REQUEST_CPU_DESTINATION_MODULE_IO : uint16_t
{
    OWN_STATION                             = 0x03FF,
    CONTROL_CPU                             = 0x03FF,
    MULTIPLE_CPU0                           = 0x03E0,
    MULTIPLE_CPU1                           = 0x03E1,
    MULTIPLE_CPU2                           = 0x03E2,
    CMULTIPLE_CPU3                          = 0x03E3,
    CONTROL_SYSTEM_CPU                      = 0x03D0,
    STANDBY_SYSTEM_CPU                      = 0x03D1,
    SYSTEM_A_CPU                            = 0x03D2,
    SYSTEM_B_CPU                            = 0x03D3,
}REQUEST_CPU_DESTINATION_MODULE_IO_T;

typedef enum class REQUEST_CCIEF_DESTINATION_MODULE_IO : uint16_t
{
    OWN_STATION                             = 0x03FF,
    REMOTE_HEAD_MODULE_NO_1                 = 0x03E0,
    REMOTE_HEAD_MODULE_NO_2                 = 0x03E1,
    CONTROL_SYSTEM_MODULE                   = 0x03D0,
    STANDBY_SYSTEM_MODULE                   = 0x03D1
}REQUEST_CCIEF_DESTINATION_MODULE_IO_T;

#pragma pack(1)

typedef struct REQUEST_MESSAGE_HEADER_IN_3E_BINARY
{
	uint16_t subheader; //
	uint8_t network;
	uint8_t station;
	uint16_t module_io;
	uint8_t multidrop_station;
	uint16_t request_length;
	uint16_t monitoring_timer;
}REQUEST_MESSAGE_HEADER_IN_3E_BINARY_T;

typedef struct RESPONSE_MESSAGE_HEADER_IN_3E_BINARY
{
	uint16_t subheader;
	uint8_t network;
	uint8_t station;
	uint16_t module_io;
	uint8_t multidrop_station;
	uint16_t response_length;
	uint16_t end_code;
}RESPONSE_MESSAGE_HEADER_IN_3E_BINARY_T;

#pragma pack()

}


#endif /* SLMP_MESSAGE_MSG_DEF_HPP_ */
