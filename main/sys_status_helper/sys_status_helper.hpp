/*
 * sys_status_helper.hpp
 *
 *  Created on: 2026年2月11日
 *      Author: r2h
 */

#ifndef MAIN_SYS_STATUS_HELPER_SYS_STATUS_HELPER_HPP_
#define MAIN_SYS_STATUS_HELPER_SYS_STATUS_HELPER_HPP_

#include <memory>

#include "../../dlink/memory/sys_info.hpp"

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"


using namespace orb_common;

namespace orb_main
{
class sys_status_helper
{
public:
	sys_status_helper(const std::shared_ptr<orb_dlink::sys_info> &status);
	sys_status_helper();
	virtual ~sys_status_helper();

	uint32_t read_system_status_code();
	void write_system_status_code(uint32_t code);
	void bind_to_dLink_system_info_object(const std::shared_ptr<orb_dlink::sys_info> &status);
private:
	std::shared_ptr<orb_dlink::sys_info> __sys_status;
};

}


#endif /* MAIN_SYS_STATUS_HELPER_SYS_STATUS_HELPER_HPP_ */
