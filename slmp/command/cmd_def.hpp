/*
 * cmd_def.hpp
 *
 *  Created on: 2026年3月20日
 *      Author: r2h
 */

#ifndef SLMP_COMMAND_CMD_DEF_HPP_
#define SLMP_COMMAND_CMD_DEF_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"

using namespace orb_common;

namespace orb_slmp
{
typedef enum class COMMAND_BINARY : uint16_t
{
	READ_TYPE_NAME 				= 0x0101,
	DEVICE_BATCH_READ 			= 0x0401,
	DEVICE_BATCH_WRITE			= 0x1401,
	DEVICE_BLOCK_READ			= 0x0406,
	DEVICE_BLOCK_WRITE			= 0x1406,
}COMMAND_BINARY_T;

typedef enum class SUB_COMMAND_BINARY : uint16_t
{
	ACCESS_IN_BIT				= 0x0001,
	R_DEVICE_DEDICATION			= 0x0002,
	L_FILE_DEDICATION			= 0x0004,
	R_FILE_DEDICATION			= 0x0040,
	DEV_EXT_SPECIFICATION    	= 0x0080
}SUB_COMMAND_BINARY_T;

#pragma pack(1)
typedef struct GENERAL_COMMAND_BINARY
{
	COMMAND_BINARY_T cmd;
	uint16_t sub;
}GENERAL_COMMAND_BINARY_T;
#pragma pack()

}
#endif /* SLMP_COMMAND_CMD_DEF_HPP_ */
