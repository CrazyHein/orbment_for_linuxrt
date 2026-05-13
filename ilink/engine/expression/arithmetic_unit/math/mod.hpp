/*
 * mod.hpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_MOD_HPP_
#define ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_MOD_HPP_

#include "../au.hpp"

namespace orb_ilink
{
namespace au
{
class MOD : public arithmetic_unit
{
public:
	MOD(au_parameters& params);
	virtual ~MOD();

	MOD(const MOD&) = delete;
	MOD(MOD&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "MOD";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class ABS : public arithmetic_unit
{
public:
	ABS(au_parameters& params);
	virtual ~ABS();

	ABS(const ABS&) = delete;
	ABS(ABS&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "ABS";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

}
}







#endif /* ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_MOD_HPP_ */
