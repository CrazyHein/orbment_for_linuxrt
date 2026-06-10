/*
 * abstract_logger.hpp
 *
 *  Created on: 2026年2月10日
 *      Author: r2h
 */

#ifndef MAIN_LOGGER_ABSTRACT_LOGGER_HPP_
#define MAIN_LOGGER_ABSTRACT_LOGGER_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

using namespace orb_common;

namespace orb_main
{
class abstract_logger
{
public:
	abstract_logger();
	virtual ~abstract_logger();
	virtual void sync_regist_event (error_classification_t cls, int32_t code, std::string_view source, std::string_view msg, bool alert) noexcept = 0;
	virtual void async_regist_event (error_classification_t cls, int32_t code, std::string_view source, std::string_view msg, bool alert) noexcept = 0;
	virtual void flush(void*) noexcept = 0;
	virtual void start_loading (void*) noexcept = 0;
	virtual void finish_loading (void*) noexcept = 0;
	virtual void reset_state (void*) noexcept = 0;
	virtual std::string name() const noexcept = 0;
};
}





#endif /* MAIN_LOGGER_ABSTRACT_LOGGER_HPP_ */
