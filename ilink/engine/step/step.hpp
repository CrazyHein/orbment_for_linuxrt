/*
 * step.hpp
 *
 *  Created on: 2026年3月13日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_STEP_STEP_HPP_
#define ILINK_ENGINE_STEP_STEP_HPP_

#include <optional>

#include <cJSON/cJSON.h>

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"

#include "../../context.hpp"
#include "../expression/expression.hpp"
#include "../event/trigger.hpp"
#include "../shader/shader.hpp"
#include "../branch/branch.hpp"

using namespace orb_common;

namespace orb_ilink
{
class step
{
public:
	step(const cJSON* step_json, const event_storage &global_events, context& ctx, const clock &clk, uint32_t num_of_step_slots, uint32_t &inline_event_idx);
	virtual ~step();

	step(const step&) = delete;
	step(step&&) = delete;
	step& operator=(const step&) = delete;
	step& operator=(step&&) = delete;

	uint32_t index() const noexcept{
		return __idx;
	}

	uint32_t alias() const noexcept{
		return __alias.value_or(__idx);
	}

	std::string to_string(uint32_t tabs = 0) const;
	void render() noexcept;
	bool next(bool update_post, uint32_t& next_step) noexcept;
	bool check_event_reference(const std::shared_ptr<event> &evt)  const noexcept;
	void reset_all_events() noexcept;

	static uint32_t STEP_INDEX(const cJSON* step_json);

private:
	uint32_t __idx;
	std::optional<uint32_t> __alias{};
	shader_vector __shaders;
	branch_vector __branches;
	event_storage __local_events;
};




typedef std::vector<std::unique_ptr<step>> step_vector;
}
#endif /* ILINK_ENGINE_STEP_STEP_HPP_ */
