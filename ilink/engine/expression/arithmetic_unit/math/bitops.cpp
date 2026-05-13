/*
 * bitops.cpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */
#include "bitops.hpp"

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

//AND
AND::AND(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "AND(a0,...)");
}
AND::~AND(){}
double AND::value() const noexcept
{
	uint32_t res = _params[0]->value();
	for (auto iter = _params.cbegin() + 1; iter != _params.cend(); ++iter)
		res &= (uint32_t)(*iter)->value();
	return res;
}
std::string AND::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> AND::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<AND>(params);
}

//OR
OR::OR(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "OR(a0,...)");
}
OR::~OR(){}
double OR::value() const noexcept
{
	uint32_t res = _params[0]->value();
	for (auto iter = _params.cbegin() + 1; iter != _params.cend(); ++iter)
		res |= (uint32_t)(*iter)->value();
	return res;
}
std::string OR::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> OR::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<OR>(params);
}

//NOT
NOT::NOT(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 1)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "NOT(a)");
}
NOT::~NOT(){}
double NOT::value() const noexcept
{
	return ~((uint32_t)_params[0]->value());
}
std::string NOT::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> NOT::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<NOT>(params);
}

//XOR
XOR::XOR(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 2)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "XOR(a,b)");
}
XOR::~XOR(){}
double XOR::value() const noexcept
{
	return ((uint32_t)_params[0]->value())^((uint32_t)_params[1]->value());
}
std::string XOR::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> XOR::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<XOR>(params);
}

//NAND
NAND::NAND(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "NAND(a0,...)");
}
NAND::~NAND(){}
double NAND::value() const noexcept
{
	uint32_t res = _params[0]->value();
	for (auto iter = _params.cbegin() + 1; iter != _params.cend(); ++iter)
		res &= (uint32_t)(*iter)->value();
	return ~res;
}
std::string NAND::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> NAND::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<NAND>(params);
}

//NOR
NOR::NOR(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "NOR(a0,...)");
}
NOR::~NOR(){}
double NOR::value() const noexcept
{
	uint32_t res = _params[0]->value();
	for (auto iter = _params.cbegin() + 1; iter != _params.cend(); ++iter)
		res |= (uint32_t)(*iter)->value();
	return ~res;
}
std::string NOR::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> NOR::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<NOR>(params);
}

//ISBITON
ISBITON::ISBITON(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 2)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "ISBITON(a,pos)");
}
ISBITON::~ISBITON(){}
double ISBITON::value() const noexcept
{
	uint32_t pos = ((uint32_t)(_params[1]->value()))%32;
	return (((uint32_t)(_params[0]->value()))&((uint32_t)(1<<pos))) != 0? 1.0 : 0.0;
}
std::string ISBITON::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> ISBITON::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<ISBITON>(params);
}

//ISBITOFF
ISBITOFF::ISBITOFF(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 2)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "ISBITOFF(a,pos)");
}
ISBITOFF::~ISBITOFF(){}
double ISBITOFF::value() const noexcept
{
	uint32_t pos = ((uint32_t)(_params[1]->value()))%32;
	return (((uint32_t)(_params[0]->value()))&((uint32_t)(1<<pos))) == 0? 1.0 : 0.0;
}
std::string ISBITOFF::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> ISBITOFF::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<ISBITOFF>(params);
}

//SETBIT
SETBIT::SETBIT(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 2)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "SETBIT(a,pos)");
}
SETBIT::~SETBIT(){}
double SETBIT::value() const noexcept
{
	uint32_t pos = ((uint32_t)(_params[1]->value()))%32;
	return (((uint32_t)(_params[0]->value()))|((uint32_t)(1<<pos)));
}
std::string SETBIT::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> SETBIT::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<SETBIT>(params);
}

//CLRBIT
CLRBIT::CLRBIT(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 2)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "CLRBIT(a,pos)");
}
CLRBIT::~CLRBIT(){}
double CLRBIT::value() const noexcept
{
	uint32_t pos = ((uint32_t)(_params[1]->value()))%32;
	return (((uint32_t)(_params[0]->value()))&(~(uint32_t)(1<<pos)));
}
std::string CLRBIT::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> CLRBIT::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<CLRBIT>(params);
}

//INVBIT
INVBIT::INVBIT(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() != 2)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "INVBIT(a,pos)");
}
INVBIT::~INVBIT(){}
double INVBIT::value() const noexcept
{
	uint32_t pos = ((uint32_t)(_params[1]->value()))%32;
	if((((uint32_t)(_params[0]->value()))&((uint32_t)(1<<pos))) != 0)
		return (((uint32_t)(_params[0]->value()))&(~(uint32_t)(1<<pos)));
	else
		return (((uint32_t)(_params[0]->value()))|((uint32_t)(1<<pos)));
}
std::string INVBIT::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> INVBIT::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<INVBIT>(params);
}


}
}
