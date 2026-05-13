/*
 * sys_status_helper.cpp
 *
 *  Created on: 2026年2月11日
 *      Author: r2h
 */
#include "sys_status_helper.hpp"

namespace orb_main
{
sys_status_helper::sys_status_helper():__sys_status(nullptr)
{

}

sys_status_helper::sys_status_helper(const std::shared_ptr<orb_dlink::sys_info> &status):__sys_status(status)
{

}

sys_status_helper::~sys_status_helper()
{}

void sys_status_helper::bind_to_dLink_system_info_object(const std::shared_ptr<orb_dlink::sys_info> &status)
{
	__sys_status = status;
}

uint32_t sys_status_helper::read_system_status_code()
{
	uint32_t status = 0;
	if(__sys_status)
	{
		auto start = (uintptr_t)&(((orb_dlink::SEGMENT_SYS_INFO_T*)0)->remote_system_status.status_code);
		__sys_status->device_read((int32_t)start, sizeof(uint32_t), (uint8_t*)&status);
	}
	return status;
}

void sys_status_helper::write_system_status_code(uint32_t code)
{
	if(__sys_status)
	{
		auto start = (uintptr_t)&(((orb_dlink::SEGMENT_SYS_INFO_T*)0)->remote_system_status.status_code);
		__sys_status->device_write((int32_t)start, sizeof(uint32_t), (uint8_t*)&code);
	}
}




}
