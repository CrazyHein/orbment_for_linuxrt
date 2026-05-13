/*
 * poly.cpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */
#include <cmath>
#include "poly.hpp"

namespace orb_ilink
{
namespace au
{
//POLY
POLY::POLY(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() % 2 != 1)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "POLY(a0+a1x1+a2x2x2...)");
}
POLY::~POLY(){}
double POLY::value() const noexcept
{
	double sum = _params[0]->value();
	for (auto iter = _params.cbegin() + 1; iter != _params.cend(); iter = iter + 2)
		sum += (*iter)->value() * std::pow((*(iter + 1))->value(), (iter + 1 - _params.cbegin())/2);
	return sum;
}
std::string POLY::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> POLY::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<POLY>(params);
}

}
}
