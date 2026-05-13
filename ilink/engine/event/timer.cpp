/*
 * timer.cpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */
#include <cstring>
#include "timer.hpp"

namespace orb_ilink
{
timer_event::timer_event(uint32_t timeout, context& ctx, const clock &clk, const char* disable_str): event{ctx, clk, disable_str},
		__counter_value{timeout}, __timeout_value{timeout}, __reset_ticks(clk.get_current_ticks())
{

}
timer_event::timer_event(const char* timeout, context& ctx, const clock &clk, const char* disable_str): event{ctx, clk, disable_str},
		__reset_ticks(clk.get_current_ticks())
{
	__timeout_expr = std::make_unique<expression>(timeout, ctx);
	__timeout_value = __timeout_expr->value();
	__counter_value = __timeout_value;
}
timer_event::timer_event(const cJSON* event_json, context& ctx, const clock &clk): event{ctx, clk, event_json},
		__reset_ticks(clk.get_current_ticks())
{
	if (cJSON_IsObject(event_json))
	{
		cJSON* type = cJSON_GetObjectItemCaseSensitive(event_json, "TYPE");
		cJSON* timeout = cJSON_GetObjectItemCaseSensitive(event_json, "TIMEOUT");
		if (cJSON_IsString(type) && strcmp(__key, type->valuestring) == 0)
		{
			if (cJSON_IsNumber(timeout) && timeout->valueint >= 0)
			{
				__timeout_value = timeout->valueint;
				__counter_value = __timeout_value;
			}
			else if(cJSON_IsString(timeout))
			{
				__timeout_expr = std::make_unique<expression>(timeout->valuestring, ctx);
				__timeout_value = __timeout_expr->value();
				__counter_value = __timeout_value;
			}
			else
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
		}
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_JSON_OBJECT);
}
timer_event::~timer_event(){}

std::string timer_event::to_string(bool escape) const
{
	std::stringstream temp;
	if (__timeout_expr == nullptr)
	{
		if (escape == false)
		{
			temp << "{\"TYPE\":" << "\"" << __key << "\",";
			_disable_state_to_string(temp, false);
			temp << "\"TIMEOUT\":" << __timeout_value << "}";
		}
		else
		{
			temp << "{\\\"TYPE\\\":" << "\\\"" << __key << "\\\",";
			_disable_state_to_string(temp, true);
			temp << "\\\"TIMEOUT\\\":" << __timeout_value << "}";
		}
	}
	else
	{
		if (escape == false)
		{
			temp << "{\"TYPE\":" << "\"" << __key << "\",";
			_disable_state_to_string(temp, false);
			temp << "\"TIMEOUT\":" << "\"" << __timeout_expr->to_string() << "\"" << "}";
		}
		else
		{
			temp << "{\\\"TYPE\\\":" << "\\\"" << __key << "\\\",";
			_disable_state_to_string(temp, true);
			temp << "\\\"TIMEOUT\\\":" << "\\\"" << __timeout_expr->to_string() << "\\\"" << "}";
		}
	}
	return temp.str();
}
void timer_event::reset() noexcept
{
	if (__timeout_expr)
		__timeout_value = __timeout_expr->value();

	__counter_value = __timeout_value;
	__reset_ticks = _clock.get_current_ticks();
}
bool timer_event::eval() noexcept
{
	bool res = false;

	bool rst = false;
	if(_disable_state(rst))
	{
		res = false;
	}
	else
	{
		if(rst)
			reset();

		if(__counter_value != 0)
		{
			uint32_t duration = _clock.get_current_ticks() - __reset_ticks;
			if(__timeout_value > duration)
				__counter_value = __timeout_value - duration;
			else
				__counter_value = 0;
		}
		res = __counter_value == 0;
	}

	return res;
}
std::string timer_event::key() const noexcept
{
	return __key;
}

}
