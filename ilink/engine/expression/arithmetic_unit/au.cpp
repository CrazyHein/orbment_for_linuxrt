/*
 * au.cpp
 *
 *  Created on: 2026年3月6日
 *      Author: r2h
 */
#include "au.hpp"
#include "./math/trigonometry.hpp"
#include "./math/mod.hpp"
#include "./math/cmp.hpp"
#include "./math/bitops.hpp"
#include "./algorithm/common.hpp"
#include "./algorithm/statistics.hpp"
#include "./algorithm/poly.hpp"
#include "./debug/trace.hpp"

namespace orb_ilink
{
std::map<std::string, au_maker> arithmetic_unit::_aus{
	{au::SIN::TAG, 			au::SIN::MAKE},
	{au::COS::TAG, 			au::COS::MAKE},
	{au::TAN::TAG, 			au::TAN::MAKE},

	{au::MOD::TAG, 			au::MOD::MAKE},
	{au::ABS::TAG,  		au::ABS::MAKE},

	{au::MAX::TAG, 			au::MAX::MAKE},
	{au::MIN::TAG, 			au::MIN::MAKE},
	{au::SUM::TAG, 			au::SUM::MAKE},
	{au::MEAN::TAG, 		au::MEAN::MAKE},
	{au::STDEV::TAG, 		au::STDEV::MAKE},
	{au::DMEAN::TAG, 		au::DMEAN::MAKE},
	{au::DSTDEV::TAG, 		au::DSTDEV::MAKE},

	{au::INRANGE::TAG, 		au::INRANGE::MAKE},
	{au::DIFF::TAG, 		au::DIFF::MAKE},

	{au::POLY::TAG, 		au::POLY::MAKE},

	{au::EQU::TAG, 			au::EQU::MAKE},
	{au::GTE::TAG,  		au::GTE::MAKE},
	{au::GRT::TAG, 			au::GRT::MAKE},
	{au::LTE::TAG, 			au::LTE::MAKE},
	{au::LES::TAG, 			au::LES::MAKE},

	{au::AND::TAG, 			au::AND::MAKE},
	{au::OR::TAG, 			au::OR::MAKE},
	{au::XOR::TAG, 			au::XOR::MAKE},
	{au::NAND::TAG, 		au::NAND::MAKE},
	{au::NOR::TAG, 			au::NOR::MAKE},
	{au::NOT::TAG, 			au::NOT::MAKE},

	{au::ISBITON::TAG, 		au::ISBITON::MAKE},
	{au::ISBITOFF::TAG, 	au::ISBITOFF::MAKE},
	{au::SETBIT::TAG, 		au::SETBIT::MAKE},
	{au::CLRBIT::TAG, 		au::CLRBIT::MAKE},
	{au::INVBIT::TAG, 		au::INVBIT::MAKE},

	{au::TRACE::TAG, 		au::TRACE::MAKE},
	{au::CTRACE::TAG, 		au::CTRACE::MAKE}
};

arithmetic_unit::arithmetic_unit(au_parameters &params): _params(params)
{

}

arithmetic_unit::~arithmetic_unit(){}


std::unique_ptr<arithmetic_unit> arithmetic_unit::MAKE_AU(const char* name, context &ctx, au_parameters &params)
{
	if(_aus.find(name) != _aus.end())
		return std::move(_aus[name](ctx, params));
	throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_UNKNOWN_SPRITE, name);
}

std::string arithmetic_unit::to_string() const
{
	std::stringstream temp;
	temp << name() << "(";
	for (auto iter = _params.begin(); iter != _params.end(); ++iter)
	{
		temp << (*iter)->to_string();
		if (iter + 1 == _params.end())
			temp << ")";
		else
			temp << ",";
	}
	return temp.str();
}

}
