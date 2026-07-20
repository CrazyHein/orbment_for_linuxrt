/*
 * amec_jy_mc_def.hpp
 *
 *  Created on: 2026年7月16日
 *      Author: r2h
 */

#ifndef PERIPHERAL_SERIAL_PORT_PROTOCOL_MC_AMEC_JY_MC_DEF_HPP_
#define PERIPHERAL_SERIAL_PORT_PROTOCOL_MC_AMEC_JY_MC_DEF_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"

using namespace orb_common;

namespace orb_peripheral_amecjy
{
#pragma pack(1)

typedef struct PREFIX
{
	uint8_t stx;
	uint8_t station_num[2];
	uint8_t cpu_num[2];
}PREFIX_T;

typedef struct SUFFIX
{
	uint8_t check_sum[2];
	uint8_t etx;
	uint8_t cr;
}SUFFIX_T;

typedef struct REQ_HEADER
{
	PREFIX_T prefix;
	uint8_t wait_time;
	uint8_t cmd[3];
	uint8_t device_name[6];
	uint8_t sep;
	uint8_t device_num[2];
}REQ_HEADER_T;

typedef struct READ_REQ
{
	REQ_HEADER_T header;
	SUFFIX_T suffix;
}READ_REQ_T;

typedef struct WRITE_REQ_HEADER
{
	REQ_HEADER_T header;
	uint8_t sep2;
}WRITE_REQ_HEADER_T;

typedef struct RSP_HEADER
{
	PREFIX_T prefix;
	uint8_t ret[2];
}RSP_HEADER_T;

typedef struct EXCEPTION_INFO
{
	uint8_t ec1[2];
	uint8_t ec2[2];
	uint8_t cmd[3];
}EXCEPTION_INFO_T;

typedef struct EXCEPTION_RSP
{
	RSP_HEADER_T header;
	EXCEPTION_INFO_T exception;
	SUFFIX_T suffix;
}EXCEPTION_RSP_T;


#pragma pack()




}
#endif /* PERIPHERAL_SERIAL_PORT_PROTOCOL_MC_AMEC_JY_MC_DEF_HPP_ */
