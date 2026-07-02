/*
 * r_models.hpp
 *
 *  Created on: 2026年1月28日
 *      Author: r2h
 */
#include <stdint.h>

#ifndef COMMON_R_MODELS_HPP_
#define COMMON_R_MODELS_HPP_

namespace orb_common
{

#define CCPU_DEDICATED_FUNCTION_NORMAL_RESULT				(0)

typedef enum class R_MODEL: uint16_t
{
	R_DUMMY											= 0x0000,
	RX10											= 0x0001,//16bit AC110 Input
	RX40C7											= 0x0002,//16bit DC24 Input
	RX41C4											= 0x0003,//32bit DC24 Input
	RX42C4											= 0x0004,//64bit DC24 Input
	RX40PC6H										= 0x0005, //16bit DC24 PC High speed Input
	RX40NC6H										= 0x0006,//16bit DC24 NC High speed Input
	RX41C6HS										= 0x0007,//32bit DC24 High speed Input
	RX61C6HS										= 0x0008, //32bit DC5 High speed Input

	RY10R2											= 0x0009,//16bit Relay Output
	RY40NT5P										= 0x000A,//16bit Transistor Leak Output
	RY41NT2P										= 0x000B,//32bit Transistor Leak Output
	RY41NT2H										= 0x000C,//32bit Transistor Leak High speed Output
	RY42NT2P										= 0x000D,//64bit Transistor Leak Output
	RY40PT5P										= 0x000E,//16bit Transistor Source Output
	RY41PT1P										= 0x000F,//32bit Transistor Source Output
	RY41PT2H										= 0x0010,//32bit Transistor Source High speed Output
	RY42PT1P										= 0x0011,//64bit Transistor Source Output

	RH42C4NT2P										= 0x0012,//32bit DC24 Input + 32bit Transistor Leak Output

	RX40NC6S_TS_S									= 0x0013,//Safety 16bit DC24 Input
	RY48PT20S_TS_S									= 0x0014,

	R60AD4											= 0x0020,
	R60ADV8											= 0x0021,
	R60ADI8											= 0x0022,

	R60DA4											= 0x0030,
	R60DAV8											= 0x0031,
	R60DAI8											= 0x0032,

	R60TD8_G										= 0x0040,
	R60RD8_G										= 0x0041,

	R60TCRT4										= 0x0050,
	R60TCTRT2TT2									= 0x0051,

	RJ71DN91_MASTER									= 0x0060,
	RJ71DN91_SLAVE									= 0x0061,

	RD77MS2											= 0x0070,
	RD77MS4											= 0x0071,
	RD77MS8											= 0x0072,
	RD77MS16										= 0x0073,

	RJ71EC92										= 0x00F0,

//	RD78G4											= 0x0100,
//	RD78G8											= 0x0101,
//	RD78G16											= 0x0102,
//	RD78G32											= 0x0103,
//	RD78G64											= 0x0104,
//	RD78GHV											= 0x0105,
//	RD78GHW											= 0x0106,
//	GENERAL_MOTION_CONTROLLER						= 0x0110,

	RD55UP06_V										= 0x0100,
	RD55UP12_V										= 0x0101,
	RD55UP06_V_SMART_ECAT							= 0x0102,
	RD55UP12_V_SMART_ECAT							= 0x0103,

	R12CCPU_V										= 0x1000,
	R12CCPU_V_SMART_ECAT							= 0x1001,

	GENERAL_SOFT_CCPU_M								= 0x8000,
	GENERAL_SOFT_CCPU_SM							= 0x8001,
	GENERAL_SOFT_CCPU_D								= 0x8002,
	GENERAL_SOFT_CCPU_SD							= 0x8003,
	GENERAL_SOFT_CCPU_B								= 0x8004,
	GENERAL_SOFT_CCPU_W								= 0x8005,
	GENERAL_SOFT_CCPU_ZR							= 0x8006,

	SHM_GENERIC_PDO_1K_1K							= 0x8010,
	SHM_GENERIC_PDO_2K_2K							= 0x8011,
	SHM_GENERIC_PDO_4K_4K							= 0x8012,
	SHM_GENERIC_PDO_8K_8K							= 0x8013,
	SHM_GENERIC_PDO_16K_16K							= 0x8014,
	SHM_GENERIC_PDO_32K_32K							= 0x8015,

	SHM_ECAT_IO_MASTER								= 0x8020
}R_MODEL_T;

}






#endif /* COMMON_R_MODELS_HPP_ */
