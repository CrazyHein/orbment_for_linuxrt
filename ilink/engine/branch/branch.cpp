/*
 * branch.cpp
 *
 *  Created on: 2026年3月12日
 *      Author: r2h
 */
#include "branch.hpp"

namespace orb_ilink
{
branch::branch(const cJSON* branch_json, const event_storage &global_events, event_storage &local_events, context& ctx, const clock &clk, uint32_t &inline_event_idx)
{
	if(cJSON_IsObject(branch_json))
	{
		cJSON* o = cJSON_GetObjectItemCaseSensitive(branch_json, "TARGET");
		if(cJSON_IsNumber(o) && o->valueint >= 0)
			__target = o->valueint;
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_BRANCH_INVALID_OBJECT_ATTR);

		o = cJSON_GetObjectItemCaseSensitive(branch_json, "TRIGGER");
		__trigger_ptr = std::make_unique<trigger>(o, global_events, local_events, ctx, clk, inline_event_idx);

		o = cJSON_GetObjectItemCaseSensitive(branch_json, "POST_SHADERS");
		if(cJSON_IsArray(o))
		{
			cJSON* s = nullptr;
			__post_shaders.reserve(cJSON_GetArraySize(o));
			cJSON_ArrayForEach(s, o)
			{
				__post_shaders.push_back(std::make_unique<shader>(s, ctx));
			}
		}
		else if(o)
			throw orbment_ex(error_classification_t::orbment, ILINK_BRANCH_INVALID_OBJECT_ATTR);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_BRANCH_INVALID_JSON_OBJECT);
}
branch::~branch(){};


std::string branch::to_string(uint32_t tabs) const
{
	std::string tabstr = std::string(tabs, '\t');

	std::stringstream temp;
	temp << tabstr << "{\n";
	temp << tabstr << "\t\"TARGET\":" << __target << ",\n";
	temp << tabstr << "\t\"TRIGGER\":\n";
	temp << __trigger_ptr->to_string(tabs + 1);

	if (__post_shaders.size() > 0)
	{
		temp << ",\n";
		temp << tabstr << "\t\"POST_SHADERS\":\n";
		temp << tabstr << "\t[\n";
		for (auto iter = __post_shaders.cbegin(); iter != __post_shaders.cend(); ++iter)
		{
			temp << tabstr << "\t\t" << (*iter)->to_string();
			if (iter == __post_shaders.cend() - 1)
				temp << "\n";
			else
				temp << ",\n";
		}
		temp << tabstr << "\t]";
	}
	temp << "\n" << tabstr << "}";
	return temp.str();
}

bool branch::eval(bool update_post, uint32_t& target) noexcept
{
	bool res = __trigger_ptr->eval();
	if(res == true)
	{
		target = __target;
		if(update_post == true)
			update_post_shaders();
	}
	return res;
}

void branch::update_post_shaders() noexcept
{
	for(auto iter = __post_shaders.begin(); iter != __post_shaders.end(); ++iter)
		(*iter)->update();
}

}
