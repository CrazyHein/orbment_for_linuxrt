/*
 * expression.cpp
 *
 *  Created on: 2026年3月9日
 *      Author: r2h
 */
#include <cstring>
#include "expression.hpp"

#include "./arithmetic_unit/au.hpp"

namespace orb_ilink
{
const char expression::__priority[7][7] =
{
	//       '+'  '-'  '*'  '/'  '('  ')'  '\0'
	/*'+'*/{ '>', '>', '<', '<', '<', '>', '>' },
	/*'-'*/{ '>', '>', '<', '<', '<', '>', '>' },
	/*'*'*/{ '>', '>', '>', '>', '<', '>', '>' },
	/*'/'*/{ '>', '>', '>', '>', '<', '>', '>' },
	/*'('*/{ '<', '<', '<', '<', '<', '=', 'X' },
	/*')'*/{ '>', '>', '>', '>', 'X', '>', '>' },
   /*'\0'*/{ '<', '<', '<', '<', '<', 'X', '=' },
};

pattern expression::__object_ref_pattern("^@0[xX][0-9a-fA-F]{1,8}", std::regex_constants::extended);
pattern expression::__env_ref_pattern("^&(DEBUG|TICK|STEP|ALIAS|RETURN|STBEGIN|STDURA|EXTICK|EXSTEP|EXALIAS|EXSTBEGIN|EXSTDURA|USER([0-9]{1,3})|INTLK([0-9]{1,3}))", std::regex_constants::extended);
pattern expression::__immediate_pattern("^(-?(([1-9][0-9]{0,})|0))(\\.[0-9]{1,})?", std::regex_constants::extended);
pattern expression::__path_pattern("^[a-zA-z_]+[0-9a-zA-z_]*\\(", std::regex_constants::extended);


sprite::sprite(const char* in, context &ctx, int32_t layer):
		__layer(layer), __au(nullptr)
{
	if(__layer == nested_depth_limit)
		throw orbment_ex(error_classification_t::orbment, ILINK_SPRITE_NESTED_DEPTH_OUT_OF_RANMGE);
	char* expr = nullptr;
	uint32_t counter = 1;
	try
	{
		expr = new char[strlen(in) + 1];
		strcpy(expr, in);

		size_t i = 0, j = 0;
		while (i < strlen(in))
		{
			if (in[i] == '(')
				break;
			i++;
		}
		expr[i] = '\0';

		i++;
		j = i;

		while (i < strlen(in))
		{
			if (in[i] == '(')
				counter++;
			else if (in[i] == ')')
				counter--;
			if ((in[i] == ',' && counter == 1) || (in[i] == ')' && counter == 0))
			{
				expr[i] = '\0';
				auto exprUniquePtr = std::make_unique<expression>(expr + j, ctx, layer + 1);
				__parameters.push_back(std::move(exprUniquePtr));

				j = i + 1;
			}
			i++;
		}
		__parameters.shrink_to_fit();
		__au = std::move(arithmetic_unit::MAKE_AU(expr, ctx, __parameters));

		delete[] expr;
	}
	catch(...)
	{
		if(expr != nullptr)
			delete[] expr;
		throw;
	}
}

sprite::~sprite(){}

ELEMENT_TYPE_T sprite::type() const noexcept
{
	return ELEMENT_TYPE_T::SPRITE;
}

std::string sprite::to_string() const
{
	return __au->to_string();
}

double sprite::value() const noexcept
{
	return __au->value();
}

void sprite::assign(const operand&) noexcept
{

}

void sprite::assign(double) noexcept
{

}

expression::expression(const char* in, context &ctx, int32_t layer)
{
	char* expr = nullptr;
	std::vector<std::shared_ptr<_operator>> operatorVector;

	try
	{
		expr = new char[strlen(in) + 1];
		strcpy(expr, in);

		uint32_t start = 0, next = 0;
		ELEMENT_TYPE_T type{};
		bool ret = true;
		while(ret)
		{
			ret = find_next_element(in, start, next, type);
			if (ret == true)
			{
				switch (type)
				{
				case ELEMENT_TYPE_T::OPERATOR:
					__original_order_vector.push_back(std::make_unique<_operator>(in[start]));
					break;
				case ELEMENT_TYPE_T::OBJECT_REFERENCE:
					expr[next] = '\0';
					__original_order_vector.push_back(std::make_unique<object_reference>(expr + start, ctx));
					break;
				case ELEMENT_TYPE_T::ENV_REFERENCE:
					expr[next] = '\0';
					__original_order_vector.push_back(env_var_reference::make_env_var_reference(expr + start, ctx));
					break;
				case ELEMENT_TYPE_T::IMMEDIATE_OPERAND:
					expr[next] = '\0';
					__original_order_vector.push_back(std::make_unique<immediate_operand>(expr + start));
					break;
				case ELEMENT_TYPE_T::SPRITE:
					expr[next] = '\0';
					__original_order_vector.push_back(std::make_unique<sprite>(expr + start, ctx, layer));
					break;
				default:
					break;
				}
				start = next;
			}
		}

		if (start <= strlen(in))
			throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID, in);

		operatorVector.push_back(std::make_unique<_operator>('\0'));
		for (auto iter = __original_order_vector.begin(); iter != __original_order_vector.end(); ++iter)
		{
			if ((*iter)->type() == ELEMENT_TYPE_T::OPERATOR)
			{
				while (operatorVector.empty() == false)
				{
					char prioriy = __priority[(size_t)(operatorVector.back()->id())][(size_t)(std::static_pointer_cast<_operator>(*iter)->id())];
					if (prioriy == '<')
					{
						operatorVector.push_back(std::static_pointer_cast<_operator>(*iter));
						break;
					}
					else if (prioriy == '=')
					{
						operatorVector.pop_back();
						break;
					}
					else if (prioriy == 'X')
					{
						throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID, in);
					}
					else if (prioriy == '>')
					{
						__post_order_vector.push_back(operatorVector.back());
						operatorVector.pop_back();
					}
				}
			}
			else
			{
				switch ((*iter)->type())
				{
				case ELEMENT_TYPE_T::OBJECT_REFERENCE:
				case ELEMENT_TYPE_T::IMMEDIATE_OPERAND:
				case ELEMENT_TYPE_T::ENV_REFERENCE:
				case ELEMENT_TYPE_T::SPRITE:
					__post_order_vector.push_back(*iter);
					break;
				default:
					break;
				}
			}
			if (operatorVector.empty() != false)
				break;
		}

		if (operatorVector.empty() == false || __post_order_vector.empty() == true)
			throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID, in);
		else
		{
			__trial(in);
			__original_order_vector.shrink_to_fit();
			__post_order_vector.shrink_to_fit();
			__buffer.reserve(__post_order_vector.size());
		}
		delete[] expr;
	}
	catch(...)
	{
		if(expr != nullptr)
			delete[] expr;
		throw;
	}
}

expression::~expression(){}

double expression::value(bool throwexception, double dft) const
{
	__buffer.clear();
	for (auto iter = __post_order_vector.begin(); iter < __post_order_vector.end(); ++iter)
	{
		if ((*iter)->type() != ELEMENT_TYPE_T::OPERATOR)
			__buffer.push_back(std::static_pointer_cast<operand>(*iter)->value());
		else
		{
//			if(__buffer.size() < 2)
//				throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID);

			switch (std::static_pointer_cast<_operator>(*iter)->id())
			{
			case OPERATOR_ID_T::ADD:
				__buffer[__buffer.size() - 2] += __buffer[__buffer.size() - 1];
				__buffer.pop_back();
				break;
			case OPERATOR_ID_T::SUBTRACT:
				__buffer[__buffer.size() - 2] -= __buffer[__buffer.size() - 1];
				__buffer.pop_back();
				break;
			case OPERATOR_ID_T::MULTIPLY:
				__buffer[__buffer.size() - 2] *= __buffer[__buffer.size() - 1];
				__buffer.pop_back();
				break;
			case OPERATOR_ID_T::DIVIDE:
				if(throwexception && __buffer[__buffer.size() - 1] == 0)
					throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_DIVIDE_BY_ZERO, to_string());
				__buffer[__buffer.size() - 2] /= __buffer[__buffer.size() - 1];
				__buffer.pop_back();
				break;
			default:
				throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID, "You shouldn't be here.");
			}
		}
	}
	if (__buffer.size() == 1)
		return __buffer[0];
	else if (__buffer.size() == 0)
		return dft;
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID, "You shouldn't be here.");
}

std::string expression::to_string() const
{
	std::stringstream ss;
	for (auto iter = __original_order_vector.begin(); iter < __original_order_vector.end() - 1; ++iter) //Do not output the final null character.
		ss << (*iter)->to_string();
	return ss.str();
}

void expression::__trial(const char* in) const
{
	__buffer.clear();
	for (auto iter = __post_order_vector.begin(); iter < __post_order_vector.end(); ++iter)
	{
		if ((*iter)->type() != ELEMENT_TYPE_T::OPERATOR)
			__buffer.push_back(1.0);
		else
		{
			if(__buffer.size() < 2)
				throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID, in);

			switch (std::static_pointer_cast<_operator>(*iter)->id())
			{
			case OPERATOR_ID_T::ADD:
				__buffer.pop_back();
				break;
			case OPERATOR_ID_T::SUBTRACT:
				__buffer.pop_back();
				break;
			case OPERATOR_ID_T::MULTIPLY:
				__buffer.pop_back();
				break;
			case OPERATOR_ID_T::DIVIDE:
				__buffer.pop_back();
				break;
			default:
				throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID, in);
			}
		}
	}
	if (__buffer.size() == 1)
		return;
	else if (__buffer.size() == 0)
		return;
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID, in);
}

bool expression::find_next_element(const char* str, uint32_t start, uint32_t &next, ELEMENT_TYPE_T &type) noexcept
{
	std::cmatch matches{};
	int32_t counter = 1;
	int32_t i = 0;

	if (start > strlen(str))
		return false;

	bool ret = __path_pattern.search(str + start, matches);
	if (ret == true)
	{
		for (i = matches.length() + start; str[i] != '\0' && counter != 0; ++i)
		{
			if (str[i] == ')') --counter;
			else if (str[i] == '(') ++counter;
		}

		if (counter == 0)
		{
			type = ELEMENT_TYPE_T::SPRITE;
			next = i;
			return true;
		}
		else
			return false;
	}

	matches = {};
	ret = __object_ref_pattern.search(str + start, matches);
	if (ret == true)
	{
		type = ELEMENT_TYPE_T::OBJECT_REFERENCE;
		next = matches.length() + start;
		return true;
	}

	matches = {};
	ret = __env_ref_pattern.search(str + start, matches);
	if (ret == true)
	{
		type = ELEMENT_TYPE_T::ENV_REFERENCE;
		next = matches.length() + start;
		return true;
	}

	if (is_an_operator(start, str))
	{
		type = ELEMENT_TYPE_T::OPERATOR;
		next = start + 1;
		return true;
	}

	matches = {};
	ret = __immediate_pattern.search(str + start, matches);
	if (ret == true)
	{
		type = ELEMENT_TYPE_T::IMMEDIATE_OPERAND;
		next = matches.length() + start;
		return true;
	}

	return false;
}

bool expression::is_an_operator(size_t idx, const char* in) noexcept
{
	if(_operator::is_an_operator(in[idx]) == false)
		return false;
	else
	{
		if (in[idx] == '-' && _operator::is_an_operator(in[idx + 1]) == false)
		{
			if (idx == 0)
				return false;
			else if (idx > 0 && _operator::is_an_operator(in[idx - 1]) == true && in[idx - 1] != ')')
				return false;
			else
				return true;
		}
		else
			return true;
	}
}

}
