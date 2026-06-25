/*
 * async_procedure.cpp
 *
 *  Created on: 2026年4月22日
 *      Author: r2h
 */
#include <tools/tools.hpp>
#include <spdlog/fmt/fmt.h>

#include "async_procedure.hpp"


namespace orb_main
{
async_procedure::synchronizer::synchronizer(const std::shared_ptr<pdo_manager> &pdos, std::string_view name,
		const async_proc_io_registry &in, const async_proc_io_registry &out, ASYNC_INIT init, ASYNC_PROCEDURE body, ASYNC_CLEAN clean):
				__proc_init{init}, __proc_body{body}, __proc_clean{clean}
{
	try
	{
//		auto ret = pthread_mutex_init(&sync_in, &mattr);
//		if(ret != 0)
//			throw posix_api_ex(ret, "Fail to initialize sync_in_lock for async_procedure arguments.");
//		ret = pthread_mutex_init(&sync_out, &mattr);
//		if(ret != 0)
//			throw posix_api_ex(ret, "Fail to initialize sync_out_lock for async_procedure arguments.");

//		auto ret = pthread_mutex_init(&sync, &mattr);
//		if(ret != 0)
//			throw posix_api_ex(ret, "Fail to initialize sync_lock for async_procedure synchronizer.");
//
//		ret = pthread_cond_init(&condition_in, nullptr);
//		if(ret != 0)
//			throw posix_api_ex(ret, "Fail to initialize condition variable(in) for async_procedure synchronizer.");
//
//		ret = pthread_cond_init(&condition_out, nullptr);
//		if(ret != 0)
//			throw posix_api_ex(ret, "Fail to initialize condition variable(out) for async_procedure synchronizer.");

		if(__proc_body == nullptr)
		{
			auto temp = fmt::format("The function pointer of async_procedure({}) body is nullptr.", name);
			throw orbment_ex(error_classification_t::orbment, IOCTRL_ASYNC_PROC_INVALID_BODY_PARAM, temp);
		}

		auto ret = sem_init(&__in_guard, 0, 1);
		if(ret != 0)
			throw posix_api_ex(errno, fmt::format("Fail to initialize input_guard for async_procedure({}) arguments.", name));

		sem_wait(&__in_guard);

		ret = sem_init(&__out_guard, 0, 1);
		if(ret != 0)
			throw posix_api_ex(errno, fmt::format("Fail to initialize output_guard for async_procedure({}) arguments.", name));

		sem_wait(&__out_guard);

		ret = sem_init(&__init_guard, 0, 1);
		if(ret != 0)
			throw posix_api_ex(errno, fmt::format("Fail to initialize initial_guard for async_procedure({}) arguments.", name));

		sem_wait(&__init_guard);

		for(auto& p : in)
		{
			PDO_AREA_T area = std::get<0>(p);
			if(area == PDO_AREA_T::TX_BIT || area == PDO_AREA_T::RX_BIT)
			{
				auto temp = fmt::format("Register in-argument({}) for async_procedure({}). Do not support PDOs located in the bit area.", std::get<2>(p), name);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_ASYNC_PROC_INVALID_IN_PARAM, temp);
			}

			PDO_INDEX_T idx{};
			void* ptr = pdos->unsafe_memory_ptr(area, std::get<2>(p).c_str(), idx);

			if(idx.variable_data_type != std::get<1>(p))
			{
				auto temp = fmt::format("Register in-argument({}) for async_procedure({}). Data type mismatch: expected={} vs actual={}.", std::get<2>(p), name, (uint32_t)std::get<1>(p), (uint32_t)idx.variable_data_type);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_ASYNC_PROC_INVALID_IN_PARAM, temp);
			}

			in_pdos.emplace_back(idx, ptr);
			auto size = device_io_helper::data_size_in_bit(idx.variable_data_type)/8;
			in_parameters.emplace_back(idx, size, std::make_unique<uint8_t[]>(size));
		}

		for(auto& p : out)
		{
			PDO_AREA_T area = std::get<0>(p);
			if(area == PDO_AREA_T::TX_BIT || area == PDO_AREA_T::RX_BIT)
			{
				auto temp = fmt::format("Register out-argument({}) for async_procedure({}). Do not support PDOs located in the bit area.", std::get<2>(p), name);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_ASYNC_PROC_INVALID_OUT_PARAM, temp);
			}
			if(area == PDO_AREA_T::RX_BLOCK)
			{
				auto temp = fmt::format("Register out-argument({}) for async_procedure({}). Do not support PDOs located in the user rx block area.", std::get<2>(p), name);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_ASYNC_PROC_INVALID_OUT_PARAM, temp);
			}

			PDO_INDEX_T idx{};
			void* ptr = pdos->unsafe_memory_ptr(area, std::get<2>(p).c_str(), idx);

			if(idx.variable_data_type != std::get<1>(p))
			{
				auto temp = fmt::format("Register out-argument({}) for async_procedure({}). Data type mismatch: expected={} vs actual={}.", std::get<2>(p), name, (uint32_t)std::get<1>(p), (uint32_t)idx.variable_data_type);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_ASYNC_PROC_INVALID_IN_PARAM, temp);
			}
			if(area == PDO_AREA_T::RX_CONTROL && idx.offset_in_bit / 8 < pdos->area_refresh_size_in_word(area) * 2)
			{
				auto temp = fmt::format("Register out-argument({}) for async_procedure({}). PDOs located in the ctrl block area cannot be within the range of automatic refreshing.", std::get<2>(p), name);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_ASYNC_PROC_INVALID_OUT_PARAM, temp);
			}

			out_pdos.emplace_back(idx, ptr);

			auto size = device_io_helper::data_size_in_bit(idx.variable_data_type)/8;
			out_parameters.emplace_back(idx, size, std::make_unique<uint8_t[]>(size));
		}
	}
	catch(...)
	{
		__clean();
		throw;
	}
}

async_procedure::synchronizer::~synchronizer()
{
//	pthread_mutex_destroy(&sync_in);
//	pthread_mutex_destroy(&sync_out);
//	pthread_mutex_destroy(&sync);
//	pthread_cond_destroy(&condition_in);
//	pthread_cond_destroy(&condition_out);
	__clean();
}

void async_procedure::synchronizer::__clean()
{
	sem_destroy(&__in_guard);
	sem_destroy(&__out_guard);
	sem_destroy(&__init_guard);
}

bool async_procedure::synchronizer::slave_init()
{
	try
	{
		if(__proc_init != nullptr)
			__proc_init(in_parameters, out_parameters);
		sem_post(&__init_guard);
		return true;
	}
	catch(...)
	{
		__init_exception_ptr = std::current_exception();
		sem_post(&__init_guard);
		return false;
	}

}

std::exception_ptr async_procedure::synchronizer::master_wait_for_slave_to_be_ready()
{
	sem_wait(&__init_guard);
	return __init_exception_ptr;
}

void async_procedure::synchronizer::slave_clean()
{
	try
	{
		if(__proc_clean != nullptr)
			__proc_clean();
	}
	catch(...)
	{

	}
}

void async_procedure::synchronizer::master_feed_in(master_loopback_value_t master, uint32_t us, uint32_t ms, uint32_t cycles, uint32_t num_of_invokes, uint32_t period_smp, uint32_t period_max,uint32_t period_min)
{
	this->master_loopback = master;
	this->us = us;
	this->ms = ms;
	this->cycles = cycles;
	this->num_of_invokes = num_of_invokes;
	this->period_smp = period_smp;
	this->period_max = period_max;
	this->period_min = period_min;

	for(size_t i = 0; i < in_parameters.size(); ++i)
	{
		memcpy(std::get<2>(in_parameters[i]).get(), std::get<1>(in_pdos[i]), std::get<1>(in_parameters[i]));
	}

	sem_post(&__in_guard);
}

void async_procedure::synchronizer::master_draw_out()
{
	sem_wait(&__out_guard);

	for(size_t i = 0; i < out_parameters.size(); ++i)
	{
		memcpy(std::get<1>(out_pdos[i]), std::get<2>(out_parameters[i]).get(), std::get<1>(out_parameters[i]));
	}
}

async_procedure::master_loopback_value_t async_procedure::synchronizer::slave_draw_in_feed_out()
{
	sem_wait(&__in_guard);

	try
	{
		if(master_loopback == master_loopback_value_t::continue_to_run)
			__proc_body(us, ms, cycles, num_of_invokes, period_smp, period_max, period_min, in_parameters, out_parameters);
	}
	catch(...)
	{

	}
	sem_post(&__out_guard);
	return master_loopback;
}


async_procedure::async_procedure(	const std::shared_ptr<pdo_manager> &pdos, const std::string& name, ASYNC_INIT proc_init, ASYNC_PROCEDURE proc_body,  ASYNC_CLEAN proc_clean,
									const async_proc_io_registry &in, const async_proc_io_registry &out,
									uint32_t io_scan_cycle_in_ms, uint32_t expected_sync_cycles, int32_t priority, const std::shared_ptr<orb_dlink::task_info> &task_info):
									name{name}, __synchronizer{pdos, name, in, out, proc_init, proc_body, proc_clean}, __expected_sync_cycles{expected_sync_cycles}, __expected_sync_in_ms{io_scan_cycle_in_ms*expected_sync_cycles}, __expected_sync_in_us{io_scan_cycle_in_ms*expected_sync_cycles*1000},
									__dl_task_info_ptr{task_info}
{
	if(expected_sync_cycles == 0)
		throw orbment_ex(error_classification_t::orbment, IOCTRL_ASYNC_PROC_INVALID_PARAM,
				fmt::format("The expected synchronization cycles must be greater than 0. The given expected_sync_cycles={} is an invalid value.", expected_sync_cycles));

	strncpy(__task_info.name, name.c_str(),  TASK_NAME_LENGTH - 1);
	__task_info.index = task_info->quantity_of_tasks();
	__task_info.type = orb_dlink::TASK_TYPE_T::PERIODIC;
	__task_info.task_periodic_param.policy = orb_dlink::TASK_SCHED_POLICY_T::FIFO;
	__task_info.task_periodic_param.priority = priority;
	__task_info.task_periodic_param.period_time_nsec = (__expected_sync_in_ms % 1000) * 1000 * 1000;
	__task_info.task_periodic_param.period_time_sec = __expected_sync_in_ms / 1000;
	__task_info.task_periodic_param.monitoring_time_nsec = (__expected_sync_in_ms % 1000) * 1000 * 1000;
	__task_info.task_periodic_param.monitoring_time_sec = __expected_sync_in_ms / 1000;
	__task_info.task_periodic_param.max_monitoring_time_nsec = (__expected_sync_in_ms % 1000) * 1000 * 1000;
	__task_info.task_periodic_param.max_monitoring_time_sec = __expected_sync_in_ms / 1000;
	__task_info.task_periodic_param.min_monitoring_time_nsec = (__expected_sync_in_ms % 1000) * 1000 * 1000;
	__task_info.task_periodic_param.min_monitoring_time_sec = __expected_sync_in_ms / 1000;
	task_info->add_task_info(__task_info);

	pthread_attr_t tattr;
	pthread_attr_init (&tattr);
	pthread_attr_setinheritsched (&tattr, PTHREAD_EXPLICIT_SCHED);
	pthread_attr_setschedpolicy (&tattr,SCHED_FIFO);
	sched_param param;
	param.sched_priority = priority;
	pthread_attr_setschedparam(&tattr, &param);

	auto ret = orb_utility::__pthread_create__(&__async_proc_handle, &tattr, __async_proc_routine, this);
	pthread_attr_destroy(&tattr);
	if(ret == 0)
		pthread_setname_np(__async_proc_handle, name.c_str());
	else
	{
		task_info->pop_task_info();
		auto temp = fmt::format("Fail to create async_proc_routine task for <{}>.", name);
		throw posix_api_ex(ret, temp);
	}

	auto ex = __synchronizer.master_wait_for_slave_to_be_ready();
	if(ex != nullptr)
	{
		task_info->pop_task_info();
		pthread_join(__async_proc_handle, nullptr);
		std::rethrow_exception(ex);
	}
}


async_procedure::~async_procedure()
{
//	pthread_cancel(__async_proc_handle);
	__operate(true, master_loopback_value_t::request_to_exit);
	pthread_join(__async_proc_handle, nullptr);
	__clean();
}

void async_procedure::operate(uint32_t us, uint32_t ms, uint32_t cycles, uint32_t period_smp, uint32_t period_max,uint32_t period_min)
{
	__operate(false, master_loopback_value_t::continue_to_run, us, ms, cycles, period_smp, period_max, period_min);
}

void async_procedure::__operate(bool forced_sync, master_loopback_value_t master_loopback, uint32_t us, uint32_t ms, uint32_t cycles, uint32_t period_smp, uint32_t period_max,uint32_t period_min)
{
	if(__initial)
	{
		__last_sync_point = cycles;
		__num_of_sync = 0;
		__last_sync_us = us;
		__synchronizer.master_feed_in(master_loopback, us, ms, cycles, __num_of_sync, __expected_sync_in_us, __expected_sync_in_us, __expected_sync_in_us);
		__initial = false;
	}

	auto delta = cycles - __last_sync_point;
	if(delta == __expected_sync_cycles || forced_sync)
	{
		uint32_t delta = us - __last_sync_us;
		__last_sync_point = cycles;
		__num_of_sync++;
		__last_sync_us = us;

		if(delta > __max_sync_us)
		{
			__max_sync_us = delta;
			__task_info.task_periodic_param.max_monitoring_time_nsec = (delta % 1000000) * 1000;
			__task_info.task_periodic_param.max_monitoring_time_sec = delta / 1000000;
		}
		if(delta < __min_sync_us)
		{
			__min_sync_us = delta;
			__task_info.task_periodic_param.min_monitoring_time_nsec = (delta % 1000000) * 1000;
			__task_info.task_periodic_param.min_monitoring_time_sec = delta / 1000000;
		}
		__task_info.task_periodic_param.monitoring_time_nsec = (delta % 1000000) * 1000;
		__task_info.task_periodic_param.monitoring_time_sec = delta / 1000000;

		__dl_task_info_ptr->device_write(orb_dlink::MAKE_TASK_INFO_ADDR(__task_info.index), sizeof(orb_dlink::SEGMENT_TASK_INFO_ITEM), (uint8_t*)&__task_info);

		__synchronizer.master_draw_out();
		__synchronizer.master_feed_in(master_loopback, us, ms, cycles, __num_of_sync, delta, __max_sync_us, __min_sync_us);
	}
}

void async_procedure::__clean()
{

}

void* async_procedure::__async_proc_routine(void *param)
{
	async_procedure* host = (async_procedure*)param;

	if(host->__synchronizer.slave_init() == false)
		return 0;

	while(host->__synchronizer.slave_draw_in_feed_out() == master_loopback_value_t::continue_to_run);

	host->__synchronizer.slave_clean();

	return 0;
}
}
