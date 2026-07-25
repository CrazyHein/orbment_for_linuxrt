/*
 * orbment.cpp
 *
 *  Created on: 2026年1月29日
 *      Author: r2h
 */
#include <driver/driver.hpp>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include "../main/orbment_constant_def.hpp"
#include "orbment.hpp"

namespace orbment
{
void block_signal(const std::vector<int32_t> &signals_ids) noexcept{
	sigset_t sset;
	sigemptyset(&sset);
	for(auto idx: signals_ids)
		sigaddset(&sset, SIGRTMIN+idx);
	pthread_sigmask(SIG_BLOCK, &sset, nullptr);
}

std::shared_ptr<orb_parameters::startup_parameters> load_startup_parameters(const char* eth0, const char* eth1, const char* file_path, const char* lic_path)
{
	return std::make_shared<orb_parameters::startup_parameters>(eth0, eth1, file_path, lic_path);
}

std::shared_ptr<orb_main::io_control> start_orbment_routine(orb_main::LOCAL_DEVICE_INIT local_dev_init,
															orb_main::REMOTE_DEVICE_INIT remote_dev_init,
															orb_main::USER_IO_PRE_PROCESS io_pre_process,
															orb_main::USER_IO_PROCESS io_process,
															const std::vector<orb_main::async_proc_configuration_t>* async_procedures,
															const std::vector<orb_main::daemon_proc_configuration_t>* daemon_procedures,
															orb_main::CPU_SET io_scan_set, orb_main::CPU_SET others_set, orb_main::CPU_SET default_set,
															const char* eth0, const char* eth1,
															const char* param,
															const char* lic,
															const char* variable_catalogue,
															const char* io_list,
															const char* log,
															const char* crash)
{
	auto planb = spdlog::rotating_logger_st("crash_report", crash, 1024*1024, 1);
	planb->set_pattern("[%Y-%m-%d %H:%M:%S.%e] %v");
	std::shared_ptr<orb_main::spdlog_logger> logger{nullptr};
	try
	{
		orb_utility::driver_initialize_with_retry(10, 2);
		orb_utility::set_user_led_status(orb_utility::USER_LED_STATUS_T::OFF);

		auto parameters = load_startup_parameters(eth0, eth1, param, lic);

		std::vector<int> timerIds;
		timerIds.push_back(parameters->io_scan_task_timer_idx());
		timerIds.push_back(parameters->dev_control_task_timer_idx());
		for(auto& remote: parameters->remote_modules)
			timerIds.push_back(remote->ip_timer_idx);
		block_signal(timerIds);

		logger = std::make_shared<orb_main::spdlog_logger>(log, 1024*1024, 10, parameters->logger_configuration.async_message_queue_depth);

		logger->start_loading(nullptr);

		auto temp = fmt::format("orbment-runtime version: {}.{} build id: {:08x}", ORBMENT_MAIN_VERSION, ORBMENT_SUB_VERSION, ORBMENT_BUILD_DATE);
		logger->async_regist_event(error_classification_t::orbment, 0, "start_orbment_routine", temp, false);

		auto ctrl = std::make_shared<orb_main::io_control>(*parameters, variable_catalogue, io_list,
				local_dev_init, remote_dev_init, io_pre_process, io_process, io_scan_set, others_set, default_set, logger);

		if(async_procedures != nullptr)
		{
			for(auto& p : *async_procedures)
			{
				uint32_t period;
				if(p.expected_sync_ms)
					period = *p.expected_sync_ms / parameters->io_scan_task_configuration.task_period_in_ms
								+ (*p.expected_sync_ms % parameters->io_scan_task_configuration.task_period_in_ms == 0 ? 0 : 1);
				else
					period = p.expected_sync_cycles;
				ctrl->register_async_procedure(p.name, p.proc_init, p.proc_body, p.proc_clean, p.in, p.out, period, p.priority);
			}
		}

		if(daemon_procedures != nullptr)
		{
			for(auto& p : *daemon_procedures)
			{
				ctrl->register_daemon_procedure(p.name, p.proc_init, p.proc_body, p.proc_clean, p.in, p.out, p.expected_execution_ms, p.priority);
			}
		}

		ctrl->start();

		logger->sync_regist_event(error_classification_t::orbment, ORBMENT_OK, "start_orbment_routine", "Runtime initialization successfully completed.", false);

		logger->finish_loading(nullptr);

		orb_utility::driver_cleanup();
		return ctrl;
	}
	catch(orbment_ex &e)
	{
		if(logger != nullptr)
		{
			logger->sync_regist_event(e.classification(), e.errorno(), "start_orbment_routine", e.what(), true);
			logger->sync_regist_event(error_classification_t::orbment, ORBMENT_OK, "start_orbment_routine", "Fatal error occurred, runtime is shutting down.", false);
		}
		else
		{
			planb->critical("[{0:04x}|{1:08x}] {2} -> {3}", (uint16_t)e.classification(), e.errorno(), "start_orbment_routine", e.what());
			planb->critical("[{0:04x}|{1:08x}] {2} -> {3}", (uint16_t)error_classification_t::orbment, ORBMENT_OK, "start_orbment_routine", "Fatal error occurred, runtime is shutting down.");

			//led control
			orb_utility::set_user_led_status(orb_utility::USER_LED_STATUS_T::FAST_BLINK);
		}
		orb_utility::driver_cleanup();
		throw;
	}
	catch(std::exception &e)
	{
		if(logger != nullptr)
		{
			logger->sync_regist_event(error_classification_t::crt, ORBMENT_UNKNOWN_ERROR, "start_orbment_routine", e.what(), true);
			logger->sync_regist_event(error_classification_t::orbment, ORBMENT_OK, "start_orbment_routine", "Fatal error occurred, runtime is shutting down.", false);
		}
		else
		{
			planb->critical("[{0:04x}|{1:08x}] {2} -> {3}", (uint16_t)error_classification_t::crt, ORBMENT_UNKNOWN_ERROR, "start_orbment_routine", e.what());
			planb->critical("[{0:04x}|{1:08x}] {2} -> {3}", (uint16_t)error_classification_t::orbment, ORBMENT_OK, "start_orbment_routine", "Fatal error occurred, runtime is shutting down.");

			//led control
			orb_utility::set_user_led_status(orb_utility::USER_LED_STATUS_T::FAST_BLINK);
		}
		orb_utility::driver_cleanup();
		throw;
	}
	catch(...)
	{
		if(logger != nullptr)
		{
			logger->sync_regist_event(error_classification_t::others, ORBMENT_UNKNOWN_ERROR, "start_orbment_routine", "An unknown exception has occurred.", true);
			logger->sync_regist_event(error_classification_t::orbment, ORBMENT_OK, "start_orbment_routine", "Fatal error occurred, runtime is shutting down.", false);
		}
		else
		{
			planb->critical("[{0:04x}|{1:08x}] {2} -> {3}", (uint16_t)error_classification_t::others, ORBMENT_UNKNOWN_ERROR, "start_orbment_routine", "An unknown exception has occurred.");
			planb->critical("[{0:04x}|{1:08x}] {2} -> {3}", (uint16_t)error_classification_t::orbment, ORBMENT_OK, "start_orbment_routine", "Fatal error occurred, runtime is shutting down.");

			//led control
			orb_utility::set_user_led_status(orb_utility::USER_LED_STATUS_T::FAST_BLINK);
		}
		orb_utility::driver_cleanup();
		throw;
	}
}

#ifdef MXRL

std::shared_ptr<orb_devices::r_xy_device> RX10(uint32_t base){
	return orb_devices::r_xy_device::RX10(base);
}
std::shared_ptr<orb_devices::r_xy_device> RX40C7(uint32_t base){
	return orb_devices::r_xy_device::RX40C7(base);
}
std::shared_ptr<orb_devices::r_xy_device> RX41C4(uint32_t base){
	return orb_devices::r_xy_device::RX41C4(base);
}
std::shared_ptr<orb_devices::r_xy_device> RX42C4(uint32_t base){
	return orb_devices::r_xy_device::RX42C4(base);
}
std::shared_ptr<orb_devices::r_xy_device> RX40PC6H(uint32_t base){
	return orb_devices::r_xy_device::RX40PC6H(base);
}
std::shared_ptr<orb_devices::r_xy_device> RX40NC6H(uint32_t base){
	return orb_devices::r_xy_device::RX40NC6H(base);
}
std::shared_ptr<orb_devices::r_xy_device> RX41C6HS(uint32_t base){
	return orb_devices::r_xy_device::RX41C6HS(base);
}
std::shared_ptr<orb_devices::r_xy_device> RX61C6HS(uint32_t base){
	return orb_devices::r_xy_device::RX61C6HS(base);
}
std::shared_ptr<orb_devices::r_xy_device> RY10R2(uint32_t base){
	return orb_devices::r_xy_device::RY10R2(base);
}
std::shared_ptr<orb_devices::r_xy_device> RY40NT5P(uint32_t base){
	return orb_devices::r_xy_device::RY40NT5P(base);
}
std::shared_ptr<orb_devices::r_xy_device> RY41NT2P(uint32_t base){
	return orb_devices::r_xy_device::RY41NT2P(base);
}
std::shared_ptr<orb_devices::r_xy_device> RY41NT2H(uint32_t base){
	return orb_devices::r_xy_device::RY41NT2H(base);
}
std::shared_ptr<orb_devices::r_xy_device> RY42NT2P(uint32_t base){
	return orb_devices::r_xy_device::RY42NT2P(base);
}
std::shared_ptr<orb_devices::r_xy_device> RY40PT5P(uint32_t base){
	return orb_devices::r_xy_device::RY40PT5P(base);
}
std::shared_ptr<orb_devices::r_xy_device> RY41PT1P(uint32_t base){
	return orb_devices::r_xy_device::RY41PT1P(base);
}
std::shared_ptr<orb_devices::r_xy_device> RY41PT2H(uint32_t base){
	return orb_devices::r_xy_device::RY41PT2H(base);
}
std::shared_ptr<orb_devices::r_xy_device> RY42PT1P(uint32_t base){
	return orb_devices::r_xy_device::RY42PT1P(base);
}
std::shared_ptr<orb_devices::r_xy_device> RH42C4NT2P(uint32_t base){
	return orb_devices::r_xy_device::RH42C4NT2P(base);
}
std::shared_ptr<orb_devices::r_xy_device> RX40NC6S_TS_S(uint32_t base){
	return orb_devices::r_xy_device::RX40NC6S_TS_S(base);
}

std::shared_ptr<orb_devices::r_ad_device> R60AD4(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask){
	return orb_devices::r_ad_device::R60AD4(base, mask);
}
std::shared_ptr<orb_devices::r_ad_device> R60ADV8(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask){
	return orb_devices::r_ad_device::R60ADV8(base, mask);
}
std::shared_ptr<orb_devices::r_ad_device> R60ADI8(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask){
	return orb_devices::r_ad_device::R60ADI8(base, mask);
}

std::shared_ptr<orb_devices::r_da_device> R60DA4(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask){
	return orb_devices::r_da_device::R60DA4(base, mask);
}
std::shared_ptr<orb_devices::r_da_device> R60DAV8(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask){
	return orb_devices::r_da_device::R60DAV8(base, mask);
}
std::shared_ptr<orb_devices::r_da_device> R60DAI8(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask){
	return orb_devices::r_da_device::R60DAI8(base, mask);
}

std::shared_ptr<orb_devices::r_ti_device> R60TD8_G(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask){
	return orb_devices::r_ti_device::R60TD8_G(base, mask);
}
std::shared_ptr<orb_devices::r_ti_device> R60RD8_G(uint32_t base, orb_devices::R_A_DEV_CHANNEL_MASK_T mask){
	return orb_devices::r_ti_device::R60RD8_G(base, mask);
}
std::shared_ptr<orb_devices::r_tc_device> R60TCRT4(uint32_t base){
	return orb_devices::r_tc_device::R60TCRT4(base);
}
std::shared_ptr<orb_devices::r_tc_device> R60TCTRT2TT2(uint32_t base){
	return orb_devices::r_tc_device::R60TCTRT2TT2(base);
}

std::shared_ptr<orb_devices::r_ec92_device> RJ71EC92_1(uint32_t base, uint32_t timeout){
	return orb_devices::r_ec92_device::RJ71EC92(base, timeout);
}

std::shared_ptr<orb_devices::r_ec92_device> RJ71EC92_2(uint32_t base, const std::vector<orb_devices::R_EC92_SLAVE_INDEX_INFO_T>& index){
	return orb_devices::r_ec92_device::RJ71EC92(base, index);
}

#endif


std::shared_ptr<orb_peripheral::cip_assembly_io> CIP_MESSAGE_IO(const orb_utility::IPv4_STRING ip, uint16_t port, int32_t sync_priority, int32_t sig_idx,
		int32_t timeout, int32_t interval, uint16_t input_Length, uint16_t output_length){
	return orb_peripheral::cip_assembly_io::CIP_MESSAGE_IO(ip, port, sync_priority, sig_idx, timeout, interval, input_Length, output_length);
}

std::shared_ptr<orb_devices::r_shm_device> R_SHM_DEVICE(uint32_t base, SHM_SIZE_T size){
	switch(size)
	{
	case SHM_SIZE_T::Rx1k_Tx1k:
		return orb_devices::r_shm_device::SHM_PDO_1K_1K(base);
	case SHM_SIZE_T::Rx2k_Tx2k:
		return orb_devices::r_shm_device::SHM_PDO_2K_2K(base);
	case SHM_SIZE_T::Rx4k_Tx4k:
		return orb_devices::r_shm_device::SHM_PDO_4K_4K(base);
	case SHM_SIZE_T::Rx8k_Tx8k:
		return orb_devices::r_shm_device::SHM_PDO_8K_8K(base);
	case SHM_SIZE_T::Rx16k_Tx16k:
		return orb_devices::r_shm_device::SHM_PDO_16K_16K(base);
	case SHM_SIZE_T::Rx32k_Tx32k:
		return orb_devices::r_shm_device::SHM_PDO_32K_32K(base);
	default:
		return nullptr;
	}
}

std::shared_ptr<orb_devices::r_shm_ecat_device> R_SHM_ECAT_IO_MASTER(uint32_t base, const std::vector<orb_devices::R_EC92_SLAVE_INDEX_INFO_T>& index){
	return orb_devices::r_shm_ecat_device::SHM_ECAT_IO_MASTER(base, index);
}

std::shared_ptr<orb_peripheral_modbusrtu::master> MODBUS_RTU_MASTER_1(const char* port, orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db, orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb){
	return std::make_shared<orb_peripheral_modbusrtu::master>(port, br, db, sb, pb);
}

std::shared_ptr<orb_peripheral_modbusrtu::master> MODBUS_RTU_MASTER_2(int32_t dev){
	return std::make_shared<orb_peripheral_modbusrtu::master>(dev);
}

std::shared_ptr<orb_peripheral_modbustcp::master> MODBUS_TCP_MASTER(int32_t dev){
	return std::make_shared<orb_peripheral_modbustcp::master>(dev, nullptr);
}

std::shared_ptr<orb_peripheral_amecjy::mc_master> JY_MC_MASTER_1(const char* port, orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db, orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb){
	return std::make_shared<orb_peripheral_amecjy::mc_master>(port, br, db, sb, pb);
}

std::shared_ptr<orb_peripheral_amecjy::mc_master> JY_MC_MASTER_2(int32_t dev){
	return std::make_shared<orb_peripheral_amecjy::mc_master>(dev);
}

std::shared_ptr<orb_peripheral_comet::ua4_master> UA4_MASTER_1(const char* port, orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db, orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb){
	return std::make_shared<orb_peripheral_comet::ua4_master>(port, br, db, sb, pb);
}

std::shared_ptr<orb_peripheral_comet::ua4_master> UA4_MASTER_2(int32_t dev){
	return std::make_shared<orb_peripheral_comet::ua4_master>(dev);
}

}
