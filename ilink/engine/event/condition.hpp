/*
 * condition.hpp
 *
 *  Created on: 2026年3月11日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EVENT_CONDITION_HPP_
#define ILINK_ENGINE_EVENT_CONDITION_HPP_

#include "event.hpp"
#include "timer.hpp"

namespace orb_ilink
{
typedef enum class CONDITION_FOR_EVENT
{
	EQUAL_TO,
	GREATER_THAN,
	LESS_THAN,
	GREATER_OR_EQUAL,
	LESS_OR_EQUAL,
}CONDITION_FOR_EVENT_T;

class condition_event: public event
{
public:
	condition_event(const char* comparandA, const char* comparandB,  const char* disable_str, context& ctx, const clock& clk, CONDITION_FOR_EVENT_T condition,
			uint32_t on_delay, uint32_t off_delay, double positive_tolerance, double negative_tolerance, bool init_value);
	condition_event(const cJSON* event_json, context& ctx, const clock& clk);
	virtual ~condition_event();

	virtual std::string to_string(bool escape = false) const override;
	virtual void reset() noexcept override;
	virtual bool eval() noexcept override;
	virtual std::string key() const noexcept override;

	static const constexpr char* __equ_key = "EQU";
	static const constexpr char* __grt_key = "GRT";
	static const constexpr char* __gte_key = "GTE";
	static const constexpr char* __les_key = "LES";
	static const constexpr char* __lte_key = "LTE";

	static std::shared_ptr<event> MAKE(context &ctx, const clock &clk, const cJSON *event_json){
		return std::make_shared<condition_event>(event_json, ctx, clk);
	}

private:

	CONDITION_FOR_EVENT_T __condition;
	std::unique_ptr<expression> __comparand_a_expr{nullptr};
	std::unique_ptr<expression> __comparand_b_expr{nullptr};
	std::unique_ptr<timer_event> __on_delay{nullptr};
	std::unique_ptr<timer_event> __off_delay{nullptr};
	double __positive_tolerance,  __negative_tolerance;
	bool __init_value;
	bool __status_value;
};
}
#endif /* ILINK_ENGINE_EVENT_CONDITION_HPP_ */
