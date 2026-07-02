/*
 * shm_generic_device_helper_def.hpp
 *
 *  Created on: 2026年6月29日
 *      Author: r2h
 */

#ifndef MAIN_DEVICE_HELPER_SHM_GENERIC_SHM_GENERIC_DEVICE_HELPER_DEF_HPP_
#define MAIN_DEVICE_HELPER_SHM_GENERIC_SHM_GENERIC_DEVICE_HELPER_DEF_HPP_

#include "../../../../common/error_code.hpp"
#include "../../../../common/exception.hpp"
#include "../../../../common/r_models.hpp"


using namespace orb_common;

namespace orb_main
{
#pragma pack(2)
typedef union alignas(2) SHM_GENERIC_DEVICE_PROCESS_IN_DATA
{
	struct
	{
		uint8_t				input_data[1024];
		uint8_t				output_data_readback[1024];
	}pdo_1k_1k;
	struct
	{
		uint8_t				input_data[1024*2];
		uint8_t				output_data_readback[1024*2];
	}pdo_2k_2k;
	struct
	{
		uint8_t				input_data[1024*4];
		uint8_t				output_data_readback[1024*4];
	}pdo_4k_4k;
	struct
	{
		uint8_t				input_data[1024*8];
		uint8_t				output_data_readback[1024*8];
	}pdo_8k_8k;
	struct
	{
		uint8_t				input_data[1024*16];
		uint8_t				output_data_readback[1024*16];
	}pdo_16k_16k;
	struct
	{
		uint8_t				input_data[1024*32];
		uint8_t				output_data_readback[1024*32];
	}pdo_32k_32k;
}SHM_GENERIC_DEVICE_PROCESS_IN_DATA_T;

typedef union alignas(2) SHM_GENERIC_DEVICE_PROCESS_OUT_DATA
{
	struct
	{
		uint8_t				output_data[1024];
	}pdo_1k_1k;
	struct
	{
		uint8_t				output_data[1024*2];
	}pdo_2k_2k;
	struct
	{
		uint8_t				output_data[1024*4];
	}pdo_4k_4k;
	struct
	{
		uint8_t				output_data[1024*8];
	}pdo_8k_8k;
	struct
	{
		uint8_t				output_data[1024*16];
	}pdo_16k_16k;
	struct
	{
		uint8_t				output_data[1024*32];
	}pdo_32k_32k;
}SHM_GENERIC_DEVICE_PROCESS_OUT_DATA_T;
#pragma pack()
}
#endif /* MAIN_DEVICE_HELPER_SHM_GENERIC_SHM_GENERIC_DEVICE_HELPER_DEF_HPP_ */
