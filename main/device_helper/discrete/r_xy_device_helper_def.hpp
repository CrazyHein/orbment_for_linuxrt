/*
 * r_xy_device_helper_def.hpp
 *
 *  Created on: 2026年2月11日
 *      Author: r2h
 */

#ifndef MAIN_DEVICE_HELPER_DISCRETE_R_XY_DEVICE_HELPER_DEF_HPP_
#define MAIN_DEVICE_HELPER_DISCRETE_R_XY_DEVICE_HELPER_DEF_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/r_models.hpp"


using namespace orb_common;

namespace orb_main
{
#pragma pack(2)
typedef union alignas(2) R_XY_DEVICE_PROCESS_IN_DATA
{
	struct
	{
		uint16_t			input_data[1];
		uint16_t			output_data_readback[1];
	}xy16_device;
	struct
	{
		uint16_t			input_data[1];
	}x16_device;
	struct
	{
		uint16_t			output_data_readback[1];
	}y16_device;
	struct
	{
		uint16_t			input_data[2];
		uint16_t			output_data_readback[2];
	}xy32_device;
	struct
	{
		uint16_t			input_data[2];
	}x32_device;
	struct
	{
		uint16_t			output_data_readback[2];
	}y32_device;
	struct
	{
		uint16_t			input_data[4];
	}x64_device;
	struct
	{
		uint16_t			output_data_readback[4];
	}y64_device;
}R_XY_DEVICE_PROCESS_IN_DATA_T;

typedef union alignas(2) R_XY_DEVICE_PROCESS_OUT_DATA
{
	struct
	{
		uint16_t			output_data[1];
	}y16_device;
	struct
	{
		uint16_t			output_data[1];
	}xy16_device;
	struct
	{
		uint16_t			output_data[2];
	}y32_device;
	struct
	{
		uint16_t			output_data[2];
	}xy32_device;
	struct
	{
		uint16_t			output_data[4];
	}y64_device;
}R_XY_DEVICE_PROCESS_OUT_DATA_T;

#pragma pack()
}





#endif /* MAIN_DEVICE_HELPER_DISCRETE_R_XY_DEVICE_HELPER_DEF_HPP_ */
