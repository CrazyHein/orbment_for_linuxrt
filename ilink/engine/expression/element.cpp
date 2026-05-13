/*
 * element.cpp
 *
 *  Created on: 2026年3月7日
 *      Author: r2h
 */
#include "element.hpp"

namespace orb_ilink
{
pattern::pattern(const char* regstr, std::regex_constants::syntax_option_type flag):__pattern(regstr, flag)
{

}

bool pattern::is_match(const char* content) noexcept
{
	try
	{
		return regex_match(content, __pattern);
	}
	catch(...)
	{
		return false;
	}
}

bool pattern::search(const char* content, std::cmatch &matches) noexcept
{
	try
	{
		return regex_search(content, matches, __pattern);
	}
	catch(...)
	{
		return false;
	}
}

element::element(){}

element::~element(){}

}
