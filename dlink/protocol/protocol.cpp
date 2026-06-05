/*
 * protocol.cpp
 *
 *  Created on: 2026年2月9日
 *      Author: r2h
 */
#include <cstring>
#include "protocol.hpp"

namespace orb_dlink
{
protocol::~protocol()
{

}

void protocol::host_write_data_to_remote(MEMORY_SEGMENT_T segment,int32_t start, int32_t length, const uint8_t *data, const timespec &timeout)
{
	PROTOCOL_FRAME_T frame;
	uint8_t trans_idx = rand() % 255;
	frame.protocol_head.trans_idx = trans_idx;
	memcpy(frame.protocol_head.protocol_flag, PROTOCOL_FLAG_INFO, PROTOCOL_FLAG_SIZE);
	frame.function_head.function = PROTOCOL_FUNC_CODE_T::WRITE;
	frame.write_request_head.segment = segment;
	frame.write_request_head.start = start;
	frame.write_request_head.length = length;

	int32_t hostLength = sizeof(PROTOCOL_HEAD_T) + sizeof(PROTOCOL_FUNCTION_HEAD_T) + sizeof(FUNC_WRITE_REQUEST_HEAD_T);
	int32_t remoteLength;

	timespec timeout_s = timeout;

	send((uint8_t*)&frame, hostLength, &remoteLength, &timeout_s);
	if(hostLength != remoteLength)
		throw orbment_ex(error_classification_t::orbment, DLINK_NETWORK_ERROR, "Some data were not sent correctly.");

	hostLength = sizeof(PROTOCOL_HEAD_T) + sizeof(PROTOCOL_FUNCTION_HEAD_T) + sizeof(FUNC_WRITE_RESPONSE_HEAD_T);
	recv((uint8_t*)&frame, hostLength, &remoteLength,  &timeout_s);
	if(hostLength != remoteLength)
		throw orbment_ex(error_classification_t::orbment, DLINK_NETWORK_ERROR, "Some data were not received correctly.");
	else if(frame.protocol_head.trans_idx != trans_idx || strncmp(frame.protocol_head.protocol_flag, PROTOCOL_FLAG_INFO, PROTOCOL_FLAG_SIZE) != 0)
		throw orbment_ex(error_classification_t::orbment, DLINK_TRANSID_MISMATCH, "n/a");
	else if(((uint8_t)frame.function_head.function ^ (uint8_t)PROTOCOL_FUNC_CODE_T::WRITE) != PROTOCOL_FUNC_RESPONSE_FLAG)
		throw orbment_ex(error_classification_t::orbment, DLINK_FUNC_CODE_MISMATCH, "n/a");
	else if(frame.write_response_head.segment != segment ||
			frame.write_response_head.start != start ||
			frame.write_response_head.length != length)
		throw orbment_ex(error_classification_t::orbment, DLINK_ADDRESS_MISMATCH, "n/a");
	else if(frame.write_response_head.exception_code != 0)
		throw dlink_ex(frame.write_response_head.exception_code, "n/a");

	hostLength = length;
	send(data, hostLength, &remoteLength, &timeout_s);
	if(hostLength != remoteLength)
		throw orbment_ex(error_classification_t::orbment, DLINK_NETWORK_ERROR, "Some data were not sent correctly.");
}

void protocol::host_read_data_fr_remote(MEMORY_SEGMENT_T segment,int32_t start, int32_t length, uint8_t *data, const timespec &timeout)
{
	PROTOCOL_FRAME_T frame;
	uint8_t trans_idx = rand() % 255;
	frame.protocol_head.trans_idx = trans_idx;
	memcpy(frame.protocol_head.protocol_flag, PROTOCOL_FLAG_INFO, PROTOCOL_FLAG_SIZE);
	frame.function_head.function = PROTOCOL_FUNC_CODE_T::READ;
	frame.read_request_head.segment = segment;
	frame.read_request_head.start = start;
	frame.read_request_head.length = length;

	int32_t hostLength = sizeof(PROTOCOL_HEAD_T) + sizeof(PROTOCOL_FUNCTION_HEAD_T) + sizeof(FUNC_READ_REQUEST_HEAD_T);
	int32_t remoteLength;

	timespec timeout_s = timeout;

	send((uint8_t*)&frame, hostLength, &remoteLength, &timeout_s);
	if(hostLength != remoteLength)
		throw orbment_ex(error_classification_t::orbment, DLINK_NETWORK_ERROR, "Some data were not sent correctly.");

	hostLength = sizeof(PROTOCOL_HEAD_T) + sizeof(PROTOCOL_FUNCTION_HEAD_T) + sizeof(FUNC_READ_RESPONSE_HEAD_T);
	recv((uint8_t*)&frame, hostLength, &remoteLength,  &timeout_s);
	if(hostLength != remoteLength)
		throw orbment_ex(error_classification_t::orbment, DLINK_NETWORK_ERROR, "Some data were not received correctly.");
	else if(frame.protocol_head.trans_idx != trans_idx || strncmp(frame.protocol_head.protocol_flag, PROTOCOL_FLAG_INFO, PROTOCOL_FLAG_SIZE) != 0)
		throw orbment_ex(error_classification_t::orbment, DLINK_TRANSID_MISMATCH, "n/a");
	else if(((uint8_t)frame.function_head.function ^ (uint8_t)PROTOCOL_FUNC_CODE_T::READ) != PROTOCOL_FUNC_RESPONSE_FLAG)
		throw orbment_ex(error_classification_t::orbment, DLINK_FUNC_CODE_MISMATCH, "n/a");
	else if(frame.read_response_head.segment != segment ||
			frame.read_response_head.start != start ||
			frame.read_response_head.length != length)
		throw orbment_ex(error_classification_t::orbment, DLINK_ADDRESS_MISMATCH, "n/a");
	else if(frame.read_response_head.exception_code != 0)
		throw dlink_ex(frame.read_response_head.exception_code, "n/a");

	hostLength = length;
	recv(data, hostLength, &remoteLength,  &timeout_s);
	if(hostLength != remoteLength)
		throw orbment_ex(error_classification_t::orbment, DLINK_NETWORK_ERROR, "Some data were not received correctly.");
}

void protocol::remote_dispatch_host_request(const timespec &rtimeout, const timespec &stimeout)
{
	PROTOCOL_FRAME_T frame{};
	frame.protocol_head.protocol_flag[0] = 0;
	PROTOCOL_FUNC_CODE_T function = PROTOCOL_FUNC_CODE_T::READ;
	int32_t start = 0;
	int32_t length = 0;
	MEMORY_SEGMENT_T segment = MEMORY_SEGMENT_T::DEVICE_IO;
	int32_t sourceLength = sizeof(PROTOCOL_FRAME);
	int32_t destLength = 0;

	timespec rtimeout_s = rtimeout;
	timespec stimeout_s = stimeout;

	recv((uint8_t*)&frame, sourceLength, &destLength, &rtimeout_s);

	if(strncmp(frame.protocol_head.protocol_flag, PROTOCOL_FLAG_INFO, PROTOCOL_FLAG_SIZE) == 0)
	{
		if(destLength == sizeof(PROTOCOL_HEAD_T) + sizeof(PROTOCOL_FUNCTION_HEAD_T) + sizeof(FUNC_READ_REQUEST_HEAD_T) &&
				frame.function_head.function == PROTOCOL_FUNC_CODE_T::READ)
		{
			segment = frame.read_request_head.segment;
			start = frame.read_request_head.start;
			length = frame.read_request_head.length;
		}
		else if(destLength == sizeof(PROTOCOL_HEAD_T) + sizeof(PROTOCOL_FUNCTION_HEAD_T) + sizeof(FUNC_WRITE_REQUEST_HEAD_T) &&
				frame.function_head.function == PROTOCOL_FUNC_CODE_T::WRITE)
		{
			segment = frame.write_request_head.segment;
			start = frame.write_request_head.start;
			length = frame.write_request_head.length;
		}
		else
			throw orbment_ex(error_classification_t::orbment, DLINK_INVALID_FUNCTION, "n/a");

		function = frame.function_head.function;
		auto queryResult = query_remote_data_ptr(function, segment, start, length);

		switch((PROTOCOL_FUNC_CODE_T)frame.function_head.function)
		{
		case PROTOCOL_FUNC_CODE_T::WRITE :
			frame.write_response_head.segment = frame.write_request_head.segment;
			frame.write_response_head.start = frame.write_request_head.start;
			frame.write_response_head.length = frame.write_request_head.length;
			frame.write_response_head.exception_code = std::get<0>(queryResult);
			frame.function_head.function = (PROTOCOL_FUNC_CODE_T)((uint8_t)function | PROTOCOL_FUNC_RESPONSE_FLAG);
			sourceLength = sizeof(PROTOCOL_HEAD_T) + sizeof(PROTOCOL_FUNCTION_HEAD_T) + sizeof(FUNC_WRITE_RESPONSE_HEAD_T);
			send((uint8_t*)&frame, sourceLength, &destLength, &stimeout_s);

			if(sourceLength == destLength)
			{
				if(std::get<0>(queryResult) == 0)
				{
					recv(std::get<1>(queryResult), length, &destLength, &rtimeout_s);
					if(length == destLength)
						sync_remote_data(function, segment, start, length, std::get<1>(queryResult));
					else
						throw orbment_ex(error_classification_t::orbment, DLINK_NETWORK_ERROR, "Some data were not received correctly.");
				}
			}
			else
				throw orbment_ex(error_classification_t::orbment, DLINK_NETWORK_ERROR, "Some data were not sent correctly.");

			break;
		case PROTOCOL_FUNC_CODE_T::READ :
			frame.read_response_head.segment = frame.read_request_head.segment;
			frame.read_response_head.start = frame.read_request_head.start;
			frame.read_response_head.length = frame.read_request_head.length;
			frame.read_response_head.exception_code = std::get<0>(queryResult);
			frame.function_head.function = (PROTOCOL_FUNC_CODE_T)((uint8_t)function | PROTOCOL_FUNC_RESPONSE_FLAG);
			sourceLength = sizeof(PROTOCOL_HEAD_T) + sizeof(PROTOCOL_FUNCTION_HEAD_T) + sizeof(FUNC_READ_RESPONSE_HEAD_T);
			send((uint8_t*)&frame, sourceLength, &destLength, &stimeout_s);

			if(sourceLength == destLength)
			{
				if(std::get<0>(queryResult) == 0)
				{
					sync_remote_data(function, segment, start, length, std::get<1>(queryResult));
					send( std::get<1>(queryResult),length, &destLength, &stimeout_s);
					if(length != destLength)
						throw orbment_ex(error_classification_t::orbment, DLINK_NETWORK_ERROR, "Some data were not sent correctly.");
				}
			}
			else
				throw orbment_ex(error_classification_t::orbment, DLINK_NETWORK_ERROR, "Some data were not sent correctly.");

			break;
		default:
			break;
		}
	}
	else
		throw orbment_ex(error_classification_t::orbment, DLINK_INVALID_PROTOCOL, "n/a");
}

}
