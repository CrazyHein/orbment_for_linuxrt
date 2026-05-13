/*
 * object_ref.hpp
 *
 *  Created on: 2026年3月7日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_OBJECT_REF_HPP_
#define ILINK_ENGINE_EXPRESSION_OBJECT_REF_HPP_

#include "operand.hpp"
#include "../../context.hpp"

namespace orb_ilink
{
class object_reference : public operand
{
public:
	explicit object_reference(uint32_t idx, context &ctx);
	explicit object_reference(const char* string, context &ctx);
	virtual ~object_reference();

	object_reference(const object_reference&) = delete;
	object_reference(object_reference&&) = delete;
	object_reference& operator=(const object_reference&) = delete;
	object_reference& operator=(object_reference&&) = delete;

	virtual ELEMENT_TYPE_T type() const noexcept override;
	virtual std::string to_string() const override;
	virtual double value() const noexcept override;
	virtual void assign(const operand&) noexcept override;
	virtual void assign(double) noexcept override;

	static bool data_type_is_supported(orb_main::PDO_INDEX_T &idx) noexcept;
	static bool is_object_reference_pattern(const char* str) noexcept;

private:
	uint32_t __object_idx;
	static pattern __pattern;
	orb_main::PDO_AREA_T __pdo_area;
	orb_main::PDO_INDEX_T __pdo_idx;
	uint8_t* __pdo_ptr;

};



}
#endif /* ILINK_ENGINE_EXPRESSION_OBJECT_REF_HPP_ */
