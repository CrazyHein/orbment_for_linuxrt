/*
 * cip_assembly_io_def.hpp
 *
 *  Created on: 2026年2月15日
 *      Author: r2h
 */

#ifndef PERIPHERAL_IP_DEVICE_CIP_CIP_ASSEMBLY_IO_DEF_HPP_
#define PERIPHERAL_IP_DEVICE_CIP_CIP_ASSEMBLY_IO_DEF_HPP_

#include <socket/socket.hpp>

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/ip_models.hpp"

using namespace orb_common;

#include "../base/ip_base_device.hpp"

namespace orb_peripheral
{

typedef struct CIP_ASSEMBLY_IO_UNIT_INFO
{
	orb_utility::IPv4_STRING	remote_ip;
	uint16_t					remote_port;
	int32_t						sync_priority;
	int32_t						signal_index;
	int32_t						timeout;
	int32_t						interval;
	uint16_t					input_size_in_byte;
	uint16_t					output_size_in_byte;
}__attribute__((packed))CIP_ASSEMBLY_IO_UNIT_INFO_T;

typedef enum class CIP_ASSEMBLY_IO_UNIT_CONNECTION : uint8_t
{
	NOT_CONNECTED					= 0x00,
	CONNECTED						= 0x01,
	CONNECTED_WITH_EXCEPTION		= 0x02,
	CONNECTED_WITH_DATA_MISSING		= 0x03,
	SYNC_TASK_TERMINATED			= 0x04
}CIP_ASSEMBLY_IO_UNIT_CONNECTION_T;

typedef struct CIP_ASSEMBLY_IO_UNIT_DIAG
{
	CIP_ASSEMBLY_IO_UNIT_CONNECTION_T	connection_status;
	uint8_t								status_code;
	uint32_t							interval;
	uint32_t							interval_min;
	uint32_t							interval_max;
	uint16_t							actual_input_size_in_byte;
}__attribute__((packed))CIP_ASSEMBLY_IO_UNIT_DIAG_T;




}


#endif /* PERIPHERAL_IP_DEVICE_CIP_CIP_ASSEMBLY_IO_DEF_HPP_ */
