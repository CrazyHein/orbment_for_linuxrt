/*
 * sys_control_helper.hpp
 *
 *  Created on: 2026年2月11日
 *      Author: r2h
 */

#ifndef MAIN_SYS_TASK_CONTROL_HELPER_SYS_CONTROL_HELPER_HPP_
#define MAIN_SYS_TASK_CONTROL_HELPER_SYS_CONTROL_HELPER_HPP_

#include <memory>

#include "sys_control_helper_def.hpp"

namespace orb_main
{
class sys_control_helper
{
public:
	sys_control_helper(const std::shared_ptr<orb_dlink::sys_control> &sys);
	sys_control_helper();
	virtual ~sys_control_helper();

	void read_remote_request(bool *new_request_arrived, SYS_CONTROL_REQUEST_T *request);
	void write_device_response(const SYS_CONTROL_RESPONSE_T &response);
	void bind_to_dLink_system_control_object(const std::shared_ptr<orb_dlink::sys_control> &sys);

private:
	std::shared_ptr<orb_dlink::sys_control> __sys_control;
};
}




#endif /* MAIN_SYS_TASK_CONTROL_HELPER_SYS_CONTROL_HELPER_HPP_ */
