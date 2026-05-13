/*
 * debugging.cpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */
#include <cstring>
#include "debugging.hpp"

namespace orb_ilink
{
constant_event::constant_event(bool alert, const clock &clk): event(clk), __alert(alert)
{

}

constant_event::constant_event(const cJSON *event_json, const clock &clk): event(clk)
{
	if (cJSON_IsObject(event_json))
	{
		cJSON* type = cJSON_GetObjectItemCaseSensitive(event_json, "TYPE");
		cJSON* eval = cJSON_GetObjectItemCaseSensitive(event_json, "EVAL");
		if (cJSON_IsString(type) && cJSON_IsBool(eval) && strcmp(__key, type->valuestring) == 0)
		{
			__alert = cJSON_IsTrue(eval);
		}
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_JSON_OBJECT);
}

constant_event::~constant_event(){}

std::string constant_event::to_string(bool escape) const
{
	std::stringstream temp;
	if (escape)
		temp << "{\\\"TYPE\\\":" << "\\\"" << __key << "\\\"," << "\\\"EVAL\\\":" << std::boolalpha << __alert << "}";
	else
		temp << "{\"TYPE\":" << "\"" << __key << "\"," << "\"EVAL\":" << std::boolalpha << __alert << "}";
	return temp.str();
}

void constant_event::reset() noexcept
{
}

bool constant_event::eval() noexcept
{
	return __alert;
}

std::string constant_event::key() const noexcept
{
	return __key;
}

}
