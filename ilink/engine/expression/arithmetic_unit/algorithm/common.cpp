/*
 * common.cpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */
#include "common.hpp"

namespace orb_ilink
{
namespace au
{
//INRANGE
INRANGE::INRANGE(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() < 3)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "INRANGE(min,max,v...)");
}
INRANGE::~INRANGE(){}
double INRANGE::value() const noexcept
{
	double res = 1.0;
	double min = _params[0]->value();
	double max = _params[1]->value();
	for (auto iter = _params.cbegin() + 2; iter != _params.cend(); ++iter)
	{
		double value = (*iter)->value();
		if( value > max || value < min)
		{
			res = 0.0;
			break;
		}
	}
	return res;
}
std::string INRANGE::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> INRANGE::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<INRANGE>(params);
}

//DIFF
DIFF::DIFF(au_parameters& params): arithmetic_unit(params),  __max(params), __min(params)
{
	if(_params.size() == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "DIFF(a...)");
}
DIFF::~DIFF(){}
double DIFF::value() const noexcept
{
	return __max.value() - __min.value();
}
std::string DIFF::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> DIFF::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<DIFF>(params);
}




}
}

