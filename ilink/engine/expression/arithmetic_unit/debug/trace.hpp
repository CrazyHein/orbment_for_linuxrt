/*
 * trace.hpp
 *
 *  Created on: 2026年5月3日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_DEBUG_TRACE_HPP_
#define ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_DEBUG_TRACE_HPP_

#include "../au.hpp"

namespace orb_ilink
{
namespace au
{
class TRACE : public arithmetic_unit
{
public:
	TRACE(context& ctx, au_parameters& params);
	virtual ~TRACE();

	TRACE(const TRACE&) = delete;
	TRACE(TRACE&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override{
		return TAG;
	}
	static const constexpr char* TAG = "TRACE";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params){
		return std::make_unique<TRACE>(ctx, params);
	}
private:
	context &__ctx;
//	std::vector<std::string> __names{};
};

class CTRACE : public arithmetic_unit
{
public:
	CTRACE(context& ctx, au_parameters& params);
	virtual ~CTRACE();

	CTRACE(const CTRACE&) = delete;
	CTRACE(CTRACE&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override{
		return TAG;
	}
	static const constexpr char* TAG = "CTRACE";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params){
		return std::make_unique<CTRACE>(ctx, params);
	}
private:
	context &__ctx;
};
}
}







#endif /* ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_DEBUG_TRACE_HPP_ */
