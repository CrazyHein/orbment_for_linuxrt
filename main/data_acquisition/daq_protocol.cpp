/*
 * daq_protocol.cpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */
#include <cstring>

#include <socket/socket.hpp>
#include <tools/tools.hpp>
#include "daq_protocol.hpp"

using namespace orb_utility;

namespace orb_main
{
daq_protocol::daq_protocol(int32_t tcp, const std::shared_ptr<daq_data_queue>  &mem, MD5_HASH &var_md5, MD5_HASH &io_md5, int32_t rtimeout, int32_t wtimeout):
		__tcp(tcp), __mem(mem), __io_list_file_md5_hash{io_md5}, __variable_catalogue_file_md5_hash{var_md5},
		__transaction(0),
		__recv_timeout(rtimeout), __send_timeout(wtimeout),
		__datagram_cmd{}, __datagram_ack{}
{
	memcpy(__datagram_ack.header.protocol_identifier, __PROTOCOL_ID, sizeof(__PROTOCOL_ID));
	orb_utility::ms_to_timespec(rtimeout, &__recv_timeout_s);
	orb_utility::ms_to_timespec(wtimeout, &__send_timeout_s);
}

daq_protocol::~daq_protocol(){}

void daq_protocol::set_socket(int32_t tcp)
{
	__tcp = tcp;
}

void daq_protocol::on_sync_data()
{
	try
	{
		__recv_cmd_datagram();
		DAQ_FUNC_CODE_VALUE_T cmd = (DAQ_FUNC_CODE_VALUE_T)(__datagram_cmd.header.func.raw_value & (uint8_t)0x1F);
		switch(cmd)
		{
		case DAQ_FUNC_CODE_VALUE_T::POLL_TX:
			if(__datagram_cmd.header.datagram_bytes == sizeof(DAQ_DATAGRAM_POLL_RSQ_T))
				__on_poll(__datagram_cmd.header.transaction, true, false, __datagram_cmd.cmd.poll_cmd.expect_frame_count);
			else
				throw orbment_ex(error_classification_t::orbment, DAQ_RECV_INVALID_CMD_PARAM, "POLL_TX");
			break;
		case DAQ_FUNC_CODE_VALUE_T::POLL_RX:
			if(__datagram_cmd.header.datagram_bytes == sizeof(DAQ_DATAGRAM_POLL_RSQ_T))
				__on_poll(__datagram_cmd.header.transaction, false, true, __datagram_cmd.cmd.poll_cmd.expect_frame_count);
			else
				throw orbment_ex(error_classification_t::orbment, DAQ_RECV_INVALID_CMD_PARAM, "POLL_RX");
			break;
		case DAQ_FUNC_CODE_VALUE_T::RESET:
			if(__datagram_cmd.header.datagram_bytes == sizeof(DAQ_DATAGRAM_RESET_RSQ_T))
				__on_reset(__datagram_cmd.header.transaction, __datagram_cmd.cmd.rst_cmd.clock_bias);
			else
				throw orbment_ex(error_classification_t::orbment, DAQ_RECV_INVALID_CMD_PARAM, "RESET");
			break;
		case DAQ_FUNC_CODE_VALUE_T::DISCARD_TX:
			if(__datagram_cmd.header.datagram_bytes == 0)
				__on_discard(__datagram_cmd.header.transaction, true, false);
			else
				throw orbment_ex(error_classification_t::orbment, DAQ_RECV_INVALID_CMD_PARAM, "DISCARD_TX");
			break;
		case DAQ_FUNC_CODE_VALUE_T::DISCARD_RX:
			if(__datagram_cmd.header.datagram_bytes == 0)
				__on_discard(__datagram_cmd.header.transaction, false, true);
			else
				throw orbment_ex(error_classification_t::orbment, DAQ_RECV_INVALID_CMD_PARAM, "DISCARD_RX");
			break;
		case DAQ_FUNC_CODE_VALUE_T::INQUIRE:
			if(__datagram_cmd.header.datagram_bytes == 0)
				__on_inquire(__datagram_cmd.header.transaction);
			else
				throw orbment_ex(error_classification_t::orbment, DAQ_RECV_INVALID_CMD_PARAM, "INQUIRE");
			break;
		case DAQ_FUNC_CODE_VALUE_T::INQUIRE_EX:
			if(__datagram_cmd.header.datagram_bytes == 0)
				__on_inquire_ex(__datagram_cmd.header.transaction);
			else
				throw orbment_ex(error_classification_t::orbment, DAQ_RECV_INVALID_CMD_PARAM, "INQUIRE_EX");
			break;
		default:
			throw orbment_ex(error_classification_t::orbment, DAQ_RECV_INVALID_CMD, "n/a");
		}
	}
	catch(...)
	{
		throw;
	}
}

void daq_protocol::__recv_cmd_datagram()
{
	auto r = __recv_timeout_s;
	socket_recv(__tcp, (uint8_t*)&__datagram_cmd, sizeof(DAQ_DATAGRAM_HEADER_T), &r);

	if(strncmp(__datagram_cmd.header.protocol_identifier, __PROTOCOL_ID, sizeof(__PROTOCOL_ID)) != 0 || __datagram_cmd.header.func.cmd != 1)
		throw orbment_ex(error_classification_t::orbment, DAQ_RECV_INVALID_DATAGRAM, "n/a");
	if(__datagram_cmd.header.datagram_bytes > sizeof(DAQ_DATAGRAM_CMD_T) - sizeof(DAQ_DATAGRAM_HEADER_T))
		throw orbment_ex(error_classification_t::orbment, DAQ_RECV_INVALID_DATAGRAM, "n/a");
	socket_recv(__tcp, (uint8_t*)&__datagram_cmd.cmd, __datagram_cmd.header.datagram_bytes, &r);
}

void daq_protocol::__on_poll(uint16_t trans, bool tx, bool rx, uint32_t expect)
{
	uint16_t *ptr0 = 0,*ptr1 = 0;
	uint32_t f0 = 0, f1 = 0, rf = 0, cf = 0;
	auto w = __send_timeout_s;
	if(tx)
	{
		__datagram_ack.header.transaction = trans;
		__datagram_ack.header.func.raw_value = 0;
		__datagram_ack.header.func.poll_tx = 1;
		__datagram_ack.header.func.ack = 1;

		__datagram_ack.ack.poll_ack.received_frame_count = __mem->direct_tx_data_memory(expect, &ptr0, f0, &ptr1, f1, rf, cf);
		__datagram_ack.ack.poll_ack.residual_frame_count = rf;
		__datagram_ack.ack.poll_ack.corrupted_frame_count = cf;
		__datagram_ack.ack.poll_ack.timestamp_size_in_word = 2;
		__datagram_ack.ack.poll_ack.ad_size_in_word = __mem->diag_size_in_word();
		__datagram_ack.ack.poll_ack.bit_size_in_word = __mem->tx_bit_size_in_word();
		__datagram_ack.ack.poll_ack.blk_size_in_word = __mem->tx_blk_size_in_word();

		__datagram_ack.header.datagram_bytes = sizeof(DAQ_DATAGRAM_POLL_RSP_T) + __datagram_ack.ack.poll_ack.received_frame_count * __mem->tx_frame_size_in_word() * sizeof(uint16_t);

		socket_send(__tcp, (uint8_t*)&__datagram_ack, sizeof(DAQ_DATAGRAM_HEADER_T) + sizeof(DAQ_DATAGRAM_POLL_RSP_T), &w);
		if(f0 != 0)
			socket_send_in_segments(__tcp, (uint8_t*)ptr0, f0 * __mem->tx_frame_size_in_word() * sizeof(uint16_t), &w);
		if(f1 != 0)
			socket_send_in_segments(__tcp, (uint8_t*)ptr1, f1 * __mem->tx_frame_size_in_word() * sizeof(uint16_t), &w);

		__mem->discard_tx_data(__datagram_ack.ack.poll_ack.received_frame_count);
	}
	else if(rx)
	{
		__datagram_ack.header.transaction = trans;
		__datagram_ack.header.func.raw_value = 0;
		__datagram_ack.header.func.poll_rx = 1;
		__datagram_ack.header.func.ack = 1;

		__datagram_ack.ack.poll_ack.received_frame_count = __mem->direct_rx_data_memory(expect, &ptr0, f0, &ptr1, f1, rf, cf);
		__datagram_ack.ack.poll_ack.residual_frame_count = rf;
		__datagram_ack.ack.poll_ack.corrupted_frame_count = cf;
		__datagram_ack.ack.poll_ack.timestamp_size_in_word = 2;
		__datagram_ack.ack.poll_ack.ad_size_in_word = __mem->ctrl_size_in_word();
		__datagram_ack.ack.poll_ack.bit_size_in_word = __mem->rx_bit_size_in_word();
		__datagram_ack.ack.poll_ack.blk_size_in_word = __mem->rx_blk_size_in_word();

		__datagram_ack.header.datagram_bytes = sizeof(DAQ_DATAGRAM_POLL_RSP_T) + __datagram_ack.ack.poll_ack.received_frame_count * __mem->rx_frame_size_in_word() * sizeof(uint16_t);

		socket_send(__tcp, (uint8_t*)&__datagram_ack, sizeof(DAQ_DATAGRAM_HEADER_T) + sizeof(DAQ_DATAGRAM_POLL_RSP_T), &w);
		if(f0 != 0)
			socket_send_in_segments(__tcp, (uint8_t*)ptr0, f0 * __mem->rx_frame_size_in_word() * sizeof(uint16_t), &w);
		if(f1 != 0)
			socket_send_in_segments(__tcp, (uint8_t*)ptr1, f1 * __mem->rx_frame_size_in_word() * sizeof(uint16_t), &w);

		__mem->discard_rx_data(__datagram_ack.ack.poll_ack.received_frame_count);
	}
}

void daq_protocol::__on_discard(uint16_t trans, bool tx, bool rx)
{
	auto w = __send_timeout_s;
	if(tx)
	{
		__mem->discard_tx_data();
		__datagram_ack.header.transaction = trans;
		__datagram_ack.header.func.raw_value = 0;
		__datagram_ack.header.func.discard_tx = 1;
		__datagram_ack.header.func.ack = 1;
		__datagram_ack.header.datagram_bytes = 0;
		socket_send(__tcp, (uint8_t*)&__datagram_ack, sizeof(DAQ_DATAGRAM_HEADER_T), &w);
	}
	else if(rx)
	{
		__mem->discard_rx_data();
		__datagram_ack.header.transaction = trans;
		__datagram_ack.header.func.raw_value = 0;
		__datagram_ack.header.func.discard_rx = 1;
		__datagram_ack.header.func.ack = 1;
		__datagram_ack.header.datagram_bytes = 0;
		socket_send(__tcp, (uint8_t*)&__datagram_ack, sizeof(DAQ_DATAGRAM_HEADER_T), &w);
	}
}

void daq_protocol::__on_inquire(uint16_t trans)
{
	auto w = __send_timeout_s;

	__datagram_ack.header.transaction = trans;
	__datagram_ack.header.func.raw_value = 0;
	__datagram_ack.header.func.inquire = 1;
	__datagram_ack.header.func.ack = 1;
	__datagram_ack.header.datagram_bytes = sizeof(DAQ_DATAGRAM_INQUIRE_RSP_T);

	__datagram_ack.ack.inquire_ack.capacity = __mem->frame_capacity();
	__datagram_ack.ack.inquire_ack.tx_timestamp_size_in_word = 2;
	__datagram_ack.ack.inquire_ack.diag_size_in_word = __mem->diag_size_in_word();
	__datagram_ack.ack.inquire_ack.tx_bit_size_in_word = __mem->tx_bit_size_in_word();
	__datagram_ack.ack.inquire_ack.tx_blk_size_in_word = __mem->tx_blk_size_in_word();
	__datagram_ack.ack.inquire_ack.rx_timestamp_size_in_word = 2;
	__datagram_ack.ack.inquire_ack.ctrl_size_in_word = __mem->ctrl_size_in_word();
	__datagram_ack.ack.inquire_ack.rx_bit_size_in_word = __mem->rx_bit_size_in_word();
	__datagram_ack.ack.inquire_ack.rx_blk_size_in_word = __mem->rx_blk_size_in_word();

	socket_send(__tcp, (uint8_t*)&__datagram_ack, sizeof(DAQ_DATAGRAM_HEADER_T) + sizeof(DAQ_DATAGRAM_INQUIRE_RSP_T), &w);
}

void daq_protocol::__on_reset(uint16_t trans, int32_t bias)
{
	auto w = __send_timeout_s;
	__mem->reset(bias);
	__datagram_ack.header.transaction = trans;
	__datagram_ack.header.func.raw_value = 0;
	__datagram_ack.header.func.discard_tx = 1;
	__datagram_ack.header.func.discard_rx = 1;
	__datagram_ack.header.func.ack = 1;
	__datagram_ack.header.datagram_bytes = 0;
	socket_send(__tcp, (uint8_t*)&__datagram_ack, sizeof(DAQ_DATAGRAM_HEADER_T), &w);
}

void daq_protocol::__on_inquire_ex(uint16_t trans)
{
	auto w = __send_timeout_s;

	__datagram_ack.header.transaction = trans;
	__datagram_ack.header.func.raw_value = 0;
	__datagram_ack.header.func.inquire = 1;
	__datagram_ack.header.func.ack = 1;
	__datagram_ack.header.datagram_bytes = sizeof(DAQ_DATAGRAM_INQUIRE_EX_RSP_T);


	__datagram_ack.ack.inquire_ex_ack.capacity = __mem->frame_capacity();
	__datagram_ack.ack.inquire_ex_ack.tx_timestamp_size_in_word = 2;
	__datagram_ack.ack.inquire_ex_ack.diag_size_in_word = __mem->diag_size_in_word();
	__datagram_ack.ack.inquire_ex_ack.tx_bit_size_in_word = __mem->tx_bit_size_in_word();
	__datagram_ack.ack.inquire_ex_ack.tx_blk_size_in_word = __mem->tx_blk_size_in_word();
	__datagram_ack.ack.inquire_ex_ack.rx_timestamp_size_in_word = 2;
	__datagram_ack.ack.inquire_ex_ack.ctrl_size_in_word = __mem->ctrl_size_in_word();
	__datagram_ack.ack.inquire_ex_ack.rx_bit_size_in_word = __mem->rx_bit_size_in_word();
	__datagram_ack.ack.inquire_ex_ack.rx_blk_size_in_word = __mem->rx_blk_size_in_word();
	__datagram_ack.ack.inquire_ex_ack.var_md5 = __variable_catalogue_file_md5_hash;
	__datagram_ack.ack.inquire_ex_ack.io_md5 = __io_list_file_md5_hash;

	socket_send(__tcp, (uint8_t*)&__datagram_ack, sizeof(DAQ_DATAGRAM_HEADER_T) + sizeof(DAQ_DATAGRAM_INQUIRE_EX_RSP_T), &w);
}

}
