/*
 * operator.hpp
 *
 *  Created on: 2026年3月7日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_OPERATOR_HPP_
#define ILINK_ENGINE_EXPRESSION_OPERATOR_HPP_

#include "element.hpp"

namespace orb_ilink
{
typedef enum class OPERATOR_ID
{
	ADD						= 0,
	SUBTRACT				= 1,
	MULTIPLY				= 2,
	DIVIDE					= 3,
	LEFT_PARENTHESIS		= 4,
	RIGHT_PARENTHESIS		= 5,
	TERMINAL				= 6
}OPERATOR_ID_T;

class _operator : public element
{
public:
	static const _operator& MAKE(char ch);
	explicit _operator(char ch);
//	explicit _operator(OPERATOR_ID_T id);
	virtual ~_operator();
	_operator(const _operator&) = delete;
	_operator(_operator&&) = delete;
	_operator& operator=(const _operator&) = delete;
	_operator& operator=(_operator&&) = delete;

	OPERATOR_ID_T id() const noexcept;
	char to_char() const;
	virtual ELEMENT_TYPE_T type() const noexcept override;
	virtual std::string to_string() const override;

	static bool is_an_operator(char c);

private:
	OPERATOR_ID_T __id;
	static _operator __operators[7];
};

inline OPERATOR_ID_T _operator::id() const noexcept
{
	return __id;
}




}

#endif /* ILINK_ENGINE_EXPRESSION_OPERATOR_HPP_ */
