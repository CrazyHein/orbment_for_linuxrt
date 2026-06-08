/*
 * exception.hpp
 *
 *  Created on: 2026年1月28日
 *      Author: r2h
 */

#ifndef COMMON_EXCEPTION_HPP_
#define COMMON_EXCEPTION_HPP_

#include <exception>
#include <string>

#include "error_code.hpp"

namespace orb_common
{
class orbment_ex : public std::exception
{
public:
	orbment_ex(error_classification_t cls, int32_t errorno);
	orbment_ex(error_classification_t cls, int32_t errorno, const std::string &msg);
	virtual const char* what() const noexcept override;
	error_classification_t classification() const noexcept;
	int32_t errorno() const noexcept;

	int32_t integrated_errorno() const noexcept;

	static int32_t make_integrated_errorno(error_classification_t cls, int32_t code) noexcept;

	virtual ~orbment_ex();
protected:
	error_classification_t _cls;
	int32_t _errorno;
	std::string _msg;
};

inline error_classification_t orbment_ex::classification() const noexcept
{
	return _cls;
}
inline int32_t orbment_ex::errorno() const noexcept
{
	return _errorno;
}

class posix_api_ex : public orbment_ex
{
public:
	posix_api_ex(int32_t errorno, const std::string &msg);
	virtual ~posix_api_ex();
};

class mxrl_api_ex : public orbment_ex
{
public:
	mxrl_api_ex(int32_t errorno, const std::string &msg);
	virtual ~mxrl_api_ex();
};

class xy_access_ex : public mxrl_api_ex
{
public:
	xy_access_ex(int32_t errorno, const std::string &msg);
	virtual ~xy_access_ex();
};

class buf_access_ex : public mxrl_api_ex
{
public:
	buf_access_ex(int32_t errorno, const std::string &msg);
	virtual ~buf_access_ex();
};

class socket_driver_ex: public orbment_ex
{
public:
	socket_driver_ex(int32_t errorno, const std::string &msg);
	virtual ~socket_driver_ex();
};

class socket_op_timeout_ex: public socket_driver_ex
{
public:
	socket_op_timeout_ex(int32_t errorno, const std::string &msg);
	virtual ~socket_op_timeout_ex();
};

class socket_connect_timeout_ex: public socket_driver_ex
{
public:
	socket_connect_timeout_ex(int32_t errorno, const std::string &msg);
	virtual ~socket_connect_timeout_ex();
};

class serial_port_driver_ex: public orbment_ex
{
public:
	serial_port_driver_ex(int32_t errorno, const std::string &msg);
	virtual ~serial_port_driver_ex();
};

class serial_port_op_timeout_ex: public serial_port_driver_ex
{
public:
	serial_port_op_timeout_ex(int32_t errorno, const std::string &msg);
	virtual ~serial_port_op_timeout_ex();
};

class dlink_ex: public orbment_ex
{
public:
	dlink_ex(int32_t errorno, const std::string &msg);
	virtual ~dlink_ex();
};

class pugixml_ex: public orbment_ex
{
public:
	pugixml_ex(const std::string &msg);
	virtual ~pugixml_ex();
};

class user_ex:  public orbment_ex
{
public:
	user_ex(int32_t errorno, const std::string &msg);
	virtual ~user_ex();
};

}





#endif /* COMMON_EXCEPTION_HPP_ */
