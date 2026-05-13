/*
 * data_packager_def.hpp
 *
 *  Created on: 2026年3月6日
 *      Author: r2h
 */

#ifndef ILINK_PROTOCOL_DATA_PACKAGER_DEF_HPP_
#define ILINK_PROTOCOL_DATA_PACKAGER_DEF_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"


using namespace orb_common;

namespace orb_ilink
{

#define ILINK_MAX_PACKAGE_SIZE						1460
#define ILINK_MAX_PACKAGE_QUANTITY					4096

#define ILINK_DATA_PACKAGE_INDEX(i) 				(i&0x7FFF)
#define ILINK_DATA_LAST_PACKAGE_INDEX(i) 			(i&0x8000)
#define ILINK_DATA_MAKE_LAST_PACKAGE_INDEX(i) 		(i|0x8000)

#define ILINK_COOKIE_LENGTH 						(4)
#define ILINK_COOKIE_STR 							("AMEC")

#pragma pack(1)

typedef struct DATA_PACKAGE_HEAD
{
	char 			cookie[ILINK_COOKIE_LENGTH];
	uint32_t 		total_length;
	uint16_t 		index;
	uint16_t 		length;
}DATA_PACKAGE_HEAD_T;

typedef struct DATA_PACKAGE
{
	union
	{
		uint8_t raw[ILINK_MAX_PACKAGE_SIZE];
		struct
		{
			DATA_PACKAGE_HEAD_T 		header;
			uint8_t 					data[ILINK_MAX_PACKAGE_SIZE - sizeof(DATA_PACKAGE_HEAD)];
		};
	};
}DATA_PACKAGE_T;

#pragma pack()




}

#endif /* ILINK_PROTOCOL_DATA_PACKAGER_DEF_HPP_ */
