/*
 * poly.hpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_ALGORITHM_POLY_HPP_
#define ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_ALGORITHM_POLY_HPP_

#include "../au.hpp"

namespace orb_ilink
{
namespace au
{
class POLY : public arithmetic_unit
{
public:
	POLY(au_parameters& params);
	virtual ~POLY();

	POLY(const POLY&) = delete;
	POLY(POLY&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "POLY";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};
}
}







#endif /* ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_ALGORITHM_POLY_HPP_ */
