/*
 * alert.cpp
 *
 *  Created on: 2026年3月11日
 *      Author: r2h
 */
#include <cstring>
#include "alert.hpp"

namespace orb_ilink
{
input_level_alert_event::input_level_alert_event(const char* alert_expr, const char* disable_str, context& ctx, const clock& clk,  double lower_level, double upper_level, INPUT_LEVEL_ALERT_PATTERN_T pattern, bool init_state)
		:event(ctx, clk, disable_str),
		 __lower_level(lower_level), __upper_level(upper_level), __pattern(pattern),  __init_state(init_state), __alert_state(init_state)
{
	__alert_expr = std::make_unique<expression>(alert_expr, ctx);
}

input_level_alert_event::input_level_alert_event(const cJSON* event_json, context& ctx, const clock& clk)
		:event(ctx, clk, event_json)
{
	if (cJSON_IsObject(event_json))
	{
		cJSON* type = cJSON_GetObjectItemCaseSensitive(event_json, "TYPE");
		cJSON* expr = cJSON_GetObjectItemCaseSensitive(event_json, "EXPRESSION");
		if (cJSON_IsString(type) && cJSON_IsString(expr) &&
			strcmp(__key, type->valuestring) == 0)
		{
			__alert_expr = std::make_unique<expression>(expr->valuestring, ctx);

			cJSON* o = cJSON_GetObjectItemCaseSensitive(event_json, "PATTERN");
			if(!o)
				__pattern = INPUT_LEVEL_ALERT_PATTERN_T::BELOW;
			else if(cJSON_IsString(o))
			{
				if (strcmp("Above", o->valuestring) == 0)
					__pattern = INPUT_LEVEL_ALERT_PATTERN_T::ABOVE;
				else if (strcmp("Below", o->valuestring) == 0)
					__pattern = INPUT_LEVEL_ALERT_PATTERN_T::BELOW;
				else
					throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			}
			else
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);

			o = cJSON_GetObjectItemCaseSensitive(event_json, "LOWER");
			if (cJSON_IsNumber(o))
				__lower_level = o->valuedouble;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__lower_level = 0;

			o = cJSON_GetObjectItemCaseSensitive(event_json, "UPPER");
			if (cJSON_IsNumber(o))
				__upper_level = o->valuedouble;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__upper_level = 0;

			o = cJSON_GetObjectItemCaseSensitive(event_json, "INITIAL_VALUE");
			if (cJSON_IsTrue(o))
				__init_state = true;
			else if (cJSON_IsFalse(o))
				__init_state = false;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__init_state = false;
			__alert_state = __init_state;
		}
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_JSON_OBJECT);
}

input_level_alert_event::~input_level_alert_event(){}

std::string input_level_alert_event::to_string(bool escape) const
{
	std::stringstream temp;
	switch (__pattern)
	{
	case INPUT_LEVEL_ALERT_PATTERN_T::ABOVE:
		if (escape == false)
		{
			temp << "{\"TYPE\":" << "\"" << __key << "\",";
			_disable_state_to_string(temp, false);
			temp << "\"EXPRESSION\":" << "\"" << __alert_expr->to_string() << "\","
			<< "\"PATTERN\":\"Above\",\"LOWER\":" << __lower_level << "," << "\"UPPER\":" << __upper_level << ","\
			<< "\"INITIAL_VALUE\":" << std::boolalpha << __init_state << "}";
		}
		else
		{
			temp << "{\\\"TYPE\\\":" << "\\\"" << __key << "\\\"," ;
			_disable_state_to_string(temp, true);
			temp << "\\\"EXPRESSION\\\":" << "\\\"" << __alert_expr->to_string() << "\\\","
			<< "\\\"PATTERN\\\":\\\"Above\\\",\\\"LOWER\\\":" << __lower_level << "," << "\\\"UPPER\\\":" << __upper_level << ","\
			<< "\\\"INITIAL_VALUE\\\":" << std::boolalpha << __init_state << "}";
		}
		break;
	case INPUT_LEVEL_ALERT_PATTERN_T::BELOW:
		if (escape == false)
		{
			temp << "{\"TYPE\":" << "\"" << __key << "\",";
			_disable_state_to_string(temp, false);
			temp << "\"EXPRESSION\":" << "\"" << __alert_expr->to_string() << "\","
			<< "\"PATTERN\":\"Below\",\"LOWER\":" << __lower_level << "," << "\"UPPER\":" << __upper_level << ","\
			<< "\"INITIAL_VALUE\":" << std::boolalpha << __init_state << "}";
		}
		else
		{
			temp << "{\\\"TYPE\\\":" << "\\\"" << __key << "\\\",";
			_disable_state_to_string(temp, true);
			temp << "\\\"EXPRESSION\\\":" << "\\\"" << __alert_expr->to_string() << "\\\","
			<< "\\\"PATTERN\\\":\\\"Below\\\",\\\"LOWER\\\":" << __lower_level << "," << "\\\"UPPER\\\":" << __upper_level << ","\
			<< "\\\"INITIAL_VALUE\\\":" << std::boolalpha << __init_state << "}";
		}
		break;
	default:
		break;
	}
	return temp.str();
}

void input_level_alert_event::reset() noexcept
{
	__alert_state = __init_state;
}

bool input_level_alert_event::eval() noexcept
{
	bool rst = false;
	if(_disable_state(rst))
	{
		__alert_state = false;
	}
	else
	{
		if(rst)
			reset();

		double value = __alert_expr->value();
		switch(__pattern)
		{
		case INPUT_LEVEL_ALERT_PATTERN_T::ABOVE:
			if(value >= __upper_level)
				__alert_state = true;
			else if(value <= __lower_level)
				__alert_state = false;
			break;
		case INPUT_LEVEL_ALERT_PATTERN_T::BELOW:
			if(value <= __lower_level)
				__alert_state = true;
			else if(value >= __upper_level)
				__alert_state = false;
			break;
		default:
			break;
		}
	}

	return __alert_state;
}

std::string input_level_alert_event::key() const noexcept
{
	return __key;
}







input_limit_alert_event::input_limit_alert_event(const char* alert_expr, const char* disable_str, context& ctx, const clock& clk,  double lower_limit, double upper_limit, bool reversed)
			:event(ctx, clk, disable_str),
			 __lower_limit(lower_limit), __upper_limit(upper_limit), __reversed(reversed)
{
	__alert_expr = std::make_unique<expression>(alert_expr, ctx);
}

input_limit_alert_event::input_limit_alert_event(const cJSON* event_json, context& ctx, const clock& clk): event(ctx, clk, event_json)
{
	if (cJSON_IsObject(event_json))
	{
		cJSON* type = cJSON_GetObjectItemCaseSensitive(event_json, "TYPE");
		cJSON* exp = cJSON_GetObjectItemCaseSensitive(event_json, "EXPRESSION");
		if (cJSON_IsString(type) && cJSON_IsString(exp) &&
			strcmp(__key, type->valuestring) == 0)
		{
			__alert_expr = std::make_unique<expression>(exp->valuestring, ctx);

			cJSON* o = cJSON_GetObjectItemCaseSensitive(event_json, "LOWER");
			if (cJSON_IsNumber(o))
				__lower_limit = o->valuedouble;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__lower_limit = 0;

			o = cJSON_GetObjectItemCaseSensitive(event_json, "UPPER");
			if (cJSON_IsNumber(o))
				__upper_limit = o->valuedouble;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__upper_limit = 0;

			o = cJSON_GetObjectItemCaseSensitive(event_json, "REVERSED");
			if (cJSON_IsTrue(o))
				__reversed = true;
			else if (cJSON_IsFalse(o))
				__reversed = false;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__reversed = false;
		}
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_JSON_OBJECT);
}

input_limit_alert_event::~input_limit_alert_event(){}

std::string input_limit_alert_event::to_string(bool escape) const
{
	std::stringstream temp;
	if (escape == false)
	{
		temp << "{\"TYPE\":" << "\"" << __key << "\",";
		_disable_state_to_string(temp, false);
		temp << "\"EXPRESSION\":" << "\"" << __alert_expr->to_string() << "\","
		<< "\"LOWER\":" << __lower_limit << "," << "\"UPPER\":" << __upper_limit << "," << "\"REVERSED\":" << std::boolalpha << __reversed << "}";
	}
	else
	{
		temp << "{\\\"TYPE\\\":" << "\\\"" << __key << "\\\",";
		_disable_state_to_string(temp, true);
		temp << "\\\"EXPRESSION\\\":" << "\\\"" << __alert_expr->to_string() << "\\\","
		<< "\\\"LOWER\\\":" << __lower_limit << "," << "\\\"UPPER\\\":" << __upper_limit << "," << "\\\"REVERSED\\\":" << std::boolalpha << __reversed << "}";
	}
	return temp.str();
}

void input_limit_alert_event::reset() noexcept
{
}

bool input_limit_alert_event::eval() noexcept
{
	bool alert = false;
	bool rst = false;
	if(_disable_state(rst))
	{
		alert = false;
	}
	else
	{
		if(rst)
			reset();

		double value = __alert_expr->value();
		if(value >= __lower_limit && value <= __upper_limit)
			alert = !__reversed;
		else
			alert = __reversed;
	}
	return alert;
}

std::string input_limit_alert_event::key() const noexcept
{
	return __key;
}






following_error_event::following_error_event(const char* setpoint, const char* feedback, const char* disable_str, context& ctx, const clock& clk,
		uint32_t on_delay, uint32_t off_delay, uint32_t stable_delay,
		double positive_tolerance, double negative_tolerance,
		double stable_positive_tolerance, double stable_negative_tolerance,
		bool init_alert_state, bool delay_time_priority, bool init_stable_state, bool tolerance_in_proportion)
		:event(ctx, clk, disable_str),
		 __positive_tolerance(positive_tolerance), __negative_tolerance(negative_tolerance),
		 __stable_positive_tolerance(stable_positive_tolerance), __stable_negative_tolerance(stable_negative_tolerance),
		 __init_alert_state(init_alert_state), __alert_state(init_alert_state), __delay_time_priority(delay_time_priority), __init_stable_state(init_stable_state), __stable_state(init_stable_state), __last_setpoint_value(0.0), __last_setpoint_value_valid(false),
		 __proportion(tolerance_in_proportion)
{
	if(on_delay > 0)
		__on_delay = std::make_unique<timer_event>(on_delay, ctx, clk);
	if(off_delay > 0)
		__off_delay = std::make_unique<timer_event>(off_delay, ctx, clk);
	if(stable_delay > 0)
		__stable_delay = std::make_unique<timer_event>(stable_delay, ctx, clk);

	__sp_expr = std::make_unique<expression>(setpoint, ctx);
	__pv_expr = std::make_unique<expression>(feedback, ctx);
}

following_error_event::following_error_event(const cJSON* event_json, context& ctx, const clock& clk)
		:event(ctx, clk, event_json), __last_setpoint_value(0.0), __last_setpoint_value_valid(false)
{
	if (cJSON_IsObject(event_json))
	{
		cJSON* type = cJSON_GetObjectItemCaseSensitive(event_json, "TYPE");
		cJSON* setpoint = cJSON_GetObjectItemCaseSensitive(event_json, "SETPOINT");
		cJSON* feedback = cJSON_GetObjectItemCaseSensitive(event_json, "FEEDBACK");
		if (cJSON_IsString(type) && cJSON_IsString(setpoint) && cJSON_IsString(feedback) &&
			strcmp(__key, type->valuestring) == 0 )
		{

			__sp_expr = std::make_unique<expression>(setpoint->valuestring, ctx);
			__pv_expr = std::make_unique<expression>(feedback->valuestring, ctx);

			cJSON* o = cJSON_GetObjectItemCaseSensitive(event_json, "POSITIVE_TOLERANCE");
			if (cJSON_IsNumber(o))
				__positive_tolerance = o->valuedouble;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__positive_tolerance = 0;

			o = cJSON_GetObjectItemCaseSensitive(event_json, "NEGATIVE_TOLERANCE");
			if (cJSON_IsNumber(o))
				__negative_tolerance = o->valuedouble;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__negative_tolerance = 0;

			o = cJSON_GetObjectItemCaseSensitive(event_json, "INITIAL_VALUE");
			if (cJSON_IsTrue(o))
				__init_alert_state = true;
			else if (cJSON_IsFalse(o))
				__init_alert_state = false;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__init_alert_state = false;

			__alert_state = __init_alert_state;

			o = cJSON_GetObjectItemCaseSensitive(event_json, "INITIAL_STATE");
			if (cJSON_IsTrue(o))
				__init_stable_state = true;
			else if (cJSON_IsFalse(o))
				__init_stable_state = false;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__init_stable_state = false;

			__stable_state = __init_stable_state;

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

			o = cJSON_GetObjectItemCaseSensitive(event_json, "STABLE_POSITIVE_TOLERANCE");
			if (cJSON_IsNumber(o))
				__stable_positive_tolerance = o->valuedouble;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__stable_positive_tolerance = 0;

			o = cJSON_GetObjectItemCaseSensitive(event_json, "STABLE_NEGATIVE_TOLERANCE");
			if (cJSON_IsNumber(o))
				__stable_negative_tolerance = o->valuedouble;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__stable_negative_tolerance = 0;

			o = cJSON_GetObjectItemCaseSensitive(event_json, "STABLE_DELAY");
			if(cJSON_IsNumber(o) && o->valueint >= 0)
				__stable_delay = std::make_unique<timer_event>(o->valueint, ctx, clk);
			else if(cJSON_IsObject(o))
				__stable_delay = std::make_unique<timer_event>(o, ctx, clk);
			else if(!o)
				__stable_delay = nullptr;
			else
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);

			o = cJSON_GetObjectItemCaseSensitive(event_json, "DELAY_TIME_PRIORITY");
			if (cJSON_IsTrue(o))
				__delay_time_priority = true;
			else if (cJSON_IsFalse(o))
				__delay_time_priority = false;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__delay_time_priority = false;

			o = cJSON_GetObjectItemCaseSensitive(event_json, "IN_PROPORTION");
			if (cJSON_IsTrue(o))
				__proportion = true;
			else if (cJSON_IsFalse(o))
				__proportion = false;
			else if(o)
				throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
			else
				__proportion = false;
		}
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_JSON_OBJECT);
}

following_error_event::~following_error_event(){}

std::string following_error_event::to_string(bool escape) const
{
	std::stringstream temp;
	if (escape == false)
	{
		temp << "{\"TYPE\":" << "\"" << __key << "\",";
		_disable_state_to_string(temp, false);
		temp << "\"SETPOINT\":" << "\"" << __sp_expr->to_string() << "\"," << "\"FEEDBACK\":" << "\"" << __pv_expr->to_string() << "\","\
		<< "\"ON_DELAY\":" << (__on_delay == 0 ? "0" : __on_delay->to_string()) << "," << "\"OFF_DELAY\":" << (__off_delay == 0 ? "0" : __off_delay->to_string()) << ","<< "\"STABLE_DELAY\":" << (__stable_delay == 0 ? "0" : __stable_delay->to_string()) << ","\
		<< "\"POSITIVE_TOLERANCE\":" << __positive_tolerance << "," << "\"NEGATIVE_TOLERANCE\":" << __negative_tolerance << ","\
		<< "\"STABLE_POSITIVE_TOLERANCE\":" << __stable_positive_tolerance << "," << "\"STABLE_NEGATIVE_TOLERANCE\":" << __stable_negative_tolerance << ","\
		<< "\"DELAY_TIME_PRIORITY\":" << std::boolalpha << __delay_time_priority << ","\
		<< "\"INITIAL_STATE\":" << std::boolalpha << __init_stable_state << ","\
		<< "\"IN_PROPORTION\":" << std::boolalpha << __proportion << ","\
		<< "\"INITIAL_VALUE\":" << std::boolalpha << __init_alert_state << "}";
	}
	else
	{
		temp << "{\\\"TYPE\\\":" << "\\\"" << __key << "\\\",";
		_disable_state_to_string(temp, true);
		temp << "\\\"SETPOINT\\\":" << "\\\"" << __sp_expr->to_string() << "\\\"," << "\\\"FEEDBACK\\\":" << "\\\"" << __pv_expr->to_string() << "\\\","\
		<< "\\\"ON_DELAY\\\":" << (__on_delay == 0 ? "0" : __on_delay->to_string(escape)) << "," << "\\\"OFF_DELAY\\\":" << (__off_delay == 0 ? "0" : __off_delay->to_string(escape)) << ","<< "\\\"STABLE_DELAY\\\":" << (__stable_delay == 0 ? "0" : __stable_delay->to_string(escape)) << ","\
		<< "\\\"POSITIVE_TOLERANCE\\\":" << __positive_tolerance << "," << "\\\"NEGATIVE_TOLERANCE\\\":" << __negative_tolerance << ","\
		<< "\\\"STABLE_POSITIVE_TOLERANCE\\\":" << __stable_positive_tolerance << "," << "\\\"STABLE_NEGATIVE_TOLERANCE\\\":" << __stable_negative_tolerance << ","\
		<< "\\\"DELAY_TIME_PRIORITY\\\":" << std::boolalpha << __delay_time_priority << ","\
		<< "\\\"INITIAL_STATE\\\":" << std::boolalpha << __init_stable_state << ","\
		<< "\\\"IN_PROPORTION\\\":" << std::boolalpha << __proportion << ","\
		<< "\\\"INITIAL_VALUE\\\":" << std::boolalpha << __init_alert_state << "}";
	}
	return temp.str();
}

void following_error_event::reset() noexcept
{
	timer_event::RESET(__on_delay);
	timer_event::RESET(__off_delay);
	timer_event::RESET(__stable_delay);
	__alert_state = __init_alert_state;
	__stable_state = __init_stable_state;
	__last_setpoint_value_valid = false;
}

bool following_error_event::eval() noexcept
{
	bool rst = false;
	if(_disable_state(rst))
	{
		__alert_state = false;
	}
	else
	{
		if(rst)
			reset();

		double sp = __sp_expr->value();
		double value = __pv_expr->value() - sp;

		if(__last_setpoint_value_valid == false)
		{
			__last_setpoint_value = sp;
			__last_setpoint_value_valid = true;
		}
		else if(sp != __last_setpoint_value)
		{
			__stable_state = false;
			timer_event::RESET(__stable_delay);
			__last_setpoint_value = sp;
		}

		if(__stable_state == false)
		{
			bool stable = timer_event::EVAL(__stable_delay);
			if(__delay_time_priority)
			{
				if(stable)
					__stable_state = true;
			}
			else
			{
				if(value <= (__proportion? sp*__stable_positive_tolerance : __stable_positive_tolerance) && value >= (__proportion? sp*__stable_negative_tolerance : __stable_negative_tolerance))
					__stable_state = true;
				else if(stable)
				{
					__stable_state = true;
				}
			}
			if(__stable_state == true)
			{
				timer_event::RESET(__on_delay);
				timer_event::RESET(__off_delay);
			}
		}

		if(__stable_state == true)
		{
			if(value <= (__proportion? sp*__positive_tolerance : __positive_tolerance) && value >= (__proportion? sp*__negative_tolerance : __negative_tolerance))
			{
				if( timer_event::EVAL(__off_delay) == true)
					__alert_state = false;
				timer_event::RESET(__on_delay);
			}
			else
			{
				if( timer_event::EVAL(__on_delay) == true)
					__alert_state = true;
				timer_event::RESET(__off_delay);
			}
		}
	}
	return __alert_state;
}

std::string following_error_event::key() const noexcept
{
	return __key;
}

}
