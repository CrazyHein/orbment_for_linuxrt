/*
 * debugging.hpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EVENT_DEBUGGING_HPP_
#define ILINK_ENGINE_EVENT_DEBUGGING_HPP_

#include "event.hpp"

namespace orb_ilink
{
class constant_event: public event
{
public:
	constant_event(bool alert, const clock &clk);
	constant_event(const cJSON *event_json, const clock &clk);
	virtual ~constant_event();

	constant_event(const constant_event&) = delete;
	constant_event(constant_event&&) = delete;


	virtual std::string to_string(bool escape = false) const override;
	virtual void reset() noexcept override;
	virtual bool eval() noexcept override;
	virtual std::string key() const noexcept override;

	static std::shared_ptr<event> MAKE(context &ctx, const clock &clk, const cJSON *event_json){
		return std::make_shared<constant_event>(event_json, clk);
	}
	static const constexpr char* __key = "CST";
private:
	bool __alert;
};

}





#endif /* ILINK_ENGINE_EVENT_DEBUGGING_HPP_ */
