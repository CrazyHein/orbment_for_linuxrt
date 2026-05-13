/*
 * cmd.hpp
 *
 *  Created on: 2026年3月20日
 *      Author: r2h
 */

#ifndef SLMP_COMMAND_CMD_HPP_
#define SLMP_COMMAND_CMD_HPP_

#include <memory>

#include "cmd_def.hpp"
#include "remote_operation.hpp"
#include "device_access.hpp"
#include "../message/msg_def.hpp"
#include "../memory/d_registers.hpp"

namespace orb_slmp
{
class command
{
public:
	command(const std::shared_ptr<d_registers> &d, const std::shared_ptr<d_registers> &w);
	uint16_t dispatch_command(MESSAGE_DATA_CODE_T encoding, uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end);
private:
	std::shared_ptr<d_registers> __d;
	std::shared_ptr<d_registers> __w;
	remote_operation __remote_operation;
	device_access __device_access;
};





}

#endif /* SLMP_COMMAND_CMD_HPP_ */
