/*
 * ip_base_device.hpp
 *
 *  Created on: 2026年2月14日
 *      Author: r2h
 */

#ifndef PERIPHERAL_IP_DEVICE_BASE_IP_BASE_DEVICE_HPP_
#define PERIPHERAL_IP_DEVICE_BASE_IP_BASE_DEVICE_HPP_

#include <string>
#include <tuple>

#include <socket/socket.hpp>

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/ip_models.hpp"

using namespace orb_common;

namespace orb_peripheral
{
class ip_base_device
{
public:
	ip_base_device(const orb_utility::IPv4_STRING ip, uint16_t port, int32_t rtimeout, int32_t wtimeout, int32_t interval, IP_MODEL_T id);
	virtual ~ip_base_device();

	std::string ip() const noexcept;
	uint16_t port() const noexcept;
	std::tuple<int32_t, int32_t> timeout() const noexcept;
	int32_t interval() const noexcept;
	IP_MODEL_T device_model_identifier() const noexcept;
	uint64_t addr() const noexcept;
	virtual uint32_t get_device_switch() = 0;
	virtual void set_device_switch(uint32_t sw) = 0;

//	static void timespec_diff(struct timespec *t1, struct timespec *t2, struct timespec *diff);

protected:
	orb_utility::IPv4_STRING _ip{};
	uint32_t _ip_number;
	uint16_t _port;
	int32_t _rtimeout;
	int32_t _wtimeout;
	int32_t _interval;
	IP_MODEL_T _model_identifier;
	int32_t _socket{INVALID_SOCKET_VALUE};
};

inline std::string ip_base_device::ip() const noexcept
{
	return std::string(_ip);
}

inline uint16_t ip_base_device::port() const noexcept
{
	return _port;
}

inline std::tuple<int32_t, int32_t> ip_base_device::timeout() const noexcept
{
	return std::make_tuple(_rtimeout, _wtimeout); // @suppress("Function cannot be instantiated")
}

inline int32_t ip_base_device::interval() const noexcept
{
	return _interval;
}

inline IP_MODEL_T ip_base_device::device_model_identifier() const noexcept
{
	return _model_identifier;
}
inline uint64_t ip_base_device::addr() const noexcept
{
	return ((uint64_t)_ip_number<< 32) + (uint64_t)_port;
}
}



#endif /* PERIPHERAL_IP_DEVICE_BASE_IP_BASE_DEVICE_HPP_ */
