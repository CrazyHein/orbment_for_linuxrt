/*
 * control_io.hpp
 *
 *  Created on: 2026年2月7日
 *      Author: r2h
 */

#ifndef DLINK_MEMORY_CONTROL_IO_HPP_
#define DLINK_MEMORY_CONTROL_IO_HPP_

#include <pthread.h>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "segment.hpp"
#include "common_def.hpp"

using namespace orb_common;

namespace orb_dlink
{
typedef union CONTROL_SEGMENT_REGION_MASK
{
	struct
	{
		uint16_t	control_in : 1;
		uint16_t	control_out : 1;
	};
	uint16_t 		control_mask;
}CONTROL_SEGMENT_REGION_MASK_T;

class sys_control: public segment
{
public:
	virtual int32_t host_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t host_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t device_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t device_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t host_can_read(int32_t start) noexcept override;
	virtual int32_t host_can_write(int32_t start) noexcept override;

public:
	sys_control();
	virtual ~sys_control();
private:
	pthread_mutex_t 			__lock;
	SEGMENT_SYS_CONTROL_IN_T 	__control_in;
	SEGMENT_SYS_CONTROL_OUT_T 	__control_out;
};

class task_control: public segment
{
public:
	virtual int32_t host_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t host_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t device_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t device_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t host_can_read(int32_t start) noexcept override;
	virtual int32_t host_can_write(int32_t start) noexcept override;

public:
	task_control();
	virtual ~task_control();
private:
	pthread_mutex_t 			__lock;
	SEGMENT_TASK_CONTROL_IN_T 	__control_in;
	SEGMENT_TASK_CONTROL_OUT_T 	__control_out;
};


}





#endif /* DLINK_MEMORY_CONTROL_IO_HPP_ */
