/*
 * bitops.hpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_BITOPS_HPP_
#define ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_BITOPS_HPP_

#include "../au.hpp"

namespace orb_ilink
{
namespace au
{
class AND : public arithmetic_unit
{
public:
	AND(au_parameters& params);
	virtual ~AND();

	AND(const AND&) = delete;
	AND(AND&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "AND";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class OR : public arithmetic_unit
{
public:
	OR(au_parameters& params);
	virtual ~OR();

	OR(const OR&) = delete;
	OR(OR&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "OR";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class XOR : public arithmetic_unit
{
public:
	XOR(au_parameters& params);
	virtual ~XOR();

	XOR(const XOR&) = delete;
	XOR(XOR&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "XOR";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class NOT : public arithmetic_unit
{
public:
	NOT(au_parameters& params);
	virtual ~NOT();

	NOT(const NOT&) = delete;
	NOT(NOT&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "NOT";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class NAND : public arithmetic_unit
{
public:
	NAND(au_parameters& params);
	virtual ~NAND();

	NAND(const NAND&) = delete;
	NAND(NAND&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "NAND";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class NOR : public arithmetic_unit
{
public:
	NOR(au_parameters& params);
	virtual ~NOR();

	NOR(const NOR&) = delete;
	NOR(NOR&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "NOR";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class ISBITON : public arithmetic_unit
{
public:
	ISBITON(au_parameters& params);
	virtual ~ISBITON();

	ISBITON(const ISBITON&) = delete;
	ISBITON(ISBITON&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "ISBITON";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class ISBITOFF : public arithmetic_unit
{
public:
	ISBITOFF(au_parameters& params);
	virtual ~ISBITOFF();

	ISBITOFF(const ISBITOFF&) = delete;
	ISBITOFF(ISBITOFF&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "ISBITOFF";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class SETBIT : public arithmetic_unit
{
public:
	SETBIT(au_parameters& params);
	virtual ~SETBIT();

	SETBIT(const SETBIT&) = delete;
	SETBIT(SETBIT&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "SETBIT";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class CLRBIT : public arithmetic_unit
{
public:
	CLRBIT(au_parameters& params);
	virtual ~CLRBIT();

	CLRBIT(const CLRBIT&) = delete;
	CLRBIT(CLRBIT&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "CLRBIT";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class INVBIT : public arithmetic_unit
{
public:
	INVBIT(au_parameters& params);
	virtual ~INVBIT();

	INVBIT(const INVBIT&) = delete;
	INVBIT(INVBIT&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "INVBIT";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

}
}






#endif /* ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_MATH_BITOPS_HPP_ */
