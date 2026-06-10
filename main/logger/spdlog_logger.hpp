/*
 * spdlog_logger.hpp
 *
 *  Created on: 2026年2月10日
 *      Author: r2h
 */

#ifndef MAIN_LOGGER_SPDLOG_LOGGER_HPP_
#define MAIN_LOGGER_SPDLOG_LOGGER_HPP_

#include <string>

#include <spdlog/spdlog.h>
#include <spdlog/async.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include "abstract_logger.hpp"

namespace orb_main
{
class spdlog_logger : public abstract_logger
{
public:
	spdlog_logger(const char* filepathname = "/home/mxr/orbment_logs/log.txt", size_t maxfilesize = 1024*1024, size_t maxfiles = 10, uint32_t queue_size = 8192);
	virtual ~spdlog_logger();
	virtual void sync_regist_event (error_classification_t cls, int32_t code, std::string_view source, std::string_view msg, bool alert) noexcept;
	virtual void async_regist_event (error_classification_t cls, int32_t code, std::string_view source, std::string_view msg, bool alert) noexcept;
	virtual void flush(void*) noexcept;
	virtual void start_loading (void*) noexcept;
	virtual void finish_loading (void*) noexcept;
	virtual void reset_state (void*) noexcept;
	virtual std::string name() const noexcept;

private:
	std::shared_ptr<spdlog::logger>  __spdlog = std::shared_ptr<spdlog::logger>(nullptr);
	const std::string __log_name = "orbment_spdlog";

	std::atomic<bool> __alert{false};
};
}





#endif /* MAIN_LOGGER_SPDLOG_LOGGER_HPP_ */
