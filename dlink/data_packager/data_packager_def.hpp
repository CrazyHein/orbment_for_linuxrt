/*
 * data_packager_def.hpp
 *
 *  Created on: 2026年2月5日
 *      Author: r2h
 */

#ifndef DLINK_DATA_PACKAGER_DATA_PACKAGER_DEF_HPP_
#define DLINK_DATA_PACKAGER_DATA_PACKAGER_DEF_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

using namespace orb_common;

namespace orb_dlink
{
#define MAX_PACKAGE_SIZE						(1460)
#define MAX_PACKAGE_QUANTITY					(1024)

#define DATA_PACKAGE_INDEX(i) 					(i&0x7FFF)
#define DATA_LAST_PACKAGE_INDEX(i) 				(i&0x8000)
#define DATA_MAKE_LAST_PACKAGE_INDEX(i) 		(i|0x8000)

#define COOKIE_LENGTH 							(4)
#define COOKIE_STR 								("AMEC")

#pragma pack(1)
typedef struct DATA_PACKAGE_HEAD
{
	char 			cookie[COOKIE_LENGTH];
	uint32_t 		total_length;
	uint16_t 		index;
	uint16_t 		length;
}DATA_PACKAGE_HEAD_T;

typedef struct DATA_PACKAGE
{
	union
	{
		uint8_t 						raw[MAX_PACKAGE_SIZE];
		struct
		{
			DATA_PACKAGE_HEAD_T 		header;
			uint8_t 					data[MAX_PACKAGE_SIZE - sizeof(DATA_PACKAGE_HEAD_T)];
		};
	};
}DATA_PACKAGE_T;

#pragma pack()

}







#endif /* DLINK_DATA_PACKAGER_DATA_PACKAGER_DEF_HPP_ */
