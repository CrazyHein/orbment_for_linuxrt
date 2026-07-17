/*
 * serial_port.hpp
 *
 *  Created on: 2026年6月4日
 *      Author: r2h
 */

#ifndef UTILITY_SERIAL_PORT_SERIAL_PORT_HPP_
#define UTILITY_SERIAL_PORT_SERIAL_PORT_HPP_

#include <stdint.h>
#include <time.h>

namespace orb_utility
{
typedef enum class serial_port_baud_rate: uint32_t
{
	BR50		= 0000001,
	BR75		= 0000002,
	BR110		= 0000003,
	BR134		= 0000004,
	BR150		= 0000005,
	BR200		= 0000006,
	BR300		= 0000007,
	BR600		= 0000010,
	BR1200		= 0000011,
	BR1800		= 0000012,
	BR2400		= 0000013,
	BR4800		= 0000014,
	BR9600		= 0000015,
	BR19200		= 0000016,
	BR38400		= 0000017,

	BR57600  	= 0010001,
	BR115200 	= 0010002,
	BR230400 	= 0010003,
	BR460800 	= 0010004,
	BR500000 	= 0010005,
	BR576000 	= 0010006,
	BR921600 	= 0010007,
	BR1000000 	= 0010010,
	BR1152000 	= 0010011,
	BR1500000 	= 0010012,
	BR2000000 	= 0010013,
	BR2500000 	= 0010014,
	BR3000000 	= 0010015,
	BR3500000 	= 0010016,
	BR4000000 	= 0010017
}serial_port_baud_rate_t;

typedef enum class serial_port_data_bits: uint32_t
{
	DB5			= 0000000,
	DB6			= 0000020,
	DB7			= 0000040,
	DB8			= 0000060
}serial_port_data_bits_t;

typedef enum class serial_port_stop_bits: uint32_t
{
	SB1			= 0000000,
	SB2			= 0000100,
}serial_port_stop_bits_t;

typedef enum class serial_port_parity_bit
{
	NONE		= 0000000,
	EVEN		= 0000400,
	ODD			= 0001000,
}serial_port_parity_bit_t;

extern "C"
{

int32_t serial_port_open(const char* port,
		serial_port_baud_rate_t baud_rate, serial_port_data_bits_t data_bits,
		serial_port_stop_bits_t stop_bits, serial_port_parity_bit_t parity_bit);

void serial_port_close(int32_t fd) noexcept;

void serial_port_recv(int32_t fd, uint8_t* buffer, int32_t size, timespec *timeout);

void serial_port_send(int32_t fd, const uint8_t* buffer, int32_t size, timespec *timeout);

void serial_port_clr(int32_t fd, int32_t timeout) noexcept;

}

}

#endif /* UTILITY_SERIAL_PORT_SERIAL_PORT_HPP_ */
