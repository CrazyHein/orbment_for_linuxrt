/*
 * expression.hpp
 *
 *  Created on: 2026年3月7日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_EXPRESSION_HPP_
#define ILINK_ENGINE_EXPRESSION_EXPRESSION_HPP_

#include <memory>

#include <spdlog/fmt/fmt.h>

#include "operand.hpp"
#include "operator.hpp"
#include "object_ref.hpp"
#include "env_ref.hpp"
#include "../../context.hpp"
#include "arithmetic_unit/au.hpp"

namespace orb_ilink
{
class expression;
class arithmetic_unit;

class sprite: public operand
{
public:
	sprite(const char* in, context &ctx, int32_t layer);
	virtual ~sprite();

	sprite(const sprite&) = delete;
	sprite(sprite&&) = delete;
	sprite& operator=(const sprite&) = delete;
	sprite& operator=(sprite&&) = delete;

	static constexpr int32_t nested_depth_limit = 3;

	int32_t layer() const;

	virtual ELEMENT_TYPE_T type() const noexcept override;
	virtual std::string to_string() const override;
	virtual double value() const noexcept override;
	virtual void assign(const operand&) noexcept override;
	virtual void assign(double) noexcept override;

private:
	std::vector<std::unique_ptr<expression>> __parameters;
	const int32_t __layer;
	std::unique_ptr<arithmetic_unit> __au;
};

inline int32_t sprite::layer() const
{
	return __layer;
}

class expression
{
public:
//	expression(const std::string& in, context &ctx, const std::shared_ptr<sprite> &upper = nullptr);
	expression(const char* in, context &ctx, int32_t layer = 0);
	virtual ~expression();

	expression(const expression&) = delete;
	expression(expression&&) = delete;
	expression& operator=(const expression&) = delete;
	expression& operator=(expression&&) = delete;

	double value(bool throwexception = false, double dft = 0.0) const;
	std::string to_string() const;

	static bool find_next_element(const char* str, uint32_t start, uint32_t &next, ELEMENT_TYPE_T &type) noexcept;
	static bool is_an_operator(size_t idx, const char* in) noexcept;
private:
	static const char __priority[7][7];
	static pattern __object_ref_pattern;
	static pattern __env_ref_pattern;
	static pattern __immediate_pattern;
	static pattern __path_pattern;
private:
	std::vector<std::shared_ptr<element>> __post_order_vector;
	std::vector<std::shared_ptr<element>> __original_order_vector;
	mutable std::vector<double> __buffer;

	void __trial(const char* in) const;

};

}

template<>
struct fmt::formatter<std::unique_ptr<orb_ilink::expression>> {
	constexpr auto parse(format_parse_context& ctx) {
	        return ctx.begin();
	}

	template<typename FormatContext>
	auto format(const std::unique_ptr<orb_ilink::expression> & e, FormatContext& ctx) const{
		return fmt::format_to(ctx.out(), "{}:{:.6f}", e->to_string(), e->value());
	}
};

template<>
struct fmt::formatter<orb_ilink::expression> {
	constexpr auto parse(format_parse_context& ctx) {
	        return ctx.begin();
	}

	template<typename FormatContext>
	auto format(const orb_ilink::expression & e, FormatContext& ctx) const{
		return fmt::format_to(ctx.out(), "{}:{:.6f}", e.to_string(), e.value());
	}
};



#endif /* ILINK_ENGINE_EXPRESSION_EXPRESSION_HPP_ */
