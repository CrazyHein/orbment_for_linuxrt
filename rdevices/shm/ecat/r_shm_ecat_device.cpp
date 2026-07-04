/*
 * r_shm_ecat_device.cpp
 *
 *  Created on: 2026年7月2日
 *      Author: r2h
 */
#include <spdlog/fmt/fmt.h>

#include "r_shm_ecat_device.hpp"

namespace orb_devices
{
std::shared_ptr<r_shm_ecat_device> r_shm_ecat_device::SHM_ECAT_IO_MASTER(uint32_t base, const std::vector<R_EC92_SLAVE_INDEX_INFO_T>& index)
{
	return std::make_shared<r_shm_ecat_device>(base, index);
}

r_shm_ecat_device::r_shm_ecat_device(uint32_t base, const std::vector<R_EC92_SLAVE_INDEX_INFO_T>& index): r_base_device(base, 16, R_MODEL_T::SHM_ECAT_IO_MASTER),
		__shms{	base,
				{
					{"SHM_ECAT_IO_MASTER_PDO_IO", sizeof(SHM_ECAT_DEVICE_PDO_OUT_MAPPING), sizeof(SHM_ECAT_DEVICE_PDO_IN_MAPPING)},
					{"SHM_ECAT_IO_MASTER_CTL_IO", sizeof(SHM_ECAT_DEVICE_CTL_IN_MAPPING), sizeof(SHM_ECAT_DEVICE_CTL_OUT_MAPPING)}
				},
				R_MODEL_T::SHM_ECAT_IO_MASTER}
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


r_shm_ecat_device::~r_shm_ecat_device()
{

}

uint16_t r_shm_ecat_device::slave_idx_to_addr(uint16_t idx)
{
	if(idx > R_EC92_SLAVES_CAPACITY)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} slave capacity = {}.",
				(uint16_t)_model_identifier, _base, R_EC92_SLAVES_CAPACITY);

		throw orbment_ex(error_classification_t::orbment, EC92_IDX_OUT_OF_RANGE, temp);
	}
	return __slave_node_addresses[idx];
}

uint16_t r_shm_ecat_device::slave_addr_to_idx(uint16_t addr)
{
	if(__slave_adr_to_idx.find(addr) == __slave_adr_to_idx.end())
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} does not have a slave node with address = {}.",
				(uint16_t)_model_identifier, _base, addr);

		throw orbment_ex(error_classification_t::orbment, EC92_PHY_ADDR_NOT_FOUND, temp);
	}
	return __slave_adr_to_idx[addr];
}

void r_shm_ecat_device::read_slave_node_pdo_info(uint16_t addr, R_EC92_SLAVE_PDO_INFO_T *tx, R_EC92_SLAVE_PDO_INFO_T *rx)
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

void r_shm_ecat_device::read_tx_pdos(SHM_ECAT_DEVICE_PDO_IN_MAPPING_T *mapping)
{
	__shms.read_tx_data(0, 0, sizeof(SHM_ECAT_DEVICE_PDO_IN_MAPPING_T), (uint8_t*)mapping, 0);
}

void r_shm_ecat_device::write_rx_pdos(SHM_ECAT_DEVICE_PDO_OUT_MAPPING_T *mapping)
{
	__shms.write_rx_data(0, 0, sizeof(SHM_ECAT_DEVICE_PDO_OUT_MAPPING_T), (uint8_t*)mapping, 0);
}

uint32_t r_shm_ecat_device::event_history(uint32_t num, R_EC92_EVENT_T *evts)
{
	return 0;
}

uint32_t r_shm_ecat_device::sdo_upload(uint32_t timeout, R_EC92_SDO_OBJECT_T* data)
{
	uint32_t error{};

	timespec counter0, counter1, delta;
	uint32_t t = 0;

	bool op = false;

	try
	{
		_device_write_lock(nullptr);

		clock_gettime(CLOCK_MONOTONIC, &counter0);
		while(true)
		{
			__shms.read_tx_data(1, 0, sizeof(__ctl_out.device_handshake_byte), (uint8_t*)&__ctl_out.device_handshake_byte, 0);
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
			if(__ctl_out.device_handshake_byte != __ctl_in.host_handshake_byte && t < timeout)
				nanosleep(&__polling_interval, nullptr);
			else
				break;
		}

		if(__ctl_out.device_handshake_byte == __ctl_in.host_handshake_byte)
		{
			__ctl_in.control_command = SHM_ECAT_CONTROL_COMMAND_T::UPLOAD_SDO;
			__ctl_in.upload_sdo.slave_address = data->slave_address;
			__ctl_in.upload_sdo.object_index = data->object_index;
			__ctl_in.upload_sdo.object_sub_index = data->object_sub_index;
			__ctl_in.upload_sdo.timeout = timeout;
			__ctl_in.host_handshake_byte ++;
			__shms.write_rx_data(1, 0,
					sizeof(__ctl_in.host_handshake_byte) + sizeof(__ctl_in.control_command) + sizeof(__ctl_in.upload_sdo),
					(uint8_t*)&__ctl_in, 0);

			do{
				nanosleep(&__polling_interval, nullptr);
				__shms.read_tx_data(1, 0, sizeof(__ctl_out.device_handshake_byte), (uint8_t*)&__ctl_out.device_handshake_byte, 0);
				clock_gettime(CLOCK_MONOTONIC, &counter1);
				orb_utility::timespec_diff(&counter0, &counter1, &delta);
				t = orb_utility::timespec_to_ms(&delta);
			}while(__ctl_out.device_handshake_byte != __ctl_in.host_handshake_byte && t < timeout);

			if(__ctl_out.device_handshake_byte == __ctl_in.host_handshake_byte)
			{
				__shms.read_tx_data(1, 0,
						sizeof(__ctl_out.device_handshake_byte) + sizeof(__ctl_out.control_result) + sizeof(__ctl_out.upload_sdo),
						(uint8_t*)&__ctl_out, 0);
				*data = __ctl_out.upload_sdo.sdo;
				error = __ctl_out.upload_sdo.error;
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

uint32_t r_shm_ecat_device::sdo_download(uint32_t timeout, R_EC92_SDO_OBJECT_T* data)
{
	uint32_t error{};

	timespec counter0, counter1, delta;
	uint32_t t = 0;

	bool op = false;

	try
	{
		_device_write_lock(nullptr);

		clock_gettime(CLOCK_MONOTONIC, &counter0);
		while(true)
		{
			__shms.read_tx_data(1, 0, sizeof(__ctl_out.device_handshake_byte), (uint8_t*)&__ctl_out.device_handshake_byte, 0);
			clock_gettime(CLOCK_MONOTONIC, &counter1);
			orb_utility::timespec_diff(&counter0, &counter1, &delta);
			t = orb_utility::timespec_to_ms(&delta);
			if(__ctl_out.device_handshake_byte != __ctl_in.host_handshake_byte && t < timeout)
				nanosleep(&__polling_interval, nullptr);
			else
				break;
		}

		if(__ctl_out.device_handshake_byte == __ctl_in.host_handshake_byte)
		{
			__ctl_in.control_command = SHM_ECAT_CONTROL_COMMAND_T::DOWNLOAD_SDO;
			__ctl_in.download_sdo.sdo = *data;
			__ctl_in.download_sdo.timeout = timeout;
			__ctl_in.host_handshake_byte ++;
			__shms.write_rx_data(1, 0,
					sizeof(__ctl_in.host_handshake_byte) + sizeof(__ctl_in.control_command) + sizeof(__ctl_in.download_sdo),
					(uint8_t*)&__ctl_in, 0);

			do{
				nanosleep(&__polling_interval, nullptr);
				__shms.read_tx_data(1, 0, sizeof(__ctl_out.device_handshake_byte), (uint8_t*)&__ctl_out.device_handshake_byte, 0);
				clock_gettime(CLOCK_MONOTONIC, &counter1);
				orb_utility::timespec_diff(&counter0, &counter1, &delta);
				t = orb_utility::timespec_to_ms(&delta);
			}while(__ctl_out.device_handshake_byte != __ctl_in.host_handshake_byte && t < timeout);

			if(__ctl_out.device_handshake_byte == __ctl_in.host_handshake_byte)
			{
				__shms.read_tx_data(1, 0,
						sizeof(__ctl_out.device_handshake_byte) + sizeof(__ctl_out.control_result) + sizeof(__ctl_out.download_sdo),
						(uint8_t*)&__ctl_out, 0);
				error = __ctl_out.download_sdo.error;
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

uint16_t r_shm_ecat_device::request_master_sm(uint32_t timeout, uint16_t sm)
{
	return 0;
}

uint16_t r_shm_ecat_device::request_slave_sm(uint32_t timeout, uint16_t idx, uint16_t sm, bool always_initialize_slave)
{
	return 0;
}

void r_shm_ecat_device::__execute_control_command(uint32_t timeout, uint16_t command)
{

}

}
