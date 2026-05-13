/*
 * sys_control_helper_def.hpp
 *
 *  Created on: 2026年2月11日
 *      Author: r2h
 */

#ifndef MAIN_SYS_TASK_CONTROL_HELPER_SYS_CONTROL_HELPER_DEF_HPP_
#define MAIN_SYS_TASK_CONTROL_HELPER_SYS_CONTROL_HELPER_DEF_HPP_

#include "../../dlink/memory/control_io.hpp"

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"


using namespace orb_common;

namespace orb_main
{
typedef enum class SYS_CONTROL_COMMAND: uint32_t
{
	SWITCH_IO_MODE			= 0x00000001,
}SYS_CONTROL_COMMAND_T;

typedef enum IO_SCAN_MODE: uint32_t
{
	LOCAL					= 0x00000001,
	REMOTE					= 0x00000002,
}IO_SCAN_MODE_T;

#pragma pack(1)

typedef struct SYS_CONTROL_REQUEST_HEAD
{
	uint8_t 						host_handshake_byte;
	SYS_CONTROL_COMMAND_T			command;
}SYS_CONTROL_REQUEST_HEAD_T;

typedef struct SYS_CONTROL_REQUEST
{
	SYS_CONTROL_REQUEST_HEAD_T		head;
	union
	{
		struct
		{
			IO_SCAN_MODE_T			mode;
		}swicth_io_mode;
	};
}SYS_CONTROL_REQUEST_T;

typedef struct SYS_CONTROL_RESPONSE_HEAD
{
	mutable uint8_t 				device_handshake_byte;
	int32_t							result;
}SYS_CONTROL_RESPONSE_HEAD_T;

typedef struct SYS_CONTROL_RESPONSE
{
	SYS_CONTROL_RESPONSE_HEAD_T		head;
	union
	{

	};
}SYS_CONTROL_RESPONSE_T;

#pragma pack()



}







#endif /* MAIN_SYS_TASK_CONTROL_HELPER_SYS_CONTROL_HELPER_DEF_HPP_ */
