/*
 * ip_models.hpp
 *
 *  Created on: 2026年2月14日
 *      Author: r2h
 */
#include <stdint.h>

#ifndef COMMON_IP_MODELS_HPP_
#define COMMON_IP_MODELS_HPP_

namespace orb_common
{

typedef enum class IP_MODEL: uint16_t
{
	IP_DUMMY															= 0x0000,
	PC104_SERIAL_PORT_SERVER											= 0x2001,//prototype smart gateway
	MOXA_SERIAL_PORT_SERVER												= 0x2002,//smart serial port server
	CIP_ASSEMBLY_IO														= 0x2003
}IP_MODEL_T;
}
#endif /* COMMON_IP_MODELS_HPP_ */
