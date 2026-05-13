/*
 * protocol_def.hpp
 *
 *  Created on: 2026年2月9日
 *      Author: r2h
 */

#ifndef DLINK_PROTOCOL_PROTOCOL_DEF_HPP_
#define DLINK_PROTOCOL_PROTOCOL_DEF_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "../memory/common_def.hpp"


using namespace orb_common;

namespace orb_dlink
{
#define PROTOCOL_FLAG_INFO				("CYB")
#define PROTOCOL_FLAG_SIZE				(3)

#define PROTOCOL_FUNC_RESPONSE_FLAG 	(0x80)
typedef enum class PROTOCOL_FUNC_CODE : uint8_t
{
	WRITE 								= 0x01,
	READ 								= 0x02
}PROTOCOL_FUNC_CODE_T;

#pragma pack(1)
typedef struct PROTOCOL_HEAD
{
	uint8_t 							trans_idx;
	char								protocol_flag[PROTOCOL_FLAG_SIZE];
}PROTOCOL_HEAD_T;

typedef struct PROTOCOL_FUNCTION_HEAD
{
	PROTOCOL_FUNC_CODE_T 				function;
}PROTOCOL_FUNCTION_HEAD_T;

typedef struct FUNC_WRITE_REQUEST_HEAD
{
	MEMORY_SEGMENT_T 	segment;
	int32_t 			start;
	int32_t 			length;
}FUNC_WRITE_REQUEST_HEAD_T;

typedef struct FUNC_WRITE_RESPONSE_HEAD
{
	MEMORY_SEGMENT_T 	segment;
	int32_t 			start;
	int32_t 			length;
	uint16_t			exception_code;
}FUNC_WRITE_RESPONSE_HEAD_T;

typedef struct FUNC_READ_REQUEST_HEAD
{
	MEMORY_SEGMENT_T 	segment;
	int32_t 			start;
	int32_t 			length;
}FUNC_READ_REQUEST_HEAD_T;

typedef struct FUNC_READ_RESPONSE_HEAD
{
	MEMORY_SEGMENT_T 	segment;
	int32_t 			start;
	int32_t 			length;
	uint16_t			exception_code;
}FUNC_READ_RESPONSE_HEAD_T;


typedef struct PROTOCOL_FRAME
{
	PROTOCOL_HEAD_T 					protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 			function_head;
	union
	{
		FUNC_WRITE_REQUEST_HEAD_T 		write_request_head;
		FUNC_WRITE_RESPONSE_HEAD_T 		write_response_head;
		FUNC_READ_REQUEST_HEAD_T		read_request_head;
		FUNC_READ_RESPONSE_HEAD_T		read_response_head;

	};
}PROTOCOL_FRAME_T;

#pragma pack()
}







#endif /* DLINK_PROTOCOL_PROTOCOL_DEF_HPP_ */
