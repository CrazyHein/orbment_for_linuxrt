/*
 * daemon_procedure.cpp
 *
 *  Created on: 2026年6月5日
 *      Author: r2h
 */
#include <sys/timerfd.h>
#include <unistd.h>

#include <tools/tools.hpp>
#include <spdlog/fmt/fmt.h>
#include "daemon_procedure.hpp"

namespace orb_main
{
daemon_procedure::mutual_exclusion_accessor::mutual_exclusion_accessor(const std::shared_ptr<pdo_manager> &pdos, std::string_view name,
		const async_proc_io_registry &in, const async_proc_io_registry &out, DAEMON_INIT init, DAEMON_PROCEDURE body, DAEMON_CLEAN clean):
						__proc_init{init}, __proc_body{body}, __proc_clean{clean}
{
	if(__proc_body == nullptr)
	{
		auto temp = fmt::format("The function pointer of daemon_procedure({}) body is nullptr.", name);
		throw orbment_ex(error_classification_t::orbment, IOCTRL_DAEMON_PROC_INVALID_BODY_PARAM, temp);
	}

	pthread_mutexattr_t  attr;
	try
	{
		pthread_mutexattr_init(&attr);
		pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
		pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

		auto ret = pthread_mutex_init(&__access_guard, &attr);
		pthread_mutexattr_destroy(&attr);
		if (ret != 0)
			throw posix_api_ex(ret, fmt::format("Fail to initialize io_guard for daemon_procedure({}) arguments.", name));

		ret = sem_init(&__init_guard, 0, 1);
		if(ret != 0)
			throw posix_api_ex(errno, fmt::format("Fail to initialize initial_guard for daemon_procedure({}) arguments.", name));

		sem_wait(&__init_guard);

		for(auto& p : in)
		{
			PDO_AREA_T area = std::get<0>(p);
			if(area == PDO_AREA_T::TX_BIT || area == PDO_AREA_T::RX_BIT)
			{
				auto temp = fmt::format("Register in-argument({}) for daemon_procedure({}). Do not support PDOs located in the bit area.", std::get<2>(p), name);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_DAEMON_PROC_INVALID_IN_PARAM, temp);
			}

			PDO_INDEX_T idx{};
			void* ptr = pdos->unsafe_memory_ptr(area, std::get<2>(p).c_str(), idx);

			if(idx.variable_data_type != std::get<1>(p))
			{
				auto temp = fmt::format("Register in-argument({}) for daemon_procedure({}). Data type mismatch: expected={} vs actual={}.", std::get<2>(p), name, (uint32_t)std::get<1>(p), (uint32_t)idx.variable_data_type);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_DAEMON_PROC_INVALID_IN_PARAM, temp);
			}

			in_pdos.emplace_back(idx, ptr);
			auto size = device_io_helper::data_size_in_bit(idx.variable_data_type)/8;
			sw_in_parameters.emplace_back(idx, size, std::make_unique<uint8_t[]>(size));
			slv_in_parameters.emplace_back(idx, size, std::make_unique<uint8_t[]>(size));
		}
		for(auto& p : out)
		{
			PDO_AREA_T area = std::get<0>(p);
			if(area == PDO_AREA_T::TX_BIT || area == PDO_AREA_T::RX_BIT)
			{
				auto temp = fmt::format("Register out-argument({}) for daemon_procedure({}). Do not support PDOs located in the bit area.", std::get<2>(p), name);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_DAEMON_PROC_INVALID_OUT_PARAM, temp);
			}
			if(area == PDO_AREA_T::RX_BLOCK)
			{
				auto temp = fmt::format("Register out-argument({}) for daemon_procedure({}). Do not support PDOs located in the user rx block area.", std::get<2>(p), name);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_DAEMON_PROC_INVALID_OUT_PARAM, temp);
			}

			PDO_INDEX_T idx{};
			void* ptr = pdos->unsafe_memory_ptr(area, std::get<2>(p).c_str(), idx);

			if(idx.variable_data_type != std::get<1>(p))
			{
				auto temp = fmt::format("Register out-argument({}) for daemon_procedure({}). Data type mismatch: expected={} vs actual={}.", std::get<2>(p), name, (uint32_t)std::get<1>(p), (uint32_t)idx.variable_data_type);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_DAEMON_PROC_INVALID_IN_PARAM, temp);
			}
			if(area == PDO_AREA_T::RX_CONTROL && idx.offset_in_bit / 8 < pdos->area_refresh_size_in_word(area) * 2)
			{
				auto temp = fmt::format("Register out-argument({}) for daemon_procedure({}). PDOs located in the ctrl block area cannot be within the range of automatic refreshing.", std::get<2>(p), name);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_DAEMON_PROC_INVALID_OUT_PARAM, temp);
			}

			out_pdos.emplace_back(idx, ptr);

			auto size = device_io_helper::data_size_in_bit(idx.variable_data_type)/8;
			sw_out_parameters.emplace_back(idx, size, std::make_unique<uint8_t[]>(size));
			slv_out_parameters.emplace_back(idx, size, std::make_unique<uint8_t[]>(size));
		}
	}
	catch(...)
	{
		__clean();
		throw;
	}
}

daemon_procedure::mutual_exclusion_accessor::~mutual_exclusion_accessor()
{
	__clean();
}

void daemon_procedure::mutual_exclusion_accessor::__clean()
{
	pthread_mutex_destroy(&__access_guard);
	sem_destroy(&__init_guard);
}

bool daemon_procedure::mutual_exclusion_accessor::slave_init()
{
	try
	{
		if(__proc_init != nullptr)
			__proc_init(slv_in_parameters, slv_out_parameters);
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

std::exception_ptr daemon_procedure::mutual_exclusion_accessor::master_wait_for_slave_to_be_ready()
{
	sem_wait(&__init_guard);
	return __init_exception_ptr;
}

void daemon_procedure::mutual_exclusion_accessor::slave_clean()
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

void daemon_procedure::mutual_exclusion_accessor::master_exchange_with_slave(master_loopback_value_t master)
{
	pthread_mutex_lock(&__access_guard);

	this->master_loopback = master;

	for(size_t i = 0; i < sw_in_parameters.size(); ++i)
	{
		memcpy(std::get<2>(sw_in_parameters[i]).get(), std::get<1>(in_pdos[i]), std::get<1>(sw_in_parameters[i]));
	}
	for(size_t i = 0; i < sw_out_parameters.size(); ++i)
	{
		memcpy(std::get<1>(out_pdos[i]), std::get<2>(sw_out_parameters[i]).get(), std::get<1>(sw_out_parameters[i]));
	}

	pthread_mutex_unlock(&__access_guard);
}

daemon_procedure::master_loopback_value_t daemon_procedure::mutual_exclusion_accessor::slave_operation()
{
	master_loopback_value_t loopback;

	pthread_mutex_lock(&__access_guard);

	loopback = this->master_loopback;

	for(size_t i = 0; i < sw_in_parameters.size(); ++i)
	{
		memcpy(std::get<2>(slv_in_parameters[i]).get(), std::get<2>(sw_in_parameters[i]).get(), std::get<1>(sw_in_parameters[i]));
	}
	for(size_t i = 0; i < sw_out_parameters.size(); ++i)
	{
		memcpy(std::get<2>(sw_out_parameters[i]).get(), std::get<2>(slv_out_parameters[i]).get(), std::get<1>(sw_out_parameters[i]));
	}

	pthread_mutex_unlock(&__access_guard);

	try
	{
		if(loopback == master_loopback_value_t::continue_to_run)
			__proc_body(slv_in_parameters, slv_out_parameters);
	}
	catch(...)
	{

	}
	return loopback;
}

daemon_procedure::daemon_procedure(	const std::shared_ptr<pdo_manager> &pdos,
									const std::string& name, DAEMON_INIT proc_init, DAEMON_PROCEDURE proc_body,  DAEMON_CLEAN proc_clean,
									const async_proc_io_registry &in, const async_proc_io_registry &out,
									uint32_t expected_execution_ms, int32_t priority, const std::shared_ptr<orb_dlink::task_info> &task_info):
									name{name}, __accessor{pdos, name, in, out, proc_init, proc_body, proc_clean}, __expected_execution_ms{expected_execution_ms}, __dl_task_info_ptr{task_info}
{
	strncpy(__task_info.name, name.c_str(),  TASK_NAME_LENGTH - 1);
	__task_info.index = task_info->quantity_of_tasks();
	__task_info.type = orb_dlink::TASK_TYPE_T::PERIODIC;
	__task_info.task_periodic_param.policy = orb_dlink::TASK_SCHED_POLICY_T::FIFO;
	__task_info.task_periodic_param.priority = priority;
	__task_info.task_periodic_param.period_time_nsec = (expected_execution_ms % 1000) * 1000 * 1000;
	__task_info.task_periodic_param.period_time_sec = expected_execution_ms / 1000;
	__task_info.task_periodic_param.monitoring_time_nsec = (expected_execution_ms % 1000) * 1000 * 1000;
	__task_info.task_periodic_param.monitoring_time_sec = expected_execution_ms / 1000;
	__task_info.task_periodic_param.max_monitoring_time_nsec = (expected_execution_ms % 1000) * 1000 * 1000;
	__task_info.task_periodic_param.max_monitoring_time_sec = expected_execution_ms / 1000;
	__task_info.task_periodic_param.min_monitoring_time_nsec = (expected_execution_ms % 1000) * 1000 * 1000;
	__task_info.task_periodic_param.min_monitoring_time_sec = expected_execution_ms / 1000;
	task_info->add_task_info(__task_info);

	itimerspec its{};
	pthread_attr_t tattr;

	try
	{
		__tfd_for_daemon = timerfd_create(CLOCK_MONOTONIC, 0);
		if(__tfd_for_daemon == -1)
		{
			auto temp = fmt::format("Fail to create file descriptor timer for daemon_procedure({}).", name);
			throw orbment_ex(error_classification_t::linuxrt, errno, temp);
		}

		its.it_value.tv_sec     = expected_execution_ms / 1000;
		its.it_value.tv_nsec    = expected_execution_ms % 1000 * 1000 * 1000;
		its.it_interval.tv_sec  = expected_execution_ms / 1000;
		its.it_interval.tv_nsec = expected_execution_ms % 1000 * 1000 * 1000;

		auto ret = timerfd_settime(__tfd_for_daemon, 0, &its, nullptr);
		if(ret != 0)
		{
			auto temp = fmt::format("Fail to set file descriptor timer of daemon_procedure({}).", name);
			throw orbment_ex(error_classification_t::linuxrt, errno, temp);
		}

		pthread_attr_init (&tattr);
		pthread_attr_setinheritsched (&tattr, PTHREAD_EXPLICIT_SCHED);
		pthread_attr_setschedpolicy (&tattr,SCHED_FIFO);
		sched_param param;
		param.sched_priority = priority;
		pthread_attr_setschedparam(&tattr, &param);

		ret = orb_utility::__pthread_create__(&__daemon_proc_handle, &tattr, __daemon_proc_routine, this);
		pthread_attr_destroy(&tattr);
		if(ret == 0)
			pthread_setname_np(__daemon_proc_handle, name.c_str());
		else
		{
			auto temp = fmt::format("Fail to create daemon_proc_routine task for <{}>.", name);
			throw posix_api_ex(ret, temp);
		}
	}
	catch(...)
	{
		if(__tfd_for_daemon != -1)
			close(__tfd_for_daemon);
		task_info->pop_task_info();
		throw;
	}


	auto ex = __accessor.master_wait_for_slave_to_be_ready();
	if(ex != nullptr)
	{
		task_info->pop_task_info();
		pthread_join(__daemon_proc_handle, nullptr);
		close(__tfd_for_daemon);
		std::rethrow_exception(ex);
	}
}


daemon_procedure::~daemon_procedure()
{
	__operate(master_loopback_value_t::request_to_exit);
	pthread_join(__daemon_proc_handle, nullptr);
	close(__tfd_for_daemon);
	__clean();
}

void daemon_procedure::operate()
{
	__operate(master_loopback_value_t::continue_to_run);
}

void daemon_procedure::__operate(master_loopback_value_t master_loopback)
{
	__accessor.master_exchange_with_slave(master_loopback);
}

void daemon_procedure::__clean()
{

}

void* daemon_procedure::__daemon_proc_routine(void *param)
{
	daemon_procedure* host = (daemon_procedure*)param;
	uint64_t expirations;

	if(host->__accessor.slave_init() == false)
		return 0;

	read(host->__tfd_for_daemon, &expirations, sizeof(expirations));

	while(true)
	{
		read(host->__tfd_for_daemon, &expirations, sizeof(expirations));

		timespec invoke_ticks, delta;

		clock_gettime(CLOCK_MONOTONIC, &invoke_ticks);
		if(host->__initial_invoke)
		{
			host->__last_invoke_ticks = invoke_ticks;
			host->__initial_invoke = false;
		}
		else
		{
			orb_utility::timespec_diff(&host->__last_invoke_ticks, &invoke_ticks, &delta);
			host->__task_info.task_periodic_param.monitoring_time_sec = delta.tv_sec;
			host->__task_info.task_periodic_param.monitoring_time_nsec = delta.tv_nsec;

			if(orb_utility::timespec_compare(&delta, &host->__max_delta) > 0)
			{
				host->__task_info.task_periodic_param.max_monitoring_time_sec = delta.tv_sec;
				host->__task_info.task_periodic_param.max_monitoring_time_nsec = delta.tv_nsec;
				host->__max_delta = delta;
			}
			if(orb_utility::timespec_compare(&delta, &host->__min_delta) < 0)
			{
				host->__task_info.task_periodic_param.min_monitoring_time_sec = delta.tv_sec;
				host->__task_info.task_periodic_param.min_monitoring_time_nsec = delta.tv_nsec;
				host->__min_delta = delta;
			}
			host->__last_invoke_ticks = invoke_ticks;
		}

		host->__dl_task_info_ptr->device_write(orb_dlink::MAKE_TASK_INFO_ADDR(host->__task_info.index), sizeof(orb_dlink::SEGMENT_TASK_INFO_ITEM), (uint8_t*)&host->__task_info);

		if(host->__accessor.slave_operation() != master_loopback_value_t::continue_to_run)
			break;
	}

	host->__accessor.slave_clean();

	return 0;
}


}
