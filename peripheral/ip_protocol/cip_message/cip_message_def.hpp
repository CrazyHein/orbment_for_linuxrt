/*
 * cip_message_def.hpp
 *
 *  Created on: 2026年2月14日
 *      Author: r2h
 */

#ifndef PERIPHERAL_IP_PROTOCOL_CIP_MESSAGE_CIP_MESSAGE_DEF_HPP_
#define PERIPHERAL_IP_PROTOCOL_CIP_MESSAGE_CIP_MESSAGE_DEF_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/ip_models.hpp"

using namespace orb_common;

namespace orb_peripheral_cipmsg
{

#pragma pack(1)

typedef enum class PROTOCOL_PREDEFINE: int32_t
{
	COMMAND_DATA_SIZE = 492,
	RESPONSE_DATA_SIZE = 496
}PROTOCOL_PREDEFINE_T;

typedef enum class SERVICE_CODE : uint8_t
{
	GET_ATTR_ALL = 0x01,
	RESET = 0x05,
	GET_ATTR_SINGLE = 0x0E,
	SET_ATTR_SINGLE = 0x10,
}SERVICE_CODE_T;

typedef enum OBJECT_DEF: uint16_t
{
	IDENTITY = 0x01,
	ASSEMBLY = 0x04,
	NX_CFG = 0x74,
	TCPIP_INTERFACE = 0xF5,
	ETHERNET_LINK = 0xF6,
}OBJECT_DEF_T;

typedef struct COMMAND_HEADER
{
	uint16_t sequence_number;
	uint16_t reserved1;
	uint16_t data_size;//The data size from Reserved 2 to the end of the data is set. The unit is bytes.  6 to 498
	uint8_t reserved2;
	uint8_t service_code;
	uint16_t class_id;
	uint16_t instance_id;
}COMMAND_HEADER_T;

typedef struct RESPONSE_HEADER
{
	uint16_t sequence_number;
	uint16_t data_size; // The data size from the next parameter to the end of the data is stored.The unit is bytes.   4 to 500
	uint8_t reserved1;
	uint8_t service_code;
	uint8_t general_status;
	uint8_t size_of_additional_status;
}RESPONSE_HEADER_T;

typedef struct COMMAND
{
	COMMAND_HEADER_T header;
	uint8_t data[(int32_t)PROTOCOL_PREDEFINE_T::COMMAND_DATA_SIZE];
}COMMAND_T;

typedef struct RESPONSE
{
	RESPONSE_HEADER_T header;
	uint8_t data[(int32_t)PROTOCOL_PREDEFINE_T::RESPONSE_DATA_SIZE];
}RESPONSE_T;

#pragma pack()



}

#endif /* PERIPHERAL_IP_PROTOCOL_CIP_MESSAGE_CIP_MESSAGE_DEF_HPP_ */
