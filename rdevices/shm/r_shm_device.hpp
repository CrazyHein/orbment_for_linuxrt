/*
 * r_shm_device.hpp
 *
 *  Created on: 2026年6月29日
 *      Author: r2h
 */

#ifndef RDEVICES_SHM_R_SHM_DEVICE_HPP_
#define RDEVICES_SHM_R_SHM_DEVICE_HPP_

#include <vector>
#include <tuple>
#include <memory>

#include <shm/shm.hpp>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "../base/r_base_device.hpp"


using namespace orb_common;

namespace orb_devices
{
class r_shm_device : public r_base_device
{
public:
	static std::shared_ptr<r_shm_device> SHM_PDO_1K_1K(uint32_t base);
	static std::shared_ptr<r_shm_device> SHM_PDO_2K_2K(uint32_t base);
	static std::shared_ptr<r_shm_device> SHM_PDO_4K_4K(uint32_t base);
	static std::shared_ptr<r_shm_device> SHM_PDO_8K_8K(uint32_t base);
	static std::shared_ptr<r_shm_device> SHM_PDO_16K_16K(uint32_t base);
	static std::shared_ptr<r_shm_device> SHM_PDO_32K_32K(uint32_t base);

	r_shm_device(uint32_t base, const std::vector<std::tuple<std::string, uint32_t, uint32_t>> &shms, R_MODEL_T id);
	virtual ~r_shm_device();

	void read_tx_data(uint32_t idx, uint32_t offset, uint32_t size, uint8_t* buf, int32_t timeout = -1);
	void write_rx_data(uint32_t idx, uint32_t offset, uint32_t size, uint8_t* buf, int32_t timeout = -1);
	void clear_rx_data(uint32_t idx, uint32_t offset, uint32_t size, int32_t timeout = -1);
	void read_rx_data(uint32_t idx, uint32_t offset, uint32_t size, uint8_t* buf, int32_t timeout = -1);

	uint32_t num_of_blks() const noexcept{
		return __sizes.size();
	};

	std::tuple<uint32_t, uint32_t> size(uint32_t idx) const{
		return __sizes.at(idx);
	}

private:
	std::vector<std::unique_ptr<orb_utility::shm>> __shms;
	std::vector<std::tuple<uint32_t, uint32_t>> __sizes;
};
}



#endif /* RDEVICES_SHM_R_SHM_DEVICE_HPP_ */
