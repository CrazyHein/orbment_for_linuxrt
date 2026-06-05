/*
 * msg.cpp
 *
 *  Created on: 2026年3月20日
 *      Author: r2h
 */
#include <iomanip>
#include <cstring>
#include <socket/socket.hpp>
#include <spdlog/fmt/fmt.h>
#include <tools/tools.hpp>

#include "msg.hpp"


namespace orb_slmp
{
message::message(void* host, int32_t handle, const std::shared_ptr<d_registers> &d, const std::shared_ptr<d_registers> &w, size_t recv_size, size_t send_size):
		_host{host}, _socket_handle{handle}, __command{d, w}, __recv_size{recv_size}, __send_size{send_size}
{
	try
	{
		__recv_buffer = new uint8_t[recv_size]{};
		__send_buffer = new uint8_t[send_size]{};
	}
	catch(...)
	{
		if(__recv_buffer)
			delete[] __recv_buffer;
		if(__send_buffer)
			delete[] __send_buffer;
		throw;
	}
}

message::~message()
{
	delete[] __recv_buffer;
	delete[] __send_buffer;
}

void message::on_command(const timespec &rtimeout, const timespec &stimeout)
{
	uint16_t end, size;
	timespec rtimeout_s = rtimeout;
	timespec stimeout_s = stimeout;;

	auto ret = __recv_request_frame(&rtimeout_s);
	switch(__type)
	{
	case MESSAGE_FRAME_TYPE_T::MC_3E:
		size = __command.dispatch_command(__encoding, std::get<0>(ret), std::get<1>(ret), __send_buffer + sizeof(RESPONSE_MESSAGE_HEADER_IN_3E_BINARY), __send_size - sizeof(RESPONSE_MESSAGE_HEADER_IN_3E_BINARY), end);
		break;
	default:
		auto temp = fmt::format("The type of the received data frame is not supported: 0x{:04x}.", (uint16_t)__type);
		throw orbment_ex(error_classification_t::orbment, SLMP_UNSUPPORTED_DATA_FRAME_TYPE, temp);
	}
	__send_response_frame(end, size, &stimeout_s);

}

std::tuple<uint8_t*, uint16_t> message::__recv_request_frame(timespec *timeout)
{
	orb_utility::socket_recv(_socket_handle, __recv_buffer, sizeof(MESSAGE_SUBHEADER_T), timeout);
	MESSAGE_SUBHEADER_T* sub = (MESSAGE_SUBHEADER_T*)__recv_buffer;

	switch(*sub)
	{
	case MESSAGE_SUBHEADER_T::MC_3E_REQ:
		__type = MESSAGE_FRAME_TYPE_T::MC_3E;
		__encoding = MESSAGE_DATA_CODE_T::BINARY;
		break;
	case MESSAGE_SUBHEADER_T::MC_4E_REQ:
		__type = MESSAGE_FRAME_TYPE_T::MC_4E;
		__encoding = MESSAGE_DATA_CODE_T::BINARY;
		break;
	default:
		auto temp = fmt::format("sub-header = 0x{:04x}.",  (uint16_t)(*sub));
		throw orbment_ex(error_classification_t::orbment, SLMP_UNSUPPORTED_DATA_FRAME_SUB, temp);
	}

	switch(__type)
	{
	case MESSAGE_FRAME_TYPE_T::MC_3E:
		if(__encoding == MESSAGE_DATA_CODE_T::BINARY)
			return __recv_3e_binary_request_frame(timeout);
		else
		{
			auto temp = fmt::format("The encoding of the received data frame is not supported: 0x{:04x}.",  (uint16_t)__encoding);
			throw orbment_ex(error_classification_t::orbment, SLMP_UNSUPPORTED_DATA_FRAME_ENCODING, temp);
		}
		break;
	default:
		auto temp = fmt::format("The type of the received data frame is not supported: 0x{:04x}.",  (uint16_t)__type);
		throw orbment_ex(error_classification_t::orbment, SLMP_UNSUPPORTED_DATA_FRAME_TYPE, temp);
	}
}

uint16_t message::__send_response_frame(uint16_t end, uint16_t size, timespec *timeout)
{
	switch(__type)
	{
	case MESSAGE_FRAME_TYPE_T::MC_3E:
		if(__encoding == MESSAGE_DATA_CODE_T::BINARY)
			return __send_3e_binary_response_frame(end, size, timeout);
		else
		{
			auto temp = fmt::format("Attempt to use unsupported data frame encoding: 0x{:04x}.",  (uint16_t)__encoding);
			throw orbment_ex(error_classification_t::orbment, SLMP_UNSUPPORTED_DATA_FRAME_ENCODING, temp);
		}
	default:
		auto temp = fmt::format("Attempting to use an unsupported response frame type: 0x{:04x}.",  (uint16_t)__type);
		throw orbment_ex(error_classification_t::orbment, SLMP_UNSUPPORTED_DATA_FRAME_TYPE, temp);
	}
}

std::tuple<uint8_t*, uint16_t> message::__recv_3e_binary_request_frame(timespec *timeout)
{
	REQUEST_MESSAGE_HEADER_IN_3E_BINARY* header = (REQUEST_MESSAGE_HEADER_IN_3E_BINARY*)__recv_buffer;
	orb_utility::socket_recv(_socket_handle, __recv_buffer + sizeof(MESSAGE_SUBHEADER_T), sizeof(REQUEST_MESSAGE_HEADER_IN_3E_BINARY) - sizeof(MESSAGE_SUBHEADER_T), timeout);
	__network = header->network;
	__station = header->station;
	__module_io = header->module_io;
	__multidrop_station = header->multidrop_station;

	if(__recv_size - sizeof(REQUEST_MESSAGE_HEADER_IN_3E_BINARY) <  header->request_length - sizeof(header->monitoring_timer))
		throw orbment_ex(error_classification_t::orbment, SLMP_INSUFFICIENT_BUFFER_SPACE);

	uint8_t* ptr = __recv_buffer + sizeof(REQUEST_MESSAGE_HEADER_IN_3E_BINARY);
	uint16_t s = header->request_length - sizeof(header->monitoring_timer);

	orb_utility::socket_recv(_socket_handle, ptr, s, timeout);
	return std::tuple<uint8_t*, uint16_t>(ptr, s);
}

uint16_t message::__send_3e_binary_response_frame(uint16_t end, uint16_t size, timespec *timeout)
{
	RESPONSE_MESSAGE_HEADER_IN_3E_BINARY* header = (RESPONSE_MESSAGE_HEADER_IN_3E_BINARY*)__send_buffer;

	if(__send_size - sizeof(RESPONSE_MESSAGE_HEADER_IN_3E_BINARY) <  size)
		throw orbment_ex(error_classification_t::orbment, SLMP_INSUFFICIENT_BUFFER_SPACE);

	header->subheader = (uint16_t)MESSAGE_SUBHEADER_T::MC_3E_RSP;
	header->network = __network;
	header->station = __station;
	header->module_io = __module_io;
	header->multidrop_station = __multidrop_station;
	header->response_length = size + sizeof(header->end_code);
	header->end_code = end;

	orb_utility::socket_send(_socket_handle, __send_buffer, sizeof(RESPONSE_MESSAGE_HEADER_IN_3E_BINARY) + size, timeout);

	return size;
}

}
