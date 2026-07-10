/*
 * io_control_def.hpp
 *
 *  Created on: 2026年2月20日
 *      Author: r2h
 */

#ifndef MAIN_TASKS_IO_CONTROL_DEF_HPP_
#define MAIN_TASKS_IO_CONTROL_DEF_HPP_

#include <optional>
#include <bits/cpu-set.h>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"
#include "../../common/ip_models.hpp"

#include "../pdo_manager/pdo_manager.hpp"
#include "../pdo_manager/pdo_assistant.hpp"
#include "../device_helper/device_helper.hpp"
#include "../../dlink/memory/sys_info.hpp"
#include "../../dlink/memory/task_info.hpp"
#include "../../dlink/memory/user_io.hpp"
#include "../../dlink/memory/device_io.hpp"
#include "../../dlink/memory/control_io.hpp"
#include "../logger/abstract_logger.hpp"

using namespace orb_common;

namespace orb_main
{
typedef std::shared_ptr<orb_devices::r_base_device> local_device_ptr;
typedef std::vector<local_device_ptr> local_device_vector;
typedef std::shared_ptr<orb_peripheral::ip_base_device> remote_device_ptr;
typedef std::vector<remote_device_ptr> remote_device_vector;
typedef std::shared_ptr<device_io_helper> device_helper_ptr;
typedef std::vector<device_helper_ptr> device_helper_vector;

typedef std::vector<std::tuple<PDO_INDEX_T, uint32_t, std::unique_ptr<uint8_t[]>>> async_proc_parameters;
typedef std::vector<std::tuple<PDO_AREA_T, DEVICE_SIDE_DATA_TYPE_T, std::string>> async_proc_io_registry;

typedef std::map<std::string, std::shared_ptr<orb_slmp::d_registers>> built_in_block_registers;

typedef void (*LOCAL_DEVICE_INIT)(		const std::shared_ptr<local_device_vector> &locals_ptr,
										const std::shared_ptr<orb_dlink::sys_info> &sys_info_ptr, const std::shared_ptr<orb_dlink::task_info> &task_info_ptr, const std::shared_ptr<orb_dlink::user_io> &user_io_ptr,
										const std::shared_ptr<pdo_assistant> &pdo_ptr, const built_in_block_registers &registers,
										const std::shared_ptr<abstract_logger> &logger_ptr);


typedef void (*REMOTE_DEVICE_INIT)(		const std::shared_ptr<remote_device_vector> &remotes_ptr,
										const std::shared_ptr<orb_dlink::sys_info> &sys_info_ptr, const std::shared_ptr<orb_dlink::task_info> &task_info_ptr, const std::shared_ptr<orb_dlink::user_io> &user_io_ptr,
										const std::shared_ptr<pdo_assistant> &pdo_ptr, const built_in_block_registers &registers,
										const std::shared_ptr<abstract_logger> &logger_ptr);

typedef void (*USER_IO_PRE_PROCESS)(uint32_t us, uint32_t ms, uint32_t cycles, uint32_t period_smp, uint32_t period_max,uint32_t period_min);
typedef void (*USER_IO_PROCESS)(uint32_t us, uint32_t ms, uint32_t cycles, uint32_t period_smp, uint32_t period_max,uint32_t period_min);

typedef void (*ASYNC_PROCEDURE)(uint32_t us, uint32_t ms, uint32_t cycles, uint32_t num_of_invokes,
								uint32_t period_smp, uint32_t period_max, uint32_t period_min,
								const async_proc_parameters &in, const async_proc_parameters &out) noexcept;

typedef void (*ASYNC_INIT)(const async_proc_parameters &in, const async_proc_parameters &out);
typedef void (*ASYNC_CLEAN)() noexcept;

typedef void (*DAEMON_PROCEDURE)(const async_proc_parameters &in, const async_proc_parameters &out) noexcept;
typedef void (*DAEMON_INIT)(const async_proc_parameters &in, const async_proc_parameters &out);
typedef void (*DAEMON_CLEAN)() noexcept;

typedef struct async_proc_configuration
{
	std::string name;
	ASYNC_INIT proc_init;
	ASYNC_PROCEDURE proc_body;
	ASYNC_CLEAN proc_clean;
	async_proc_io_registry in;
	async_proc_io_registry out;
	uint32_t expected_sync_cycles;
	std::optional<uint32_t> expected_sync_ms;
	int32_t priority;
}async_proc_configuration_t;

typedef struct daemon_proc_configuration
{
	std::string name;
	DAEMON_INIT proc_init;
	DAEMON_PROCEDURE proc_body;
	DAEMON_CLEAN proc_clean;
	async_proc_io_registry in;
	async_proc_io_registry out;
	uint32_t expected_execution_ms;
	int32_t priority;
}daemon_proc_configuration_t;

typedef void (*CPU_SET)(cpu_set_t &set);
}







#endif /* MAIN_TASKS_IO_CONTROL_DEF_HPP_ */
