/*
 * pdo_intlk.cpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */
#include <assert.h>
#include "pdo_intlk.hpp"

namespace orb_main
{
class pdo_intlk_expr;

pdo_intlk_element::pdo_intlk_element(const std::weak_ptr<pdo_intlk_expr> &root_ptr):
		__layer(root_ptr.lock() == nullptr? 0:(root_ptr.lock()->layer() + 1))
{

}

pdo_intlk_element::~pdo_intlk_element(){}

pdo_intlk_operand::pdo_intlk_operand(const uint16_t* pdo_data_object, uint32_t bit, const std::weak_ptr<pdo_intlk_expr> &root_ptr):
		pdo_intlk_element(root_ptr), __pdo_data_object(pdo_data_object + bit/16), __bit(bit%16), __mask(1 << (bit%16))
{
	assert(pdo_data_object != nullptr);
}

pdo_intlk_operand::~pdo_intlk_operand(){}

bool pdo_intlk_operand::value() const noexcept
{
//	return ((*(__pdo_data_object + __bit/16))&(1<<__bit%16)) != 0;
	return ((*(__pdo_data_object))&__mask) != 0;
}

INTLK_LOGIC_ELEMENT_TYPE_T pdo_intlk_operand::type() const noexcept
{
	return INTLK_LOGIC_ELEMENT_TYPE_T::OPERAND;
}

pdo_intlk_expr::pdo_intlk_expr(INTLK_LOGIC_OPERATOR_T op, const std::weak_ptr<pdo_intlk_expr> &root_ptr):
		pdo_intlk_element(root_ptr), __logic_operator(op)
{

}

pdo_intlk_expr::~pdo_intlk_expr()
{

}

bool pdo_intlk_expr::value() const noexcept
{
	bool res = false;
	if(__logic_elements.size() == 0)
		return false;
	else
		res = (*__logic_elements.begin())->value();

	for(auto iter = __logic_elements.cbegin() + 1; iter != __logic_elements.cend(); ++iter)
	{
		switch(__logic_operator)
		{
		case INTLK_LOGIC_OPERATOR_T::AND:
		case INTLK_LOGIC_OPERATOR_T::NAND:
			res &= (*iter)->value();
			break;
		case INTLK_LOGIC_OPERATOR_T::OR:
		case INTLK_LOGIC_OPERATOR_T::NOR:
			res |= (*iter)->value();
			break;
		case INTLK_LOGIC_OPERATOR_T::XOR:
			res ^= (*iter)->value();
			break;
		case INTLK_LOGIC_OPERATOR_T::NOT:
			break;
		}
	}

//	if(__logic_operator == INTLK_LOGIC_OPERATOR_T::NAND ||
//			__logic_operator == INTLK_LOGIC_OPERATOR_T::NOR ||
//			__logic_operator == INTLK_LOGIC_OPERATOR_T::NAND)
	if(((uint8_t)__logic_operator & 0x10) != 0)
		res = !res;

	return res;
}

INTLK_LOGIC_ELEMENT_TYPE_T pdo_intlk_expr::type() const noexcept
{
	return INTLK_LOGIC_ELEMENT_TYPE_T::EXPRESSION;
}

pdo_intlk_target::pdo_intlk_target(uint16_t* rx_bit_area):__area_ptr(rx_bit_area)
{
	assert(__area_ptr != nullptr);
}

pdo_intlk_target::~pdo_intlk_target(){}

void pdo_intlk_target::reset_target_bits() const noexcept
{
	for(auto iter = __bits.cbegin(); iter != __bits.cend(); ++iter)
		*(__area_ptr + (*iter)/16) &= (~(1<<((*iter)%16)));
}

void pdo_intlk_target::reset_target_bits(uint16_t* rx_bit_area) const noexcept
{
	for(auto iter = __bits.cbegin(); iter != __bits.cend(); ++iter)
		*(rx_bit_area + (*iter)/16) &= (~(1<<((*iter)%16)));
}

pdo_intlk_logic::pdo_intlk_logic(uint32_t attr, const std::shared_ptr<pdo_intlk_target> &target, const std::shared_ptr<pdo_intlk_expr> &statement):
		__target_ptr(target), __statement_ptr(statement), __attr(attr)
{
	assert(__target_ptr != nullptr);
	assert(__statement_ptr != nullptr);
}

pdo_intlk_logic::~pdo_intlk_logic()
{
}

bool pdo_intlk_logic::execute() const noexcept
{
	bool res = false;
	if(__statement_ptr->value() != true)
	{
		__target_ptr->reset_target_bits();
		res = true;
	}
	return res;
}

bool pdo_intlk_logic::execute(uint16_t* rx_bit_area) const noexcept
{
	bool res = false;
	if(__statement_ptr->value() != true)
	{
		__target_ptr->reset_target_bits(rx_bit_area);
		res = true;
	}
	return res;
}

}
