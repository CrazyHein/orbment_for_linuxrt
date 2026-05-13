/*
 * pdo_assistant.cpp
 *
 *  Created on: 2026年4月30日
 *      Author: r2h
 */
#include "pdo_assistant.hpp"

namespace orb_main
{
pdo_assistant::pdo_assistant(const std::shared_ptr<pdo_manager> &mgr, pthread_t owner): __pdo_manager_ptr{mgr}, __owner{owner}
{

}

pdo_assistant::~pdo_assistant()
{

}

void pdo_assistant::write_reserved_pdo(RESERVED_PDO_KEY_T key, const void* data, uint32_t size)
{
	if(pthread_self() != __owner)
		throw orbment_ex(error_classification_t::orbment, PDO_ILLEGAL_OPERATION, "Cross-thread invocation of this interface is not permitted.");
	__pdo_manager_ptr->write_reserved_pdo(key, data, size);
}

uint32_t pdo_assistant::read_reserved_pdo(RESERVED_PDO_KEY_T key, void* data, uint32_t size)
{
	if(pthread_self() != __owner)
		throw orbment_ex(error_classification_t::orbment, PDO_ILLEGAL_OPERATION, "Cross-thread invocation of this interface is not permitted.");
	return __pdo_manager_ptr->read_reserved_pdo(key, data, size);
}

void pdo_assistant::write_pdo(PDO_AREA_T area, uint32_t offset, uint32_t size, uint8_t* data)
{
	if(pthread_self() != __owner)
		throw orbment_ex(error_classification_t::orbment, PDO_ILLEGAL_OPERATION, "Cross-thread invocation of this interface is not permitted.");
	__pdo_manager_ptr->write_pdo(area, offset, size, data);
}

void pdo_assistant::read_pdo(PDO_AREA_T area, uint32_t offset, uint32_t size, uint8_t* data)
{
	if(pthread_self() != __owner)
		throw orbment_ex(error_classification_t::orbment, PDO_ILLEGAL_OPERATION, "Cross-thread invocation of this interface is not permitted.");
	__pdo_manager_ptr->read_pdo(area, offset, size, data);
}

void pdo_assistant::register_watchdog_outputs(const watchdog_output_registry& r)
{
	if(pthread_self() != __owner)
		throw orbment_ex(error_classification_t::orbment, PDO_ILLEGAL_OPERATION, "Cross-thread invocation of this interface is not permitted.");
	__pdo_manager_ptr->register_watchdog_outputs(r);
}

void pdo_assistant::set_watchdog_reload_value(uint32_t ms)
{
	if(pthread_self() != __owner)
		throw orbment_ex(error_classification_t::orbment, PDO_ILLEGAL_OPERATION, "Cross-thread invocation of this interface is not permitted.");
	__pdo_manager_ptr->set_watchdog_reload_value(ms);
}

uint32_t pdo_assistant::get_watchdog_reload_value() const
{
	if(pthread_self() != __owner)
		throw orbment_ex(error_classification_t::orbment, PDO_ILLEGAL_OPERATION, "Cross-thread invocation of this interface is not permitted.");
	return __pdo_manager_ptr->get_watchdog_reload_value();
}

}
