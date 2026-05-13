/*
 * cmp.hpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_CMP_HPP_
#define ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_CMP_HPP_

#include "../au.hpp"

namespace orb_ilink
{
namespace au
{
class EQU : public arithmetic_unit
{
public:
	EQU(au_parameters& params);
	virtual ~EQU();

	EQU(const EQU&) = delete;
	EQU(EQU&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "EQU";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class GTE : public arithmetic_unit
{
public:
	GTE(au_parameters& params);
	virtual ~GTE();

	GTE(const GTE&) = delete;
	GTE(GTE&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "GTE";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class GRT : public arithmetic_unit
{
public:
	GRT(au_parameters& params);
	virtual ~GRT();

	GRT(const GRT&) = delete;
	GRT(GRT&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "GRT";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class LTE : public arithmetic_unit
{
public:
	LTE(au_parameters& params);
	virtual ~LTE();

	LTE(const LTE&) = delete;
	LTE(LTE&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "LTE";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class LES : public arithmetic_unit
{
public:
	LES(au_parameters& params);
	virtual ~LES();

	LES(const LES&) = delete;
	LES(LES&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "LES";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};
}
}







#endif /* ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_CMP_HPP_ */
