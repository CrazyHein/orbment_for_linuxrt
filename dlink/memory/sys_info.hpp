/*
 * sys_info.hpp
 *
 *  Created on: 2026年2月7日
 *      Author: r2h
 */

#ifndef DLINK_MEMORY_SYS_INFO_HPP_
#define DLINK_MEMORY_SYS_INFO_HPP_

#include <pthread.h>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "common_def.hpp"
#include "segment.hpp"

using namespace orb_common;

namespace orb_dlink
{
class sys_info : public segment
{
public:
	sys_info(const SEGMENT_SYS_INFO_T &info);
	virtual ~sys_info();

public:
	virtual int32_t host_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t host_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t device_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t device_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t host_can_read(int32_t start) noexcept override;
	virtual int32_t host_can_write(int32_t start) noexcept override;

private:
	SEGMENT_SYS_INFO_T	__info;
	pthread_mutex_t __lock;
};





}
#endif /* DLINK_MEMORY_SYS_INFO_HPP_ */
