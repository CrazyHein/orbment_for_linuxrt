/*
 * env_ref.cpp
 *
 *  Created on: 2026年3月8日
 *      Author: r2h
 */
#include <cstring>
#include "env_ref.hpp"

namespace orb_ilink
{
pattern env_var_reference::__pattern("^&(DEBUG|TICK|STEP|ALIAS|RETURN|STBEGIN|STDURA|EXTICK|EXSTEP|EXALIAS|EXSTBEGIN|EXSTDURA|USER([0-9]{1,3})|INTLK([0-9]{1,3}))$");
pattern env_var_reference::__user_var_pattern("^&(USER([0-9]{1,3}))$");
pattern env_var_reference::__intlk_state_pattern("^&(INTLK([0-9]{1,3}))$");

const std::string env_var_reference::keyword_return_code = "&RETURN";
const std::string env_var_reference::keyword_debug_code = "&DEBUG";
const std::string env_var_reference::keyword_current_ticks = "&TICK";
const std::string env_var_reference::keyword_current_step_id = "&STEP";
const std::string env_var_reference::keyword_current_step_alias = "&ALIAS";
const std::string env_var_reference::keyword_current_step_begin_point = "&STBEGIN";
const std::string env_var_reference::keyword_current_step_duration = "&STDURA";
const std::string env_var_reference::keyword_exception_ticks = "&EXTICK";
const std::string env_var_reference::keyword_exception_step_id = "&EXSTEP";
const std::string env_var_reference::keyword_exception_step_alias = "&EXALIAS";
const std::string env_var_reference::keyword_exception_step_begin_point = "EXSTBEGIN";
const std::string env_var_reference::keyword_exception_step_duration = "&EXSTDURA";
const std::string env_var_reference::keyword_user_variable = "&USER";
const std::string env_var_reference::keyword_intlk_state = "&INTLK";

std::map<std::string, env_var_maker> env_var_reference::__singleton_env_var_makers{
	{env_var_reference::keyword_return_code, return_code::MAKE},
	{env_var_reference::keyword_debug_code, debug_code::MAKE},
	{env_var_reference::keyword_current_ticks, current_ticks::MAKE},
	{env_var_reference::keyword_current_step_id, current_step_id::MAKE},
	{env_var_reference::keyword_current_step_alias, current_step_alias::MAKE},
	{env_var_reference::keyword_current_step_begin_point, current_step_begin_point::MAKE},
	{env_var_reference::keyword_current_step_duration, current_step_duration::MAKE},
	{env_var_reference::keyword_exception_ticks, exception_ticks::MAKE},
	{env_var_reference::keyword_exception_step_id, exception_step_id::MAKE},
	{env_var_reference::keyword_exception_step_alias, exception_step_alias::MAKE},
	{env_var_reference::keyword_exception_step_begin_point, exception_step_begin_point::MAKE},
	{env_var_reference::keyword_exception_step_duration, exception_step_duration::MAKE},
};

std::map<std::string, std::shared_ptr<operand>> env_var_reference::__singleton_var_storage{
	{env_var_reference::keyword_return_code, nullptr},
	{env_var_reference::keyword_debug_code, nullptr},
	{env_var_reference::keyword_current_ticks, nullptr},
	{env_var_reference::keyword_current_step_id, nullptr},
	{env_var_reference::keyword_current_step_alias, nullptr},
	{env_var_reference::keyword_current_step_begin_point, nullptr},
	{env_var_reference::keyword_current_step_duration, nullptr},
	{env_var_reference::keyword_exception_ticks, nullptr},
	{env_var_reference::keyword_exception_step_id, nullptr},
	{env_var_reference::keyword_exception_step_alias, nullptr},
	{env_var_reference::keyword_exception_step_begin_point, nullptr},
	{env_var_reference::keyword_exception_step_duration, nullptr},
};

std::shared_ptr<operand> env_var_reference::make_env_var_reference(const char* name, context& ctx)
{
	if(env_var_reference::__singleton_var_storage.find(name) != env_var_reference::__singleton_var_storage.end())
	{
		if(env_var_reference::__singleton_var_storage[name] == nullptr)
			env_var_reference::__singleton_var_storage[name] = env_var_reference::__singleton_env_var_makers[name](ctx);
		return env_var_reference::__singleton_var_storage[name];
	}
	else
	{
		uint32_t idx;
		if(__user_var_pattern.is_match(name))
		{
			sscanf(name, "&USER%3u", &idx);
			return std::make_shared<user_variable>(ctx, idx);
		}
		else if(__intlk_state_pattern.is_match(name))
		{
			sscanf(name, "&INTLK%3u", &idx);
			return std::make_shared<intlk_state>(ctx, idx);
		}
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_INVALID_ENV_VAR_NAME, name);
	}
}

user_variable::user_variable(context& ctx, uint32_t idx): __var_idx{idx}, __ctx(ctx)
{
	if (idx >= ctx.user_variables_capacity)
		throw orbment_ex(error_classification_t::orbment, ILINK_USER_VAR_ADDR_OUT_OF_RANGE);
}
user_variable::~user_variable(){}

std::string user_variable::to_string() const
{
	std::stringstream temp;
	temp << env_var_reference::keyword_user_variable << __var_idx;
	return temp.str();
}

intlk_state::intlk_state(context& ctx, uint32_t idx): __intlk_idx{idx}, __ctx(ctx)
{
	if (idx >= ctx.do_get_intlk_states().size())
		throw orbment_ex(error_classification_t::orbment, ILINK_INTLK_STATE_ADDR_OUT_OF_RANGE);
}

intlk_state::~intlk_state(){}

std::string intlk_state::to_string() const
{
	std::stringstream temp;
	temp << env_var_reference::keyword_intlk_state << __intlk_idx;
	return temp.str();
}

bool env_var_reference::is_env_var_reference_pattern(const char* str) noexcept
{
	return __pattern.is_match(str);
}

bool env_var_reference::is_user_var_reference_pattern(const char* str) noexcept
{
	return __user_var_pattern.is_match(str);
}

bool env_var_reference::is_intlk_state_reference_pattern(const char* str) noexcept
{
	return __intlk_state_pattern.is_match(str);
}

}
