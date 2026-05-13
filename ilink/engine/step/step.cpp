/*
 * step.cpp
 *
 *  Created on: 2026年3月13日
 *      Author: r2h
 */
#include "step.hpp"

namespace orb_ilink
{
step::step(const cJSON* step_json, const event_storage &global_events, context& ctx, const clock &clk, uint32_t num_of_step_slots, uint32_t &inline_event_idx)
{
	uint32_t localEvtIdx = 0;
	if (cJSON_IsObject(step_json))
	{
		cJSON* o = cJSON_GetObjectItemCaseSensitive(step_json, "ID");
		if (cJSON_IsNumber(o) && o->valueint >= 0)
			__idx = o->valueint;
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_STEP_INVALID_OBJECT_ATTR);

		if(__idx >= num_of_step_slots)
			throw orbment_ex(error_classification_t::orbment, ILINK_STEP_IDX_OUT_OF_RANGE);

		o = cJSON_GetObjectItemCaseSensitive(step_json, "ALIAS");
		if (cJSON_IsNumber(o) && o->valueint >= 0)
			__alias = o->valueint;
		else if(o)
			throw orbment_ex(error_classification_t::orbment, ILINK_STEP_INVALID_OBJECT_ATTR);

		o = cJSON_GetObjectItemCaseSensitive(step_json, "EVENTS");
		if (cJSON_IsArray(o))
		{
			cJSON* s = nullptr;
			cJSON_ArrayForEach(s, o)
			{
				cJSON* indexObject = cJSON_GetObjectItemCaseSensitive(s, "ID");
				if (cJSON_IsNumber(indexObject) && indexObject->valueint >= 0)
					localEvtIdx = indexObject->valueint;
				else
					throw orbment_ex(error_classification_t::orbment, ILINK_STEP_INVALID_OBJECT_ATTR);

				auto iter = __local_events.find(localEvtIdx);
				if(iter != __local_events.end())
					throw orbment_ex(error_classification_t::orbment, ILINK_STEP_DUPLICATED_EVT_IDX);

				__local_events[localEvtIdx] = event::MAKE_EVT(ctx, clk, cJSON_GetObjectItemCaseSensitive(s, "EVENT"));
			}
		}
		else if(o)
			throw orbment_ex(error_classification_t::orbment, ILINK_STEP_INVALID_OBJECT_ATTR);

		o = cJSON_GetObjectItemCaseSensitive(step_json, "SHADERS");
		if (cJSON_IsArray(o))
		{
			cJSON* s = nullptr;
			__shaders.reserve(cJSON_GetArraySize(o));
			cJSON_ArrayForEach(s, o)
			{
				__shaders.push_back(std::make_unique<shader>(s, ctx));
			}
		}
		else if (o)
			throw orbment_ex(error_classification_t::orbment, ILINK_STEP_INVALID_OBJECT_ATTR);

		o = cJSON_GetObjectItemCaseSensitive(step_json, "END_POINTS");
		if (cJSON_IsArray(o))
		{
			cJSON* s = nullptr;
			__branches.reserve(cJSON_GetArraySize(o));
			cJSON_ArrayForEach(s, o)
			{
				auto branch_ptr = std::make_unique<branch>(s, global_events, __local_events, ctx, clk, inline_event_idx);
				if(branch_ptr->target() >= num_of_step_slots)
					throw orbment_ex(error_classification_t::orbment, ILINK_STEP_TARET_IDX_OUT_OF_RANGE);
				__branches.push_back(std::move(branch_ptr));
			}
		}
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_STEP_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_STEP_INVALID_JSON_OBJECT);
}

step::~step(){}

std::string step::to_string(uint32_t tabs) const
{
	std::string tabstr = std::string(tabs, '\t');

	std::stringstream temp;
	temp << tabstr << "{\n";
	temp << tabstr << "\t\"ID\":" << __idx;
	if(__alias)
		temp << ",\n" <<tabstr << "\t\"ALIAS\":" << *__alias;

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

	if (__shaders.size() > 0)
	{
		temp << ",\n";
		temp << tabstr << "\t\"SHADERS\":\n";
		temp << tabstr << "\t[\n";
		for (auto iter = __shaders.cbegin(); iter != __shaders.cend(); ++iter)
		{
			temp << tabstr << "\t\t" << (*iter)->to_string();
			if (iter == __shaders.cend() - 1)
				temp << "\n";
			else
				temp << ",\n";
		}
		temp << tabstr << "\t]";
	}

	if (__branches.size() > 0)
	{
		temp << ",\n";
		temp << tabstr << "\t\"END_POINTS\":\n";
		temp << tabstr << "\t[\n";
		for (auto iter = __branches.cbegin(); iter != __branches.cend(); ++iter)
		{
			temp << (*iter)->to_string(tabs + 2);
			if (iter == __branches.cend() - 1)
				temp << "\n";
			else
				temp << ",\n";
		}
		temp << tabstr << "\t]";
	}

	temp << "\n" << tabstr << "}";
	return temp.str();
}
void step::render() noexcept
{
	for (auto iter = __shaders.begin(); iter != __shaders.end(); ++iter)
		(*iter)->update();
}

bool step::next(bool update_post, uint32_t& next_step) noexcept
{
	bool res = false;
	for (auto iter = __branches.begin(); iter != __branches.end(); ++iter)
	{
		res = (*iter)->eval(update_post, next_step);
		if (res == true)
			break;
	}
	return res;
}

bool step::check_event_reference(const std::shared_ptr<event> &evt)  const noexcept
{
	bool res = false;
	for (auto branch = __branches.cbegin(); branch != __branches.cend(); ++branch)
	{
		res = (*branch)->check_event_reference(evt);
		if (res == true)
			break;
	}
	return res;
}

void step::reset_all_events() noexcept
{
	for (auto iter = __local_events.begin(); iter != __local_events.end(); ++iter)
		iter->second->reset();
}

uint32_t step::STEP_INDEX(const cJSON* step_json)
{
	if (cJSON_IsObject(step_json))
	{
		cJSON* o = cJSON_GetObjectItemCaseSensitive(step_json, "ID");

		if (cJSON_IsNumber(o) && o->valueint >= 0)
			return o->valueint;
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_STEP_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_STEP_INVALID_JSON_OBJECT);
}





}
