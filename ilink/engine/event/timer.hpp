/*
 * timer.hpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EVENT_TIMER_HPP_
#define ILINK_ENGINE_EVENT_TIMER_HPP_

#include "event.hpp"

namespace orb_ilink
{
class timer_event: public event
{
public:
	timer_event(uint32_t timeout, context& ctx, const clock &clk, const char* disable_str = nullptr);
	timer_event(const char* timeout, context& ctx, const clock &clk, const char* disable_str = nullptr);
	timer_event(const cJSON* event_json, context& ctx, const clock &clk);
	virtual ~timer_event();

	timer_event(const timer_event&) = delete;
	timer_event(timer_event&&) = delete;

	virtual std::string to_string(bool escape = false) const override;
	virtual void reset() noexcept override;
	virtual bool eval() noexcept override;
	virtual std::string key() const noexcept override;

	uint32_t counter_value() const noexcept;
	uint32_t timeout_value() const noexcept;
	bool time_is_up() const noexcept;

	static bool EVAL(const std::unique_ptr<timer_event> &timer);
	static void RESET(const std::unique_ptr<timer_event> &timer);

	static std::shared_ptr<event> MAKE(context &ctx, const clock &clk, const cJSON *event_json){
		return std::make_shared<timer_event>(event_json, ctx, clk);
	}
	static const constexpr char* __key = "TIM";
private:
	uint32_t __counter_value;
	uint32_t __timeout_value;
	uint32_t __reset_ticks;
	std::unique_ptr<expression>	__timeout_expr{nullptr};
};


inline uint32_t timer_event::counter_value() const noexcept
{
	return __counter_value;
}

inline uint32_t timer_event::timeout_value() const noexcept
{
	return __timeout_value;
}

inline bool timer_event::time_is_up() const noexcept
{
	return __counter_value == 0;
}

inline bool timer_event::EVAL(const std::unique_ptr<timer_event> &timer)
{
	return (timer == nullptr ? true : timer->eval());
}
inline void timer_event::RESET(const std::unique_ptr<timer_event> &timer)
{
	if(timer != nullptr) timer->reset();
}

}







#endif /* ILINK_ENGINE_EVENT_TIMER_HPP_ */
