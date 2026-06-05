/*
 * socket.cpp
 *
 *  Created on: 2026年1月28日
 *      Author: r2h
 */
#include <poll.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netinet/tcp.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>

#include <spdlog/fmt/fmt.h>
#include <tools/tools.hpp>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "socket.hpp"

using namespace orb_common;

namespace orb_utility
{
uint32_t whether_ip_is_valid(const IPv4_STRING ip)
{
	if(ip == nullptr)
		throw orbment_ex(error_classification_t::orbment, INVALID_IP_ADDR, "nullptr");
	in_addr addr;
	auto ret = inet_aton(ip, &addr);
	if(ret == 0)
		throw orbment_ex(error_classification_t::orbment, INVALID_IP_ADDR, ip);
	return addr.s_addr;
}

uint64_t make_ip_port_address(const char* ip, uint16_t port) noexcept
{
	in_addr addr;
	auto ret = inet_aton(ip, &addr);
	if(ret == 0)
		return 0;
	else
		return ((uint64_t)addr.s_addr << 32) + port;
}

void get_phyical_address(const char* name, PHY_ADDR& addr)
{
	struct ifreq interface{};
	int32_t sc = socket(AF_INET, SOCK_STREAM, 0);
	if(sc == INVALID_SOCKET_VALUE)
		throw socket_driver_ex(errno, "Fail to create a socket object.");
	strncpy(interface.ifr_ifrn.ifrn_name, name, IFNAMSIZ - 1);
	auto ret = ioctl(sc, SIOCGIFHWADDR, &interface);
	close(sc);
	if(ret < 0)
		throw socket_driver_ex(errno, fmt::format("Fail to do ioctl(SIOCGIFHWADDR, {}).", name));

	memcpy(addr, interface.ifr_ifru.ifru_hwaddr.sa_data, sizeof(addr));
}

int32_t socket_create()
{
	int32_t sc = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if(sc == INVALID_SOCKET_VALUE)
		throw socket_driver_ex(errno, "Fail to create a socket object.");
	int on = 1;
	auto ret = setsockopt(sc, IPPROTO_TCP, TCP_NODELAY, (void*)&on,sizeof(on));
	if(ret != 0)
		throw socket_driver_ex(errno, "Fail to set the options(TCP_NODELAY) of the socket object.");
	return sc;
}
void socket_close(int32_t handle)
{
	auto ret = close(handle);
	if(ret != 0)
		throw socket_driver_ex(errno, "Failed to call socket_close.");
}

void socket_shutdown(int32_t handle)
{
	auto ret = shutdown(handle, SHUT_RDWR);
	if(ret != 0)
		throw socket_driver_ex(errno, "Failed to call 'socket_close'.");
}

void socket_close_noexcept(int32_t handle) noexcept
{
	close(handle);
}

void socket_shutdown_noexcept(int32_t handle)
{
	shutdown(handle, SHUT_RDWR);
}

void socket_bind_listen(int32_t handle, const IPv4_STRING ip, uint16_t port, int32_t backlog)
{
	struct sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(port);

	if(ip == nullptr || ip[0] == 0)
		addr.sin_addr.s_addr = htonl(INADDR_ANY);
	else if(inet_aton(ip, &addr.sin_addr) == 0)
		throw orbment_ex(error_classification_t::orbment, INVALID_IP_ADDR, ip);

	auto ret = bind(handle, (sockaddr*)&addr, sizeof(addr));
	if(ret == 0)
		ret = listen(handle, backlog);
	else
		throw socket_driver_ex(errno, fmt::format("Failed to call 'bind({}:{})'.", ip == nullptr? "ANY": ip, port));
	if(ret != 0)
		throw socket_driver_ex(errno, fmt::format("Failed to call 'listen({}:{})'.", ip == nullptr? "ANY": ip, port));
}

void socket_connect(int32_t handle, const IPv4_STRING ip, uint16_t port)
{
	struct sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(port);

	if(inet_aton(ip, &addr.sin_addr) == 0)
		throw orbment_ex(error_classification_t::orbment, INVALID_IP_ADDR, ip);

	auto ret = connect(handle, (sockaddr*)&addr, sizeof(addr));
	if(ret != 0)
		throw socket_driver_ex(errno, fmt::format("Failed to call 'connect({}:{})'.", ip == nullptr? "ANY": ip, port));
}

void socket_accept(int32_t handle, IPv4_STRING ip, uint16_t* port, int32_t* new_handle)
{
	struct pollfd fds[1];
	fds[0].fd = handle;
	fds[0].events = POLLIN;
	int nfds = 1;

	struct sockaddr_in addr = {0};
	socklen_t size = sizeof(addr);

	while(true)
	{
		auto ret = poll(fds, nfds, -1);
		if(ret == 1)
		{
			*new_handle = accept(handle, (sockaddr*)&addr, &size);
			if(*new_handle == INVALID_SOCKET_VALUE)
				throw socket_driver_ex(errno, "Failed to call 'accept'.");
			strcpy(ip, inet_ntoa(addr.sin_addr));
			*port = ntohs(addr.sin_port);
			break;
		}
		else
			throw socket_driver_ex(errno, "Failed to call 'poll(accept)'.");
	}
}

void socket_recv(int32_t handle, uint8_t* buffer, int32_t size, timespec *timeout)
{
	struct pollfd fds[1];
	fds[0].fd = handle;
	fds[0].events = POLLIN;
	int nfds = 1;

	int32_t readsize = 0;
	while(readsize < size)
	{
		auto ret = ppoll_remaining(fds, nfds, timeout);
		if(ret > 0)
		{
			int32_t readonce = recv(handle, buffer + readsize, size - readsize, 0);
			if(readonce > 0)
				readsize += readonce;
			else
				throw socket_driver_ex(errno, "Failed to call 'recv'. Has the connection been disconnected?");
		}
		else if(ret < 0)
			throw socket_driver_ex(errno, "Failed to call 'poll(recv)'.");
		else
			throw socket_op_timeout_ex(ret, "Failed to call 'poll(recv)'. Timeout?");
	}
}

void socket_send(int32_t handle, const uint8_t* buffer, int32_t size, timespec *timeout)
{
	struct pollfd fds[1];
	fds[0].fd = handle;
	fds[0].events = POLLOUT;
	int nfds = 1;

	int32_t writesize = 0;
	while(writesize < size)
	{
		auto ret = ppoll_remaining(fds, nfds, timeout);
		if(ret > 0)
		{
			int32_t writeonce = send(handle, buffer + writesize, size - writesize, MSG_NOSIGNAL);
			if(writeonce > 0)
				writesize += writeonce;
			else
				throw socket_driver_ex(errno, "Failed to call 'send'. Has the connection been disconnected?");
		}
		else if(ret < 0)
			throw socket_driver_ex(errno, "Failed to call 'poll(send)'.");
		else
			throw socket_op_timeout_ex(ret, "Failed to call 'poll(send)'. Timeout?");
	}
}

void socket_send_in_segments(int32_t handle, const uint8_t* buffer, int32_t size, timespec *timeout, int32_t segment)
{
	int32_t writesize = 0;
	while(writesize < size)
	{
		int32_t minibatch = size - writesize > segment ? segment : size - writesize;
		socket_send(handle, buffer + writesize, minibatch, timeout);
		writesize += minibatch;
	}
}

void socket_clr(int32_t handle, int32_t timeout) noexcept
{
	uint8_t data[16];
	struct pollfd fds[1];
	fds[0].fd = handle;
	fds[0].events = POLLIN;
	int nfds = 1;

	while(true)
	{
		auto ret = poll(fds, nfds, timeout);
		if(ret > 0)
			recv(handle, data, 16, 0);
		else
			break;
	}
}
}
