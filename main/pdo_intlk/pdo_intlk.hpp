/*
 * pdo_intlk.hpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */

#ifndef MAIN_PDO_INTLK_PDO_INTLK_HPP_
#define MAIN_PDO_INTLK_PDO_INTLK_HPP_

#include <vector>
#include <memory>

#include "pdo_intlk_def.hpp"

namespace orb_main
{
class pdo_intlk_expr;

class pdo_intlk_element
{
private:
	const int32_t __layer;
public:
	pdo_intlk_element(const std::weak_ptr<pdo_intlk_expr> &root_ptr);
	virtual ~pdo_intlk_element();
	int32_t layer() const noexcept;
	virtual bool value() const noexcept = 0;
	virtual INTLK_LOGIC_ELEMENT_TYPE_T type() const noexcept = 0;
};

inline int32_t pdo_intlk_element::layer() const noexcept{
	return __layer;
}

class pdo_intlk_operand : public pdo_intlk_element
{
public:
	pdo_intlk_operand(const uint16_t* pdo_data_object, uint32_t bit, const std::weak_ptr<pdo_intlk_expr> &root_ptr);
	virtual ~pdo_intlk_operand();
	virtual bool value() const noexcept;
	virtual INTLK_LOGIC_ELEMENT_TYPE_T type() const noexcept;
private:
	const uint16_t* const __pdo_data_object;
	const uint32_t __bit;
	const uint16_t __mask;
};

class pdo_intlk_expr : public pdo_intlk_element
{
public:
	pdo_intlk_expr(INTLK_LOGIC_OPERATOR_T op, const std::weak_ptr<pdo_intlk_expr> &root_ptr);
	virtual ~pdo_intlk_expr();
	virtual bool value() const noexcept;
	virtual INTLK_LOGIC_ELEMENT_TYPE_T type() const noexcept;
	INTLK_LOGIC_OPERATOR_T logic_operator() const noexcept;
	std::vector<std::shared_ptr<pdo_intlk_element>>& logic_elements() noexcept;

private:
	std::vector<std::shared_ptr<pdo_intlk_element>> __logic_elements;
	const INTLK_LOGIC_OPERATOR_T __logic_operator;
};

inline INTLK_LOGIC_OPERATOR_T pdo_intlk_expr::logic_operator() const noexcept{
	return __logic_operator;
}
inline std::vector<std::shared_ptr<pdo_intlk_element>>& pdo_intlk_expr::logic_elements() noexcept{
	return __logic_elements;
}

class pdo_intlk_target
{
public:
	pdo_intlk_target(uint16_t* rx_bit_area);
	virtual ~pdo_intlk_target();
	std::vector<uint32_t>& target_bits() noexcept;
	void reset_target_bits() const noexcept;
	void reset_target_bits(uint16_t* rx_bit_area) const noexcept;
private:
	uint16_t* const __area_ptr;
	std::vector<uint32_t> __bits;
};

inline std::vector<uint32_t>& pdo_intlk_target::target_bits() noexcept{
	return __bits;
}

class pdo_intlk_logic
{
public:
	pdo_intlk_logic(uint32_t attr, const std::shared_ptr<pdo_intlk_target> &target, const std::shared_ptr<pdo_intlk_expr> &statement);
	pdo_intlk_logic(const pdo_intlk_logic&) = delete;
	virtual ~pdo_intlk_logic();
	bool execute() const noexcept;
	bool execute(uint16_t* rx_bit_area) const noexcept;
	uint32_t attr() const noexcept;
private:
	const std::shared_ptr<pdo_intlk_target> __target_ptr;
	const std::shared_ptr<pdo_intlk_expr> __statement_ptr;
	uint32_t __attr;
};

inline uint32_t pdo_intlk_logic::attr() const noexcept{
	return __attr;
}

}
#endif /* MAIN_PDO_INTLK_PDO_INTLK_HPP_ */
