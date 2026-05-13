/*
 * branch.hpp
 *
 *  Created on: 2026年3月12日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_BRANCH_BRANCH_HPP_
#define ILINK_ENGINE_BRANCH_BRANCH_HPP_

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
class branch
{
public:
	branch(const cJSON* branch_json, const event_storage &global_events, event_storage &local_events, context& ctx, const clock &clk, uint32_t &inline_event_idx);
	virtual ~branch();

	branch(const branch&) = delete;
	branch(branch&&) = delete;
	branch& operator=(const branch&) = delete;
	branch& operator=(branch&&) = delete;

	uint32_t target() const noexcept{
		return __target;
	}

	bool check_event_reference(const std::shared_ptr<event> &evt) const noexcept{
		return __trigger_ptr == nullptr ? false : __trigger_ptr->search(evt);
	}

	std::string to_string(uint32_t tabs = 0) const;
	bool eval(bool update_post, uint32_t& target) noexcept;
	void update_post_shaders() noexcept;

private:
	uint32_t __target;
	std::unique_ptr<trigger> __trigger_ptr;
	shader_vector __post_shaders;
};

typedef std::vector<std::unique_ptr<branch>> branch_vector;



}
#endif /* ILINK_ENGINE_BRANCH_BRANCH_HPP_ */
