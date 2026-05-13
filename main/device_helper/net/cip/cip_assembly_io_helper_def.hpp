/*
 * cip_assembly_io_helper_def.hpp
 *
 *  Created on: 2026年2月15日
 *      Author: r2h
 */

#ifndef MAIN_DEVICE_HELPER_NET_CIP_CIP_ASSEMBLY_IO_HELPER_DEF_HPP_
#define MAIN_DEVICE_HELPER_NET_CIP_CIP_ASSEMBLY_IO_HELPER_DEF_HPP_

#include "../../../../common/error_code.hpp"
#include "../../../../common/exception.hpp"
#include "../../../../common/r_models.hpp"

#include "../../../../peripheral/ip_device/cip/cip_assembly_io.hpp"

using namespace orb_common;
using namespace orb_peripheral;

namespace orb_main
{
#pragma pack(1)

typedef struct CIP_ASSEMBLY_IO_H_DIAG_AREA
{
	CIP_ASSEMBLY_IO_UNIT_INFO_T	info;
	CIP_ASSEMBLY_IO_UNIT_DIAG_T	diag;
}CIP_ASSEMBLY_IO_H_DIAG_AREA_T;

#pragma pack()
}







#endif /* MAIN_DEVICE_HELPER_NET_CIP_CIP_ASSEMBLY_IO_HELPER_DEF_HPP_ */
