/*
 * remote_operation.cpp
 *
 *  Created on: 2026年3月20日
 *      Author: r2h
 */
#include "remote_operation.hpp"

namespace orb_slmp
{
const READ_TYPE_NAME_RSP_BINARY_T remote_operation::__type_name{};

uint16_t remote_operation::on_read_type_name_binary(uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end)
{
	if(rsp_size < sizeof(READ_TYPE_NAME_RSP_BINARY_T))
		throw orbment_ex(error_classification_t::orbment, SLMP_INSUFFICIENT_BUFFER_SPACE);

	memcpy(rsp_buffer, &remote_operation::__type_name, sizeof(READ_TYPE_NAME_RSP_BINARY_T));
	end = 0xFFFF & ORBMENT_OK;

	return sizeof(READ_TYPE_NAME_RSP_BINARY_T);
}


}
