/*
 * exception.hpp
 *
 *  Created on: 2026年3月13日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXCEPTION_EXCEPTION_HPP_
#define ILINK_ENGINE_EXCEPTION_EXCEPTION_HPP_

#include <cJSON/cJSON.h>

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"

#include "../../context.hpp"
#include "../event/trigger.hpp"
#include "../branch/branch.hpp"

using namespace orb_common;

namespace orb_ilink
{
class exception_response
{
public:
	exception_response() = default;
	virtual ~exception_response() = default;

	exception_response(const exception_response&) = delete;
	exception_response(exception_response&&) = delete;
	exception_response& operator=(const exception_response&) = delete;
	exception_response& operator=(exception_response&&) = delete;

	std::string to_string(uint32_t tabs = 0) const;
	void set_response(const cJSON* response_json, const event_storage &global_events, context& ctx, const clock &clk, uint32_t num_of_step_slots, uint32_t &inline_event_idx);
	void reset() noexcept;
	bool check_event_reference(const std::shared_ptr<event> &evt)  const noexcept;
	void reset_all_events() noexcept;
	bool next(bool update_post, uint32_t& next_step) noexcept;

private:
	void* __exception_context{};
	branch_vector __branches;
	event_storage __local_events;
};





}
#endif /* ILINK_ENGINE_EXCEPTION_EXCEPTION_HPP_ */
