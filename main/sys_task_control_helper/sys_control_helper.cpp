/*
 * sys_control_helper.cpp
 *
 *  Created on: 2026年2月11日
 *      Author: r2h
 */
#include "sys_control_helper.hpp"

namespace orb_main
{
sys_control_helper::sys_control_helper(const std::shared_ptr<orb_dlink::sys_control> &sys):__sys_control{sys}
{

}

sys_control_helper::sys_control_helper():__sys_control{nullptr}
{

}

sys_control_helper:: ~sys_control_helper()
{

}
void sys_control_helper::read_remote_request(bool *new_request_arrived, SYS_CONTROL_REQUEST_T *request)
{
	*new_request_arrived = false;
	SYS_CONTROL_RESPONSE_HEAD_T responseHead;
	orb_dlink::CONTROL_SEGMENT_REGION_MASK_T  addr;
	if(__sys_control != nullptr)
	{
		addr.control_mask = 0; addr.control_in = 1;
		__sys_control->device_read((int32_t)addr.control_mask, sizeof(SYS_CONTROL_REQUEST_HEAD_T), (uint8_t*)request);

		addr.control_mask = 0; addr.control_out = 1;
		__sys_control->device_read((int32_t)addr.control_mask, sizeof(SYS_CONTROL_RESPONSE_HEAD_T), (uint8_t*)&responseHead);

		if(request->head.host_handshake_byte != responseHead.device_handshake_byte)
		{
			*new_request_arrived = true;
			addr.control_mask = 0; addr.control_in = 1;
			int32_t length = 0;
			switch(request->head.command)
			{
			case SYS_CONTROL_COMMAND_T::SWITCH_IO_MODE:
				length = sizeof(SYS_CONTROL_REQUEST_HEAD_T) + sizeof(request->swicth_io_mode);
				break;
			default:
				length = sizeof(SYS_CONTROL_REQUEST_T);
			}
			__sys_control->device_read((int32_t)addr.control_mask, length, (uint8_t*)request);
		}
	}
}

void sys_control_helper::write_device_response(const SYS_CONTROL_RESPONSE_T &response)
{
	int32_t length = 0;
	orb_dlink::CONTROL_SEGMENT_REGION_MASK_T addr;
	SYS_CONTROL_REQUEST_HEAD_T requestHead;
	if(__sys_control != nullptr)
	{
		addr.control_mask = 0; addr.control_in = 1;
		__sys_control->device_read((int32_t)addr.control_mask, sizeof(SYS_CONTROL_REQUEST_HEAD_T), (uint8_t*)&requestHead);
		response.head.device_handshake_byte = requestHead.host_handshake_byte;
		addr.control_mask = 0; addr.control_out = 1;
		switch(requestHead.command)
		{
		case SYS_CONTROL_COMMAND_T::SWITCH_IO_MODE:
			length = sizeof(SYS_CONTROL_RESPONSE_HEAD_T);
			break;
		default:
			length = sizeof(SYS_CONTROL_RESPONSE_T);
		}
		__sys_control->device_write((int32_t)addr.control_mask, length, (uint8_t*)&response);
	}
}

void sys_control_helper::bind_to_dLink_system_control_object(const std::shared_ptr<orb_dlink::sys_control> &sys)
{
	__sys_control = sys;
}
}
