/*
 * engine.cpp
 *
 *  Created on: 2026年2月14日
 *      Author: r2h
 */
#include <iomanip>
#include <spdlog/fmt/fmt.h>
#include <tools/tools.hpp>
#include "engine.hpp"

namespace orb_ilink
{
engine::engine(void* controller, trace tracer,
		void* manager, search_object searcher, get_intlk_states getter, uint32_t step_capacity, uint32_t throughput):
		__step_capacity{step_capacity}, __throughput{throughput}, __ctx{controller, tracer, manager, searcher, getter}, __clk{0}, __steps{step_capacity}
{
	pthread_mutexattr_t  attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

	auto ret = pthread_mutex_init(&__sync_access_lock, &attr);
	pthread_mutexattr_destroy(&attr);
	if(ret != 0)
		throw posix_api_ex(ret, "Fail to initialize sync_access_lock for rt_rcp engine.");
}

engine::~engine()
{
	pthread_mutex_destroy(&__sync_access_lock);
}

void engine::rcp_initialize_state(const cJSON* initial_value_of_user_variables)
{
	__lock(0);
	try
	{
		__ctx.reset_env_vars();
		__clk.set_initial_ticks(0);

		for(auto iter = __global_events.begin(); iter != __global_events.end(); ++iter)
			iter->second->reset();
		for(auto iter = __scrolls.begin(); iter != __scrolls.end(); ++iter)
			iter->second->reset_all_events();
		__exception_response.reset_all_events();
		for(auto iter = __steps.begin(); iter != __steps.end(); ++iter)
		{
			if(*iter != nullptr)
				(*iter)->reset_all_events();
		}

		cJSON* o = cJSON_GetObjectItemCaseSensitive(initial_value_of_user_variables, "USER_VARIABLES");
		__ctx.set_user_vars(o);
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_add_global_events(uint32_t idx, const cJSON* event_json)
{
	auto temp = fmt::format("Global Event with ID = {} already exists.", idx);
	__lock(0);
	try
	{
		auto iter = __global_events.find(idx);
		if (iter != __global_events.end())
			throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_GEVT_IDX_DUPLICATED, temp);

		__global_events[idx] = event::MAKE_EVT(__ctx, __clk, event_json);

		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_add_global_events(const cJSON* event_or_event_array_json)
{
	__lock(0);
	try
	{
		if (cJSON_IsArray(event_or_event_array_json))
			__rcp_add_global_events_json_array(event_or_event_array_json);
		else if (cJSON_IsObject(event_or_event_array_json))
			__rcp_add_global_events_json_object(event_or_event_array_json);
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_INVALID_JSON_OBJECT);
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_remove_global_events(uint32_t idx)
{
	auto temp = fmt::format("Global Event with ID = {}.", idx);
	__lock(0);
	try
	{
		auto iter = __global_events.find(idx);
		if (iter != __global_events.end())
		{
			if(iter->second->reference_count() != 0)
				throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_GEVT_REF_BY_RCP, temp);
		}
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_GEVT_IDX_NOT_FOUND, temp);
		__global_events.erase(idx);
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_remove_global_events(uint32_t start_idx, uint32_t end_idx)
{
	if (start_idx > end_idx)
		rcp_clear_global_events();
	__lock(0);
	try
	{
		for (uint32_t idx = start_idx; idx <= end_idx; ++idx)
		{
			auto iter = __global_events.find(idx);
			if (iter != __global_events.end() && iter->second->reference_count() != 0)
			{
				auto temp = fmt::format("Global Event with ID = {}.", iter->first);
				throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_GEVT_REF_BY_RCP, temp);
			}
		}
		for (uint32_t idx = start_idx; idx <= end_idx; ++idx)
		{
			auto iter = __global_events.find(idx);
			if (iter != __global_events.end())
				__global_events.erase(idx);
		}
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_clear_global_events()
{
	__lock(0);
	try
	{
		for(auto& evt : __global_events)
		{
			if(evt.second->reference_count() != 0)
			{
				auto temp = fmt::format("Global Event with ID = {}.", evt.first);
				throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_GEVT_REF_BY_RCP, temp);
			}
		}
		__global_events.clear();

		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

std::string engine::rcp_global_events_echo(uint32_t idx) const
{
	std::stringstream temp;
	__lock(0);
	try
	{
		auto iter = __global_events.find(idx);
		if (iter != __global_events.end())
			temp << "{\"ID\":" << iter->first << "," << iter->second->to_string() << "}";
		else
		{
			auto temp = fmt::format("Global Event with ID = {} does not exist.", idx);
			throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_GEVT_IDX_NOT_FOUND, temp);
		}
		__unlock();
		return temp.str();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

std::string engine::rcp_global_events_echo(uint32_t start_idx, uint32_t end_idx) const
{
	if (start_idx > end_idx)
		return rcp_global_events_echo();

	std::stringstream temp;
	uint32_t counter = 0;

	__lock(0);
	try
	{
		temp << "[";
		for (uint32_t i = start_idx; i <= end_idx; ++i)
		{
			auto iter = __global_events.find(i);
			if (iter != __global_events.end())
			{
				if (counter == 0)
					temp << "\n";
				else
					temp << ",\n";
				temp << "\t" << "{\"ID\":" << iter->first << "," << iter->second->to_string() << "}";
				counter++;
			}
		}
		temp << "\n]";
		__unlock();
		return temp.str();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

std::string engine::rcp_global_events_echo() const
{
	uint32_t index = __global_events.size();
	std::stringstream temp;
	__lock(0);
	try
	{
		temp << "[\n";
		for (auto iter = __global_events.begin(); iter != __global_events.end(); ++iter)
		{
			temp << "\t" << "{\"ID\":" << iter->first << "," << iter->second->to_string() << "}";
			index--;
			if (index == 0)
				temp << "\n";
			else
				temp << ",\n";
		}
		temp << "]";
		__unlock();
		return temp.str();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_set_steps(const cJSON* step_or_step_array_json)
{
	__lock(0);
	try
	{
		if (cJSON_IsArray(step_or_step_array_json))
			__rcp_set_steps_json_array(step_or_step_array_json);
		else if (cJSON_IsObject(step_or_step_array_json))
			__rcp_set_steps_json_object(step_or_step_array_json);
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_INVALID_JSON_OBJECT);
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_reset_step_slots(uint32_t idx)
{
	if(idx >= __step_capacity)
	{
		auto temp = fmt::format("Step ID = {} is not in the range: [0, {}].", idx, __step_capacity - 1);
		throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_STEP_IDX_OUT_OF_RANGE, temp);
	}
	__lock(0);
	try
	{
		__steps[idx] = nullptr;
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_reset_step_slots(uint32_t start_idx, uint32_t end_idx)
{
	if (start_idx > end_idx)
		rcp_reset_step_slots();
	__lock(0);
	try
	{
		auto pos = start_idx;
		while(pos <= end_idx && pos < __step_capacity)
		{
			__steps[pos] = nullptr;
			pos++;
		}
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}
void engine::rcp_reset_step_slots()
{
	__lock(0);
	try
	{
		for (auto iter = __steps.begin(); iter != __steps.end(); ++iter)
			(*iter) = nullptr;
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

std::string  engine::rcp_step_slots_echo(uint32_t idx) const
{
	std::string ret;
	if(idx >= __step_capacity)
	{
		auto temp = fmt::format("Step ID = {} is not in the range: [0, {}].", idx, __step_capacity - 1);
		throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_STEP_IDX_OUT_OF_RANGE, temp);
	}
	__lock(0);
	try
	{
		if(__steps[idx] == nullptr)
		{
			auto temp = fmt::format("The slot for Step ID = {} is empty.", idx);
			throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_STEP_SLOT_IS_EMPTY, temp);
		}
		ret = __steps[idx]->to_string();
		__unlock();
		return ret;
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

std::string engine::rcp_step_slots_echo(uint32_t start_idx, uint32_t end_idx) const
{
	if (start_idx > end_idx)
		return rcp_step_slots_echo();

	std::stringstream temp;
	__lock(0);
	try
	{
		uint32_t index = 0;
		uint32_t pos = start_idx;

		temp << "[";
		while(pos <= end_idx && pos < __step_capacity)
		{
			if (__steps[pos] != nullptr)
			{
				if (index == 0)
					temp << "\n";
				else
					temp << ",\n";
				temp << __steps[pos]->to_string(1);
				index++;
			}
			pos++;
		}
		temp << "\n]";
		__unlock();
		return temp.str();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

std::string engine::rcp_step_slots_echo() const
{
	std::stringstream temp;

	__lock(0);
	try
	{
		uint32_t index = 0;
		temp << "[";
		for (auto iter = __steps.begin(); iter != __steps.end(); ++iter)
		{
			if ((*iter) != nullptr)
			{
				if (index == 0)
					temp << "\n";
				else
					temp << ",\n";
				temp << (*iter)->to_string(1);
				index++;
			}
		}
		temp << "\n]";
		__unlock();
		return temp.str();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_add_scrolls(const cJSON* scroll_or_scroll_array_json)
{
	__lock(0);
	try
	{
		if (cJSON_IsArray(scroll_or_scroll_array_json))
			__rcp_add_scrolls_json_array(scroll_or_scroll_array_json);
		else if (cJSON_IsObject(scroll_or_scroll_array_json))
			__rcp_add_scrolls_json_object(scroll_or_scroll_array_json);
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_INVALID_JSON_OBJECT);
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_remove_scrolls(uint32_t idx)
{

	__lock(0);
	try
	{
		auto iter = __scrolls.find(idx);
		if (iter == __scrolls.end())
		{
			auto temp = fmt::format("Scroll with ID = {} does not exist.", idx);
			throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_SCROLL_IDX_NOT_FOUND, temp);
		}
		__scrolls.erase(idx);
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}
void engine::rcp_remove_scrolls(uint32_t start_idx, uint32_t end_idx)
{
	if(start_idx > end_idx)
		rcp_clear_scrolls();
	__lock(0);
	try
	{
		for(uint32_t i = start_idx; i <= end_idx; ++i)
		{
			if(__scrolls.find(i) != __scrolls.end())
				__scrolls.erase(i);
		}
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}
void engine::rcp_clear_scrolls()
{
	__lock(0);
	try
	{
		__scrolls.clear();
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

std::string engine::rcp_scrolls_echo(uint32_t idx) const
{
	std::string ret;
	__lock(0);
	try
	{
		auto iter = __scrolls.find(idx);
		if (iter == __scrolls.end())
		{
			auto temp = fmt::format("Scroll with ID = {} does not exist.", idx);
			throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_SCROLL_IDX_NOT_FOUND, temp);
		}
		ret = iter->second->to_string();
		__unlock();
		return ret;
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

std::string engine::rcp_scrolls_echo(uint32_t start_idx, uint32_t end_idx) const
{
	std::stringstream temp;
	if (start_idx > end_idx)
		return rcp_scrolls_echo();

	__lock(0);
	try
	{
		temp << "[";
		uint32_t counter = 0;
		for (uint32_t i = start_idx; i <= end_idx; ++i)
		{
			auto iter = __scrolls.find(i);
			if (iter != __scrolls.end())
			{
				if (counter == 0)
					temp << "\n";
				else
					temp << ",\n";
				temp << iter->second->to_string(1);
				counter++;
			}
		}
		temp << "\n]";
		__unlock();
		return temp.str();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

std::string engine::rcp_scrolls_echo() const
{
	std::stringstream temp;
	__lock(0);
	try
	{

		uint32_t index = __scrolls.size();
		temp << "[\n";
		for (auto iter = __scrolls.begin(); iter != __scrolls.end(); ++iter)
		{
			temp << iter->second->to_string(1);
			index--;
			if (index == 0)
				temp << "\n";
			else
				temp << ",\n";
		}
		temp << "]";
		__unlock();
		return temp.str();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_set_exception_response(const cJSON* exception_json)
{
	__lock(0);
	try
	{
		__exception_response.set_response(exception_json, __global_events, __ctx, __clk, __step_capacity, __inline_event_index);
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

void engine::rcp_reset_exception_response()
{
	__lock(0);
	try
	{
		__exception_response.reset();
		__unlock();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

std::string engine::rcp_exception_response_echo() const
{
	std::string temp;
	__lock(0);
	try
	{
		temp = __exception_response.to_string();
		__unlock();
		return temp;
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}

std::string engine::rcp_user_variables_echo(uint32_t idx) const
{
	if(idx >= __ctx.user_variables_capacity)
	{
		auto temp = fmt::format("UVAR ID = {} is not in the range: [0, {}].", idx, __ctx.user_variables_capacity - 1);
		throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_UVAR_IDX_OUT_OF_RANGE, temp);
	}
	std::stringstream temp;
	__lock(0);
	try
	{
		temp << "{\n\t\"&USER" << idx << "\": " << std::fixed << __ctx.user_variables[idx] << "\n}";
		__unlock();
		return temp.str();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}

}
std::string engine::rcp_user_variables_echo(uint32_t start_idx, uint32_t end_idx) const
{
	std::stringstream temp;
	__lock(0);
	try
	{
		uint32_t pos = start_idx;
		temp << "{\n";
		while(pos <= end_idx && pos < __ctx.user_variables_capacity)
		{
			temp << "\t\"&USER" << pos << "\": " << std::fixed << __ctx.user_variables[pos] << ",\n";
			pos++;
		}
		temp.seekp(-2, std::ios_base::end);
		temp << "\n}";
		__unlock();
		return temp.str();
	}
	catch(...)
	{
		__tryunlock();
		throw;
	}
}


void engine::__rcp_add_global_events_json_object(const cJSON* event_json)
{
	uint32_t idx = 0;
	cJSON* o = cJSON_GetObjectItemCaseSensitive(event_json, "ID");
	if (cJSON_IsNumber(o) && o->valueint >= 0)
		idx = o->valueint;
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);

	rcp_add_global_events(idx, cJSON_GetObjectItemCaseSensitive(o, "EVENT"));
}

void engine::__rcp_add_global_events_json_array(const cJSON* events_json)
{
	cJSON *s = 0;
	uint32_t idx = 0;
	cJSON_ArrayForEach(s, events_json)
	{
		cJSON* i = cJSON_GetObjectItemCaseSensitive(s, "ID");
		if (cJSON_IsNumber(i) && i->valueint >= 0)
			idx = i->valueint;
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_EVENT_INVALID_OBJECT_ATTR);

		rcp_add_global_events(idx, cJSON_GetObjectItemCaseSensitive(s, "EVENT"));
	}
}

void engine::__rcp_set_steps_json_object(const cJSON* step_json)
{
	auto s = std::make_unique<step>(step_json, __global_events, __ctx, __clk, __step_capacity, __inline_event_index);
	uint32_t idx = s->index();
	if(__steps[idx] != nullptr)
		__steps[idx] = nullptr;
	__steps[idx] = std::move(s);
}

void engine::__rcp_set_steps_json_array(const cJSON* steps_json)
{
	cJSON *s = 0;
	cJSON_ArrayForEach(s, steps_json)
	{
		__rcp_set_steps_json_object(s);
	}
}

void engine::__rcp_add_scrolls_json_object(const cJSON* scroll_json)
{
	uint32_t idx = 0;
	cJSON* indexObject = cJSON_GetObjectItemCaseSensitive(scroll_json, "ID");
	if (cJSON_IsNumber(indexObject) && indexObject->valueint >= 0)
		idx = indexObject->valueint;
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_SCROLL_INVALID_OBJECT_ATTR);

	auto iter = __scrolls.find(idx);
	if (iter != __scrolls.end())
		throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_SCROLL_IDX_DUPLICATED);

	__scrolls[idx] = std::make_unique<scroll>(scroll_json, __global_events, __ctx, __clk, __inline_event_index);
}

void engine::__rcp_add_scrolls_json_array(const cJSON* scrolls_json)
{
	cJSON *s = 0;
	cJSON_ArrayForEach(s, scrolls_json)
	{
		__rcp_add_scrolls_json_object(s);
	}
}

void engine::__lock(int32_t ms) const
{
	if(ms < 0)
		pthread_mutex_lock(&__sync_access_lock);
	else if(ms == 0)
	{
		auto ret = pthread_mutex_trylock(&__sync_access_lock);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to lock sync_access_lock for rt_rcp engine.");
	}
	else
	{
		timespec abs{};
		orb_utility::ms_to_timespec(ms, &abs);
		auto ret = pthread_mutex_timedlock(&__sync_access_lock, &abs);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to lock sync_access_lock for rt_rcp engine.");
	}
}

bool engine::__trylock() const noexcept
{
	return pthread_mutex_trylock(&__sync_access_lock) == 0;
}

void engine::__unlock() const
{
	auto ret = pthread_mutex_unlock(&__sync_access_lock);
	if(ret != 0)
		throw posix_api_ex(ret, "Fail to unlock sync_access_lock for rt_rcp engine.");
}

bool engine::__tryunlock() const noexcept
{
	return pthread_mutex_unlock(&__sync_access_lock) == 0;
}

void engine::__acquire_ownership(int32_t timeout)
{
	__lock(timeout);
	if(__owner == 0)
	{
		__owner_t = pthread_self();
		__owner = &__owner_t;
	}
	else
	{
		__unlock();
		throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_RECURSIVE_ACQUIRING);
	}
}

void engine::__release_ownership(int32_t timeout)
{
	__lock(timeout);
	if(__owner == 0)
	{
		__unlock();
		throw orbment_ex(error_classification_t::orbment, ILINK_ENGINE_RECURSIVE_RELEASING);
	}
	else
	{
		__owner = 0;
		__unlock();
		__unlock();
	}
}

int32_t engine::__try_acquire_ownership() noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;
	if(__owner == 0)
	{
		__owner_t = pthread_self();
		__owner = &__owner_t;
		return ORBMENT_OK;
	}
	else
	{
		__tryunlock();
		return ILINK_ENGINE_RECURSIVE_ACQUIRING;
	}
}

int32_t engine::__try_release_ownership() noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;
	if(__owner == 0)
	{
		__tryunlock();
		return ILINK_ENGINE_RECURSIVE_RELEASING;
	}
	else
	{
		__owner = 0;
		__tryunlock();
		__tryunlock();
		return ORBMENT_OK;
	}
}

void engine::__reset(uint32_t step_idx, uint32_t ms, uint32_t* current_ms, bool require_init) noexcept
{
	__suspended = false;
	__suspending_delta = 0;

	if(require_init)
	{
		__ctx.reset_env_vars();
		__clk.set_initial_ticks(ms);
		for(auto iter = __global_events.begin(); iter != __global_events.end(); ++iter)
			iter->second->reset();
		for(auto iter = __scrolls.begin(); iter != __scrolls.end(); ++iter)
			iter->second->reset_all_events();
		__exception_response.reset_all_events();
		if(__steps[__ctx.current_step_id])
			__steps[__ctx.current_step_id]->reset_all_events();
	}

	__ctx.current_step_id = step_idx;
	__operate(ENGINE_OPERATION_MODE_T::DEFAULT,  ms);
	*current_ms = __clk.get_current_ticks();
}

void engine::__goto(uint32_t step_idx, uint32_t ms) noexcept
{
	__suspending_delta = 0;
	__clk.update(ms);
	__ctx.current_ticks = __clk.get_duration_ticks();

	__ctx.current_step_id = step_idx;
	__ctx.current_step_begin_point = __ctx.current_ticks;
	__ctx.current_step_duration = 0;
	if(__steps[__ctx.current_step_id])
		__steps[__ctx.current_step_id]->reset_all_events();

	__operate(ENGINE_OPERATION_MODE_T::DEFAULT,  ms);
}

void engine::__operate(ENGINE_OPERATION_MODE_T mode,  uint32_t ms) noexcept
{
	uint32_t m = (uint32_t)mode;
	if((m & (uint32_t)ENGINE_OPERATION_MODE_T::UPDATE_CLOCK) != 0)
	{
		if(__suspended)
			__suspending_delta += ms - __clk.get_current_ticks();

		__clk.update(ms);
		__ctx.current_ticks = __clk.get_duration_ticks() - __suspending_delta;
	}

	if(__suspended == false && (m & (uint32_t)ENGINE_OPERATION_MODE_T::SCROLL_RENDER) != 0)
	{
		for(auto iter = __scrolls.begin(); iter != __scrolls.end(); ++iter)
			iter->second->render();
	}

	if(__suspended == false && (m & (uint32_t)ENGINE_OPERATION_MODE_T::STEP_EVALUATE) != 0)
	{
		if(__steps[__ctx.current_step_id] != 0)
		{
			uint32_t loop = __throughput;
			__ctx.current_step_duration = __ctx.current_ticks - __ctx.current_step_begin_point;
			__steps[__ctx.current_step_id]->render();
			while(loop--)
			{
				uint32_t currentStep = __ctx.current_step_id;
				if(__exception_response.next(true, __ctx.current_step_id))
				{
					//Save current context
					__ctx.exception_ticks = __ctx.current_ticks;
					__ctx.exception_step_id = currentStep;
					__ctx.exception_step_alias = __steps[currentStep]->alias();
					__ctx.exception_step_begin_point = __ctx.current_step_begin_point;
					__ctx.exception_step_duration = __ctx.current_step_duration;

					__ctx.current_step_begin_point = __ctx.current_ticks;
					__ctx.current_step_duration = 0;
					if(__steps[__ctx.current_step_id])
						__steps[__ctx.current_step_id]->reset_all_events();
					else
						break;
				}
				else if(__steps[__ctx.current_step_id]->next(true, __ctx.current_step_id))
				{
					__ctx.current_step_begin_point = __ctx.current_ticks;
					__ctx.current_step_duration = 0;
					if(__steps[__ctx.current_step_id])
						__steps[__ctx.current_step_id]->reset_all_events();
					else
						break;
				}
				else
					break;
				if(__steps[__ctx.current_step_id] != 0)
					__steps[__ctx.current_step_id]->render();
			}
			if(__steps[__ctx.current_step_id] != nullptr)
				__ctx.current_step_alias = __steps[__ctx.current_step_id]->alias();
			else
				__ctx.current_step_alias = uint32_t(-1);
		}
	}
}

int32_t engine::c_activate(pthread_t owner, uint32_t step_idx, uint32_t ms, uint32_t* current_ms, bool require_init) noexcept
{
	if(step_idx >= __step_capacity)
		return ILINK_ENGINE_STEP_IDX_OUT_OF_RANGE;
	auto ret = __try_acquire_ownership();
	if(ret == ORBMENT_OK)
		ret = c_reset(step_idx, ms, current_ms, require_init);
	return ret;
}
int32_t engine::c_shutdown(pthread_t owner, uint32_t ms) noexcept
{
	return __try_release_ownership();
}
int32_t engine::c_reset(uint32_t step_idx, uint32_t ms, uint32_t* current_ms, bool require_init) noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;
	if(step_idx >= __step_capacity)
	{
		__tryunlock();
		return ILINK_ENGINE_STEP_IDX_OUT_OF_RANGE;
	}
	if(__owner == 0)
	{
		__tryunlock();
		return ILINK_ENGINE_IS_NOT_ACTIVATED;
	}

	__reset(step_idx, ms, current_ms, require_init);

	__tryunlock();
	return ORBMENT_OK;
}
int32_t engine::c_suspend(uint32_t ms) noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;
	if(__owner == 0)
	{
		__tryunlock();
		return ILINK_ENGINE_IS_NOT_ACTIVATED;
	}
	__suspended = true;
	__operate(ENGINE_OPERATION_MODE_T::DEFAULT,  ms);

	__tryunlock();
	return ORBMENT_OK;
}
int32_t engine::c_resume(uint32_t ms) noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;
	if(__owner == 0)
	{
		__tryunlock();
		return ILINK_ENGINE_IS_NOT_ACTIVATED;
	}
	__suspended = false;
	__operate(ENGINE_OPERATION_MODE_T::DEFAULT,  ms);

	__tryunlock();
	return ORBMENT_OK;
}
int32_t engine::c_goto(uint32_t step_idx, uint32_t ms) noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;
	if(step_idx >= __step_capacity)
	{
		__tryunlock();
		return ILINK_ENGINE_STEP_IDX_OUT_OF_RANGE;
	}
	if(__owner == 0)
	{
		__tryunlock();
		return ILINK_ENGINE_IS_NOT_ACTIVATED;
	}

	__goto(step_idx, ms);

	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_operate(ENGINE_OPERATION_MODE_T mode,  uint32_t ms) noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;
	if(__owner == 0)
	{
		__tryunlock();
		return ILINK_ENGINE_IS_NOT_ACTIVATED;
	}

	__operate(ENGINE_OPERATION_MODE_T::DEFAULT,  ms);

	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_state(ENGINE_STATE_T &state) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	state.raw_state_dword = 0;
	state.active = (__owner != 0);
	state.idle = ((state.active == 0) ||(__ctx.current_step_id >= __step_capacity) || (__steps[__ctx.current_step_id] == 0));
	state.suspended = (__owner != 0) && (__suspended == true);
	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_millicounter(uint32_t &ticks) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	ticks = __ctx.current_ticks;
	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_step_pos(uint32_t &pos) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	pos = __ctx.current_step_id;
	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_step_alias(uint32_t &alias) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;
	alias = __ctx.current_step_alias;
	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_return_code(int32_t &ret) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	ret = __ctx.return_code;
	__tryunlock();
	return ORBMENT_OK;
}
int32_t engine::c_step_begin_point(uint32_t &ticks) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	ticks = __ctx.current_step_begin_point;
	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_step_duration(uint32_t &ticks) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	ticks = __ctx.current_step_duration;
	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_engine_running_context(ENGINE_STATE_T &state, int32_t &ret,
		uint32_t &ticks, uint32_t &id, uint32_t &alias, uint32_t &begin, uint32_t &duration) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	state.raw_state_dword = 0;
	state.active = (__owner != 0);
	state.idle = ((state.active == 0) ||(__ctx.current_step_id >= __step_capacity) || (__steps[__ctx.current_step_id] == 0));
	state.suspended = (__owner != 0) && (__suspended == true);
	ret = __ctx.return_code;

	ticks = __ctx.current_ticks;
	id = __ctx.current_step_id;
	alias = __ctx.current_step_alias;
	begin = __ctx.current_step_begin_point;
	duration = __ctx.current_step_duration;
	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_exception_point(uint32_t &ticks) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	ticks = __ctx.exception_ticks;
	__tryunlock();
	return ORBMENT_OK;
}
int32_t engine::c_exception_step_pos(uint32_t &pos) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	pos = __ctx.exception_step_id;
	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_exception_step_alias(uint32_t &alias) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	alias = __ctx.exception_step_alias;
	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_exception_step_begin_point(uint32_t &ticks) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	ticks = __ctx.exception_step_begin_point;
	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_exception_step_duration(uint32_t &ticks) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	ticks = __ctx.exception_step_duration;
	__tryunlock();
	return ORBMENT_OK;
}

int32_t engine::c_engine_exception_context(uint32_t &ticks, uint32_t &id, uint32_t &alias, uint32_t &begin, uint32_t &duration) const noexcept
{
	if(__trylock() == false)
		return ILINK_ENGINE_FAIL_TO_LOCK_ENGINE;

	ticks = __ctx.exception_ticks;
	id = __ctx.exception_step_id;
	alias = __ctx.exception_step_alias;
	begin =  __ctx.exception_step_begin_point;
	duration = __ctx.exception_step_duration;
	__tryunlock();
	return ORBMENT_OK;
}

}
