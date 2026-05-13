/*
 * event.cpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */
#include "event.hpp"
#include "debugging.hpp"
#include "alert.hpp"
#include "condition.hpp"
#include "timer.hpp"

namespace orb_ilink
{
std::map<std::string, evt_maker> event::_evts{
	{constant_event::__key, 				constant_event::MAKE},

	{timer_event::__key, 					timer_event::MAKE},

	{input_level_alert_event::__key, 		input_level_alert_event::MAKE},
	{input_limit_alert_event::__key, 		input_limit_alert_event::MAKE},
	{following_error_event::__key, 			following_error_event::MAKE},

	{condition_event::__equ_key, 			condition_event::MAKE},
	{condition_event::__grt_key, 			condition_event::MAKE},
	{condition_event::__gte_key, 			condition_event::MAKE},
	{condition_event::__les_key, 			condition_event::MAKE},
	{condition_event::__lte_key, 			condition_event::MAKE}
};

event::event(context &ctx, const clock &clk, const cJSON *event_json): _clock{clk}
{
	if (cJSON_IsObject(event_json))
	{
		cJSON* o = cJSON_GetObjectItemCaseSensitive(event_json, "DISABLED");
		if(cJSON_IsString(o))
			__disable_expr = std::make_unique<expression>(o->valuestring, ctx);
		else if(o)
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_JSON_OBJECT);
}

event::event(const clock &clk): _clock{clk}
{

}

event::event(context &ctx, const clock &clk, const char *disable_str): _clock{clk}
{
	if(disable_str != nullptr)
		__disable_expr = std::make_unique<expression>(disable_str, ctx);
}

event::~event(){}

bool event::_disable_state(bool &reset_required)
{
	if(__disable_expr == nullptr)
	{
		reset_required = false;
		return false;
	}
	bool disabled = __disable_expr->value() == 0.0 ? false : true;
	if(__last_diable_state == true && disabled == false)
		reset_required = true;
	else
		reset_required = false;
	__last_diable_state = disabled;
	return disabled;
}

std::shared_ptr<event> event::MAKE_EVT(context &ctx, const clock &clk, const cJSON *event_json)
{
	if (cJSON_IsObject(event_json) == false)
		throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_JSON_OBJECT);
	cJSON* type = cJSON_GetObjectItemCaseSensitive(event_json, "TYPE");
	if (cJSON_IsString(type) == false)
		throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
	if(_evts.find(type->valuestring) != _evts.end())
		return _evts[type->valuestring](ctx, clk, event_json);
	throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_UNKNOWN_EVENT_TYPE, type->valuestring);
}

clock::clock(uint32_t initial_ticks): __initial_ticks{initial_ticks}, __current_ticks{initial_ticks}
{

}

}
