/*
 * spdlog_logger.cpp
 *
 *  Created on: 2026年2月10日
 *      Author: r2h
 */
#include <driver/driver.hpp>
#include <tools/tools.hpp>

#include "spdlog_logger.hpp"

namespace orb_main
{
spdlog_logger::spdlog_logger(const char* filepathname, size_t maxfilesize, size_t maxfiles, uint32_t queue_size)
{
	cpu_set_t all, others;
	orb_utility::others_cpu_set(others);
	orb_utility::default_cpu_set(all);

	pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &others);
	try
	{
		spdlog::init_thread_pool(queue_size, 1);

		__spdlog = spdlog::create_async<spdlog::sinks::rotating_file_sink_mt>(__log_name, filepathname, maxfilesize, maxfiles);
		__spdlog->set_level(spdlog::level::info);
		__spdlog->set_pattern("[%Y-%m-%d %H:%M:%S.%e] %v");

		spdlog::flush_every(std::chrono::seconds(5));

		pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &all);
	}
	catch(...)
	{
		pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &all);
		throw;
	}
}

spdlog_logger::~spdlog_logger(){
	spdlog::shutdown();
}

void spdlog_logger::sync_regist_event (error_classification_t cls, int32_t code, std::string_view source, std::string_view msg, bool alert) noexcept
{
	try
	{
		__spdlog->info("[{0:04x}|{1:08x}] {2} -> {3}", (uint16_t)cls, (uint32_t)code, source, msg);
		__spdlog->flush();
	}
	catch(...)
	{

	}
	if(alert && __alert.load(std::memory_order_relaxed) == false)
	{
		__alert.store(true, std::memory_order_relaxed);
		orb_utility::set_user_led_status(orb_utility::USER_LED_STATUS_T::FAST_BLINK);
	}
}

void spdlog_logger::async_regist_event (error_classification_t cls, int32_t code, std::string_view source, std::string_view msg, bool alert) noexcept
{
	try
	{
		__spdlog->info("[{0:04x}|{1:08x}] {2} -> {3}", (uint16_t)cls, (uint32_t)code, source, msg);
	}
	catch(...)
	{

	}
	if(alert && __alert.load(std::memory_order_relaxed) == false)
	{
		__alert.store(true, std::memory_order_relaxed);
		orb_utility::set_user_led_status(orb_utility::USER_LED_STATUS_T::FAST_BLINK);
	}
}
void spdlog_logger::flush(void*) noexcept
{
	try
	{
		__spdlog->flush();
	}
	catch(...)
	{

	}
}

void spdlog_logger::start_loading (void*) noexcept
{
	if(__alert.load(std::memory_order_relaxed) == false)
	{
		orb_utility::set_user_led_status(orb_utility::USER_LED_STATUS_T::SLOW_BLINK);
	}
}

void spdlog_logger::finish_loading (void*) noexcept
{
	if(__alert.load(std::memory_order_relaxed) == false)
	{
		orb_utility::set_user_led_status(orb_utility::USER_LED_STATUS_T::ON);
	}
}

void spdlog_logger::reset_state (void*) noexcept
{
	orb_utility::set_user_led_status(orb_utility::USER_LED_STATUS_T::OFF);
}

std::string spdlog_logger::name() const noexcept
{
	return __log_name;
}
}
