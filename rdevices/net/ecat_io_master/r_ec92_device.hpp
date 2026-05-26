/*
 * r_ec92_device.hpp
 *
 *  Created on: 2026年3月17日
 *      Author: r2h
 */

#ifndef RDEVICES_NET_ECAT_IO_MASTER_R_EC92_DEVICE_HPP_
#define RDEVICES_NET_ECAT_IO_MASTER_R_EC92_DEVICE_HPP_

#include <vector>
#include <map>

#include <tools/tools.hpp>

#include "../../buf/r_buffer_device.hpp"

#include "r_ec92_device_address.hpp"
#include "r_ec92_device_def.hpp"

namespace orb_devices
{
class r_ec92_device: public r_buf_device
{
public:
	static std::shared_ptr<r_ec92_device> RJ71EC92(uint32_t base, const std::vector<R_EC92_SLAVE_INDEX_INFO_T>& index);
	static std::shared_ptr<r_ec92_device> RJ71EC92(uint32_t base, uint32_t timeout);
	r_ec92_device(uint32_t base, uint32_t timeout);
	r_ec92_device(uint32_t base, const std::vector<R_EC92_SLAVE_INDEX_INFO_T>& index);
	virtual ~r_ec92_device();

	uint16_t number_of_slaves_registered() const noexcept;
	uint16_t tx_size_in_word() const noexcept;
	uint16_t rx_size_in_word() const noexcept;

	uint16_t slave_idx_to_addr(uint16_t idx);
	uint16_t slave_addr_to_idx(uint16_t addr);

	void read_master_diagnostic_info(R_EC92_MASTER_DIAG_INFO_T *info);
	uint16_t read_slaves_error_code(uint16_t addr);
	uint16_t read_slaves_error_code(uint16_t idx, uint16_t num, uint16_t* addr, uint16_t* error);

	void read_slave_node_pdo_info(uint16_t addr, R_EC92_SLAVE_PDO_INFO_T *tx, R_EC92_SLAVE_PDO_INFO_T *rx);

	uint32_t event_history(uint32_t num, R_EC92_EVENT_T *evts);

	uint16_t read_slave_pdo(uint32_t timeout, uint16_t offset, uint16_t size, uint16_t *buffer);
	uint16_t read_slave_pdo_with_lock(uint32_t timeout, uint16_t offset, uint16_t size, uint16_t *buffer);
	uint16_t write_slave_pdo(uint32_t timeout, uint16_t offset, uint16_t size, uint16_t *buffer);
	uint16_t write_slave_pdo_with_lock(uint32_t timeout, uint16_t offset, uint16_t size, uint16_t *buffer);

	uint32_t sdo_upload(uint32_t timeout, R_EC92_SDO_OBJECT_T* data);
	uint32_t sdo_download(uint32_t timeout, R_EC92_SDO_OBJECT_T* data);

	uint16_t current_master_sm();
	uint16_t current_slave_sm(uint16_t idx, uint16_t num, uint16_t* sm);

	uint16_t request_master_sm(uint32_t timeout, uint16_t sm);
	uint16_t request_slave_sm(uint32_t timeout, uint16_t idx, uint16_t sm, bool always_initialize_slave);

	void stop_communication(uint32_t timeout);
	void restart_communication(uint32_t timeout);

	uint32_t get_polling_interval() const noexcept{
		return orb_utility::timespec_to_ms(&__polling_interval);
	}

	void set_polling_interval(uint32_t ms) noexcept{
		orb_utility::ms_to_timespec(ms, &__polling_interval);
	}

	virtual	bool ready_flag() override;

private:
	uint16_t __slave_node_addresses[R_EC92_SLAVES_CAPACITY]{};
	uint16_t __number_of_slave_nodes{};
	R_EC92_SLAVE_PDO_INFO_T __slave_node_tx_pdo_info[R_EC92_SLAVES_CAPACITY]{};
	R_EC92_SLAVE_PDO_INFO_T __slave_node_rx_pdo_info[R_EC92_SLAVES_CAPACITY]{};
	std::map<uint16_t, uint16_t> __slave_adr_to_idx;

	uint16_t __tx_size_in_word{}, __rx_size_in_word{};

	inline static timespec __polling_interval{0, 5000000};

	void __execute_control_command(uint32_t timeout, uint16_t command);
};

inline uint16_t r_ec92_device::number_of_slaves_registered() const noexcept{
	return __number_of_slave_nodes;
}

inline uint16_t r_ec92_device::tx_size_in_word() const noexcept{
	return __tx_size_in_word;
}

inline uint16_t r_ec92_device::rx_size_in_word() const noexcept{
	return __rx_size_in_word;
}



}
#endif /* RDEVICES_NET_ECAT_IO_MASTER_R_EC92_DEVICE_HPP_ */
