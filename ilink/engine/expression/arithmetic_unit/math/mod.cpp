/*
 * mod.cpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */
#include <cmath>
#include "mod.hpp"

namespace orb_ilink
{
namespace au
{
MOD::MOD(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 2)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "MOD(x,y)");
}
MOD::~MOD()
{

}

double MOD::value() const noexcept
{
	double denom = _params[1]->value();
	if(denom == 0)
		return 0.0;
	else
		return std::fmod(_params[0]->value(), denom);
}

std::string MOD::name() const noexcept
{
	return TAG;
}

std::unique_ptr<arithmetic_unit> MOD::MAKE(context& ctx, au_parameters& params)
{
	return std::make_unique<MOD>(params);
}

ABS::ABS(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 1)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "ABS(x)");
}
ABS::~ABS()
{

}

double ABS::value() const noexcept
{
	return std::fabs(_params[0]->value());
}

std::string ABS::name() const noexcept
{
	return TAG;
}

std::unique_ptr<arithmetic_unit> ABS::MAKE(context& ctx, au_parameters& params)
{
	return std::make_unique<ABS>(params);
}
}
}
