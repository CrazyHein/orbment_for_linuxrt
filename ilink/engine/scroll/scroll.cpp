/*
 * scroll.cpp
 *
 *  Created on: 2026年3月13日
 *      Author: r2h
 */
#include "scroll.hpp"

namespace orb_ilink
{
scroll::scroll(const cJSON* scroll_json, const event_storage &global_events, context& ctx, const clock &clk, uint32_t &inline_event_idx)
{
	uint32_t localEvtIdx = 0;
	if (cJSON_IsObject(scroll_json))
	{
		cJSON* o = cJSON_GetObjectItemCaseSensitive(scroll_json, "ID");

		if (cJSON_IsNumber(o) && o->valueint >= 0)
			__idx = o->valueint;
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_SCROLL_INVALID_OBJECT_ATTR);

		o = cJSON_GetObjectItemCaseSensitive(scroll_json, "EVENTS");
		if (cJSON_IsArray(o))
		{
			cJSON* s = nullptr;
			cJSON_ArrayForEach(s, o)
			{
				cJSON* evtIdx = cJSON_GetObjectItemCaseSensitive(s, "ID");
				if (cJSON_IsNumber(evtIdx) && evtIdx->valueint >= 0)
					localEvtIdx = evtIdx->valueint;
				else
					throw orbment_ex(error_classification_t::orbment, ILINK_SCROLL_INVALID_OBJECT_ATTR);

				auto iter = __local_events.find(localEvtIdx);
				if (iter != __local_events.end())
					throw orbment_ex(error_classification_t::orbment, ILINK_SCROLL_DUPLICATED_EVT_IDX);

				__local_events[localEvtIdx] = event::MAKE_EVT(ctx, clk, cJSON_GetObjectItemCaseSensitive(s, "EVENT"));
			}
		}
		else if(0)
			throw orbment_ex(error_classification_t::orbment, ILINK_SCROLL_INVALID_OBJECT_ATTR);

		o = cJSON_GetObjectItemCaseSensitive(scroll_json, "TRIGGER");
		__trigger_ptr = std::make_unique<trigger>(o, global_events, __local_events, ctx, clk, inline_event_idx);

		o = cJSON_GetObjectItemCaseSensitive(scroll_json, "ON_SHADERS");
		if (cJSON_IsArray(o))
		{
			__on_shaders.reserve(cJSON_GetArraySize(o));
			cJSON* s = nullptr;
			cJSON_ArrayForEach(s, o)
			{
				__on_shaders.push_back(std::make_unique<shader>(s, ctx));
			}
		}
		else if(o)
			throw orbment_ex(error_classification_t::orbment, ILINK_SCROLL_INVALID_OBJECT_ATTR);

		o = cJSON_GetObjectItemCaseSensitive(scroll_json, "OFF_SHADERS");
		if (cJSON_IsArray(o))
		{
			__off_shaders.reserve(cJSON_GetArraySize(o));
			cJSON* s = nullptr;
			cJSON_ArrayForEach(s, o)
			{
				__off_shaders.push_back(std::make_unique<shader>(s, ctx));
			}
		}
		else if(o)
			throw orbment_ex(error_classification_t::orbment, ILINK_SCROLL_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_SCROLL_INVALID_JSON_OBJECT);
}

scroll::~scroll(){}

void scroll::reset_all_events() noexcept
{
	for (auto iter = __local_events.begin(); iter != __local_events.end(); ++iter)
		iter->second->reset();
}

std::string scroll::to_string(uint32_t tabs) const
{
	std::string tabstr = std::string(tabs, '\t');

	std::stringstream temp;
	temp << tabstr << "{\n";
	temp << tabstr << "\t\"ID\":" << __idx;

	uint32_t index = __local_events.size();

	if (__local_events.size() > 0)
	{
		temp << ",\n";
		temp << tabstr << "\t\"EVENTS\":\n";
		temp << tabstr << "\t[\n";
		for (auto iter = __local_events.cbegin(); iter != __local_events.cend(); ++iter)
		{
			temp << tabstr << "\t\t" << "{\"ID\":" << iter->first << "," << iter->second->to_string() << "}";
			index--;
			if (index == 0)
				temp << "\n";
			else
				temp << ",\n";
		}
		temp << tabstr << "\t]";
	}

	if (__on_shaders.size() > 0)
	{
		temp << ",\n";
		temp << tabstr << "\t\"ON_SHADERS\":\n";
		temp << tabstr << "\t[\n";
		for (auto iter = __on_shaders.cbegin(); iter != __on_shaders.cend(); ++iter)
		{
			temp << tabstr << "\t\t" << (*iter)->to_string();
			if (iter == __on_shaders.cend() - 1)
				temp << "\n";
			else
				temp << ",\n";
		}
		temp << tabstr << "\t]";
	}

	if (__off_shaders.size() > 0)
	{
		temp << ",\n";
		temp << tabstr << "\t\"OFF_SHADERS\":\n";
		temp << tabstr << "\t[\n";
		for (auto iter = __off_shaders.cbegin(); iter != __off_shaders.cend(); ++iter)
		{
			temp << tabstr << "\t\t" << (*iter)->to_string();
			if (iter == __off_shaders.cend() - 1)
				temp << "\n";
			else
				temp << ",\n";
		}
		temp << tabstr << "\t]";
	}
	temp << ",\n";
	temp << tabstr << "\t\"TRIGGER\":\n";
	temp << __trigger_ptr->to_string(tabs + 1);

	temp << "\n" << tabstr << "}";
	return temp.str();
}
void scroll::render() noexcept
{
	bool res = __trigger_ptr->eval();
	if (res)
	{
		for (auto iter = __on_shaders.begin(); iter != __on_shaders.end(); ++iter)
			(*iter)->update();
	}
	else
	{
		for (auto iter = __off_shaders.begin(); iter != __off_shaders.end(); ++iter)
			(*iter)->update();
	}
}

uint32_t scroll::SCROLL_INDEX(const cJSON * scroll_json)
{
	if (cJSON_IsObject(scroll_json))
	{
		cJSON* o = cJSON_GetObjectItemCaseSensitive(scroll_json, "ID");

		if (cJSON_IsNumber(o) && o->valueint >= 0)
			return o->valueint;
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_SCROLL_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_SCROLL_INVALID_JSON_OBJECT);
}


}
