/*
 * event.hpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EVENT_EVENT_HPP_
#define ILINK_ENGINE_EVENT_EVENT_HPP_

#include <cJSON/cJSON.h>

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"

#include "../../context.hpp"
#include "../expression/expression.hpp"

using namespace orb_common;

namespace orb_ilink
{
class clock
{
public:
	clock(uint32_t initial_ticks = 0);
	void update(uint32_t ticks) noexcept;
	uint32_t get_current_ticks() const noexcept;
	uint32_t get_initial_ticks() const noexcept;
	uint32_t get_duration_ticks() const noexcept;
	void set_initial_ticks(uint32_t) noexcept;
private:
	uint32_t __initial_ticks{};
	uint32_t __current_ticks{};
};

inline void clock::update(uint32_t ticks) noexcept
{
	__current_ticks = ticks;
}
inline uint32_t clock::get_current_ticks() const noexcept
{
	return __current_ticks;
}
inline uint32_t clock::get_initial_ticks() const noexcept
{
	return __initial_ticks;
}
inline uint32_t clock::get_duration_ticks() const noexcept
{
	return __current_ticks - __initial_ticks;
}

inline void clock::set_initial_ticks(uint32_t ticks) noexcept
{
	__initial_ticks = ticks;
	__current_ticks = ticks;
}

class event;
typedef std::shared_ptr<event> (*evt_maker)(context &ctx, const clock &clk, const cJSON *event_json);

class event
{
	friend class trigger_operand;
public:
	event(context &ctx, const clock &clk, const cJSON *event_json);
	event(const clock &clk);
	event(context &ctx, const clock &clk, const char *disable_str);
	virtual ~event();

	event(const event&) = delete;
	event(event&&) = delete;
	event& operator=(const event&) = delete;
	event& operator=(event&&) = delete;

	uint32_t reference_count() const;

	virtual std::string to_string(bool escape = false) const = 0;
	virtual void reset() noexcept = 0;
	virtual bool eval() noexcept = 0;
	virtual std::string key() const noexcept = 0;

	static std::shared_ptr<event> MAKE_EVT(context &ctx, const clock &clk, const cJSON *event_json);

protected:
	const clock& _clock;
	bool _disable_state(bool &reset_required);
	void _disable_state_to_string(std::stringstream &ss, bool escape) const;

	static std::map<std::string, evt_maker> _evts;

private:
	std::unique_ptr<expression> __disable_expr{nullptr};
	bool __last_diable_state{false};
	uint32_t __reference_counter{};
};

inline uint32_t event::reference_count() const
{
	return __reference_counter;
}

inline void event::_disable_state_to_string(std::stringstream &ss, bool escape) const
{
	if(!escape)
		ss << "\"DISABLED\":" << "\"" << (__disable_expr == nullptr ? "0" : __disable_expr->to_string()) << "\",";
	else
		ss << "\\\"DISABLED\\\":" << "\\\"" << (__disable_expr == nullptr ? "0" : __disable_expr->to_string()) << "\\\",";
}

}







#endif /* ILINK_ENGINE_EVENT_EVENT_HPP_ */
