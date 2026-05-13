/*
 * element.hpp
 *
 *  Created on: 2026年3月7日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_ELEMENT_HPP_
#define ILINK_ENGINE_EXPRESSION_ELEMENT_HPP_

#include <regex>

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/r_models.hpp"

using namespace orb_common;

namespace orb_ilink
{
class pattern
{
public:
	pattern(const char* regstr, std::regex_constants::syntax_option_type flag = std::regex_constants::extended | std::regex_constants::nosubs);
	bool is_match(const char* content) noexcept;
	bool search(const char* content, std::cmatch &matches) noexcept;
private:
	std::regex __pattern;
};

typedef enum class ELEMENT_TYPE
{
	NONE					= -1,
	OBJECT_REFERENCE		= -2,
	IMMEDIATE_OPERAND		= -3,
	ENV_REFERENCE			= -4,
	OPERATOR				= -5,
	SPRITE					= -6
}ELEMENT_TYPE_T;

class element
{
public:
	element();
	virtual ~element();
	virtual ELEMENT_TYPE_T type() const noexcept = 0;
	virtual std::string to_string() const = 0;
};



}






#endif /* ILINK_ENGINE_EXPRESSION_ELEMENT_HPP_ */
