/*
 * operand.hpp
 *
 *  Created on: 2026年3月7日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_OPERAND_HPP_
#define ILINK_ENGINE_EXPRESSION_OPERAND_HPP_

#include "element.hpp"

namespace orb_ilink
{
class operand : public element
{
public:
	operand();
	virtual ~operand();
	virtual double value() const noexcept = 0;
	virtual void assign(const operand&) noexcept = 0;
	virtual void assign(double) noexcept = 0;
};

class immediate_operand : public operand
{
public:
	explicit immediate_operand(double value);
	explicit immediate_operand(const char* string);
	virtual ~immediate_operand();

	immediate_operand(const immediate_operand&);
	immediate_operand(immediate_operand&&) = delete;
	immediate_operand& operator=(const immediate_operand&);
	immediate_operand& operator=(immediate_operand&&) = delete;

	virtual ELEMENT_TYPE_T type() const noexcept override;
	virtual std::string to_string() const override;
	virtual double value() const noexcept override;
	virtual void assign(const operand&) noexcept override;
	virtual void assign(double) noexcept override;
private:
	double __value;
	static pattern __pattern;

};

}

#endif /* ILINK_ENGINE_EXPRESSION_OPERAND_HPP_ */
