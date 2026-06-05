/*
 * cip_message_master.cpp
 *
 *  Created on: 2026年2月14日
 *      Author: r2h
 */
#include <cstring>
#include <tools/tools.hpp>
#include "cip_message_master.hpp"

namespace orb_peripheral_cipmsg
{
master::master(int32_t dev, pthread_mutex_t *ext_mutex): __dev(dev), __mutex_ptr(ext_mutex)
{
	if(ext_mutex == nullptr)
	{
		pthread_mutexattr_t  attr;
		pthread_mutexattr_init(&attr);
		pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
		pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

		auto ret = pthread_mutex_init(&__mutex, &attr);
		pthread_mutexattr_destroy(&attr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for cip_message_master.");
		__mutex_ptr = &__mutex;
		__internal_mutex = true;
	}
}

master:: ~master()
{
	if(__internal_mutex)
		pthread_mutex_destroy(&__mutex);
}

uint8_t master::__execute_service_code(uint8_t service_code, uint16_t class_id, uint16_t instance_id, bool attribute, uint16_t attribute_id, uint8_t* wdata, uint16_t wlength,
		uint8_t *size_of_additional, uint8_t *rdata, uint16_t *rlength, const timespec &timeout)
{
	__transaction++;
	timespec timeout_s = timeout;

	if(attribute)
	{
		if(wlength > (int32_t)PROTOCOL_PREDEFINE_T::COMMAND_DATA_SIZE - 2)
			throw orbment_ex(error_classification_t::orbment, CIP_CMD_SIZE_OUT_OF_RANGE);
	}
	else if(wlength > (int32_t)PROTOCOL_PREDEFINE_T::COMMAND_DATA_SIZE)
		throw orbment_ex(error_classification_t::orbment, CIP_CMD_SIZE_OUT_OF_RANGE);

	try
	{
		int32_t datagramLength = 0;
		__command.header.sequence_number = __transaction;
		__command.header.service_code = service_code;
		__command.header.class_id = class_id;
		__command.header.instance_id = instance_id;

		if(attribute)
		{
			__command.header.data_size = 8 + wlength;
			memcpy(__command.data, &attribute_id, 2);
			if(wlength > 0)
				memcpy(__command.data + 2, wdata, wlength);
			datagramLength = 2 + wlength + sizeof(COMMAND_HEADER_T);
		}
		else
		{
			__command.header.data_size = 6 + wlength;
			if(wlength > 0)
				memcpy(__command.data, wdata, wlength);
			datagramLength = wlength + sizeof(COMMAND_HEADER_T);
		}

		orb_utility::socket_send(__dev, (uint8_t*)&__command, datagramLength, &timeout_s);

		orb_utility::socket_recv(__dev, (uint8_t*)&__response, sizeof(RESPONSE_HEADER_T), &timeout_s);

		datagramLength = __response.header.data_size - 4;
		if(datagramLength < 0)
			throw orbment_ex(error_classification_t::orbment, CIP_DATAGRAM_SIZE_INVALID);
		else if(datagramLength > (int32_t)PROTOCOL_PREDEFINE_T::RESPONSE_DATA_SIZE)
			throw orbment_ex(error_classification_t::orbment, CIP_RSP_SIZE_OUT_OF_RANGE);

		if(__command.header.sequence_number != __response.header.sequence_number)
			throw orbment_ex(error_classification_t::orbment, CIP_TRANS_ID_MISMATCH);
		if((__command.header.service_code | 0x80) != __response.header.service_code)
			throw orbment_ex(error_classification_t::orbment, CIP_SEV_CODE_ID_MISMATCH);

		*size_of_additional = __response.header.size_of_additional_status;
		if(*rlength >= datagramLength)
			orb_utility::socket_recv(__dev, rdata, datagramLength, &timeout_s);
		else
		{
			orb_utility::socket_recv(__dev, rdata, *rlength, &timeout_s);
			orb_utility::socket_recv(__dev, __response.data, datagramLength - (*rlength), &timeout_s);
		}

		*rlength = datagramLength;
		return __response.header.general_status;
	}
	catch(socket_driver_ex&)
	{
		throw;
	}
	catch(orbment_ex &)
	{
		orb_utility::socket_clr(__dev, 1000);
		throw;
	}
}


void master::set_socket(int32_t dev)
{
	pthread_mutex_lock(__mutex_ptr);
	__dev = dev;
	pthread_mutex_unlock(__mutex_ptr);
}

uint8_t master::get_attribute_single(uint16_t class_id, uint16_t instance_id, bool attribute, uint16_t attribute_id, uint8_t* data, uint16_t* length, const timespec &timeout)
{
	uint8_t sizeOfAdditional = 0;
	uint8_t res = 0;
	try
	{
		pthread_mutex_lock(__mutex_ptr);
		res = __execute_service_code((uint8_t)SERVICE_CODE_T::GET_ATTR_SINGLE,
				class_id, instance_id, attribute, attribute_id, 0, 0, &sizeOfAdditional, data, length, timeout);
		pthread_mutex_unlock(__mutex_ptr);
		return res;
	}
	catch(...)
	{
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
}

uint8_t master::get_assembly_input(uint8_t* data, uint16_t* length, const timespec &timeout)
{
	return get_attribute_single((uint16_t)OBJECT_DEF_T::ASSEMBLY, 0x64, true, 0x03, data, length, timeout);
}


}
