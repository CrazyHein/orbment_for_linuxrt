/*
 * exception.cpp
 *
 *  Created on: 2026年1月28日
 *      Author: r2h
 */
#include <sstream>
#include <iomanip>
#include "exception.hpp"


namespace orb_common
{
orbment_ex::orbment_ex(error_classification_t cls, int32_t errorno): _cls(cls), _errorno(errorno), _msg("n/a")
{

}
orbment_ex::orbment_ex(error_classification_t cls, int32_t errorno, const std::string &msg): _cls(cls), _errorno(errorno), _msg(msg)
{

}
const char* orbment_ex::what() const noexcept
{
	return _msg.c_str();
}

int32_t orbment_ex::make_integrated_errorno(error_classification_t cls, int32_t code) noexcept
{
	uint32_t c = ((uint32_t)cls) << 20;
	return c + (uint32_t)code;
}

int32_t orbment_ex::integrated_errorno() const noexcept
{
	return make_integrated_errorno(_cls, _errorno);
}

orbment_ex::~orbment_ex()
{
}

posix_api_ex::posix_api_ex(int32_t errorno, const std::string &msg): orbment_ex(error_classification_t::posix, errorno, msg)
{

}

posix_api_ex::~posix_api_ex(){}

mxrl_api_ex::mxrl_api_ex(int32_t errorno, const std::string &msg): orbment_ex(error_classification_t::mitsubishi, errorno, msg)
{

}

mxrl_api_ex::~mxrl_api_ex(){}

xy_access_ex::xy_access_ex(int32_t errorno,  const std::string &msg): mxrl_api_ex(errorno, msg)
{

}
xy_access_ex::~xy_access_ex()
{
}

buf_access_ex::buf_access_ex(int32_t errorno, const std::string &msg): mxrl_api_ex(errorno, msg)
{

}
buf_access_ex::~buf_access_ex()
{
}

socket_driver_ex::socket_driver_ex(int32_t errorno, const std::string &msg): orbment_ex(error_classification_t::linuxrt, errorno, msg)
{

}

socket_driver_ex::~socket_driver_ex(){}

socket_op_timeout_ex::socket_op_timeout_ex(int32_t errorno, const std::string &msg): socket_driver_ex(errorno, msg)
{

}



socket_op_timeout_ex::~socket_op_timeout_ex(){}

socket_connect_timeout_ex::socket_connect_timeout_ex(int32_t errorno, const std::string &msg): socket_driver_ex(errorno, msg)
{

}

socket_connect_timeout_ex::~socket_connect_timeout_ex(){}

serial_port_driver_ex::serial_port_driver_ex(int32_t errorno, const std::string &msg): orbment_ex(error_classification_t::linuxrt, errorno, msg)
{

}

serial_port_driver_ex::~serial_port_driver_ex(){}

serial_port_op_timeout_ex::serial_port_op_timeout_ex(int32_t errorno, const std::string &msg): serial_port_driver_ex(errorno, msg)
{

}

serial_port_op_timeout_ex::~serial_port_op_timeout_ex(){}

dlink_ex::dlink_ex(int32_t errorno, const std::string &msg): orbment_ex(error_classification_t::dlink, errorno, msg)
{

}

dlink_ex::~dlink_ex(){}

pugixml_ex::pugixml_ex(const std::string &msg): orbment_ex(error_classification_t::pugixml, PUGIXML_EXCEPTION, msg)
{

}

pugixml_ex::~pugixml_ex(){}

user_ex::user_ex(int32_t errorno, const std::string &msg): orbment_ex(error_classification_t::user, errorno, msg)
{

}

user_ex::~user_ex(){}

}
