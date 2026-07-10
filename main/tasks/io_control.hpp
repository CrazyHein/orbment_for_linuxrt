/*
 * io_control.hpp
 *
 *  Created on: 2026年2月20日
 *      Author: r2h
 */

#ifndef MAIN_TASKS_IO_CONTROL_HPP_
#define MAIN_TASKS_IO_CONTROL_HPP_


#include "io_control_def.hpp"
#include "async_procedure.hpp"
#include "daemon_procedure.hpp"
#include "../../dlink/server/server.hpp"
#include "../sys_status_helper/sys_status_helper.hpp"
#include "../sys_task_control_helper/sys_control_helper.hpp"
#include "../device_helper/device_helper.hpp"
#include "../user_parameters.hpp"
#include "../../ilink/protocol/server.hpp"
#include "../../slmp/server/server.hpp"

using namespace orb_parameters;

namespace orb_main
{
class io_control:  public std::enable_shared_from_this<io_control>
{
public:
	io_control(const startup_parameters &param, const char* variable_catalogue, const char* io_list,
				LOCAL_DEVICE_INIT local_dev_init, REMOTE_DEVICE_INIT remote_dev_init, USER_IO_PRE_PROCESS io_pre_process, USER_IO_PROCESS io_process,
				CPU_SET io_scan_set, CPU_SET others_set, CPU_SET default_set, const std::shared_ptr<abstract_logger> &logger_ptr);
	virtual ~io_control();
	void start();
	void stop();

	uint16_t w_batch_read_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept;
	uint16_t w_batch_write_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept;
	uint16_t w_block_read(orb_slmp::memory_block_t *blks, size_t num_of_blks) noexcept;
	uint16_t w_block_write(orb_slmp::memory_block_t *blks, size_t num_of_blks) noexcept;

	uint16_t d_batch_read_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept;
	uint16_t d_batch_write_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept;
	uint16_t d_block_read(orb_slmp::memory_block_t *blks, size_t num_of_blks) noexcept;
	uint16_t d_block_write(orb_slmp::memory_block_t *blks, size_t num_of_blks) noexcept;

	void register_async_procedure(const std::string& name, ASYNC_INIT proc_init, ASYNC_PROCEDURE proc_body, ASYNC_CLEAN proc_clean,
			const async_proc_io_registry &in, const async_proc_io_registry &out,
			uint32_t expected_sync_cycles, int32_t priority);
	void register_daemon_procedure(const std::string& name, DAEMON_INIT proc_init, DAEMON_PROCEDURE proc_body, DAEMON_CLEAN proc_clean,
			const async_proc_io_registry &in, const async_proc_io_registry &out,
			uint32_t expected_execution_ms, int32_t priority);

	static void static_c_async_regist_event(void* handle, error_classification_t cls, int32_t code, const std::string_view source, const std::string_view msg) noexcept;

private:
	static constexpr size_t 								__io_image_align = __STDCPP_DEFAULT_NEW_ALIGNMENT__  > device_io_helper::expected_io_image_alignment ?  __STDCPP_DEFAULT_NEW_ALIGNMENT__  : device_io_helper::expected_io_image_alignment;
	std::shared_ptr<abstract_logger>						__logger;
	ORBMENT_FUNCTION_MASK_T									__orbment_function{};
	CPU_CFG_T 												__cpu_configuration{};
	DEVICE_IO_SCAN_CFG_T 									__io_scan_task_configuration{};
	DEVICE_CONTROL_CFG_T 									__dev_control_task_configuration{};
	DLINK_SERVER_CFG_T 										__dlink_server_configuration{};
	RLINK_SERVER_CFG_T 										__rlink_server_configuration{};
	ILINK_SERVER_CFG_T 										__ilink_server_configuration{};
	SLMP_SERVER_CFG_T										__slmp_server_configuration{};
	int32_t													__io_scan_task_timer_idx{};
	int32_t													__device_control_task_timer_idx{};

	IO_SCAN_MODE_T											__scan_mode{IO_SCAN_MODE_T::LOCAL};

	std::shared_ptr<local_device_vector> 					__locals_ptr{};
	std::shared_ptr<remote_device_vector> 					__remotes_ptr{};

	std::shared_ptr<orb_dlink::sys_info> 					__dl_sys_info_ptr{};
	std::shared_ptr<orb_dlink::task_info> 					__dl_task_info_ptr{};
	std::shared_ptr<orb_dlink::device_io>					__dl_device_io_ptr{};
	std::shared_ptr<orb_dlink::sys_control> 				__dl_sys_control_ptr{};
	std::shared_ptr<orb_dlink::task_control> 				__dl_task_control_ptr{};
	std::shared_ptr<orb_dlink::user_io> 					__dl_user_io_ptr{};

	std::shared_ptr<orb_slmp::d_registers>					__dev_d_ptr{};
	std::shared_ptr<orb_slmp::d_registers>					__dev_w_ptr{};
	built_in_block_registers								__dev_registers{};
	std::shared_ptr<pdo_manager> 							__pdo_manager_ptr{};

//	pthread_mutex_t											__device_io_scan_task_mutex{};
//	pthread_mutex_t											__device_control_task_mutex{};

	pthread_mutex_t											__io_control_op_mutex{};
	static void		 										__start_periodic_task1(void *(*__start_routine) (void *), void* param, const char* name, timer_t &timerid, pthread_t &handle, uint32_t period, int32_t priority, int32_t sig_idx);
	static void												__stop_periodic_task1(pthread_t &handle, timer_t &timerid, std::atomic<bool> &flag);
	timer_t													__timer_for_io_scan{};
	timer_t													__timer_for_device_control{};
	static void		 										__start_periodic_task2(void *(*__start_routine) (void *), void* param, const char* name, int &timerfd, pthread_t &handle, uint32_t period, int32_t priority);
	static void												__stop_periodic_task2(pthread_t &handle, int &timerfd, std::atomic<bool> &flag);
	int														__tfd_for_io_scan{-1};
	int														__tfd_for_device_control{-1};
	pthread_t 												__io_scan_task_handle{};
	pthread_t 												__device_control_task_handle{};
	static void* 											__io_scan_routine(void *param);
	static void* 											__device_control_routine(void *param);
	std::atomic<bool> 										__io_scan_stop_flag{false};
	std::atomic<bool> 										__device_control_stop_flag{false};
	bool													__io_control_running{false};

	sys_status_helper										__sys_status_helper;
	sys_control_helper										__sys_control_helper;
	std::shared_ptr<device_helper_vector>					__device_helpers;

	orb_dlink::SEGMENT_TASK_INFO_ITEM_T						__task_info_item_for_ioscan{};
	orb_dlink::SEGMENT_TASK_INFO_ITEM_T						__task_info_item_for_devctrl{};

	std::vector<uint8_t*>									__local_process_in_vector{};
	std::vector<uint8_t*>									__local_process_out_vector{};

	std::unique_ptr<orb_dlink::remote_server>				__dl_remote_server;
	std::shared_ptr<orb_ilink::engine>						__rcp_engine;
	std::unique_ptr<orb_ilink::protocol_server>				__il_remote_server;

	std::unique_ptr<orb_slmp::server> 						__slmp_server;

	cpu_set_t 												__io_scan_cpuset;
	cpu_set_t												__others_cpuset;
	cpu_set_t												__default_cpuset;

	void __clean() noexcept;
	void __driver_initialize();
	void __driver_cleanup() noexcept;
	inline static thread_local bool __driver_ready{false};

protected:
	LOCAL_DEVICE_INIT _local_dev_init_routine{};
	REMOTE_DEVICE_INIT _remote_dev_init_routine{};
	USER_IO_PRE_PROCESS _user_io_pre_process_routine{};
	USER_IO_PROCESS _user_io_process_routine{};
	std::map<std::string, std::unique_ptr<async_procedure>> _async_procedures;
	std::map<std::string, std::unique_ptr<daemon_procedure>> _daemon_procedures;
	virtual void _do_io_safe_state(void *param) noexcept;
	virtual void _do_io_scan(const timespec &time);
	virtual void _do_device_control(void *param);
	virtual void _do_process_control(uint32_t us, uint32_t ms, uint32_t cycles,
			uint32_t period_smp, uint32_t period_max,uint32_t period_min,
			uint32_t duty_smp, uint32_t duty_max,uint32_t duty_min);
};
}

#endif /* MAIN_TASKS_IO_CONTROL_HPP_ */
