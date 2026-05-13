/*
 * daq_protocol_def.hpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */

#ifndef MAIN_DATA_ACQUISITION_DAQ_PROTOCOL_DEF_HPP_
#define MAIN_DATA_ACQUISITION_DAQ_PROTOCOL_DEF_HPP_

#include <encryption/md5/md5.h>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"


using namespace orb_common;

namespace orb_main
{
typedef struct DAQ_FUNC_CODE
{
	union
	{
		uint8_t 						raw_value;
		struct
		{
			uint8_t						discard_tx	: 1;
			uint8_t						discard_rx	: 1;
			uint8_t						poll_tx		: 1;
			uint8_t						poll_rx		: 1;
			uint8_t						inquire		: 1;
			uint8_t						cmd			: 1;
			uint8_t						ack			: 1;
			uint8_t						exception	: 1;
		};
	};
}__attribute__((packed)) DAQ_FUNC_CODE_T;

typedef enum class DAQ_FUNC_CODE_VALUE
{
	DISCARD_TX = 1,
	DISCARD_RX = 2,
	POLL_TX = 4,
	POLL_RX = 8,
	INQUIRE = 16,
	RESET = 3,
	INQUIRE_EX = 31,
}DAQ_FUNC_CODE_VALUE_T;

typedef enum class DAQ_EXCEPTION_CODE: uint8_t
{
	NO_EXCEPTION						= 0x00,

}DAQ_EXCEPTION_CODE_T;

typedef struct DAQ_DATAGRAM_HEADER
{
	uint16_t 							transaction;
	char								protocol_identifier[3];//'D''A''Q'
	DAQ_FUNC_CODE_T						func;
	uint32_t							datagram_bytes;
}__attribute__((packed)) DAQ_DATAGRAM_HEADER_T;

typedef struct DAQ_DATAGRAM_EXCEPTION_RSP
{
	uint8_t								exception_code;
}__attribute__((packed)) DAQ_DATAGRAM_EXCEPTION_RSP_T;

typedef struct DAQ_DATAGRAM_INQUIRE_RSP
{
	uint32_t							capacity;
	uint32_t							tx_timestamp_size_in_word;
	uint32_t							diag_size_in_word;
	uint32_t							tx_bit_size_in_word;
	uint32_t							tx_blk_size_in_word;
	uint32_t							rx_timestamp_size_in_word;
	uint32_t							ctrl_size_in_word;
	uint32_t							rx_bit_size_in_word;
	uint32_t							rx_blk_size_in_word;
}__attribute__((packed)) DAQ_DATAGRAM_INQUIRE_RSP_T;

typedef struct DAQ_DATAGRAM_INQUIRE_EX_RSP
{
	MD5_HASH 							var_md5;
	MD5_HASH							io_md5;
	uint32_t							capacity;
	uint32_t							tx_timestamp_size_in_word;
	uint32_t							diag_size_in_word;
	uint32_t							tx_bit_size_in_word;
	uint32_t							tx_blk_size_in_word;
	uint32_t							rx_timestamp_size_in_word;
	uint32_t							ctrl_size_in_word;
	uint32_t							rx_bit_size_in_word;
	uint32_t							rx_blk_size_in_word;
}__attribute__((packed)) DAQ_DATAGRAM_INQUIRE_EX_RSP_T;

typedef struct DAQ_DATAGRAM_POLL_RSQ
{
	uint32_t							expect_frame_count;
}__attribute__((packed)) DAQ_DATAGRAM_POLL_RSQ_T;

typedef struct DAQ_DATAGRAM_POLL_RSP
{
	uint32_t							received_frame_count;
	uint32_t							residual_frame_count;
	uint32_t							corrupted_frame_count;
	uint32_t							timestamp_size_in_word;
	uint32_t							ad_size_in_word;
	uint32_t							bit_size_in_word;
	uint32_t							blk_size_in_word;
}__attribute__((packed)) DAQ_DATAGRAM_POLL_RSP_T;

typedef struct DAQ_DATAGRAM_RESET_RSQ
{
	int32_t								clock_bias;
}__attribute__((packed)) DAQ_DATAGRAM_RESET_RSQ_T;

typedef struct DAQ_DATAGRAM_CMD
{
	DAQ_DATAGRAM_HEADER_T				header;
	union
	{
		DAQ_DATAGRAM_POLL_RSQ_T			poll_cmd;
		DAQ_DATAGRAM_RESET_RSQ_T		rst_cmd;
	}cmd;
}__attribute__((packed)) DAQ_DATAGRAM_CMD_T;

typedef struct DAQ_DATAGRAM_ACK
{
	DAQ_DATAGRAM_HEADER_T				header;
	union
	{
		DAQ_DATAGRAM_INQUIRE_RSP_T		inquire_ack;
		DAQ_DATAGRAM_INQUIRE_EX_RSP_T	inquire_ex_ack;
		DAQ_DATAGRAM_POLL_RSP_T			poll_ack;
		DAQ_DATAGRAM_EXCEPTION_RSP_T	exception_ack;
	}ack;
}__attribute__((packed)) DAQ_DATAGRAM_ACK_T;


}







#endif /* MAIN_DATA_ACQUISITION_DAQ_PROTOCOL_DEF_HPP_ */
