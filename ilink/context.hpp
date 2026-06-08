/*
 * context.hpp
 *
 *  Created on: 2026年3月7日
 *      Author: r2h
 */

#ifndef ILINK_CONTEXT_HPP_
#define ILINK_CONTEXT_HPP_

#include <memory>
#include <cJSON/cJSON.h>

#include "../main/pdo_manager/pdo_manager_def.hpp"

namespace orb_ilink
{
typedef uint8_t* (*search_object)(void* handle, uint32_t idx, orb_main::PDO_AREA_T &area, orb_main::PDO_INDEX_T &pdo_idx);
typedef const std::vector<bool>& (*get_intlk_states)(void* handle);
typedef void (*trace)(void* handle, error_classification_t cls, int32_t code, std::string_view source, std::string_view msg);

class context
{
public:
	context(void *controller, trace tracer, void *manager, search_object searcher, get_intlk_states getter);
	uint8_t* do_search_object(uint32_t idx, orb_main::PDO_AREA_T &area, orb_main::PDO_INDEX_T &pdo_idx);
	const std::vector<bool>& do_get_intlk_states();
	void do_trace(error_classification_t cls, int32_t code, std::string_view source, std::string_view msg);

	static constexpr size_t user_variables_capacity = 1000;
	double user_variables[user_variables_capacity]{};

	int32_t return_code{};
	double debug_code{};

	uint32_t current_ticks{};
	uint32_t current_step_id{};
	uint32_t current_step_alias{uint32_t(-1)};
	uint32_t current_step_begin_point{};
	uint32_t current_step_duration{};

	uint32_t exception_ticks{};
	uint32_t exception_step_id{uint32_t(-1)};
	uint32_t exception_step_alias{uint32_t(-1)};
	uint32_t exception_step_begin_point{};
	uint32_t exception_step_duration{};

	void reset_env_vars() noexcept;
	void set_user_vars(const cJSON* init_values_json);

private:
	void* __controller;
	trace __tracer;
	void* __object_manager;
	search_object __object_searcher;
	get_intlk_states __intlk_states_getter;
};


}






#endif /* ILINK_CONTEXT_HPP_ */
