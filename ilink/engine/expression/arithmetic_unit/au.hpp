/*
 * au.hpp
 *
 *  Created on: 2026年3月6日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_AU_HPP_
#define ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_AU_HPP_

#include <memory>

#include "../expression.hpp"

namespace orb_ilink
{
class expression;
class arithmetic_unit;

typedef const std::vector<std::unique_ptr<expression>> au_parameters;
typedef std::unique_ptr<arithmetic_unit> (*au_maker)(context &ctx, au_parameters& params);

class arithmetic_unit
{
public:
	static std::unique_ptr<arithmetic_unit> MAKE_AU(const char* name, context &ctx, au_parameters &params);
public:
	arithmetic_unit(au_parameters &params);
	virtual ~arithmetic_unit();

	arithmetic_unit(const arithmetic_unit&) = delete;
	arithmetic_unit(arithmetic_unit&&) = delete;
	arithmetic_unit& operator=(const arithmetic_unit&) = delete;
	arithmetic_unit& operator=(arithmetic_unit&&) = delete;

	virtual double value() const noexcept = 0;
	virtual std::string name() const noexcept = 0;
	std::string to_string() const;

protected:
	au_parameters &_params;
	static std::map<std::string, au_maker> _aus;
};


}



#endif /* ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_AU_HPP_ */
