/*
 * msg.hpp
 *
 *  Created on: 2026年3月19日
 *      Author: r2h
 */

#ifndef SLMP_MESSAGE_MSG_HPP_
#define SLMP_MESSAGE_MSG_HPP_

#include <memory>
#include <tuple>

#include "msg_def.hpp"
#include "../command/cmd.hpp"
#include "../memory/d_registers.hpp"

namespace orb_slmp
{

class message
{
friend class server;
public:
	message(void* host, int32_t handle, const std::shared_ptr<d_registers> &d, const std::shared_ptr<d_registers> &w, size_t recv_size = 4096, size_t send_size = 4096);
	virtual ~message();

	void on_command(const timespec &rtimeout, const timespec &stimeout);

	void set_socket(int32_t handle) noexcept{
		_socket_handle = handle;
	}
protected:
	void* _host{nullptr};
	int32_t _socket_handle{INVALID_SOCKET_VALUE};
private:
	command __command;
	uint8_t* __recv_buffer{nullptr};
	uint8_t* __send_buffer{nullptr};
	uint8_t* __req_command_ptr{nullptr};
	uint16_t __req_command_size{};
	const size_t __recv_size;
	const size_t __send_size;
	MESSAGE_FRAME_TYPE_T __type{};
	MESSAGE_DATA_CODE_T __encoding{};
	uint8_t __network{};
	uint8_t __station{};
	uint16_t __module_io{};
	uint8_t __multidrop_station{};

	std::tuple<uint8_t*, uint16_t> __recv_request_frame(timespec *timeout);
	uint16_t __send_response_frame(uint16_t end, uint16_t size, timespec *timeout);
	std::tuple<uint8_t*, uint16_t> __recv_3e_binary_request_frame(timespec *timeout);
	uint16_t __send_3e_binary_response_frame(uint16_t end, uint16_t size, timespec *timeout);

};


}
#endif /* SLMP_MESSAGE_MSG_HPP_ */
