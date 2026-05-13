/*
 * protocol_common.hpp
 *
 *  Created on: 2026年3月6日
 *      Author: r2h
 */

#ifndef ILINK_PROTOCOL_PROTOCOL_COMMON_HPP_
#define ILINK_PROTOCOL_PROTOCOL_COMMON_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"


using namespace orb_common;

namespace orb_ilink
{
#define ILINK_PROTOCOL_FLAG_INFO						("ARK")
#define ILINK_PROTOCOL_FLAG_SIZE						(3)

#define ILINK_PROTOCOL_FUNC_RESPONSE_FLAG 				(0x80)

typedef enum class PROTOCOL_FUNC_CODE: uint8_t
{
	DOWNLOAD						= 0x01,
	ECHO 							= 0x02,
	CLEAR							= 0x03,
	INFO							= 0x10,
	INITIALIZE						= 0x20,
}PROTOCOL_FUNC_CODE_T;

typedef enum class PROTOCOL_RECIPE_SEGMENT: uint8_t
{
	GLOBAL_EVENT					= 0x01,
	SCROLL							= 0x03,
	STEP							= 0x04,
	EXCEPTION						= 0x05, //Reliability Availability Serviceability
	USER_VAR						= 0x06
}PROTOCOL_RECIPE_SEGMENT_T;

#pragma pack(1)

typedef struct PROTOCOL_HEAD
{
	uint8_t 									transIndex;
	char										protocolFlag[ILINK_PROTOCOL_FLAG_SIZE];
}PROTOCOL_HEAD_T;

typedef struct PROTOCOL_FUNCTION_HEAD
{
	PROTOCOL_FUNC_CODE_T 						function;
}PROTOCOL_FUNCTION_HEAD_T;

typedef struct RECIPE_DOWNLOAD_REQUEST_HEAD
{
	PROTOCOL_RECIPE_SEGMENT_T 					recipe_segment;
	uint32_t 									content_size_in_byte;
}RECIPE_DOWNLOAD_REQUEST_HEAD_T;

typedef struct RECIPE_DOWNLOAD_RESPONSE_HEAD
{
	PROTOCOL_RECIPE_SEGMENT_T 					recipe_segment;
	uint32_t 									content_size_in_byte;
	int32_t										exception;
}RECIPE_DOWNLOAD_RESPONSE_HEAD_T;

typedef struct RECIPE_ECHO_REQUEST_HEAD
{
	PROTOCOL_RECIPE_SEGMENT_T 					recipe_segment;
	uint32_t 									start_index;
	uint32_t 									end_index;
}RECIPE_ECHO_REQUEST_HEAD_T;

typedef struct RECIPE_ECHO_RESPONSE_HEAD
{
	PROTOCOL_RECIPE_SEGMENT_T 					recipe_segment;
	uint32_t 									start_index;
	uint32_t 									end_index;
	int32_t										exception;
	uint32_t 									content_size_in_byte;
}RECIPE_ECHO_RESPONSE_HEAD_T;

typedef struct RECIPE_CLEAR_REQUEST_HEAD
{
	PROTOCOL_RECIPE_SEGMENT_T 					recipe_segment;
	uint32_t 									start_index;
	uint32_t 									end_index;
}RECIPE_CLEAR_REQUEST_HEAD_T;

typedef struct RECIPE_CLEAR_RESPONSE_HEAD
{
	PROTOCOL_RECIPE_SEGMENT_T 					recipe_segment;
	uint32_t 									start_index;
	uint32_t 									end_index;
	int32_t										exception;
}RECIPE_CLEAR_RESPONSE_HEAD_T;

typedef struct ENGINE_INFO_RESPONSE_HEAD
{
	int32_t										exception;
	uint32_t									version;
	uint32_t									step_capacity;
	uint32_t									throughput;
}ENGINE_INFO_RESPONSE_HEAD_T;

typedef struct RECIPE_INITIALIZE_REQUEST_HEAD
{
	uint32_t 									content_size_in_byte;
}RECIPE_INITIALIZE_REQUEST_HEAD_T;

typedef struct RECIPE_INITIALIZE_RESPONSE_HEAD
{
	uint32_t 									content_size_in_byte;
	int32_t										exception;
}RECIPE_INITIALIZE_RESPONSE_HEAD_T;


typedef struct PROTOCOL_FRAME
{
	PROTOCOL_HEAD_T 							protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 					function_head;
	union
	{
		RECIPE_DOWNLOAD_REQUEST_HEAD_T 			download_request_head;
		RECIPE_DOWNLOAD_RESPONSE_HEAD_T 		download_response_head;
		RECIPE_ECHO_REQUEST_HEAD_T				echo_request_head;
		RECIPE_ECHO_RESPONSE_HEAD_T				echo_response_head;
		RECIPE_CLEAR_REQUEST_HEAD_T				clear_request_head;
		RECIPE_CLEAR_RESPONSE_HEAD_T			clear_response_head;
		ENGINE_INFO_RESPONSE_HEAD_T				info_response_head;
		RECIPE_INITIALIZE_REQUEST_HEAD_T 		initialize_request_head;
		RECIPE_INITIALIZE_RESPONSE_HEAD_T 		initialize_response_head;
	};
}PROTOCOL_FRAME_T;

typedef struct PROTOCOL_RECIPE_DOWNLOAD_RSQ_FRAME
{
	PROTOCOL_HEAD_T 							protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 					function_head;
	RECIPE_DOWNLOAD_REQUEST_HEAD_T				request;
}PROTOCOL_RECIPE_DOWNLOAD_RSQ_FRAME_T;

typedef struct PROTOCOL_RECIPE_DOWNLOAD_RSP_FRAME
{
	PROTOCOL_HEAD_T 							protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 					function_head;
	RECIPE_DOWNLOAD_RESPONSE_HEAD_T				response;
}PROTOCOL_RECIPE_DOWNLOAD_RSP_FRAME_T;

typedef struct PROTOCOL_RECIPE_ECHO_RSQ_FRAME
{
	PROTOCOL_HEAD_T 							protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 					function_head;
	RECIPE_ECHO_REQUEST_HEAD_T					request;
}PROTOCOL_RECIPE_ECHO_RSQ_FRAME_T;

typedef struct PROTOCOL_RECIPE_ECHO_RSP_FRAME
{
	PROTOCOL_HEAD_T 							protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 					function_head;
	RECIPE_ECHO_RESPONSE_HEAD_T					response;
}PROTOCOL_RECIPE_ECHO_RSP_FRAME_T;

typedef struct PROTOCOL_RECIPE_CLEAR_RSQ_FRAME
{
	PROTOCOL_HEAD_T 							protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 					function_head;
	RECIPE_CLEAR_REQUEST_HEAD_T					request;
}PROTOCOL_RECIPE_CLEAR_RSQ_FRAME_T;

typedef struct PROTOCOL_RECIPE_CLEAR_RSP_FRAME
{
	PROTOCOL_HEAD_T 							protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 					function_head;
	RECIPE_CLEAR_RESPONSE_HEAD_T				response;
}PROTOCOL_RECIPE_CLEAR_RSP_FRAME_T;

typedef struct PROTOCOL_ENGINE_INFO_RSQ_FRAME
{
	PROTOCOL_HEAD_T 							protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 					function_head;
}PROTOCOL_ENGINE_INFO_RSQ_FRAME_T;

typedef struct PROTOCOL_ENGINE_INFO_RSP_FRAME
{
	PROTOCOL_HEAD_T 							protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 					function_head;
	ENGINE_INFO_RESPONSE_HEAD_T					response;
}PROTOCOL_ENGINE_INFO_RSP_FRAME_T;

typedef struct PROTOCOL_RECIPE_INITIALIZE_RSQ_FRAME
{
	PROTOCOL_HEAD_T 							protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 					function_head;
	RECIPE_INITIALIZE_REQUEST_HEAD_T			request;
}PROTOCOL_RECIPE_INITIALIZE_RSQ_FRAME_T;

typedef struct PROTOCOL_RECIPE_INITIALIZATION_RSP_FRAME
{
	PROTOCOL_HEAD_T 							protocol_head;
	PROTOCOL_FUNCTION_HEAD_T 					function_head;
	RECIPE_INITIALIZE_RESPONSE_HEAD_T			response;
}PROTOCOL_RECIPE_INITIALIZE_RSP_FRAME_T;

#pragma pack()

inline PROTOCOL_FUNC_CODE_T make_response_func_code(PROTOCOL_FUNC_CODE_T code){
	return (PROTOCOL_FUNC_CODE_T)((uint8_t)code | ILINK_PROTOCOL_FUNC_RESPONSE_FLAG);
}

}






#endif /* ILINK_PROTOCOL_PROTOCOL_COMMON_HPP_ */
