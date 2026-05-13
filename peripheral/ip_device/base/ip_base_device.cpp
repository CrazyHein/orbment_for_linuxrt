/*
 * ip_base_device.cpp
 *
 *  Created on: 2026年2月14日
 *      Author: r2h
 */
#include <cstring>
#include "ip_base_device.hpp"

namespace orb_peripheral
{
ip_base_device::ip_base_device(const orb_utility::IPv4_STRING ip, uint16_t port, int32_t rtimeout, int32_t wtimeout, int32_t interval, IP_MODEL_T id):
		_port{port}, _rtimeout{rtimeout}, _wtimeout{wtimeout}, _interval{interval}, _model_identifier{id}
{
	memset(_ip, 0, sizeof(_ip));
	strncpy(_ip, ip, sizeof(orb_utility::IPv4_STRING) - 1);
	_ip_number = orb_utility::whether_ip_is_valid(_ip);
}

ip_base_device::~ip_base_device(){}

}
