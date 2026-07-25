/*
 * module.hpp
 *
 *  Created on: 2026年6月9日
 *      Author: r2h
 */

#ifndef RDEVICES_CONFIGURATION_MODULE_HPP_
#define RDEVICES_CONFIGURATION_MODULE_HPP_


#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

using namespace orb_common;

namespace orb_devices
{
#pragma pack(2)

typedef struct UNIT_INFO1
{
	uint16_t reserved 	: 14;
	uint16_t series 	: 1;
	uint16_t installed 	: 1;
}UNIT_INFO1_T;

typedef struct UNIT_INFO2
{
	uint16_t bits 		: 4;
	uint16_t category 	: 4;
	uint16_t reserved 	: 8;
}UNIT_INFO2_T;

typedef struct UNIT_INFO3
{
	uint16_t reserved;
}UNIT_INFO3_T;

#pragma pack()

}
#endif /* RDEVICES_CONFIGURATION_MODULE_HPP_ */
