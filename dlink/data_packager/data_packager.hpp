/*
 * data_packager.hpp
 *
 *  Created on: 2026年2月5日
 *      Author: r2h
 */

#ifndef DLINK_DATA_PACKAGER_DATA_PACKAGER_HPP_
#define DLINK_DATA_PACKAGER_DATA_PACKAGER_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "data_packager_def.hpp"

using namespace orb_common;

namespace orb_dlink
{
class data_packager
{
public:
	data_packager();
	virtual ~data_packager();
	void recv(uint8_t *buffer, int32_t buffer_size, int32_t* recv_size, timespec *timeout);
	void send(const uint8_t *buffer, int32_t buffer_size, int32_t* send_size, timespec *timeout);
private:
	void	__recv_package(DATA_PACKAGE_HEAD_T *header, uint8_t *buffer,int32_t buffer_size, int32_t* recv_size, timespec *timeout);
	void	__send_package(const uint8_t *buffer, int32_t buffer_size, int32_t* send_size, uint32_t total_length, uint16_t index, timespec *timeout);

	const uint16_t __package_data_length = MAX_PACKAGE_SIZE - sizeof(DATA_PACKAGE_HEAD_T);;
protected:
	int32_t _socket_handle;
};
}








#endif /* DLINK_DATA_PACKAGER_DATA_PACKAGER_HPP_ */
