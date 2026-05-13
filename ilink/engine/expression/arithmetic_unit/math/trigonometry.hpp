/*
 * trigonometry.hpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_TRIGONOMETRY_HPP_
#define ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_TRIGONOMETRY_HPP_

#include "../au.hpp"

namespace orb_ilink
{
namespace au
{
class SIN : public arithmetic_unit
{
public:
	SIN(au_parameters& params);
	virtual ~SIN();

	SIN(const SIN&) = delete;
	SIN(SIN&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "SIN";
	static std::unique_ptr<arithmetic_unit> MAKE(context &ctx, au_parameters& params);
};

class COS : public arithmetic_unit
{
public:
	COS(au_parameters& params);
	virtual ~COS();

	COS(const COS&) = delete;
	COS(COS&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "COS";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class TAN : public arithmetic_unit
{
public:
	TAN(au_parameters& params);
	virtual ~TAN();

	TAN(const TAN&) = delete;
	TAN(TAN&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "TAN";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};


}
}






#endif /* ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_TRIGONOMETRY_HPP_ */
