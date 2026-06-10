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

typedef struct UNIT_INFO
{
	uint16_t bits : 4;
	uint16_t category : 4;
	uint16_t reserved : 12;
}UNIT_INFO_T;

#pragma pack()

}
#endif /* RDEVICES_CONFIGURATION_MODULE_HPP_ */
