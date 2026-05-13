/*
 * operand.cpp
 *
 *  Created on: 2026年3月7日
 *      Author: r2h
 */
#include <iomanip>
#include "operand.hpp"

namespace orb_ilink
{
operand::operand(){}

operand::~operand(){}

pattern immediate_operand::__pattern("^(-?(([1-9][0-9]{0,})|0))(\\.[0-9]{1,})?$");

immediate_operand::immediate_operand(double value): operand(), __value(value)
{

}

immediate_operand::immediate_operand(const char* string): operand()
{
	if(__pattern.is_match(string) == false)
		throw orbment_ex(error_classification_t::orbment, ILINK_IMMEDIATE_OPERAND_PATTERN_ERROR);
	if(sscanf(string, "%lf", &__value) != 1)
		throw orbment_ex(error_classification_t::orbment, ILINK_IMMEDIATE_OPERAND_PATTERN_ERROR);
}

immediate_operand::~immediate_operand(){}

immediate_operand::immediate_operand(const immediate_operand& iop)
{
	__value = iop.value();
}

immediate_operand& immediate_operand::operator=(const immediate_operand& iop)
{
	__value = iop.value();
	return *this;
}

ELEMENT_TYPE_T immediate_operand::type() const noexcept
{
	return ELEMENT_TYPE_T::IMMEDIATE_OPERAND;
}

std::string immediate_operand::to_string() const
{
	std::stringstream temp;
	temp << std::setiosflags(std::ios::fixed) << __value;
	return temp.str();
}

double immediate_operand::value() const noexcept
{
	return __value;
}
void immediate_operand::assign(const operand& op) noexcept
{
	__value = op.value();
}
void immediate_operand::assign(double v) noexcept
{
	__value = v;
}









}
