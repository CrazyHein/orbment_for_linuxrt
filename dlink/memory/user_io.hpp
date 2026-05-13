/*
 * user_io.hpp
 *
 *  Created on: 2026年2月7日
 *      Author: r2h
 */

#ifndef DLINK_MEMORY_USER_IO_HPP_
#define DLINK_MEMORY_USER_IO_HPP_

#include <pthread.h>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "segment.hpp"

using namespace orb_common;

namespace orb_dlink
{
class user_io: public segment
{
public:
	virtual int32_t host_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t host_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t device_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t device_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t host_can_read(int32_t start) noexcept override;
	virtual int32_t host_can_write(int32_t start) noexcept override;

public:
	user_io(int32_t size);
	virtual ~user_io();

private:
	pthread_mutex_t __memory_lock;
	int32_t __memory_size;
	uint8_t* __memory_ptr;
};
}







#endif /* DLINK_MEMORY_USER_IO_HPP_ */
