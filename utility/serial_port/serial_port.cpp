/*
 * serial_port.cpp
 *
 *  Created on: 2026年6月4日
 *      Author: r2h
 */
#include <spdlog/fmt/fmt.h>

#include <poll.h>
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>

#include <tools/tools.hpp>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "serial_port.hpp"

using namespace orb_common;

namespace orb_utility
{

int32_t serial_port_open(const char* port,
		serial_port_baud_rate_t baud_rate, serial_port_data_bits_t data_bits,
		serial_port_stop_bits_t stop_bits, serial_port_parity_bit_t parity_bit)
{
	struct termios options;

	auto fd = open(port, O_RDWR | O_NOCTTY | O_NDELAY);
	if(fd == -1)
		throw serial_port_driver_ex(errno, fmt::format("Fail to open serial port: {}.", port));

	fcntl(fd, F_SETFL, 0);

	try
	{
		if(tcgetattr(fd, &options) == -1)
			throw serial_port_driver_ex(errno, fmt::format("Fail to read parameters associated with serial port: {}.", port));

		options.c_iflag &= ~(IGNBRK | BRKINT | PARMRK | ISTRIP | INLCR | IGNCR | ICRNL | IXON);
		options.c_oflag &= ~OPOST;
		options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

		cfsetispeed(&options, (uint32_t)baud_rate);
		cfsetospeed(&options, (uint32_t)baud_rate);

		options.c_cflag |= CLOCAL | CREAD;

		options.c_cflag &= ~CSIZE;
		options.c_cflag |= (uint32_t)data_bits;

		if(stop_bits == serial_port_stop_bits_t::SB1)
			options.c_cflag &= ~CSTOPB;
		else
			options.c_cflag |= (uint32_t)serial_port_stop_bits_t::SB2;

		if(parity_bit == serial_port_parity_bit_t::EVEN)
		{
			options.c_iflag |= INPCK;
			options.c_cflag |= PARENB;
		}
		else if(parity_bit == serial_port_parity_bit_t::ODD)
		{
			options.c_iflag |= INPCK;
			options.c_cflag |= PARENB;
			options.c_cflag |= PARODD;
		}
		else
		{
			options.c_iflag &= ~INPCK;
			options.c_cflag &= ~PARENB;
		}

		if(tcsetattr(fd, TCSANOW, &options) == -1)
			throw serial_port_driver_ex(errno, fmt::format("Fail to write parameters associated with serial port: {}.", port));
	}
	catch(...)
	{
		close(fd);
		throw;
	}
	return fd;
}

void serial_port_close(int32_t fd) noexcept
{
	close(fd);
}

void serial_port_recv(int32_t fd, uint8_t* buffer, int32_t size, timespec *timeout)
{
	struct pollfd fds[1];
	fds[0].fd = fd;
	fds[0].events = POLLIN;
	int nfds = 1;

	int32_t readsize = 0;
	while(readsize < size)
	{
		auto ret = ppoll_remaining(fds, nfds, timeout);
		if(ret > 0)
		{
			int32_t readonce = read(fd, buffer + readsize, size - readsize);
			if(readonce > 0)
				readsize += readonce;
			else
				throw serial_port_driver_ex(errno, "Failed to call 'serial port read'. Has port been closed?");
		}
		else if(ret < 0)
			throw serial_port_driver_ex(errno, "Failed to call 'poll(serial port read)'.");
		else
			throw serial_port_op_timeout_ex(ret, "Failed to call 'poll(serial port read)'. Timeout?");
	}
}

void serial_port_send(int32_t fd, const uint8_t* buffer, int32_t size, timespec *timeout)
{
	struct pollfd fds[1];
	fds[0].fd = fd;
	fds[0].events = POLLOUT;
	int nfds = 1;

	int32_t writesize = 0;
	while(writesize < size)
	{
		auto ret = ppoll_remaining(fds, nfds, timeout);
		if(ret > 0)
		{
			int32_t writeonce = write(fd, buffer + writesize, size - writesize);
			if(writeonce > 0)
				writesize += writeonce;
			else
				throw serial_port_driver_ex(errno, "Failed to call 'serial port write'. Has port been closed?");
		}
		else if(ret < 0)
			throw serial_port_driver_ex(errno, "Failed to call 'poll(serial port read)'.");
		else
			throw serial_port_op_timeout_ex(ret, "Failed to call 'poll(serial port read)'. Timeout?");
	}
}

void serial_port_clr(int32_t fd, int32_t timeout) noexcept
{
	struct pollfd fds[1];
	fds[0].fd = fd;
	fds[0].events = POLLIN;
	int nfds = 1;

	while(true)
	{
		auto ret = poll(fds, nfds, timeout);
		if(ret > 0)
			tcflush(fd, TCIOFLUSH);
		else
			break;
	}
}



}

