/*
 * context.cpp
 *
 *  Created on: 2026年3月7日
 *      Author: r2h
 */
#include <cstring>

#include "context.hpp"
#include "./engine/expression/env_ref.hpp"

namespace orb_ilink
{
context::context(void *controller, trace tracer, void* manager, search_object searcher, get_intlk_states getter):
		__controller{controller}, __tracer{tracer},
		__object_manager{manager}, __object_searcher{searcher}, __intlk_states_getter{getter}
{

}

void context::reset_env_vars() noexcept
{
	memset(user_variables, 0, sizeof(user_variables));

	return_code = 0;
	debug_code = 0;

	current_ticks = 0;
	current_step_id = 0;
	current_step_alias = uint32_t(-1);
	current_step_begin_point = 0;
	current_step_duration = 0;

	exception_ticks = 0;
	exception_step_id = uint32_t(-1);
	exception_step_alias = uint32_t(-1);
	exception_step_begin_point = 0;
	exception_step_duration = 0;
}

void context::set_user_vars(const cJSON* init_values_json)
{
	if (cJSON_IsObject(init_values_json))
	{
		cJSON *var = nullptr;
		uint32_t idx = 0;

		cJSON_ArrayForEach(var, init_values_json)
		{
			if(env_var_reference::is_user_var_reference_pattern(var->string))
			{
				if(cJSON_IsNumber(var))
				{
					sscanf(var->string, "&USER%3u", &idx);
					if (idx >= user_variables_capacity)
						throw orbment_ex(error_classification_t::orbment, ILINK_USER_VAR_ADDR_OUT_OF_RANGE);
					user_variables[idx] = var->valuedouble;
				}
				else
					throw orbment_ex(error_classification_t::orbment, ILINK_USER_VAR_VALUE_ILLEGAL);
			}
			else
				throw orbment_ex(error_classification_t::orbment, ILINK_USER_VAR_NAME_ILLEGAL);
		}
	}
}

uint8_t* context::do_search_object(uint32_t idx, orb_main::PDO_AREA_T &area, orb_main::PDO_INDEX_T &pdo_idx)
{
	if(__object_searcher == nullptr || __object_manager == nullptr)
		throw orbment_ex(error_classification_t::orbment, ILINK_OBJECT_SEARCHER_IS_NULLPTR);
	return __object_searcher(__object_manager, idx, area, pdo_idx);
}

const std::vector<bool>& context::do_get_intlk_states()
{
	if(__intlk_states_getter == nullptr || __object_manager == nullptr)
		throw orbment_ex(error_classification_t::orbment, ILINK_INTLK_STATES_GETTER_IS_NULLPTR);
	return __intlk_states_getter(__object_manager);
}

void context::do_trace(error_classification_t cls, int32_t code, std::string_view source, std::string_view msg)
{
	if(__tracer == nullptr || __controller == nullptr)
		throw orbment_ex(error_classification_t::orbment, ILINK_TRACER_IS_NULLPTR);
	return __tracer(__controller, cls, code, source, msg);
}

}
