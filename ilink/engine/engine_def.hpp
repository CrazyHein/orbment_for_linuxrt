/*
 * engine_def.hpp
 *
 *  Created on: 2026年2月14日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_ENGINE_DEF_HPP_
#define ILINK_ENGINE_ENGINE_DEF_HPP_

#include "../common/error_code.hpp"
#include "../common/exception.hpp"
#include "../common/r_models.hpp"


using namespace orb_common;

namespace orb_ilink
{
typedef enum class ENGINE_OPERATION_MODE: uint32_t
{
	SCROLL_RENDER							= 0x00000001,
	STEP_EVALUATE							= 0x00000002,
	UPDATE_CLOCK							= 0x00000004,
	DEFAULT									= 0x00000007
}ENGINE_OPERATION_MODE_T;

typedef struct ENGINE_STATE
{
	union
	{
		struct
		{
			uint32_t			active 						: 1;
			uint32_t			idle				 		: 1;
			uint32_t			suspended					: 1;
		};
		uint32_t				raw_state_dword;
	};
	ENGINE_STATE()
	{
		raw_state_dword = 0;
		idle = 1;
	}
}ENGINE_STATE_T;

}







#endif /* ILINK_ENGINE_ENGINE_DEF_HPP_ */
