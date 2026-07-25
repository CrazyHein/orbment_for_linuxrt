/*
 * orbment.hpp
 *
 *  Created on: 2026年1月27日
 *      Author: r2h
 */

#ifndef ORBMENT_HPP_
#define ORBMENT_HPP_

#include <vector>
#include <signal.h>

#include <driver/driver.hpp>

#include "./main/user_parameters.hpp"
#include "./main/tasks/io_control_def.hpp"
#include "./main/tasks/io_control.hpp"
#include "./main/logger/spdlog_logger.hpp"

namespace orbment
{

typedef enum class SHM_SIZE : uint8_t
{
	Rx1k_Tx1k,
	Rx2k_Tx2k,
	Rx4k_Tx4k,
	Rx8k_Tx8k,
	Rx16k_Tx16k,
	Rx32k_Tx32k,
}SHM_SIZE_T;

extern "C"
{

void block_signal(const std::vector<int32_t> &signals_ids) noexcept;

std::shared_ptr<orb_parameters::startup_parameters> load_startup_parameters(const char* eth0 = "eth0", const char* eth1 = "eth1",
																			const char* file_path = "/home/mxr/r2h_task_user_parameters.xml",
																			const char* lic_path = "/home/mxr/lic.bin");

std::shared_ptr<orb_main::io_control> start_orbment_routine(orb_main::LOCAL_DEVICE_INIT local_dev_init = nullptr,
															orb_main::REMOTE_DEVICE_INIT remote_dev_init = nullptr,
															orb_main::USER_IO_PRE_PROCESS io_pre_process = nullptr,
															orb_main::USER_IO_PROCESS io_process = nullptr,
															const std::vector<orb_main::async_proc_configuration_t>* async_procedures = nullptr,
															const std::vector<orb_main::daemon_proc_configuration_t>* daemon_procedures = nullptr,
															orb_main::CPU_SET io_scan_set = nullptr, orb_main::CPU_SET others_set = nullptr, orb_main::CPU_SET default_set = nullptr,
															const char* eth0 = "eth0", const char* eth1 = "eth1",
															const char* param = "/home/mxr/r2h_task_user_parameters.xml",
															const char* lic = "/home/mxr/lic.bin",
															const char* variable_catalogue = "/home/mxr/variable_catalogue.xml",
															const char* io_list = "/home/mxr/io_list.xml",
															const char* log = "/home/mxr/orbment_logs/log.txt",
															const char* crash = "/home/mxr/orbment_logs/crash.log");

inline void set_bit(uint8_t* ptr, const orb_main::PDO_INDEX_T &idx)
{
	uint32_t pos = idx.offset_in_bit % 8;
	*ptr = (uint8_t)((*ptr) | (1 << pos));
}

inline void clr_bit(uint8_t* ptr, const orb_main::PDO_INDEX_T &idx)
{
	uint32_t pos = idx.offset_in_bit % 8;
	*ptr = (uint8_t)((*ptr) & ~(1 << pos));
}

inline void inv_bit(uint8_t* ptr, const orb_main::PDO_INDEX_T &idx)
{
	uint32_t pos = idx.offset_in_bit % 8;
	if((uint8_t)((*ptr) & (1 << pos)) != 0)
		*ptr = (uint8_t)((*ptr) & ~(1 << pos));
	else
		*ptr = (uint8_t)((*ptr) | (1 << pos));
}

inline bool bit_status(uint8_t* ptr, const orb_main::PDO_INDEX_T &idx)
{
	uint32_t pos = idx.offset_in_bit % 8;
	return (uint8_t)((*ptr) & (1 << pos)) != 0;
}

#ifdef MXRL
std::shared_ptr<orb_devices::r_xy_device> RX10(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RX40C7(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RX41C4(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RX42C4(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RX40PC6H(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RX40NC6H(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RX41C6HS(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RX61C6HS(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RY10R2(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RY40NT5P(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RY41NT2P(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RY41NT2H(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RY42NT2P(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RY40PT5P(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RY41PT1P(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RY41PT2H(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RY42PT1P(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RH42C4NT2P(uint32_t base);
std::shared_ptr<orb_devices::r_xy_device> RX40NC6S_TS_S(uint32_t base);

std::shared_ptr<orb_devices::r_ad_device> R60AD4(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask);
std::shared_ptr<orb_devices::r_ad_device> R60ADV8(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask);
std::shared_ptr<orb_devices::r_ad_device> R60ADI8(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask);

std::shared_ptr<orb_devices::r_da_device> R60DA4(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask);
std::shared_ptr<orb_devices::r_da_device> R60DAV8(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask);
std::shared_ptr<orb_devices::r_da_device> R60DAI8(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask);

std::shared_ptr<orb_devices::r_ti_device> R60TD8_G(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask);
std::shared_ptr<orb_devices::r_ti_device> R60RD8_G(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask);

std::shared_ptr<orb_devices::r_tc_device> R60TCRT4(uint32_t base);
std::shared_ptr<orb_devices::r_tc_device> R60TCTRT2TT2(uint32_t base);

std::shared_ptr<orb_devices::r_ec92_device> RJ71EC92_1(uint32_t base, uint32_t timeout);
std::shared_ptr<orb_devices::r_ec92_device> RJ71EC92_2(uint32_t base, const std::vector<orb_devices::R_EC92_SLAVE_INDEX_INFO_T>& index);

#endif

std::shared_ptr<orb_peripheral::cip_assembly_io> CIP_MESSAGE_IO(const orb_utility::IPv4_STRING ip, uint16_t port, int32_t sync_priority, int32_t sig_idx,
		int32_t timeout, int32_t interval, uint16_t input_Length, uint16_t output_length);

std::shared_ptr<orb_devices::r_shm_device> R_SHM_DEVICE(uint32_t base, SHM_SIZE_T size);

std::shared_ptr<orb_devices::r_shm_ecat_device> R_SHM_ECAT_IO_MASTER(uint32_t base, const std::vector<orb_devices::R_EC92_SLAVE_INDEX_INFO_T>& index);

std::shared_ptr<orb_peripheral_modbusrtu::master> MODBUS_RTU_MASTER_1(const char* port, orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db, orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb);
std::shared_ptr<orb_peripheral_modbusrtu::master> MODBUS_RTU_MASTER_2(int32_t dev);

std::shared_ptr<orb_peripheral_modbustcp::master> MODBUS_TCP_MASTER(int32_t dev);

std::shared_ptr<orb_peripheral_amecjy::mc_master> JY_MC_MASTER_1(const char* port, orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db, orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb);
std::shared_ptr<orb_peripheral_amecjy::mc_master> JY_MC_MASTER_2(int32_t dev);

std::shared_ptr<orb_peripheral_comet::ua4_master> UA4_MASTER_1(const char* port, orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db, orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb);
std::shared_ptr<orb_peripheral_comet::ua4_master> UA4_MASTER_2(int32_t dev);

}

}






#endif /* ORBMENT_HPP_ */
