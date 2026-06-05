/*
 * daq_protocol.hpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */

#ifndef MAIN_DATA_ACQUISITION_DAQ_PROTOCOL_HPP_
#define MAIN_DATA_ACQUISITION_DAQ_PROTOCOL_HPP_
#include <memory>

#include "data_queue.hpp"
#include "daq_protocol_def.hpp"

namespace orb_main
{
class daq_protocol
{
public:
	daq_protocol(int32_t tcp, const std::shared_ptr<daq_data_queue>  &mem, MD5_HASH &var_md5, MD5_HASH &io_md5, int32_t rtimeout, int32_t wtimeout);
	virtual ~daq_protocol();

	void set_socket(int32_t tcp);
	void on_sync_data();
private:
	int32_t __tcp;
	std::shared_ptr<daq_data_queue> __mem;
	MD5_HASH __io_list_file_md5_hash;
	MD5_HASH __variable_catalogue_file_md5_hash;
	uint16_t __transaction;

	int32_t __recv_timeout, __send_timeout;
	timespec __recv_timeout_s, __send_timeout_s;

	void __recv_cmd_datagram();
	void __on_poll(uint16_t trans, bool tx, bool rx, uint32_t expect);
	void __on_discard(uint16_t trans, bool tx, bool rx);
	void __on_inquire(uint16_t trans);
	void __on_inquire_ex(uint16_t trans);
	void __on_reset(uint16_t trans, int32_t bias);

	DAQ_DATAGRAM_CMD_T __datagram_cmd;
	DAQ_DATAGRAM_ACK_T __datagram_ack;

	static constexpr char __PROTOCOL_ID[3]{'D','A', 'Q'};

};
}







#endif /* MAIN_DATA_ACQUISITION_DAQ_PROTOCOL_HPP_ */
