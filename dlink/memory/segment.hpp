/*
 * segment.hpp
 *
 *  Created on: 2026年2月6日
 *      Author: r2h
 */

#ifndef DLINK_MEMORY_SEGMENT_HPP_
#define DLINK_MEMORY_SEGMENT_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

using namespace orb_common;

namespace orb_dlink
{
class segment
{
public:
	virtual ~segment();
	virtual int32_t host_write(int32_t start, int32_t length, const uint8_t *data) = 0;
	virtual int32_t host_read(int32_t start, int32_t length, uint8_t *data) = 0;
	virtual int32_t device_write(int32_t start, int32_t length, const uint8_t *data) = 0;
	virtual int32_t device_read(int32_t start, int32_t length, uint8_t *data) = 0;
	virtual int32_t host_can_read(int32_t start) noexcept = 0;
	virtual int32_t host_can_write(int32_t start) noexcept = 0;
};

}







#endif /* DLINK_MEMORY_SEGMENT_HPP_ */
