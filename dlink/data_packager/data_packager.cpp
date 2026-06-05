/*
 * data_packager.cpp
 *
 *  Created on: 2026年2月5日
 *      Author: r2h
 */

#include <cstring>

#include "data_packager.hpp"

#include "../../utility/socket/socket.hpp"

using namespace orb_utility;

namespace orb_dlink
{
data_packager::data_packager(void):_socket_handle(INVALID_SOCKET_VALUE)
{
}

data_packager::~data_packager(){}

void data_packager::recv(uint8_t *buffer, int32_t buffer_size, int32_t* recv_size, timespec *timeout)
{
	DATA_PACKAGE_T package;
	*recv_size = 0;
	int32_t recv = 0;
	uint16_t lastIndex = 0xFFFF;
	uint32_t total = 0xFFFFFFFF;

//	memset(&package, 0, sizeof(DATA_PACKAGE_T));

	while(true)
	{
		if(*recv_size < buffer_size)
			__recv_package(&(package.header), buffer + (*recv_size), buffer_size - (*recv_size), &recv, timeout);
		else
			__recv_package(&(package.header), package.data, __package_data_length, &recv, timeout);
		(*recv_size) += recv;
		lastIndex++;
		if(total == 0xFFFFFFFF)
			total = package.header.total_length;
		if(lastIndex != DATA_PACKAGE_INDEX(package.header.index))
			throw orbment_ex(error_classification_t::orbment, DLINK_CORRUPT_INDEX, "recv");
		else if(DATA_PACKAGE_INDEX(package.header.index) == MAX_PACKAGE_QUANTITY-1 && DATA_LAST_PACKAGE_INDEX(package.header.index) == 0)
			throw orbment_ex(error_classification_t::orbment, DLINK_TOO_MANY_PACKAGES, "recv");
		else if(lastIndex != 0 && total != package.header.total_length)
			throw orbment_ex(error_classification_t::orbment, DLINK_CORRUPT_DATA, "recv");
		else if(DATA_LAST_PACKAGE_INDEX(package.header.index) && total != (uint32_t)(*recv_size))
			throw orbment_ex(error_classification_t::orbment, DLINK_CORRUPT_DATA, "recv");
		if(DATA_LAST_PACKAGE_INDEX(package.header.index))
			break;
	}
}

void data_packager::send(const uint8_t *buffer, int32_t buffer_size, int32_t* send_size, timespec *timeout)
{
	if(buffer_size/__package_data_length  + (buffer_size%__package_data_length != 0) > MAX_PACKAGE_QUANTITY)
		throw orbment_ex(error_classification_t::orbment, DLINK_TOO_MANY_PACKAGES, "send");

	*send_size = 0;
	int32_t slice = 0;
	uint16_t index = 0;
	while((*send_size) < buffer_size)
	{
		if(buffer_size - (*send_size) <= __package_data_length)
			index = DATA_MAKE_LAST_PACKAGE_INDEX(index);
		__send_package(buffer + (*send_size), buffer_size - (*send_size), &slice, buffer_size, index++, timeout);
		*send_size = (*send_size) + slice;
	}
}

void data_packager::__recv_package(DATA_PACKAGE_HEAD_T *header, uint8_t *buffer,int32_t buffer_size, int32_t* recv_size, timespec *timeout)
{
	DATA_PACKAGE_T package;
//	memset(&package, 0, sizeof(DATA_PACKAGE_T));
	socket_recv(_socket_handle, (uint8_t*)header, sizeof(DATA_PACKAGE_HEAD_T), timeout);
	if(strncmp(COOKIE_STR, header->cookie, COOKIE_LENGTH) != 0)
		throw orbment_ex(error_classification_t::orbment, DLINK_INVALID_FRAME, "The cookie data does not meet the expected requirements.");
	if(header->length > __package_data_length)
		throw orbment_ex(error_classification_t::orbment, DLINK_PACKAGE_SIZE_OUT_OF_RANGE, "recv_package");
	else if(header->length <= 0)
		throw orbment_ex(error_classification_t::orbment, DLINK_PACKAGE_SIZE_OUT_OF_RANGE, "recv_package");

	*recv_size = (buffer_size >= header->length) ? (header->length) : buffer_size;
	socket_recv(_socket_handle, buffer, *recv_size, timeout);
	if(buffer_size < header->length)
	{
		int32_t left = header->length - buffer_size;
		socket_recv(_socket_handle, package.data, left, timeout);
	}
	*recv_size = header->length;
}

void data_packager::__send_package(const uint8_t *buffer, int32_t buffer_size, int32_t* send_size, uint32_t total_length, uint16_t index, timespec *timeout)
{
	DATA_PACKAGE_T package;
	if(buffer_size <= 0)
		throw orbment_ex(error_classification_t::orbment, DLINK_INVALID_PACKAGE_DATA_SIZE, "send_package");

	memcpy(package.header.cookie, COOKIE_STR, COOKIE_LENGTH);
	uint16_t length = buffer_size > __package_data_length ? __package_data_length : buffer_size;

	package.header.length = length;
	package.header.total_length = total_length;
	package.header.index = index;
	memcpy(package.data, buffer, length);

	socket_send(_socket_handle, package.raw, length + sizeof(DATA_PACKAGE_HEAD_T), timeout);
	*send_size = length;
}


}
