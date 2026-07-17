/*
 * socket.hpp
 *
 *  Created on: 2026年1月28日
 *      Author: r2h
 */

#ifndef UTILITY_SOCKET_SOCKET_HPP_
#define UTILITY_SOCKET_SOCKET_HPP_

#include <stdint.h>
#include <netinet/in.h>
#include <net/if.h>
#include <linux/if_ether.h>

namespace orb_utility
{

typedef char IPv4_STRING[INET_ADDRSTRLEN];
typedef uint8_t PHY_ADDR[ETH_ALEN];

extern "C"
{

uint32_t whether_ip_is_valid(const IPv4_STRING ip);

uint64_t make_ip_port_address(const char* ip, uint16_t port) noexcept;

void get_phyical_address(const char* name, PHY_ADDR& addr);

int32_t socket_create();

void socket_close(int32_t handle);

void socket_shutdown(int32_t handle);

void socket_close_noexcept(int32_t handle) noexcept;

void socket_shutdown_noexcept(int32_t handle);

void socket_bind_listen(int32_t handle, const IPv4_STRING ip, uint16_t port, int32_t backlog);

void socket_connect(int32_t handle, const IPv4_STRING ip, uint16_t port);

void socket_accept(int32_t handle, IPv4_STRING ip, uint16_t* port, int32_t* new_handle);

void socket_recv(int32_t handle, uint8_t* buffer, int32_t size, timespec *timeout);

void socket_send(int32_t handle, const uint8_t* buffer, int32_t size, timespec *timeout);

void socket_send_in_segments(int32_t handle, const uint8_t* buffer, int32_t size, timespec *timeout, int32_t segment = 1460);

void socket_clr(int32_t handle, int32_t timeout) noexcept;
}
}







#endif /* UTILITY_SOCKET_SOCKET_HPP_ */
