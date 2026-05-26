/*
 * r_ec92_device.cpp
 *
 *  Created on: 2026年3月17日
 *      Author: r2h
 */
#include <cstring>
#include <tools/tools.hpp>
#include <spdlog/fmt/fmt.h>

#include "r_ec92_device.hpp"

namespace orb_devices
{
std::shared_ptr<r_ec92_device> r_ec92_device::RJ71EC92(uint32_t base, const std::vector<R_EC92_SLAVE_INDEX_INFO_T>& index)
{
	return std::make_shared<r_ec92_device>(base, index);
}
std::shared_ptr<r_ec92_device> r_ec92_device::RJ71EC92(uint32_t base, uint32_t timeout)
{
	return std::make_shared<r_ec92_device>(base, timeout);
}

r_ec92_device::r_ec92_device(uint32_t base, uint32_t timeout): r_buf_device(base, R_EC92_DEV_BIT_SIZE, R_MODEL_T::RJ71EC92)
{
	timespec counter0, counter1, delta;
	uint32_t t = 0;
	R_EC92_MASTER_DIAG_INFO_T info{};
	clock_gettime(CLOCK_MONOTONIC, &counter0);
	do
	{
		read_buffer(R_EC92_BUF_NUM_OF_SLAVES, sizeof(R_EC92_MASTER_DIAG_INFO_T)/2,  (uint16_t*)&info);
		clock_gettime(CLOCK_MONOTONIC, &counter1);
		orb_utility::timespec_diff(&counter0, &counter1, &delta);
		t = orb_utility::timespec_to_ms(&delta);
	}while(info.configuration_state != R_EC92_CFG_COMPLETE && t < timeout);

	if(info.configuration_state == R_EC92_CFG_COMPLETE)
	{
		if(__number_of_slave_nodes > R_EC92_SLAVES_CAPACITY)
		{
			auto temp = fmt::format("Number of slave nodes(firmware) is {}. The slave capacity(driver) of device@0x{:08x} is {}",
					info.number_of_slaves_registered, base, R_EC92_SLAVES_CAPACITY);
			throw orbment_ex(error_classification_t::orbment, EC92_INVALID_PARAMETERS, temp);
		}

		__number_of_slave_nodes = info.number_of_slaves_registered;
		read_buffer(R_EC92_BUF_SLAVE_ADDR(0), __number_of_slave_nodes, __slave_node_addresses);
		read_buffer(R_EC92_BUF_SLAVE_TX_INDEX(0), sizeof(R_EC92_SLAVE_PDO_INFO_T)/2*__number_of_slave_nodes,
						(uint16_t*)__slave_node_tx_pdo_info);
		read_buffer(R_EC92_BUF_SLAVE_RX_INDEX(0),  sizeof(R_EC92_SLAVE_PDO_INFO_T)/2*__number_of_slave_nodes,
						(uint16_t*)__slave_node_rx_pdo_info);
		for(uint16_t i = 0; i < __number_of_slave_nodes; ++i)
		{
			__slave_adr_to_idx[__slave_node_addresses[i]] = i;

			auto temp = __slave_node_rx_pdo_info[i].slave_data_offset_in_word + __slave_node_rx_pdo_info[i].slave_data_size_in_word;
			if(temp > __rx_size_in_word)
				__rx_size_in_word = temp;

			temp = __slave_node_tx_pdo_info[i].slave_data_offset_in_word + __slave_node_tx_pdo_info[i].slave_data_size_in_word;
			if(temp > __tx_size_in_word)
				__tx_size_in_word = temp;
		}
	}
	else
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} cannot finish configuration within an extended period.", (uint16_t)_model_identifier, _base);
		throw orbment_ex(error_classification_t::orbment, EC92_OPERATION_TIMEOUT, temp);
	}
}

r_ec92_device::r_ec92_device(uint32_t base, const std::vector<R_EC92_SLAVE_INDEX_INFO_T>& index): r_buf_device(base, R_EC92_DEV_BIT_SIZE, R_MODEL_T::RJ71EC92)
{
	if(index.size() > R_EC92_SLAVES_CAPACITY)
	{
		auto temp = fmt::format("Input vector size is {}. The slave capacity of device@0x{:08x} is {}",
				index.size(), base, R_EC92_SLAVES_CAPACITY);
		throw orbment_ex(error_classification_t::orbment, EC92_INVALID_PARAMETERS, temp);
	}

	__number_of_slave_nodes = index.size();
	for(uint16_t i = 0; i < __number_of_slave_nodes; ++i)
	{
		__slave_node_addresses[i] = index[i].slave_address;
		__slave_node_tx_pdo_info[i] = index[i].tx_index;
		__slave_node_rx_pdo_info[i] = index[i].rx_index;
		__slave_adr_to_idx[index[i].slave_address] = i;

		auto temp = __slave_node_rx_pdo_info[i].slave_data_offset_in_word + __slave_node_rx_pdo_info[i].slave_data_size_in_word;
		if(temp > __rx_size_in_word)
			__rx_size_in_word = temp;

		temp = __slave_node_tx_pdo_info[i].slave_data_offset_in_word + __slave_node_tx_pdo_info[i].slave_data_size_in_word;
		if(temp > __tx_size_in_word)
			__tx_size_in_word = temp;
	}
}

r_ec92_device::~r_ec92_device()
{

}

bool r_ec92_device::ready_flag()
{
	return read_x(R_EC92_X_READY_FLAG);
}

uint16_t r_ec92_device::slave_idx_to_addr(uint16_t idx)
{
	if(idx > R_EC92_SLAVES_CAPACITY)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} slave capacity = {}.",
				(uint16_t)_model_identifier, _base, R_EC92_SLAVES_CAPACITY);

		throw orbment_ex(error_classification_t::orbment, EC92_IDX_OUT_OF_RANGE, temp);
	}
	return __slave_node_addresses[idx];
}

uint16_t r_ec92_device::slave_addr_to_idx(uint16_t addr)
{
	if(__slave_adr_to_idx.find(addr) == __slave_adr_to_idx.end())
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} does not have a slave node with address = {}.",
				(uint16_t)_model_identifier, _base, addr);

		throw orbment_ex(error_classification_t::orbment, EC92_PHY_ADDR_NOT_FOUND, temp);
	}
	return __slave_adr_to_idx[addr];
}

void r_ec92_device::read_master_diagnostic_info(R_EC92_MASTER_DIAG_INFO_T *info)
{
	read_buffer(R_EC92_BUF_NUM_OF_SLAVES, sizeof(R_EC92_MASTER_DIAG_INFO_T)/2,  (uint16_t*)info);
}

uint16_t r_ec92_device::read_slaves_error_code(uint16_t addr)
{
	if(__slave_adr_to_idx.find(addr) == __slave_adr_to_idx.end())
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} does not have a slave node with address = {}.",
				(uint16_t)_model_identifier, _base, addr);

		throw orbment_ex(error_classification_t::orbment, EC92_PHY_ADDR_NOT_FOUND, temp);
	}
	uint16_t err;
	read_buffer(R_EC92_BUF_SLAVE_ERROR_STATUS(__slave_adr_to_idx[addr]), 1, &err);
	return err;
}

uint16_t r_ec92_device::read_slaves_error_code(uint16_t idx, uint16_t num, uint16_t* addr, uint16_t* error)
{
	int32_t c = 0;
	if(idx + num > R_EC92_SLAVES_CAPACITY)
		c = R_EC92_SLAVES_CAPACITY > idx ? R_EC92_SLAVES_CAPACITY - idx: 0;
	else
		c = num;
	if(c > 0)
	{
		if(addr != nullptr)
			read_buffer(R_EC92_BUF_SLAVE_ADDR(idx), c, addr);
		if(error != nullptr)
			read_buffer(R_EC92_BUF_SLAVE_ERROR_STATUS(idx), c, error);
	}

	return c;
}

void r_ec92_device::read_slave_node_pdo_info(uint16_t addr, R_EC92_SLAVE_PDO_INFO_T *tx, R_EC92_SLAVE_PDO_INFO_T *rx)
{
	if(__slave_adr_to_idx.find(addr) == __slave_adr_to_idx.end())
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} does not have a slave node with address = {}.",
				(uint16_t)_model_identifier, _base, addr);

		throw orbment_ex(error_classification_t::orbment, EC92_PHY_ADDR_NOT_FOUND, temp);
	}
	if(tx != nullptr)
		memcpy(tx, &__slave_node_tx_pdo_info[__slave_adr_to_idx[addr]], sizeof(R_EC92_SLAVE_PDO_INFO_T));
	if(rx != nullptr)
		memcpy(rx, &__slave_node_rx_pdo_info[__slave_adr_to_idx[addr]], sizeof(R_EC92_SLAVE_PDO_INFO_T));
}

uint32_t r_ec92_device::event_history(uint32_t num, R_EC92_EVENT_T *evts)
{
	uint32_t ret = 0;
	uint32_t next  = 0;
	read_buffer(R_EC92_BUF_EVENT_HEAD, 2, (uint16_t*)&next);
	if(next == 0)
		ret = 0;
	else if(num > R_EC92_EVENTS_CAPACITY)
		ret = R_EC92_EVENTS_CAPACITY;
	else
		ret = num;

	if(ret != 0)
	{
		if(next >= ret)
			read_buffer(R_EC92_BUF_EVENT_INFO((next - ret)),  ret*sizeof(R_EC92_EVENT_T)/2 , (uint16_t*)evts);
		else
		{
			uint32_t offset = (ret - next)*sizeof(R_EC92_EVENT_T)/2;
			read_buffer(R_EC92_BUF_EVENT_INFO(R_EC92_EVENTS_CAPACITY) - offset, offset , (uint16_t*)evts);
			read_buffer(R_EC92_BUF_EVENT_INFO(0), next*sizeof(R_EC92_EVENT_T)/2 , (uint16_t*)evts + offset);
		}
	}
	return ret;
}

uint16_t r_ec92_device::read_slave_pdo(uint32_t timeout, uint16_t offset, uint16_t size, uint16_t *buffer)
{
	timespec counter0, counter1, delta;
	uint32_t t = 0;

	uint16_t inputDataReadResponse, inputDataReadRequest;
	int32_t readSize = offset + size <= R_EC92_INPUT_DATA_SIZE_IN_WORD ? size : R_EC92_INPUT_DATA_SIZE_IN_WORD - offset;

	if(readSize > 0)
	{
		clock_gettime(CLOCK_MONOTONIC, &counter0);
		while(true)
		{
			read_buffer(R_EC92_BUF_INPUT_DATA_READ_REQUEST, 1,  &inputDataReadRequest);
			read_buffer(R_EC92_BUF_INPUT_DATA_READ_RESPONSE, 1, &inputDataReadResponse);
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
			if(inputDataReadRequest == inputDataReadResponse && t < timeout)
				nanosleep(&__polling_interval, nullptr);
			else
				break;
		}

		if(inputDataReadRequest != inputDataReadResponse)
		{
			read_buffer(R_EC92_BUF_INPUT_DATA_PTR + offset, (uint32_t)readSize, buffer);
			write_buffer(R_EC92_BUF_INPUT_DATA_READ_RESPONSE, 1, &inputDataReadRequest);
			return readSize;
		}
		else
		{
			if(timeout != 0)
			{
				auto temp = fmt::format("M0x{:04x}@0x{:08x} cannot finish reading within the specified timeout period.",
						(uint16_t)_model_identifier, _base);

				throw orbment_ex(error_classification_t::orbment, EC92_OPERATION_TIMEOUT, temp);
			}
			return 0;
		}
	}
	else
		return 0;
}

uint16_t r_ec92_device::read_slave_pdo_with_lock(uint32_t timeout, uint16_t offset, uint16_t size, uint16_t *buffer)
{
	try
	{
		_device_write_lock(nullptr);
		auto ret = read_slave_pdo(timeout, offset, size, buffer);
		_device_unlock();
		return ret;
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
}

uint16_t r_ec92_device::write_slave_pdo(uint32_t timeout, uint16_t offset, uint16_t size, uint16_t *buffer)
{
	timespec counter0, counter1, delta;
	uint32_t t = 0;

	uint16_t outputDataReadResponse, outputDataReadRequest;
	int32_t writeSize = offset + size <= R_EC92_OUTPUT_DATA_SIZE_IN_WORD ? size : R_EC92_OUTPUT_DATA_SIZE_IN_WORD - offset;

	if(writeSize > 0)
	{
		clock_gettime(CLOCK_MONOTONIC, &counter0);
		while(true)
		{
			read_buffer(R_EC92_BUF_OUTPUT_DATA_READ_RESPONSE, 1, &outputDataReadResponse);
			read_buffer(R_EC92_BUF_OUTPUT_DATA_READ_REQUEST, 1, &outputDataReadRequest);
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
			if(outputDataReadResponse != outputDataReadRequest && t < timeout)
				nanosleep(&__polling_interval, nullptr);
			else
				break;
		}

		if(outputDataReadResponse == outputDataReadRequest)
		{
			write_buffer(R_EC92_BUF_OUTPUT_DATA_PTR + offset, (uint32_t)writeSize, buffer);
			outputDataReadRequest++;
			outputDataReadRequest &= 0xFF;
			write_buffer(R_EC92_BUF_OUTPUT_DATA_READ_REQUEST, 1, &outputDataReadRequest);
			return writeSize;
		}
		else
		{
			if(timeout != 0)
			{
				auto temp = fmt::format("M0x{:04x}@0x{:08x} cannot finish writing within the specified timeout period.",
						(uint16_t)_model_identifier, _base);

				throw orbment_ex(error_classification_t::orbment, EC92_OPERATION_TIMEOUT, temp);
			}
			return 0;
		}
	}
	else
		return 0;
}

uint16_t r_ec92_device::write_slave_pdo_with_lock(uint32_t timeout, uint16_t offset, uint16_t size, uint16_t *buffer)
{
	try
	{
		_device_write_lock(nullptr);
		auto ret = write_slave_pdo(timeout, offset, size, buffer);
		_device_unlock();
		return ret;
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
}

uint32_t r_ec92_device::sdo_upload(uint32_t timeout, R_EC92_SDO_OBJECT_T* data)
{
	uint32_t error{};

	timespec counter0, counter1, delta;
	uint32_t t = 0;

	uint16_t sdoControlCommand, sdoCompletedCommand;

	bool op = false;

	try
	{
		_device_write_lock(nullptr);

		sdoControlCommand = R_EC92_SDO_NO_COMMAND;
		write_buffer(R_EC92_BUF_SDO_CONTROL_COMMAND, 1, &sdoControlCommand);

		clock_gettime(CLOCK_MONOTONIC, &counter0);
		while(true)
		{
			read_buffer(R_EC92_BUF_SDO_CONTROL_RESPONSE, 1, &sdoCompletedCommand);
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
			if(sdoControlCommand != sdoCompletedCommand && t < timeout)
				nanosleep(&__polling_interval, nullptr);
			else
				break;
		}

		if(sdoControlCommand == sdoCompletedCommand)
		{
			write_buffer(R_EC92_BUF_SDO_TRANSMIT_SLAVE_ADDRESS, 3, (uint16_t*)data);
			sdoControlCommand = R_EC92_SDO_UPLOAD_COMMAND;
			write_buffer(R_EC92_BUF_SDO_CONTROL_COMMAND, 1, &sdoControlCommand);

			do{
				nanosleep(&__polling_interval, nullptr);
				read_buffer(R_EC92_BUF_SDO_CONTROL_RESPONSE, 1, &sdoCompletedCommand);
				clock_gettime(CLOCK_MONOTONIC, &counter1);
				orb_utility::timespec_diff(&counter0, &counter1, &delta);
				t = orb_utility::timespec_to_ms(&delta);
			}while(sdoControlCommand != sdoCompletedCommand && t < timeout);

			if(sdoControlCommand == sdoCompletedCommand)
			{
				read_buffer(R_EC92_BUF_SDO_RECEIVED_SLAVE_ADDRESS, sizeof(R_EC92_SDO_OBJECT_T)/2, (uint16_t*)data);
				read_buffer(R_EC92_BUF_SDO_CONTROL_ERROR, 2, (uint16_t*)&error);
				sdoControlCommand = R_EC92_SDO_NO_COMMAND;
				write_buffer(R_EC92_BUF_SDO_CONTROL_COMMAND, 1, &sdoControlCommand);
			}
			else
				op = true;
		}
		else
			op = true;

		if(op)
		{
			auto temp = fmt::format("M0x{:04x}@0x{:08x} cannot finish uploading sdo within the specified timeout period.",
					(uint16_t)_model_identifier, _base);

			throw orbment_ex(error_classification_t::orbment, EC92_OPERATION_TIMEOUT, temp);
		}

		_device_unlock();
		return error;
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
}

uint32_t r_ec92_device::sdo_download(uint32_t timeout, R_EC92_SDO_OBJECT_T* data)
{
	uint32_t error{};

	timespec counter0, counter1, delta;
	uint32_t t = 0;

	uint16_t sdoControlCommand, sdoCompletedCommand;

	bool op = false;

	try
	{
		_device_write_lock(nullptr);

		sdoControlCommand = R_EC92_SDO_NO_COMMAND;
		write_buffer(R_EC92_BUF_SDO_CONTROL_COMMAND, 1, &sdoControlCommand);

		clock_gettime(CLOCK_MONOTONIC, &counter0);
		while(true)
		{
			read_buffer(R_EC92_BUF_SDO_CONTROL_RESPONSE, 1, &sdoCompletedCommand);
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
			if(sdoControlCommand != sdoCompletedCommand && t < timeout)
				nanosleep(&__polling_interval, nullptr);
			else
				break;
		}

		if(sdoControlCommand == sdoCompletedCommand)
		{
			write_buffer(R_EC92_BUF_SDO_TRANSMIT_SLAVE_ADDRESS, sizeof(R_EC92_SDO_OBJECT_T)/2, (uint16_t*)data);
			sdoControlCommand = R_EC92_SDO_DOWNLOAD_COMMAND;
			write_buffer(R_EC92_BUF_SDO_CONTROL_COMMAND, 1, &sdoControlCommand);
			do{
				nanosleep(&__polling_interval, nullptr);
				read_buffer(R_EC92_BUF_SDO_CONTROL_RESPONSE, 1, &sdoCompletedCommand);
				clock_gettime(CLOCK_MONOTONIC, &counter1);
				orb_utility::timespec_diff(&counter0, &counter1, &delta);
				t = orb_utility::timespec_to_ms(&delta);
			}while(sdoControlCommand != sdoCompletedCommand && t < timeout);

			if(sdoControlCommand == sdoCompletedCommand)
			{
				read_buffer(R_EC92_BUF_SDO_CONTROL_ERROR, 2, (uint16_t*)&error);
				sdoControlCommand = R_EC92_SDO_NO_COMMAND;
				write_buffer(R_EC92_BUF_SDO_CONTROL_COMMAND, 1, &sdoControlCommand);
			}
			else
				op = true;
		}
		else
			op = true;

		if(op)
		{
			auto temp = fmt::format("M0x{:04x}@0x{:08x} cannot finish downloading sdo within the specified timeout period.",
					(uint16_t)_model_identifier, _base);

			throw orbment_ex(error_classification_t::orbment, EC92_OPERATION_TIMEOUT, temp);
		}

		_device_unlock();
		return error;
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
}

uint16_t r_ec92_device::current_master_sm()
{
	uint16_t sm;
	read_buffer(R_EC92_BUF_MASTER_ESM_STATE, 1, &sm);
	return sm;
}

uint16_t r_ec92_device::current_slave_sm(uint16_t idx, uint16_t num, uint16_t* sm)
{
	uint16_t ret = idx + num <= R_EC92_SLAVES_CAPACITY ? num : R_EC92_SLAVES_CAPACITY - idx;
	if(ret > 0)
	{
		read_buffer(R_EC92_BUF_SLAVE_ESM_STATE(idx), ret, sm);
		return ret;
	}
	else
		return 0;
}

uint16_t r_ec92_device::request_master_sm(uint32_t timeout, uint16_t sm)
{
	uint16_t error{};
	R_EC92_MASTER_ESM_REQUEST_T stateRequest;
	R_EC92_MASTER_ESM_RESPONSE_T stateResponse;

	timespec counter0, counter1, delta;
	uint32_t t = 0;

	bool op = false;

	try
	{
		_device_write_lock(nullptr);

		stateRequest.raw = 0;
		write_buffer(R_EC92_BUF_MASTER_ESM_REQUEST, 1, &stateRequest.raw);

		clock_gettime(CLOCK_MONOTONIC, &counter0);
		do{
			read_buffer(R_EC92_BUF_MASTER_ESM_RESPONSE, 1, &stateResponse.raw);
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
		}while(stateRequest.raw != stateResponse.raw && t < timeout);

		if(stateRequest.raw == stateResponse.raw)
		{
			stateRequest.details.esm = sm;
			write_buffer(R_EC92_BUF_MASTER_ESM_REQUEST, 1, &stateRequest.raw);
			do{
				read_buffer(R_EC92_BUF_MASTER_ESM_RESPONSE, 1, &stateResponse.raw);
				clock_gettime(CLOCK_MONOTONIC, &counter1);
				orb_utility::timespec_diff(&counter0, &counter1, &delta);
				t = orb_utility::timespec_to_ms(&delta);
			}while(stateRequest.raw != stateResponse.raw && t < timeout);
			if(stateRequest.raw == stateResponse.raw)
			{
				read_buffer(R_EC92_BUF_MASTER_ESM_REQUEST_RET, 1, &error);
				stateRequest.raw = 0;
				write_buffer(R_EC92_BUF_MASTER_ESM_REQUEST, 1, &stateRequest.raw);
			}
			else
				op = true;
		}
		else
			op = true;

		if(op)
		{
			auto temp = fmt::format("M0x{:04x}@0x{:08x} the master state machine transition cannot be completed within the specified timeout period(->{}).",
					(uint16_t)_model_identifier, _base, sm);

			throw orbment_ex(error_classification_t::orbment, EC92_OPERATION_TIMEOUT, temp);
		}

		_device_unlock();
		return error;
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
}

uint16_t r_ec92_device::request_slave_sm(uint32_t timeout, uint16_t idx, uint16_t sm, bool always_initialize_slave)
{
	uint16_t error{};
	R_EC92_SLAVE_ESM_REQUEST_T stateRequest;
	R_EC92_SLAVE_ESM_RESPONSE_T stateResponse;

	timespec counter0, counter1, delta;
	uint32_t t = 0;
	bool op = false;

	try
	{
		_device_write_lock(nullptr);

		stateRequest.raw = 0;
		write_buffer(R_EC92_BUF_SLAVE_ESM_REQUEST(idx), 1, &stateRequest.raw);

		clock_gettime(CLOCK_MONOTONIC, &counter0);
		do{
			read_buffer(R_EC92_BUF_SLAVE_ESM_RESPONSE(idx), 1, &stateResponse.raw);
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
		}while(stateRequest.raw != stateResponse.raw && t < timeout);

		if(stateRequest.raw == stateResponse.raw)
		{
			stateRequest.details.esm = sm;
			if(always_initialize_slave)
				stateRequest.details.always_initialize_slave = 1;
			write_buffer(R_EC92_BUF_SLAVE_ESM_REQUEST(idx), 1, &stateRequest.raw);
			do{
				read_buffer(R_EC92_BUF_SLAVE_ESM_RESPONSE(idx), 1, &stateResponse.raw);
				clock_gettime(CLOCK_MONOTONIC, &counter1);
				orb_utility::timespec_diff(&counter0, &counter1, &delta);
				t = orb_utility::timespec_to_ms(&delta);
			}while(stateRequest.raw != stateResponse.raw && t < timeout);
			if(stateRequest.raw == stateResponse.raw)
			{
				read_buffer(R_EC92_BUF_SLAVE_ESM_REQUEST_RET(idx), 1, &error);
				stateRequest.raw = 0;
				write_buffer(R_EC92_BUF_SLAVE_ESM_REQUEST(idx), 1, &stateRequest.raw);
			}
			else
				op = true;
		}
		else
			op = true;

		if(op)
		{
			auto temp = fmt::format("M0x{:04x}@0x{:08x} the slave(idx={}) state machine transition cannot be completed within the specified timeout period(->{}).",
					(uint16_t)_model_identifier, _base, idx, sm);
			throw orbment_ex(error_classification_t::orbment, EC92_OPERATION_TIMEOUT, temp);
		}

		_device_unlock();
		return error;
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
}

void r_ec92_device::stop_communication(uint32_t timeout)
{
	__execute_control_command(timeout, R_EC92_CONTROL_STOP_REQUEST);
}

void r_ec92_device::restart_communication(uint32_t timeout)
{
	__execute_control_command(timeout, R_EC92_CONTROL_RESTART_REQUEST);
}

void r_ec92_device::__execute_control_command(uint32_t timeout, uint16_t command)
{
	uint16_t commandRequest;
	uint16_t commandResponse;

	timespec counter0, counter1, delta;
	uint32_t t = 0;
	bool op = false;

	try
	{
		_device_write_lock(nullptr);

		commandRequest = 0;
		write_buffer(R_EC92_BUF_CONTROL_COMMAND, 1, &commandRequest);

		clock_gettime(CLOCK_MONOTONIC, &counter0);
		do{
			read_buffer(R_EC92_BUF_CONTROL_RESPONSE, 1, &commandResponse);
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
		}while(commandRequest != commandResponse && t < timeout);

		if(commandRequest == commandResponse)
		{
			commandRequest = command;
			write_buffer(R_EC92_BUF_CONTROL_COMMAND, 1, &commandRequest);
			do{
				read_buffer(R_EC92_BUF_CONTROL_RESPONSE, 1, &commandResponse);
				clock_gettime(CLOCK_MONOTONIC, &counter1);
				orb_utility::timespec_diff(&counter0, &counter1, &delta);
				t = orb_utility::timespec_to_ms(&delta);
			}while(commandRequest != commandResponse && t < timeout);
			if(commandRequest == commandResponse)
			{
				commandRequest = 0;
				write_buffer(R_EC92_BUF_CONTROL_COMMAND, 1, &commandRequest);
			}
			else
				op = true;
		}
		else
			op = true;

		if(op)
		{
			auto temp = fmt::format("M0x{:04x}@0x{:08x} the specified command(cmd={}) cannot be completed within the specified timeout period.",
					(uint16_t)_model_identifier, _base, command);

			throw orbment_ex(error_classification_t::orbment, EC92_OPERATION_TIMEOUT, temp);
		}

		_device_unlock();
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
}


}
