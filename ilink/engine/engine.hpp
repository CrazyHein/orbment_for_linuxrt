/*
 * engine.hpp
 *
 *  Created on: 2026年2月14日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_ENGINE_HPP_
#define ILINK_ENGINE_ENGINE_HPP_

#include <pthread.h>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"

#include "engine_def.hpp"
#include "../context.hpp"
#include "./event/trigger.hpp"
#include "./scroll/scroll.hpp"
#include "./exception/exception.hpp"
#include "./step/step.hpp"

namespace orb_ilink
{
class engine
{
public:
	engine(void* controller, trace tracer,
			void* manager, search_object searcher, get_intlk_states getter, uint32_t step_capacity = 4096, uint32_t throughput = 32);
	~engine();

	engine(const engine&) = delete;
	engine(engine&&) = delete;
	engine& operator=(const engine&) = delete;
	engine& operator=(engine&&) = delete;

	inline uint32_t step_capacity() const{
		return __step_capacity;
	}

	inline uint32_t throughput() const{
		return __throughput;
	}

	static constexpr const uint version = 1;

public:
	void rcp_initialize_state(const cJSON* initial_value_of_user_variables);

	void rcp_add_global_events(uint32_t idx, const cJSON* event_json);
	void rcp_add_global_events(const cJSON* event_or_event_array_json);
	void rcp_remove_global_events(uint32_t idx);
	void rcp_remove_global_events(uint32_t start_idx, uint32_t end_idx);
	void rcp_clear_global_events();

	std::string rcp_global_events_echo(uint32_t idx) const;
	std::string rcp_global_events_echo(uint32_t start_idx, uint32_t end_idx) const;
	std::string rcp_global_events_echo() const;

	void rcp_set_steps(const cJSON* step_or_step_array_json);
	void rcp_reset_step_slots(uint32_t idx);
	void rcp_reset_step_slots(uint32_t start_idx, uint32_t end_idx);
	void rcp_reset_step_slots();

	std::string rcp_step_slots_echo(uint32_t idx) const;
	std::string rcp_step_slots_echo(uint32_t start_idx, uint32_t end_idx) const;
	std::string rcp_step_slots_echo() const;

	void rcp_add_scrolls(const cJSON* scroll_or_scroll_array_json);
	void rcp_remove_scrolls(uint32_t idx);
	void rcp_remove_scrolls(uint32_t start_idx, uint32_t end_idx);
	void rcp_clear_scrolls();

	std::string rcp_scrolls_echo(uint32_t idx) const;
	std::string rcp_scrolls_echo(uint32_t start_idx, uint32_t end_idx) const;
	std::string rcp_scrolls_echo() const;

	void rcp_set_exception_response(const cJSON* exception_json);
	void rcp_reset_exception_response();
	std::string rcp_exception_response_echo() const;

	std::string rcp_user_variables_echo(uint32_t idx) const;
	std::string rcp_user_variables_echo(uint32_t start_idx, uint32_t end_idx) const;

private:
	void __rcp_add_global_events_json_object(const cJSON* event_json);
	void __rcp_add_global_events_json_array(const cJSON* events_json);
	void __rcp_set_steps_json_object(const cJSON* step_json);
	void __rcp_set_steps_json_array(const cJSON* steps_json);
	void __rcp_add_scrolls_json_object(const cJSON* scroll_json);
	void __rcp_add_scrolls_json_array(const cJSON* scrolls_json);

public:
	int32_t c_activate(pthread_t owner, uint32_t step_idx, uint32_t ms, uint32_t* current_ms, bool require_init) noexcept;
	int32_t c_shutdown(pthread_t owner, uint32_t ms) noexcept;
	int32_t c_reset(uint32_t step_idx, uint32_t ms, uint32_t* current_ms, bool require_init) noexcept;
	int32_t c_suspend(uint32_t ms) noexcept;
	int32_t c_resume(uint32_t ms) noexcept;
	int32_t c_goto(uint32_t step_idx, uint32_t ms) noexcept;
	int32_t c_operate(ENGINE_OPERATION_MODE_T mode,  uint32_t ms) noexcept;

	int32_t c_state(ENGINE_STATE_T &state) const noexcept;
	int32_t c_millicounter(uint32_t &ticks) const noexcept;
	int32_t c_step_pos(uint32_t &pos) const noexcept;
	int32_t c_step_alias(uint32_t &alias) const noexcept;
	int32_t c_return_code(int32_t &ret) const noexcept;
	int32_t c_step_begin_point(uint32_t &ticks) const noexcept;
	int32_t c_step_duration(uint32_t &ticks) const noexcept;

	int32_t c_engine_running_context(ENGINE_STATE_T &state, int32_t &ret,
			uint32_t &ticks, uint32_t &id, uint32_t &alias, uint32_t &begin, uint32_t &duration) const noexcept;

	int32_t c_exception_point(uint32_t &ticks) const noexcept;
	int32_t c_exception_step_pos(uint32_t &pos) const noexcept;
	int32_t c_exception_step_alias(uint32_t &alias) const noexcept;
	int32_t c_exception_step_begin_point(uint32_t &ticks) const noexcept;
	int32_t c_exception_step_duration(uint32_t &ticks) const noexcept;

	int32_t c_engine_exception_context(uint32_t &ticks, uint32_t &id, uint32_t &alias, uint32_t &begin, uint32_t &duration) const noexcept;

private:
	mutable pthread_mutex_t __sync_access_lock{};
	uint32_t __step_capacity;
	uint32_t __throughput;
	bool __suspended{false};
	uint32_t __suspending_delta{0};
	uint32_t __inline_event_index{10000};
	pthread_t __owner_t{};
	void* __owner{nullptr};

	context __ctx;
	clock __clk;
	event_storage __global_events;
	step_vector __steps;
	scroll_storage __scrolls;
	exception_response __exception_response;

	void __lock(int32_t ms) const;
	bool __trylock() const noexcept;
	void __unlock() const;
	bool __tryunlock() const noexcept;

	void __acquire_ownership(int32_t timeout);
	void __release_ownership(int32_t timeout);
	int32_t __try_acquire_ownership() noexcept;
	int32_t __try_release_ownership() noexcept;

	void __reset(uint32_t step_idx, uint32_t ms, uint32_t* current_ms, bool require_init) noexcept;
	void __goto(uint32_t step_idx, uint32_t ms) noexcept;
	void __operate(ENGINE_OPERATION_MODE_T mode,  uint32_t ms) noexcept;
};

}



#endif /* ILINK_ENGINE_ENGINE_HPP_ */
