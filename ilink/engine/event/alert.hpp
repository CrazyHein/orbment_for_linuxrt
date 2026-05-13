/*
 * alert.hpp
 *
 *  Created on: 2026年3月11日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EVENT_ALERT_HPP_
#define ILINK_ENGINE_EVENT_ALERT_HPP_

#include "event.hpp"
#include "timer.hpp"

namespace orb_ilink
{
typedef enum class INPUT_LEVEL_ALERT_PATTERN
{
	ABOVE,
	BELOW
}INPUT_LEVEL_ALERT_PATTERN_T;
class input_level_alert_event: public event
{
public:
	input_level_alert_event(const char* alert_expr, const char* disable_str, context& ctx, const clock& clk,  double lower_level, double upper_level, INPUT_LEVEL_ALERT_PATTERN_T pattern, bool init_state);
	input_level_alert_event(const cJSON* event_json, context& ctx, const clock& clk);
	virtual ~input_level_alert_event();

	input_level_alert_event(const input_level_alert_event&) = delete;
	input_level_alert_event(input_level_alert_event&&) = delete;

	virtual std::string to_string(bool escape = false) const override;
	virtual void reset() noexcept override;
	virtual bool eval() noexcept override;
	virtual std::string key() const noexcept override;

	static std::shared_ptr<event> MAKE(context &ctx, const clock &clk, const cJSON *event_json){
		return std::make_shared<input_level_alert_event>(event_json, ctx, clk);
	}

	static const constexpr char* __key = "LVL";
private:
	double __lower_level, __upper_level;
	INPUT_LEVEL_ALERT_PATTERN_T __pattern;
	std::unique_ptr<expression>	__alert_expr{nullptr};
	bool __init_state;
	bool __alert_state;
};

class input_limit_alert_event: public event
{
public:
	input_limit_alert_event(const char* alert_expr, const char* disable_str, context& ctx, const clock& clk,  double lower_limit, double upper_limit, bool reversed);
	input_limit_alert_event(const cJSON* event_json, context& ctx, const clock& clk);
	~input_limit_alert_event();

	input_limit_alert_event(const input_limit_alert_event&) = delete;
	input_limit_alert_event(input_limit_alert_event&&) = delete;

	virtual std::string to_string(bool escape = false) const override;
	virtual void reset() noexcept override;
	virtual bool eval() noexcept override;
	virtual std::string key() const noexcept override;

	static std::shared_ptr<event> MAKE(context &ctx, const clock &clk, const cJSON *event_json){
		return std::make_shared<input_limit_alert_event>(event_json, ctx, clk);
	}

	static const constexpr char* __key = "LMT";
private:
	double __lower_limit, __upper_limit;
	std::unique_ptr<expression>	__alert_expr{nullptr};
	bool __reversed;
};


class following_error_event: public event
{
public:
	following_error_event(const char* setpoint, const char* feedback, const char* disable_str, context& ctx, const clock& clk,
			uint32_t on_delay, uint32_t off_delay, uint32_t stable_delay,
			double positive_tolerance, double negative_tolerance,
			double stable_positive_tolerance, double stable_negative_tolerance,
			bool init_alert_state, bool delay_time_priority, bool init_stable_state, bool tolerance_in_proportion);
	following_error_event(const cJSON* event_json, context& ctx, const clock& clk);
	virtual ~following_error_event();

	following_error_event(const following_error_event&) = delete;
	following_error_event(following_error_event&&) = delete;

	virtual std::string to_string(bool escape = false) const override;
	virtual void reset() noexcept override;
	virtual bool eval() noexcept override;
	virtual std::string key() const noexcept override;

	static std::shared_ptr<event> MAKE(context &ctx, const clock &clk, const cJSON *event_json){
		return std::make_shared<following_error_event>(event_json, ctx, clk);
	}

	static const constexpr char* __key = "ERR";
private:
	std::unique_ptr<timer_event> __on_delay{nullptr};
	std::unique_ptr<timer_event> __off_delay{nullptr};
	std::unique_ptr<timer_event> __stable_delay{nullptr};
	std::unique_ptr<expression>	__sp_expr{nullptr};
	std::unique_ptr<expression>	__pv_expr{nullptr};
	double __positive_tolerance,  __negative_tolerance;
	double __stable_positive_tolerance,  __stable_negative_tolerance;
	bool __init_alert_state;
	bool __alert_state;
	bool __delay_time_priority;
	bool __init_stable_state;
	bool __stable_state;
	double __last_setpoint_value;
	bool __last_setpoint_value_valid;
	bool __proportion;
};







}
#endif /* ILINK_ENGINE_EVENT_ALERT_HPP_ */
