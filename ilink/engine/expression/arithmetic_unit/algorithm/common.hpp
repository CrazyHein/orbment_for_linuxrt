/*
 * common.hpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_ALGORITHM_COMMON_HPP_
#define ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_ALGORITHM_COMMON_HPP_

#include "../au.hpp"
#include "statistics.hpp"

namespace orb_ilink
{
namespace au
{
class INRANGE : public arithmetic_unit
{
public:
	INRANGE(au_parameters& params);
	virtual ~INRANGE();

	INRANGE(const INRANGE&) = delete;
	INRANGE(INRANGE&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "INRANGE";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class DIFF : public arithmetic_unit
{
public:
	DIFF(au_parameters& params);
	virtual ~DIFF();

	DIFF(const DIFF&) = delete;
	DIFF(DIFF&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "DIFF";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);

private:
	MAX __max;
	MIN __min;
};


}
}







#endif /* ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_ALGORITHM_COMMON_HPP_ */
