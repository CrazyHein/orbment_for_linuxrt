/*
 * protocol.hpp
 *
 *  Created on: 2026年2月9日
 *      Author: r2h
 */

#ifndef DLINK_PROTOCOL_PROTOCOL_HPP_
#define DLINK_PROTOCOL_PROTOCOL_HPP_

#include <tuple>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "protocol_def.hpp"
#include "../data_packager/data_packager.hpp"
#include "../memory/common_def.hpp"

using namespace orb_common;

namespace orb_dlink
{
class protocol : public data_packager
{
public:
	virtual ~protocol();
	void host_write_data_to_remote(MEMORY_SEGMENT_T segment,int32_t start, int32_t length, const uint8_t *data, const timespec &timeout);
	void host_read_data_fr_remote(MEMORY_SEGMENT_T segment,int32_t start, int32_t length, uint8_t *data, const timespec &timeout);

	void remote_dispatch_host_request(const timespec &rtimeout, const timespec &stimeout);

	virtual std::tuple<uint16_t, uint8_t*> query_remote_data_ptr(PROTOCOL_FUNC_CODE_T func, MEMORY_SEGMENT_T segment, int32_t start, int32_t length) noexcept = 0;
	virtual int32_t sync_remote_data(PROTOCOL_FUNC_CODE_T func, MEMORY_SEGMENT_T segment, int32_t start, int32_t length, uint8_t *data_ptr) noexcept = 0;
};
}







#endif /* DLINK_PROTOCOL_PROTOCOL_HPP_ */
