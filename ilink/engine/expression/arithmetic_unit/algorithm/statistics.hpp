/*
 * statistics.hpp
 *
 *  Created on: 2026年3月10日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_ALGORITHM_STATISTICS_HPP_
#define ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_ALGORITHM_STATISTICS_HPP_

#include "../au.hpp"

namespace orb_ilink
{
namespace au
{
class MAX : public arithmetic_unit
{
public:
	MAX(au_parameters& params);
	virtual ~MAX();

	MAX(const MAX&) = delete;
	MAX(MAX&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "MAX";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class MIN : public arithmetic_unit
{
public:
	MIN(au_parameters& params);
	virtual ~MIN();

	MIN(const MIN&) = delete;
	MIN(MIN&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "MIN";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class SUM : public arithmetic_unit
{
public:
	SUM(au_parameters& params);
	virtual ~SUM();

	SUM(const SUM&) = delete;
	SUM(SUM&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "SUM";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class MEAN : public arithmetic_unit
{
public:
	MEAN(au_parameters& params);
	virtual ~MEAN();

	MEAN(const MEAN&) = delete;
	MEAN(MEAN&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "MEAN";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
private:
	SUM __sum;
};

class DMEAN : public arithmetic_unit
{
public:
	DMEAN(au_parameters& params);
	virtual ~DMEAN();

	DMEAN(const DMEAN&) = delete;
	DMEAN(DMEAN&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "DMEAN";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
};

class STDEV : public arithmetic_unit
{
public:
	STDEV(au_parameters& params);
	virtual ~STDEV();

	STDEV(const STDEV&) = delete;
	STDEV(STDEV&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "STDEV";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
private:
	MEAN __mean;
};

class DSTDEV : public arithmetic_unit
{
public:
	DSTDEV(au_parameters& params);
	virtual ~DSTDEV();

	DSTDEV(const DSTDEV&) = delete;
	DSTDEV(DSTDEV&&) = delete;

	virtual double value() const noexcept override;
	virtual std::string name() const noexcept override;
	static const constexpr char* TAG = "DSTDEV";
	static std::unique_ptr<arithmetic_unit> MAKE(context& ctx, au_parameters& params);
private:
	DMEAN __dmean;
};
}
}






#endif /* ILINK_ENGINE_EXPRESSION_ARITHMETIC_UNIT_ALGORITHM_STATISTICS_HPP_ */
