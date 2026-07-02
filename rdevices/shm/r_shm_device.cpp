/*
 * r_shm_device.cpp
 *
 *  Created on: 2026年6月29日
 *      Author: r2h
 */
#include <spdlog/fmt/fmt.h>

#include "r_shm_device.hpp"

namespace orb_devices
{
std::shared_ptr<r_shm_device> r_shm_device::SHM_PDO_1K_1K(uint32_t base)
{
	std::vector<std::tuple<std::string, uint32_t, uint32_t>> shms = {{"SHM_GENERIC_PDO", 1024, 1024}};
	return std::make_shared<r_shm_device>(base, shms, R_MODEL_T::SHM_GENERIC_PDO_1K_1K);
}

std::shared_ptr<r_shm_device> r_shm_device::SHM_PDO_2K_2K(uint32_t base)
{
	std::vector<std::tuple<std::string, uint32_t, uint32_t>> shms = {{"SHM_GENERIC_PDO", 1024*2, 1024*2}};
	return std::make_shared<r_shm_device>(base, shms, R_MODEL_T::SHM_GENERIC_PDO_2K_2K);
}

std::shared_ptr<r_shm_device> r_shm_device::SHM_PDO_4K_4K(uint32_t base)
{
	std::vector<std::tuple<std::string, uint32_t, uint32_t>> shms = {{"SHM_GENERIC_PDO", 1024*4, 1024*4}};
	return std::make_shared<r_shm_device>(base, shms, R_MODEL_T::SHM_GENERIC_PDO_4K_4K);
}

std::shared_ptr<r_shm_device> r_shm_device::SHM_PDO_8K_8K(uint32_t base)
{
	std::vector<std::tuple<std::string, uint32_t, uint32_t>> shms = {{"SHM_GENERIC_PDO", 1024*8, 1024*8}};
	return std::make_shared<r_shm_device>(base, shms, R_MODEL_T::SHM_GENERIC_PDO_8K_8K);
}

std::shared_ptr<r_shm_device> r_shm_device::SHM_PDO_16K_16K(uint32_t base)
{
	std::vector<std::tuple<std::string, uint32_t, uint32_t>> shms = {{"SHM_GENERIC_PDO", 1024*16, 1024*16}};
	return std::make_shared<r_shm_device>(base, shms, R_MODEL_T::SHM_GENERIC_PDO_16K_16K);
}

std::shared_ptr<r_shm_device> r_shm_device::SHM_PDO_32K_32K(uint32_t base)
{
	std::vector<std::tuple<std::string, uint32_t, uint32_t>> shms = {{"SHM_GENERIC_PDO", 1024*32, 1024*32}};
	return std::make_shared<r_shm_device>(base, shms, R_MODEL_T::SHM_GENERIC_PDO_32K_32K);
}

r_shm_device::r_shm_device(uint32_t base, const std::vector<std::tuple<std::string, uint32_t, uint32_t>> &shms, R_MODEL_T id): r_base_device(base, 16, id)
{
	for(auto &shm : shms)
	{
		__shms.emplace_back(std::make_unique<orb_utility::shm>(
				fmt::format("0x{:08x}_{}_FILE_0x{:08x}_0x{:08x}", base, std::get<0>(shm), std::get<1>(shm), std::get<2>(shm)),
				fmt::format("0x{:08x}_{}_SEM_0x{:08x}_0x{:08x}", base, std::get<0>(shm), std::get<1>(shm), std::get<2>(shm)),
				std::get<1>(shm) + std::get<2>(shm),
				10, 2));
		__sizes.emplace_back(std::get<1>(shm), std::get<2>(shm));
	}
}

r_shm_device::~r_shm_device()
{

}

void r_shm_device::read_tx_data(uint32_t idx, uint32_t offset, uint32_t size, uint8_t* buf, int32_t timeout)
{
	if(idx >= __sizes.size())
		throw orbment_ex(error_classification_t::orbment, OUT_OF_SHM_INDEX, fmt::format("read_shm_tx_data@0x{:08x}[{}]-[{}, {}]", std::get<0>(get_address()), idx, offset, offset + size - 1));

	auto rx = std::get<0>(__sizes[idx]);
	auto tx = std::get<1>(__sizes[idx]);

	if(offset >= tx || offset + size > tx)
		throw orbment_ex(error_classification_t::orbment, OUT_OF_SHM_TX_RANGE, fmt::format("read_shm_tx_data@0x{:08x}[{}]-[{}, {}]", std::get<0>(get_address()), idx, offset, offset + size - 1));

	__shms[idx]->read(rx + offset, size, buf, timeout);
}

void r_shm_device::write_rx_data(uint32_t idx, uint32_t offset, uint32_t size, uint8_t* buf, int32_t timeout)
{
	if(idx >= __sizes.size())
		throw orbment_ex(error_classification_t::orbment, OUT_OF_SHM_INDEX, fmt::format("write_shm_rx_data@0x{:08x}[{}]-[{}, {}]", std::get<0>(get_address()), idx, offset, offset + size - 1));

	auto rx = std::get<0>(__sizes[idx]);

	if(offset >= rx || offset + size > rx)
		throw orbment_ex(error_classification_t::orbment, OUT_OF_SHM_RX_RANGE, fmt::format("write_shm_rx_data@0x{:08x}[{}]-[{}, {}]", std::get<0>(get_address()), idx, offset, offset + size - 1));

	__shms[idx]->write(offset, size, buf, timeout);
}

void r_shm_device::clear_rx_data(uint32_t idx, uint32_t offset, uint32_t size, int32_t timeout)
{
	if(idx >= __sizes.size())
		throw orbment_ex(error_classification_t::orbment, OUT_OF_SHM_INDEX, fmt::format("clear_shm_rx_data@0x{:08x}[{}]-[{}, {}]", std::get<0>(get_address()), idx, offset, offset + size - 1));

	auto rx = std::get<0>(__sizes[idx]);

	if(offset >= rx || offset + size > rx)
		throw orbment_ex(error_classification_t::orbment, OUT_OF_SHM_RX_RANGE, fmt::format("clear_shm_rx_data@0x{:08x}[{}]-[{}, {}]", std::get<0>(get_address()), idx, offset, offset + size - 1));

	__shms[idx]->clear(offset, size, timeout);
}

void r_shm_device::read_rx_data(uint32_t idx, uint32_t offset, uint32_t size, uint8_t* buf, int32_t timeout)
{
	if(idx >= __sizes.size())
		throw orbment_ex(error_classification_t::orbment, OUT_OF_SHM_INDEX, fmt::format("read_shm_rx_data@0x{:08x}[{}]-[{}, {}]", std::get<0>(get_address()), idx, offset, offset + size - 1));

	auto rx = std::get<0>(__sizes[idx]);

	if(offset >= rx || offset + size > rx)
		throw orbment_ex(error_classification_t::orbment, OUT_OF_SHM_RX_RANGE, fmt::format("read_shm_rx_data@0x{:08x}[{}]-[{}, {}]", std::get<0>(get_address()), idx, offset, offset + size - 1));

	__shms[idx]->read(offset, size, buf, timeout);
}





}
