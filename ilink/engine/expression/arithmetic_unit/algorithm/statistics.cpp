/*
 * statistics.cpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */
#include <cmath>
#include <numeric>
#include "statistics.hpp"

namespace orb_ilink
{
namespace au
{
//MAX
MAX::MAX(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "MAX(n...)");
}
MAX::~MAX(){}
double MAX::value() const noexcept
{
	if(_params.size() == 1)
		return _params[0]->value();
	else
	{
		double max = _params[0]->value();
		for (auto iter = _params.cbegin() + 1; iter != _params.cend(); ++iter)
			max = std::max<double>(max, (*iter)->value());
		return max;
	}
}
std::string MAX::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> MAX::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<MAX>(params);
}

//MIN
MIN::MIN(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "MIN(n...)");
}
MIN::~MIN(){}
double MIN::value() const noexcept
{
	if(_params.size() == 1)
		return _params[0]->value();
	else
	{
		double min = _params[0]->value();
		for (auto iter = _params.cbegin() + 1; iter != _params.cend(); ++iter)
			min = std::min<double>(min, (*iter)->value());
		return min;
	}
}
std::string MIN::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> MIN::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<MIN>(params);
}

//SUM
SUM::SUM(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "SUM(n...)");
}
SUM::~SUM(){}
double SUM::value() const noexcept
{
	return std::accumulate(_params.cbegin(), _params.cend(), 0.0,
			[](const double sum, const std::unique_ptr<expression>& e){return sum + e->value();});
}
std::string SUM::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> SUM::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<SUM>(params);
}

//MEAN
MEAN::MEAN(au_parameters& params): arithmetic_unit(params), __sum(params)
{
	if(_params.size() == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "MEAN(n...)");
}
MEAN::~MEAN(){}
double MEAN::value() const noexcept
{
	return __sum.value()/_params.size();
}
std::string MEAN::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> MEAN::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<MEAN>(params);
}

//DMEAN
DMEAN::DMEAN(au_parameters& params): arithmetic_unit(params)
{
	if(_params.size() == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "DMEAN(n...)");
}
DMEAN::~DMEAN(){}
double DMEAN::value() const noexcept
{
	int32_t n = 0;
	return std::accumulate(_params.cbegin() + 1, _params.cend(), _params[0]->value(),
			[&n](const double sum, const std::unique_ptr<expression>& e) { n++; return sum + (e->value() - sum) / (n + 1); });
}
std::string DMEAN::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> DMEAN::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<DMEAN>(params);
}

//STDEV
STDEV::STDEV(au_parameters& params): arithmetic_unit(params), __mean(params)
{
	if(_params.size() < 2)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "STDEV(n0,n1...)");
}
STDEV::~STDEV(){}
double STDEV::value() const noexcept
{
	double mean = __mean.value();
	double sum = std::accumulate(_params.cbegin(), _params.cend(), 0.0,
			[mean](const double sum, const std::unique_ptr<expression>& e){return sum + std::pow(e->value() - mean, 2);});

	return std::sqrt(sum/(_params.size() - 1));
}
std::string STDEV::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> STDEV::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<STDEV>(params);
}

//DSTDEV
DSTDEV::DSTDEV(au_parameters& params): arithmetic_unit(params), __dmean(params)
{
	if(_params.size() < 2)
		throw orbment_ex(error_classification_t::orbment, ILINK_EXPR_INVALID_SPRITE_PARAMS, "DSTDEV(n0,n1...)");
}
DSTDEV::~DSTDEV(){}
double DSTDEV::value() const noexcept
{
	double mean = __dmean.value();
	int32_t n = 0;
	auto dev = std::accumulate(_params.cbegin() + 1, _params.cend(), std::pow(_params[0]->value() - mean, 2),
			[&n, mean](const double sum, const std::unique_ptr<expression>& e) { n++; return sum + (std::pow(e->value() - mean, 2) - sum) / (n + 1); });

	return sqrt(dev * ((double)_params.size() /(double)(_params.size() - 1)));

//	double sum = 0.0;
//	for (auto iter = _params.cbegin(); iter != _params.cend(); ++iter)
//	{
//		double d = (*iter)->value();
//		sum += (d - mean)*(d- mean);
//	}
//	return sqrt(sum/(_params.size() - 1));
}
std::string DSTDEV::name() const noexcept{
	return TAG;
}
std::unique_ptr<arithmetic_unit> DSTDEV::MAKE(context& ctx, au_parameters& params){
	return std::make_unique<DSTDEV>(params);
}

}
}
