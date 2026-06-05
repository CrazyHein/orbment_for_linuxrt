/*
 * data_packager.cpp
 *
 *  Created on: 2026年3月6日
 *      Author: r2h
 */
#include <pthread.h>

#include <tools/tools.hpp>

#include "data_packager.hpp"

#include "../../utility/socket/socket.hpp"

using namespace orb_utility;

namespace orb_ilink
{
data_packager::data_packager(pthread_mutex_t *ext_lock): __mutex_ptr(ext_lock), _socket_handle(INVALID_SOCKET_VALUE)
{
	if(ext_lock == nullptr)
	{
		pthread_mutexattr_t  attr;
		pthread_mutexattr_init(&attr);
		pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
		pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

		auto ret = pthread_mutex_init(&__mutex, &attr);
		pthread_mutexattr_destroy(&attr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for ilink data_packager.");
		__mutex_ptr = &__mutex;
		__internal_mutex = true;
	}
}

data_packager::~data_packager()
{
	if(__internal_mutex)
		pthread_mutex_destroy(&__mutex);
}

void data_packager::data_recv(uint8_t *buffer, int32_t buffer_size, int32_t* recv_size, timespec *timeout)
{
//	DATA_PACKAGE_T package;
	*recv_size = 0;
	int32_t recv = 0;
	uint32_t total = 0xFFFFFFFF;
	uint16_t totalPackage = 0;
	int32_t lastPackageLength = 0;

//	memset(&package, 0, sizeof(DATA_PACKAGE_T));

	pthread_mutex_lock(&__mutex);
	__reset_package_ids();
	try
	{
		while(true)
		{
			__recv_package(&(__package_buffer.header), __package_buffer.data, __package_data_length, &recv, timeout);
			(*recv_size) += recv;

			if (total == 0xFFFFFFFF)
			{
				total = __package_buffer.header.total_length;
				totalPackage = total / __package_data_length  + (total%__package_data_length != 0);
				lastPackageLength = total % __package_data_length == 0 ? __package_data_length : total % __package_data_length;
			}
			if (totalPackage > ILINK_MAX_PACKAGE_QUANTITY)
				throw orbment_ex(error_classification_t::orbment, ILINK_TOO_MANY_PACKAGES, "recv");
			else if (ILINK_DATA_PACKAGE_INDEX(__package_buffer.header.index) >= totalPackage)
				throw orbment_ex(error_classification_t::orbment, ILINK_PACKAGE_INDEX_OUT_OF_RANGE, "recv");
			else if ((ILINK_DATA_PACKAGE_INDEX(__package_buffer.header.index) == totalPackage - 1 && ILINK_DATA_LAST_PACKAGE_INDEX(__package_buffer.header.index) == 0) ||
					(ILINK_DATA_PACKAGE_INDEX(__package_buffer.header.index) != totalPackage - 1 && ILINK_DATA_LAST_PACKAGE_INDEX(__package_buffer.header.index)))
				throw orbment_ex(error_classification_t::orbment, ILINK_INVALID_PACKAGE_INDEX, "recv");
			else if (__test_package_ids(ILINK_DATA_PACKAGE_INDEX(__package_buffer.header.index)))
				throw orbment_ex(error_classification_t::orbment, ILINK_DUPLICATED_PACKAGE_INDEX, "recv");
			else if (total != __package_buffer.header.total_length)
				throw orbment_ex(error_classification_t::orbment, ILINK_CORRUPT_DATA, "recv");
			else if((ILINK_DATA_LAST_PACKAGE_INDEX(__package_buffer.header.index) == 0 && recv != __package_data_length) || (ILINK_DATA_LAST_PACKAGE_INDEX(__package_buffer.header.index) && recv != lastPackageLength))
				throw orbment_ex(error_classification_t::orbment, ILINK_CORRUPT_DATA, "recv");

			int32_t length = buffer_size - ILINK_DATA_PACKAGE_INDEX(__package_buffer.header.index)*__package_data_length - recv >= 0 ?  recv : buffer_size - ILINK_DATA_PACKAGE_INDEX(__package_buffer.header.index)*__package_data_length;

			if(length > 0)
				memcpy(buffer + ILINK_DATA_PACKAGE_INDEX(__package_buffer.header.index)*__package_data_length, __package_buffer.data, length);
			__set_package_ids(ILINK_DATA_PACKAGE_INDEX(__package_buffer.header.index));
			if ((uint32_t)(*recv_size) == total)
				break;
		}
		pthread_mutex_unlock(&__mutex);
	}
	catch(...)
	{
		pthread_mutex_unlock(&__mutex);
		throw;
	}
}

void data_packager::data_send(const uint8_t *buffer, int32_t buffer_size, int32_t* send_size, timespec *timeout)
{
	if(buffer_size/__package_data_length  + (buffer_size%__package_data_length != 0) > ILINK_MAX_PACKAGE_QUANTITY)
		throw orbment_ex(error_classification_t::orbment, ILINK_TOO_MANY_PACKAGES, "send");

	*send_size = 0;
	int32_t slice = 0;
	uint16_t index = 0;

	pthread_mutex_lock(&__mutex);
	try
	{
		while((*send_size) < buffer_size)
		{
			if(buffer_size - (*send_size) <= __package_data_length)
				index = ILINK_DATA_MAKE_LAST_PACKAGE_INDEX(index);
			__send_package(buffer + (*send_size), buffer_size - (*send_size), &slice, buffer_size, index++, timeout);
			*send_size = (*send_size) + slice;
		}
		pthread_mutex_unlock(&__mutex);
	}
	catch(...)
	{
		pthread_mutex_unlock(&__mutex);
		throw;
	}
}

void data_packager::__recv_package(DATA_PACKAGE_HEAD_T *header, uint8_t *buffer,int32_t buffer_size, int32_t* recv_size, timespec *timeout)
{
	DATA_PACKAGE_T package;
//	memset(&package, 0, sizeof(DATA_PACKAGE_T));
	socket_recv(_socket_handle, (uint8_t*)header, sizeof(DATA_PACKAGE_HEAD_T), timeout);
	if(strncmp(ILINK_COOKIE_STR, header->cookie, ILINK_COOKIE_LENGTH) != 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_INVALID_FRAME, "The cookie data does not meet the expected requirements.");
	if(header->length > __package_data_length)
		throw orbment_ex(error_classification_t::orbment, ILINK_PACKAGE_SIZE_OUT_OF_RANGE, "recv_package");
	else if(header->length <= 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_PACKAGE_SIZE_OUT_OF_RANGE, "recv_package");

	*recv_size = (buffer_size >= header->length) ? (header->length) : buffer_size;
	socket_recv(_socket_handle, buffer, *recv_size, timeout);
	if(buffer_size < header->length)
	{
		int32_t left = header->length - buffer_size;
		socket_recv(_socket_handle, package.data, left, timeout);
	}
	*recv_size = header->length;
}

void data_packager::__send_package(const uint8_t *buffer,int32_t buffer_size, int32_t* send_size, uint32_t total_length, uint16_t index, timespec *timeout)
{
	DATA_PACKAGE_T package;
	if(buffer_size <= 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_INVALID_PACKAGE_DATA_SIZE, "send_package");

	memcpy(package.header.cookie, ILINK_COOKIE_STR, ILINK_COOKIE_LENGTH);
	uint16_t length = buffer_size > __package_data_length ? __package_data_length : buffer_size;

	package.header.length = length;
	package.header.total_length = total_length;
	package.header.index = index;
	memcpy(package.data, buffer, length);

	socket_send(_socket_handle, package.raw, length + sizeof(DATA_PACKAGE_HEAD_T), timeout);
	*send_size = length;
}





}



