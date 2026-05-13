/*
 * scroll.hpp
 *
 *  Created on: 2026年3月13日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_SCROLL_SCROLL_HPP_
#define ILINK_ENGINE_SCROLL_SCROLL_HPP_

#include <cJSON/cJSON.h>

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"

#include "../../context.hpp"
#include "../expression/expression.hpp"
#include "../event/trigger.hpp"
#include "../shader/shader.hpp"

using namespace orb_common;

namespace orb_ilink
{
class scroll
{
public:
	scroll(const cJSON* scroll_json, const event_storage &global_events, context& ctx, const clock &clk, uint32_t &inline_event_idx);
	virtual ~scroll();

	scroll(const scroll&) = delete;
	scroll(scroll&&) = delete;
	scroll& operator=(const scroll&) = delete;
	scroll& operator=(scroll&&) = delete;

	uint32_t index() const noexcept{
		return __idx;
	}
	bool check_event_reference(const std::shared_ptr<event> &evt) const noexcept{
		return __trigger_ptr == nullptr ? false : __trigger_ptr->search(evt);
	}

	void reset_all_events() noexcept;
	std::string to_string(uint32_t tabs = 0) const;
	void render() noexcept;

	static uint32_t SCROLL_INDEX(const cJSON * scroll_json);
private:
	uint32_t __idx;
	std::unique_ptr<trigger> __trigger_ptr;
	shader_vector __on_shaders;
	shader_vector __off_shaders;
	event_storage __local_events;
};

typedef std::map<uint32_t, std::unique_ptr<scroll>> scroll_storage;
}


#endif /* ILINK_ENGINE_SCROLL_SCROLL_HPP_ */
