/*
 * condition.cpp
 *
 *  Created on: 2026年3月11日
 *      Author: r2h
 */
#include <cstring>
#include "condition.hpp"

namespace orb_ilink
{
condition_event::condition_event(const char* comparandA, const char* comparandB,  const char* disable_str, context& ctx, const clock& clk, CONDITION_FOR_EVENT_T condition,
		uint32_t on_delay, uint32_t off_delay, double positive_tolerance, double negative_tolerance, bool init_value)
				:event(ctx, clk, disable_str), __condition(condition),
				 __positive_tolerance(positive_tolerance), __negative_tolerance(negative_tolerance), __init_value(init_value), __status_value(init_value)
{
	if(on_delay > 0)
		__on_delay = std::make_unique<timer_event>(on_delay, ctx, clk);
	if(off_delay > 0)
		__off_delay = std::make_unique<timer_event>(off_delay, ctx, clk);

	__comparand_a_expr = std::make_unique<expression>(comparandA, ctx);
	__comparand_b_expr = std::make_unique<expression>(comparandB, ctx);
}
condition_event::condition_event(const cJSON* event_json, context& ctx, const clock& clk): event(ctx, clk, event_json)
{
	if (cJSON_IsObject(event_json))
	{
		cJSON* type = cJSON_GetObjectItemCaseSensitive(event_json, "TYPE");
		if(cJSON_IsString(type))
		{
			if(strcmp(__equ_key, type->valuestring) == 0)
				__condition = CONDITION_FOR_EVENT_T::EQUAL_TO;
			else if(strcmp(__grt_key, type->valuestring) == 0)
				__condition = CONDITION_FOR_EVENT_T::GREATER_THAN;
			else if(strcmp(__les_key, type->valuestring) == 0)
				__condition = CONDITION_FOR_EVENT_T::LESS_THAN;
			else if(strcmp(__gte_key, type->valuestring) == 0)
				__condition = CONDITION_FOR_EVENT_T::GREATER_OR_EQUAL;
			else if(strcmp(__lte_key, type->valuestring) == 0)
				__condition = CONDITION_FOR_EVENT_T::LESS_OR_EQUAL;
			else
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
		}
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);

		cJSON* comparandA = cJSON_GetObjectItemCaseSensitive(event_json, "COMPARAND_A");
		cJSON* comparandB = cJSON_GetObjectItemCaseSensitive(event_json, "COMPARAND_B");
		if(cJSON_IsString(comparandA) && cJSON_IsString(comparandB))
		{
			__comparand_a_expr = std::make_unique<expression>(comparandA->valuestring, ctx);
			__comparand_b_expr = std::make_unique<expression>(comparandB->valuestring, ctx);
		}
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);

		cJSON* o = cJSON_GetObjectItemCaseSensitive(event_json, "POSITIVE_TOLERANCE");
		if (cJSON_IsNumber(o))
			__positive_tolerance = o->valuedouble;
		else if(o)
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);

		o = cJSON_GetObjectItemCaseSensitive(event_json, "NEGATIVE_TOLERANCE");
		if (cJSON_IsNumber(o))
			__negative_tolerance = o->valuedouble;
		else if(o)
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);

		o = cJSON_GetObjectItemCaseSensitive(event_json, "INITIAL_VALUE");
		if (cJSON_IsTrue(o))
			__init_value = true;
		else if (cJSON_IsFalse(o))
			__init_value = false;
		else if(o)
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
		else
			__init_value = false;
		__status_value = __init_value;

		o = cJSON_GetObjectItemCaseSensitive(event_json, "ON_DELAY");
		if(cJSON_IsNumber(o) && o->valueint >= 0)
			__on_delay = std::make_unique<timer_event>(o->valueint, ctx, clk);
		else if(cJSON_IsObject(o))
			__on_delay = std::make_unique<timer_event>(o, ctx, clk);
		else if(!o)
			__on_delay = nullptr;
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);

		o = cJSON_GetObjectItemCaseSensitive(event_json, "OFF_DELAY");
		if (cJSON_IsNumber(o) && o->valueint >= 0)
			__off_delay = std::make_unique<timer_event>(o->valueint, ctx, clk);
		else if (cJSON_IsObject(o))
			__off_delay = std::make_unique<timer_event>(o, ctx, clk);
		else if(!o)
			__off_delay = nullptr;
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_JSON_OBJECT);
}
condition_event::~condition_event(){}

std::string condition_event::to_string(bool escape) const
{
	std::stringstream temp;
	escape ? temp << "{\\\"TYPE\\\":" << "\\\"" << key() << "\\\"," : temp << "{\"TYPE\":" << "\"" << key() << "\",";

	if (escape == false)
	{
		_disable_state_to_string(temp, false);
		temp << "\"COMPARAND_A\":" << "\"" << __comparand_a_expr->to_string() << "\"," << "\"COMPARAND_B\":" << "\"" << __comparand_b_expr->to_string() << "\","\
		<< "\"ON_DELAY\":" << (__on_delay == 0 ? "0" : __on_delay->to_string()) << "," << "\"OFF_DELAY\":" << (__off_delay == 0 ? "0" : __off_delay->to_string()) << ","\
		<< "\"POSITIVE_TOLERANCE\":" << __positive_tolerance << "," << "\"NEGATIVE_TOLERANCE\":" << __negative_tolerance << ","\
		<< "\"INITIAL_VALUE\":" << std::boolalpha << __init_value << "}";
	}
	else
	{
		_disable_state_to_string(temp, true);
		temp << "\\\"COMPARAND_A\\\":" << "\\\"" << __comparand_a_expr->to_string() << "\\\"," << "\\\"COMPARAND_B\\\":" << "\\\"" << __comparand_b_expr->to_string() << "\\\","\
		<< "\\\"ON_DELAY\\\":" << (__on_delay == 0 ? "0" : __on_delay->to_string(escape)) << "," << "\\\"OFF_DELAY\\\":" << (__off_delay == 0 ? "0" : __off_delay->to_string(escape)) << ","\
		<< "\\\"POSITIVE_TOLERANCE\\\":" << __positive_tolerance << "," << "\\\"NEGATIVE_TOLERANCE\\\":" << __negative_tolerance << ","\
		<< "\\\"INITIAL_VALUE\\\":" << std::boolalpha << __init_value << "}";
	}
	return temp.str();
}

void condition_event::reset() noexcept
{
	timer_event::RESET(__on_delay);
	timer_event::RESET(__off_delay);
	__status_value = __init_value;
}

bool condition_event::eval() noexcept
{
	bool rst = false;
	if(_disable_state(rst))
	{
		__status_value = false;
	}
	else
	{
		if(rst)
			reset();

		double value = __comparand_a_expr->value() - __comparand_b_expr->value();
		bool on = false;
		switch(__condition)
		{
		case CONDITION_FOR_EVENT_T::EQUAL_TO:
			if(value <= __positive_tolerance && value >= __negative_tolerance)
				on = true;
			break;
		case CONDITION_FOR_EVENT_T::GREATER_THAN:
			if(value > __positive_tolerance)
				on = true;
			break;
		case CONDITION_FOR_EVENT_T::LESS_THAN:
			if(value < __negative_tolerance)
				on = true;
			break;
		case CONDITION_FOR_EVENT_T::GREATER_OR_EQUAL:
			if(value >= __negative_tolerance)
				on = true;
			break;
		case CONDITION_FOR_EVENT_T::LESS_OR_EQUAL:
			if(value <= __positive_tolerance)
				on = true;
			break;
		default:
			break;
		}

		if(on == false)
		{
			if(timer_event::EVAL(__off_delay) == true)
				__status_value = false;
			timer_event::RESET(__on_delay);
		}
		else
		{
			if(timer_event::EVAL(__on_delay))
				__status_value = true;
			timer_event::RESET(__off_delay);
		}
	}

	return __status_value;
}

std::string condition_event::key() const noexcept
{
	switch(__condition)
	{
	case CONDITION_FOR_EVENT_T::EQUAL_TO:
		return __equ_key;
	case CONDITION_FOR_EVENT_T::GREATER_THAN:
		return __grt_key;
	case CONDITION_FOR_EVENT_T::LESS_THAN:
		return __les_key;
	case CONDITION_FOR_EVENT_T::GREATER_OR_EQUAL:
		return __gte_key;
	case CONDITION_FOR_EVENT_T::LESS_OR_EQUAL:
		return __lte_key;
	default:
		return "UKN";
	}
}


}
