/*
 * remote_operation.hpp
 *
 *  Created on: 2026年3月20日
 *      Author: r2h
 */

#ifndef SLMP_COMMAND_REMOTE_OPERATION_HPP_
#define SLMP_COMMAND_REMOTE_OPERATION_HPP_

#include <cstring>

#include "cmd_def.hpp"

namespace orb_slmp
{

#pragma pack(1)
typedef struct READ_TYPE_NAME_REQ_BINARY
{
	COMMAND_BINARY_T cmd;
	uint16_t sub;

	READ_TYPE_NAME_REQ_BINARY()
	{
		cmd = COMMAND_BINARY_T::READ_TYPE_NAME;
		sub = 0x0000;
	}
}READ_TYPE_NAME_RSQ_BINARY_T;

typedef struct READ_TYPE_NAME_RSP_BINARY
{
	char model[16];
	uint16_t code;
	READ_TYPE_NAME_RSP_BINARY()
	{
		memset(model, 0x20, sizeof(model));
		memcpy(model, "orbment_plc", sizeof("orbment_plc"));
		code = 0x8366;
	}
}READ_TYPE_NAME_RSP_BINARY_T;

#pragma pack()

class remote_operation
{
public:
	remote_operation() = default;
	uint16_t on_read_type_name_binary(uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end);
private:
	static const READ_TYPE_NAME_RSP_BINARY_T __type_name;
//	static

};

}

#endif /* SLMP_COMMAND_REMOTE_OPERATION_HPP_ */
