/*
 * trigonometry.cpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */
#include <cmath>
#include "trigonometry.hpp"

namespace orb_ilink
{
namespace au
{
////AND
//AND::AND(au_parameters& params): arithmetic_unit(params)
//{
//throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS,
//}
//AND::~AND(){}
//double AND::value() const
//{
//}
//std::string AND::name() const noexcept{
//	return TAG;
//}
//std::unique_ptr<arithmetic_unit> AND::MAKE(au_parameters& params){
//	return std::make_unique<AND>(params);
//}

//SIN
SIN::SIN(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 1)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "SIN(x)");
}
SIN::~SIN(){}
double SIN::value() const noexcept
{
	return std::sin(_params[0]->value());
}
std::string SIN::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> SIN::MAKE(context &ctx, au_parameters& params){
	return std::make_unique<SIN>(params);
}

//COS
COS::COS(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 1)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "COS(x)");
}
COS::~COS(){}
double COS::value() const noexcept
{
	return std::cos(_params[0]->value());
}
std::string COS::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> COS::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<COS>(params);
}

//TAN
TAN::TAN(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 1)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "TAN(x)");
}
TAN::~TAN(){}
double TAN::value() const noexcept
{
	return std::tan(_params[0]->value());
}
std::string TAN::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> TAN::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<TAN>(params);
}

}
}
