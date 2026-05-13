/*
 * trace.cpp
 *
 *  Created on: 2026年5月3日
 *      Author: r2h
 */
//#include <iostream>
//#include <ranges>
#include <spdlog/fmt/ranges.h>

#include "trace.hpp"

namespace orb_ilink
{
namespace au
{

TRACE::TRACE(context& ctx, au_parameters& params): arithmetic_unit(params), __ctx{ctx}
{
	if(_params.size() == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "TRACE(n...)");
//	for(auto& p : params)
//		__names.push_back(p->to_string());
}

TRACE::~TRACE(){}

double TRACE::value() const noexcept
{
	try
	{
		__ctx.do_trace(error_classification_t::orbment, 0x00000000, "rcp_trace", fmt::format("{}", fmt::join(_params.begin(), _params.end(), ", ")).c_str());
		return 1.0;
	}
	catch(...)
	{
		return 0.0;
	}
}

CTRACE::CTRACE(context& ctx, au_parameters& params): arithmetic_unit(params), __ctx{ctx}
{
	if(_params.size() <= 1)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "TRACE(c,n...)");
}

CTRACE::~CTRACE(){}

double CTRACE::value() const noexcept
{
	try
	{
		if(_params[0]->value() != 0)
		{
			__ctx.do_trace(error_classification_t::orbment, 0x00000000, "rcp_trace", fmt::format("{}", fmt::join(_params.begin() + 1, _params.end(), ", ")).c_str());
			return 1.0;
		}
		return 0.0;
	}
	catch(...)
	{
		return 0.0;
	}
}

}

}

