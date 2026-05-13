/*
 * r_analog_device_def.hpp
 *
 *  Created on: 2026年2月4日
 *      Author: r2h
 */

#ifndef RDEVICES_ANALOG_R_ANALOG_DEVICE_DEF_HPP_
#define RDEVICES_ANALOG_R_ANALOG_DEVICE_DEF_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"


using namespace orb_common;

namespace orb_devices
{
typedef union R_A_DEV_CHANNEL_MASK
{
	struct
	{
		uint8_t	channel_0 : 1;
		uint8_t	channel_1 : 1;
		uint8_t	channel_2 : 1;
		uint8_t	channel_3 : 1;
		uint8_t	channel_4 : 1;
		uint8_t	channel_5 : 1;
		uint8_t	channel_6 : 1;
		uint8_t	channel_7 : 1;
	};
	uint8_t mask_value;
}R_A_DEV_CHANNEL_MASK_T;
}





#endif /* RDEVICES_ANALOG_R_ANALOG_DEVICE_DEF_HPP_ */
