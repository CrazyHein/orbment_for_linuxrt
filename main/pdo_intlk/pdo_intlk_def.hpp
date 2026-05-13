/*
 * pdo_intlk_def.hpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */

#ifndef MAIN_PDO_INTLK_PDO_INTLK_DEF_HPP_
#define MAIN_PDO_INTLK_PDO_INTLK_DEF_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"


using namespace orb_common;

namespace orb_main
{
typedef enum class INTLK_LOGIC_ELEMENT_TYPE
{
	OPERAND					= 0x01,
	EXPRESSION				= 0x02
}INTLK_LOGIC_ELEMENT_TYPE_T;

typedef enum class INTLK_LOGIC_OPERATOR
{
	AND						= 0x01,
	OR						= 0x02,
	NOT						= 0x10,
	XOR						= 0x03,
	NAND					= 0x11,
	NOR						= 0x12,
}INTLK_LOGIC_OPERATOR_T;


}
#endif /* MAIN_PDO_INTLK_PDO_INTLK_DEF_HPP_ */
