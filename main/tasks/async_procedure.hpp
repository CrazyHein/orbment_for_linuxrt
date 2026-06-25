/*
 * async_procedure.hpp
 *
 *  Created on: 2026年4月21日
 *      Author: r2h
 */

#ifndef MAIN_TASKS_ASYNC_PROCEDURE_HPP_
#define MAIN_TASKS_ASYNC_PROCEDURE_HPP_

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
class async_procedure
{
typedef enum class master_loopback_value: int32_t
{
	continue_to_run 						=  0,
	request_to_exit							= -1,

}master_loopback_value_t;

struct synchronizer
{
//	pthread_mutex_t sync{};
//	pthread_mutex_t sync_in{};
//	pthread_mutex_t sync_out{};
//	pthread_cond_t condition_in{};
//	pthread_cond_t condition_out{};
	sem_t __in_guard{};
	sem_t __out_guard{};
	sem_t __init_guard{};

	std::exception_ptr __init_exception_ptr{};

	uint32_t us{}, ms{}, cycles{}, num_of_invokes{}, period_smp{}, period_max{}, period_min{};
	master_loopback_value_t master_loopback{};

	async_proc_parameters in_parameters;
	async_proc_parameters out_parameters;

	std::vector<std::tuple<PDO_INDEX_T, void*>> in_pdos;
	std::vector<std::tuple<PDO_INDEX_T, void*>> out_pdos;

	ASYNC_INIT __proc_init{nullptr};
	ASYNC_PROCEDURE __proc_body{nullptr};
	ASYNC_CLEAN __proc_clean{nullptr};

	synchronizer(const std::shared_ptr<pdo_manager> &pdos, std::string_view name,
			const async_proc_io_registry &in, const async_proc_io_registry &out, ASYNC_INIT init, ASYNC_PROCEDURE body, ASYNC_CLEAN clean);
	~synchronizer();
	void __clean();


	bool slave_init();
	std::exception_ptr master_wait_for_slave_to_be_ready();
	void master_feed_in(master_loopback_value_t master, uint32_t us, uint32_t ms, uint32_t cycles, uint32_t num_of_invokes, uint32_t period_smp, uint32_t period_max, uint32_t period_min);
	void master_draw_out();
	master_loopback_value_t slave_draw_in_feed_out();
	void slave_clean();
};
public:
	async_procedure(const std::shared_ptr<pdo_manager> &pdos,
			const std::string& name, ASYNC_INIT proc_init, ASYNC_PROCEDURE proc_body,  ASYNC_CLEAN proc_clean,
			const async_proc_io_registry &in, const async_proc_io_registry &out,
			uint32_t io_scan_cycle_in_ms, uint32_t expected_sync_cycles, int32_t priority, const std::shared_ptr<orb_dlink::task_info> &task_info);
	virtual ~async_procedure();

	void operate(uint32_t us, uint32_t ms, uint32_t cycles, uint32_t period_smp, uint32_t period_max, uint32_t period_min);

	const std::string name;

private:
	synchronizer __synchronizer;

	pthread_t __async_proc_handle{0};
	static void* __async_proc_routine(void *param);

	bool __initial{true};
	const uint32_t __expected_sync_cycles;
	const uint32_t __expected_sync_in_ms;
	const uint32_t __expected_sync_in_us;
	uint32_t __last_sync_point{};
	uint32_t __num_of_sync{};
	uint32_t __last_sync_us{0};
	uint32_t __max_sync_us{0};
	uint32_t __min_sync_us{std::numeric_limits<decltype(__min_sync_us)>::max()};

	orb_dlink::SEGMENT_TASK_INFO_ITEM_T __task_info{};
	std::shared_ptr<orb_dlink::task_info> __dl_task_info_ptr{nullptr};

	void __operate(bool forced_sync, master_loopback_value_t master_loopback, uint32_t us = 0, uint32_t ms = 0, uint32_t cycles = 0, uint32_t period_smp = 0, uint32_t period_max = 0, uint32_t period_min = 0);

	void __clean();
};




}
#endif /* MAIN_TASKS_ASYNC_PROCEDURE_HPP_ */
