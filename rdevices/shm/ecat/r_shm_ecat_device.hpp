/*
 * r_shm_ecat_device.hpp
 *
 *  Created on: 2026年6月29日
 *      Author: r2h
 */

#ifndef RDEVICES_SHM_ECAT_R_SHM_ECAT_DEVICE_HPP_
#define RDEVICES_SHM_ECAT_R_SHM_ECAT_DEVICE_HPP_

#include <map>

#include <tools/tools.hpp>

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/r_models.hpp"

#include "../../base/r_base_device.hpp"
#include "../r_shm_device.hpp"

#include "r_shm_ecat_device_def.hpp"

using namespace orb_common;

namespace orb_devices
{
class r_shm_ecat_device : public r_base_device
{
public:
	static std::shared_ptr<r_shm_ecat_device> SHM_ECAT_IO_MASTER(uint32_t base, const std::vector<R_EC92_SLAVE_INDEX_INFO_T>& index);
	r_shm_ecat_device(uint32_t base, const std::vector<R_EC92_SLAVE_INDEX_INFO_T>& index);
	virtual ~r_shm_ecat_device();

	uint16_t number_of_slaves_registered() const noexcept{
		return __number_of_slave_nodes;
	}
	uint16_t tx_size_in_word() const noexcept{
		return __tx_size_in_word;
	}
	uint16_t rx_size_in_word() const noexcept{
		return __rx_size_in_word;
	}
	uint32_t get_polling_interval() const noexcept{
		return orb_utility::timespec_to_ms(&__polling_interval);
	}
	void set_polling_interval(uint32_t ms) noexcept{
		orb_utility::ms_to_timespec(ms, &__polling_interval);
	}

	uint16_t slave_idx_to_addr(uint16_t idx);
	uint16_t slave_addr_to_idx(uint16_t addr);

	void read_slave_node_pdo_info(uint16_t addr, R_EC92_SLAVE_PDO_INFO_T *tx, R_EC92_SLAVE_PDO_INFO_T *rx);

	void  read_tx_pdos(SHM_ECAT_DEVICE_PDO_IN_MAPPING_T *mapping);
	void  write_rx_pdos(SHM_ECAT_DEVICE_PDO_OUT_MAPPING_T *mapping);

	uint32_t event_history(uint32_t num, R_EC92_EVENT_T *evts);

	uint32_t sdo_upload(uint32_t timeout, R_EC92_SDO_OBJECT_T* data);
	uint32_t sdo_download(uint32_t timeout, R_EC92_SDO_OBJECT_T* data);

	uint16_t request_master_sm(uint32_t timeout, uint16_t sm);
	uint16_t request_slave_sm(uint32_t timeout, uint16_t idx, uint16_t sm, bool always_initialize_slave);

private:
	r_shm_device __shms;
	uint16_t __slave_node_addresses[R_EC92_SLAVES_CAPACITY]{};
	uint16_t __number_of_slave_nodes{};
	R_EC92_SLAVE_PDO_INFO_T __slave_node_tx_pdo_info[R_EC92_SLAVES_CAPACITY]{};
	R_EC92_SLAVE_PDO_INFO_T __slave_node_rx_pdo_info[R_EC92_SLAVES_CAPACITY]{};
	std::map<uint16_t, uint16_t> __slave_adr_to_idx;

	uint16_t __tx_size_in_word{}, __rx_size_in_word{};

	inline static timespec __polling_interval{0, 5000000};

	void __execute_control_command(uint32_t timeout, uint16_t command);

	SHM_ECAT_DEVICE_CTL_IN_MAPPING_T __ctl_in{};
	SHM_ECAT_DEVICE_CTL_OUT_MAPPING_T __ctl_out{};
};






}
#endif /* RDEVICES_SHM_ECAT_R_SHM_ECAT_DEVICE_HPP_ */
