/*
 * operator.cpp
 *
 *  Created on: 2026年3月7日
 *      Author: r2h
 */
#include "operator.hpp"

namespace orb_ilink
{
_operator _operator::__operators[] = {
		_operator('+'),
		_operator('-'),
		_operator('*'),
		_operator('/'),
		_operator('('),
		_operator(')'),
		_operator('\0')
};

const _operator& _operator::MAKE(char ch)
{
	switch (ch)
	{
	case '+':
		return __operators[(int32_t)OPERATOR_ID_T::ADD];
	case '-':
		return __operators[(int32_t)OPERATOR_ID_T::SUBTRACT];
	case '*':
		return __operators[(int32_t)OPERATOR_ID_T::MULTIPLY];
	case '/':
		return __operators[(int32_t)OPERATOR_ID_T::DIVIDE];
	case '(':
		return __operators[(int32_t)OPERATOR_ID_T::LEFT_PARENTHESIS];
	case ')':
		return __operators[(int32_t)OPERATOR_ID_T::RIGHT_PARENTHESIS];
	case '\0':
		return __operators[(int32_t)OPERATOR_ID_T::TERMINAL];
	default:
		throw orbment_ex(error_classification_t::orbment, ILINK_OPERATOR_UNKNOWN_CHAR);
	}
}

_operator::_operator(char ch): element()
{
	switch (ch)
	{
	case '+':
		__id = OPERATOR_ID_T::ADD;
		break;
	case '-':
		__id = OPERATOR_ID_T::SUBTRACT;
		break;
	case '*':
		__id = OPERATOR_ID_T::MULTIPLY;
		break;
	case '/':
		__id = OPERATOR_ID_T::DIVIDE;
		break;
	case '(':
		__id = OPERATOR_ID_T::LEFT_PARENTHESIS;
		break;
	case ')':
		__id = OPERATOR_ID_T::RIGHT_PARENTHESIS;
		break;
	case '\0':
		__id = OPERATOR_ID_T::TERMINAL;
		break;
	default:
		throw orbment_ex(error_classification_t::orbment, ILINK_OPERATOR_UNKNOWN_CHAR);
	}
}

_operator::~_operator(){}



char _operator::to_char() const
{
	switch (__id)
	{
	case OPERATOR_ID_T::ADD:
		return '+';
	case OPERATOR_ID_T::SUBTRACT:
		return '-';
	case OPERATOR_ID_T::MULTIPLY:
		return '*';
	case OPERATOR_ID_T::DIVIDE:
		return '/';
	case OPERATOR_ID_T::TERMINAL:
		return '\0';
	case OPERATOR_ID_T::LEFT_PARENTHESIS:
		return '(';
	case OPERATOR_ID_T::RIGHT_PARENTHESIS:
		return ')';
	default:
		throw orbment_ex(error_classification_t::orbment, ILINK_OPERATOR_UNKNOWN_ID);
	}
}

ELEMENT_TYPE_T _operator::type() const noexcept
{
	return ELEMENT_TYPE_T::OPERATOR;
}
std::string _operator::to_string() const
{
	return std::string(1, to_char());
}

bool _operator::is_an_operator(char c)
{
	switch (c)
	{
		case'+':
		case'-':
		case'*':
		case'/':
		case'(':
		case')':
		case'\0':
			return true;
		default:
			return false;
	}
}


}
