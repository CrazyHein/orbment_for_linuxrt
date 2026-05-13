/*
 * cmd.cpp
 *
 *  Created on: 2026年3月20日
 *      Author: r2h
 */
#include <iomanip>
#include "cmd.hpp"


namespace orb_slmp
{
command::command(const std::shared_ptr<d_registers> &d, const std::shared_ptr<d_registers> &w): __d{d}, __w{w}, __device_access{d, w}
{

}

uint16_t command::dispatch_command(MESSAGE_DATA_CODE_T encoding, uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end)
{
	if(encoding == MESSAGE_DATA_CODE_T::ASCII)
		throw orbment_ex(error_classification_t::orbment, SLMP_UNSUPPORTED_DATA_FRAME_ENCODING);
	if(req_size < sizeof(GENERAL_COMMAND_BINARY_T))
		throw orbment_ex(error_classification_t::orbment, SLMP_INVALID_COMMAND);

	GENERAL_COMMAND_BINARY_T *cmd = (GENERAL_COMMAND_BINARY_T*)req_buffer;
	switch(cmd->cmd)
	{
	case COMMAND_BINARY_T::READ_TYPE_NAME:
		return __remote_operation.on_read_type_name_binary(req_buffer, req_size, rsp_buffer, rsp_size, end);
	case COMMAND_BINARY_T::DEVICE_BATCH_READ:
		return __device_access.on_device_batch_read_binary(req_buffer, req_size, rsp_buffer, rsp_size, end);
	case COMMAND_BINARY_T::DEVICE_BATCH_WRITE:
		return __device_access.on_device_batch_write_binary(req_buffer, req_size, rsp_buffer, rsp_size, end);
	case COMMAND_BINARY_T::DEVICE_BLOCK_READ:
		return __device_access.on_device_block_read_binary(req_buffer, req_size, rsp_buffer, rsp_size, end);
	case COMMAND_BINARY_T::DEVICE_BLOCK_WRITE:
		return __device_access.on_device_block_write_binary(req_buffer, req_size, rsp_buffer, rsp_size, end);
	default:
		throw orbment_ex(error_classification_t::orbment, SLMP_UNSUPPORTED_COMMAND);
	}
}


}
