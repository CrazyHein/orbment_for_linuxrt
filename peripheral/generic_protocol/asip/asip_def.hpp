/*
 * asip_def.hpp
 *
 *  Created on: 2026年7月21日
 *      Author: r2h
 */

#ifndef PERIPHERAL_GENERIC_PROTOCOL_ASIP_ASIP_DEF_HPP_
#define PERIPHERAL_GENERIC_PROTOCOL_ASIP_ASIP_DEF_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"

using namespace orb_common;

namespace orb_peripheral_asip
{
#pragma pack(1)

typedef struct GENERATOR_STATUS
{
	uint8_t alm 	: 1; //Alarms or error messages are pending, read error list.
	uint8_t msg 	: 1; //Alarms, warnings and/or information pending.
	uint8_t resv1 	: 1; //Reserved for future extensions.
	uint8_t pwr		: 1; //Power is currently supplied.
	uint8_t actifc	: 1; //Interface is currently active.
	uint8_t rdy2	: 1; //Ready, power can be delivered (even calibrated).
	uint8_t rdy1	: 1; //Ready, boot process complete.
	uint8_t resv2 	: 1; //Reserved for future extensions.
}GENERATOR_STATUS_T;

typedef enum class COMMAND : uint8_t
{
	telegram_error				= 0xFE,
	parameter_read 				= 0x01,
	parameter_write 			= 0x02,
	file_transfer				= 0x03,
	message_read				= 0x04,
	control_of_interface		= 0x05,
	read_lower_parameter_limit	= 0x1A,
	read_upper_parameter_limit	= 0x1B,
}COMMAND_T;

typedef enum class STATUS : uint8_t
{
	NO_ERROR					= 0x00,
	NO_DATA						= 0xFF,
}STATUS_T;

typedef enum class DATA_TYPE : uint8_t
{
	IND							= 0x01,//1 byte, bit value LSB on | off [0x01|0x00]
	SINT8						= 0x02,//1 byte, signed integer [-128 to 127]
	UINT8						= 0x05,//1 byte, unsigned integer value [0 to 255]
	SINT16						= 0x03,//2 bytes, signed integer value [-32 768 to 32 767]
	UINT16						= 0x06,//2 bytes, unsigned integer [0 to 65 535]
	SINT32						= 0x04,//4 bytes, signed integer value [-2 147 483 648 to 2 147 483 647]
	UINT32						= 0x07,//4 bytes, unsigned integer value [0 to 4 294 967 295]
	FLT32						= 0x08,//4 bytes, floating point IEEE
	FLT64						= 0x11,//8 bytes, floating point IEEE
	FSIZE						= 0x40,//4 bytes, unsigned integer [0 to 4294967295], file size in bytes
	TIM96						= 0x41,//12 bytes, time stamp (8 bytes seconds since Jan. 1st 1970, followed by 4 bytes microseconds)
	SINT16_TIM96				= 0x42,//2 bytes, signed integer [-32768 to 32767] and 12 bytes time stamp
	UINT16_TIM96				= 0x43,//2 bytes, unsigned integer value [0 to 65 535] and 12-byte time stamp
	STRUC_INDICATION			= 0x50,
	STRUC_IND_SHORT				= 0x51,
	STRUC_EVENT					= 0x52,
	STRUC_PARAM_LOG				= 0x53,
	VECT						= 0x5F,//1 to 248 bytes of vector data; data field with length of 1 byte followed by up to 247 bytes of data
}DATA_TYPE_T;

typedef struct DATA_OBJECT_IDX
{
	uint16_t idx;
	uint8_t sub_idx;
}DATA_OBJECT_IDX_T;

typedef struct DATA_OBJECT_TYPE
{
	STATUS_T status;
	DATA_TYPE_T data_type;
}DATA_OBJECT_TYPE_T;

typedef struct DATA_OBJECT_ATTR
{
	uint16_t idx;
	uint8_t sub_idx;
	STATUS_T status;
	DATA_TYPE_T data_type;
}DATA_OBJECT_ATTR_T;

typedef union DOB
{
	uint8_t raw[253];
	struct
	{
		DATA_OBJECT_ATTR_T attr;
		uint8_t data[248];
	}type_a;
	struct
	{
		DATA_OBJECT_IDX_T idx;
		DATA_OBJECT_TYPE_T type;
		uint8_t data[248];
	}type_b;
}DOB_T;

typedef struct DATA_UNIT
{
	GENERATOR_STATUS_T gs;
	COMMAND_T cmd;
	DOB_T dob;
}DATA_UNIT_T;

typedef struct TELEGRAM
{
	uint8_t length;
	DATA_UNIT data;
}TELEGRAM_T;


#pragma pack()
}
#endif /* PERIPHERAL_GENERIC_PROTOCOL_ASIP_ASIP_DEF_HPP_ */
