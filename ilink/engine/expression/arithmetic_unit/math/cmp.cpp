/*
 * cmp.cpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */
#include "cmp.hpp"

namespace orb_ilink
{
namespace au
{
//EQU
EQU::EQU(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 6)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "EQU(a,b,p_tol,n_tol,true,false)");
}
EQU::~EQU(){}
double EQU::value() const noexcept
{
	double delta = _params[0]->value() - _params[1]->value();
	return delta >= _params[3]->value() && delta <= _params[2]->value() ? _params[4]->value() : _params[5]->value();
}
std::string EQU::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> EQU::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<EQU>(params);
}

//GTE
GTE::GTE(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 5)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "GTE(a,b,n_tol,true,false)");
}
GTE::~GTE(){}
double GTE::value() const noexcept
{
	double delta = _params[0]->value() - _params[1]->value();
	return delta >= _params[2]->value() ? _params[3]->value() : _params[4]->value();
}
std::string GTE::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> GTE::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<GTE>(params);
}

//GRT
GRT::GRT(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 5)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "GRT(a,b,p_tol,true,false)");
}
GRT::~GRT(){}
double GRT::value() const noexcept
{
	double delta = _params[0]->value() - _params[1]->value();
	return delta > _params[2]->value() ? _params[3]->value() : _params[4]->value();
}
std::string GRT::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> GRT::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<GRT>(params);
}

//LTE
LTE::LTE(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 5)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "LTE(a,b,p_tol,true,false)");
}
LTE::~LTE(){}
double LTE::value() const noexcept
{
	double delta = _params[0]->value() - _params[1]->value();
	return delta <= _params[2]->value() ? _params[3]->value() : _params[4]->value();
}
std::string LTE::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> LTE::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<LTE>(params);
}

//LES
LES::LES(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 5)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "LES(a,b,n_tol,true,false)");
}
LES::~LES(){}
double LES::value() const noexcept
{
	double delta = _params[0]->value() - _params[1]->value();
	return delta < _params[2]->value() ? _params[3]->value() : _params[4]->value();
}
std::string LES::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> LES::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<LES>(params);
}

}
}
