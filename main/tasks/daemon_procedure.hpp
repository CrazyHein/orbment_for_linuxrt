/*
 * daemon_procedure.hpp
 *
 *  Created on: 2026年6月5日
 *      Author: r2h
 */

#ifndef MAIN_TASKS_DAEMON_PROCEDURE_HPP_
#define MAIN_TASKS_DAEMON_PROCEDURE_HPP_

#include <pthread.h>
#include <semaphore.h>
#include <exception>
#include <stdexcept>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"

#include "io_control_def.hpp"

using namespace orb_common;

namespace orb_main
{
class daemon_procedure
{
typedef enum class master_loopback_value: int32_t
{
	continue_to_run 						=  0,
	request_to_exit							= -1,
	wait_for_start_signal					= -2
}master_loopback_value_t;

struct mutual_exclusion_accessor
{
	pthread_mutex_t __access_guard{};
	sem_t __init_guard{};

	std::exception_ptr __init_exception_ptr{};

	master_loopback_value_t master_loopback{master_loopback_value_t::wait_for_start_signal};

	async_proc_parameters sw_in_parameters, slv_in_parameters;
	async_proc_parameters sw_out_parameters, slv_out_parameters;;

	std::vector<std::tuple<PDO_INDEX_T, void*>> in_pdos;
	std::vector<std::tuple<PDO_INDEX_T, void*>> out_pdos;

	DAEMON_INIT __proc_init{nullptr};
	DAEMON_PROCEDURE __proc_body{nullptr};
	DAEMON_CLEAN __proc_clean{nullptr};

	mutual_exclusion_accessor(const std::shared_ptr<pdo_manager> &pdos, std::string_view name,
			const async_proc_io_registry &in, const async_proc_io_registry &out, DAEMON_INIT init, DAEMON_PROCEDURE body, DAEMON_CLEAN clean);
	~mutual_exclusion_accessor();
	void __clean();

	bool slave_init();
	std::exception_ptr master_wait_for_slave_to_be_ready();
	void master_exchange_with_slave(master_loopback_value_t master);
	master_loopback_value_t slave_operation();
	void slave_clean();
};

public:
	daemon_procedure(const std::shared_ptr<pdo_manager> &pdos,
			const std::string& name, DAEMON_INIT proc_init, DAEMON_PROCEDURE proc_body,  DAEMON_CLEAN proc_clean,
			const async_proc_io_registry &in, const async_proc_io_registry &out,
			uint32_t expected_execution_ms, int32_t priority, const std::shared_ptr<orb_dlink::task_info> &task_info);
	virtual ~daemon_procedure();

	void operate();

	const std::string name;

private:
	mutual_exclusion_accessor __accessor;

	pthread_t __daemon_proc_handle{0};
	static void* __daemon_proc_routine(void *param);

	const uint32_t __expected_execution_ms;
	int	__tfd_for_daemon{-1};

	orb_dlink::SEGMENT_TASK_INFO_ITEM_T __task_info{};
	std::shared_ptr<orb_dlink::task_info> __dl_task_info_ptr{nullptr};
	bool __initial_invoke{true};
	timespec __last_invoke_ticks{};
	timespec __min_delta{std::numeric_limits<decltype(timespec::tv_sec)>::max(), std::numeric_limits<decltype(timespec::tv_nsec)>::max()};
	timespec __max_delta{std::numeric_limits<decltype(timespec::tv_sec)>::min(), std::numeric_limits<decltype(timespec::tv_nsec)>::min()};

	void __operate(master_loopback_value_t master_loopback);

	void __clean();

};



}
#endif /* MAIN_TASKS_DAEMON_PROCEDURE_HPP_ */
