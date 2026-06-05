/*
 * data_packager.hpp
 *
 *  Created on: 2026年3月6日
 *      Author: r2h
 */

#ifndef ILINK_PROTOCOL_DATA_PACKAGER_HPP_
#define ILINK_PROTOCOL_DATA_PACKAGER_HPP_

#include <cstring>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"

#include "data_packager_def.hpp"


using namespace orb_common;

namespace orb_ilink
{

class data_packager
{
public:
	data_packager(pthread_mutex_t *ext_lock);
	data_packager(const data_packager&) = delete;
	data_packager(data_packager&&) = delete;
	data_packager& operator=(const data_packager&) = delete;
	data_packager& operator=(data_packager&&) = delete;
	virtual ~data_packager();

	void data_recv(uint8_t *buffer, int32_t buffer_size, int32_t* recv_size, timespec *timeout);
	void data_send(const uint8_t *buffer, int32_t buffer_size, int32_t* send_size, timespec *timeout);

private:
	void __recv_package(DATA_PACKAGE_HEAD_T *header, uint8_t *buffer,int32_t buffer_size, int32_t* recv_size, timespec *timeout);
	void __send_package(const uint8_t *buffer,int32_t buffer_size, int32_t* send_size, uint32_t total_length, uint16_t index, timespec *timeout);

	const uint16_t		__package_data_length = ILINK_MAX_PACKAGE_SIZE - sizeof(DATA_PACKAGE_HEAD_T);
	uint8_t				__package_ids[ILINK_MAX_PACKAGE_QUANTITY / 8]{};
	DATA_PACKAGE_T		__package_buffer{};
	pthread_mutex_t 	__mutex{};
	pthread_mutex_t* 	__mutex_ptr{nullptr};
	bool 				__internal_mutex{false};

	inline void	__reset_package_ids();
	inline void	__set_package_ids(uint16_t);
	inline bool	__test_package_ids(uint16_t);

protected:
	int32_t _socket_handle;
};

inline void data_packager::__reset_package_ids()
{
	memset(__package_ids, 0, ILINK_MAX_PACKAGE_QUANTITY / 8);
}

inline void data_packager::__set_package_ids(uint16_t index)
{
	*(__package_ids + index / 8) |= (1 << index % 8);
}

inline bool data_packager::__test_package_ids(uint16_t index)
{
	return ((*(__package_ids + index / 8)) & (1 << index % 8)) != 0;
}


}

#endif /* ILINK_PROTOCOL_DATA_PACKAGER_HPP_ */
