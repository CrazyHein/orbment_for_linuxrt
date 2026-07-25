/*
 * interface.hpp
 *
 *  Created on: 2026年7月21日
 *      Author: r2h
 */

#ifndef PERIPHERAL_GENERIC_PROTOCOL_INTERFACE_HPP_
#define PERIPHERAL_GENERIC_PROTOCOL_INTERFACE_HPP_

#include <serial_port/serial_port.hpp>
#include <socket/socket.hpp>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"

using namespace orb_common;
using namespace orb_utility;

namespace orb_peripheral_generic
{
class port
{
public:
	virtual ~port();
	virtual void send(uint8_t* buffer, int32_t size, timespec *timeout) = 0;
	virtual void recv(uint8_t* buffer, int32_t size, timespec *timeout) = 0;
	virtual void clr(int32_t timeout) noexcept = 0;
};


class serial_port : public port
{
public:
	serial_port(const char* port,
				serial_port_baud_rate_t baud_rate, serial_port_data_bits_t data_bits,
				serial_port_stop_bits_t stop_bits, serial_port_parity_bit_t parity_bit){
		__dev = serial_port_open(port, baud_rate, data_bits, stop_bits, parity_bit);
	}
	virtual ~serial_port(){
		serial_port_close(__dev);
	}
	virtual void send(uint8_t* buffer, int32_t size, timespec *timeout) override{
		serial_port_send(__dev, buffer, size, timeout);
	}
	virtual void recv(uint8_t* buffer, int32_t size, timespec *timeout) override{
		serial_port_recv(__dev, buffer, size, timeout);
	}
	virtual void clr(int32_t timeout) noexcept override{
		serial_port_clr(__dev, timeout);
	}
private:
	int32_t __dev{-1};
};

class ethernet_port : public port
{
public:
	ethernet_port(int32_t dev): __dev{dev}{}
	virtual ~ethernet_port(){};
	virtual void send(uint8_t* buffer, int32_t size, timespec *timeout) override{
		socket_send(__dev, buffer, size, timeout);
	}
	virtual void recv(uint8_t* buffer, int32_t size, timespec *timeout) override{
		socket_recv(__dev, buffer, size, timeout);
	}
	virtual void clr(int32_t timeout) noexcept override{
		socket_clr(__dev, timeout);
	}
private:
	int32_t __dev{-1};
};


}
#endif /* PERIPHERAL_GENERIC_PROTOCOL_INTERFACE_HPP_ */
