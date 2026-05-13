/*
 * cip_assembly_io.hpp
 *
 *  Created on: 2026年2月15日
 *      Author: r2h
 */

#ifndef PERIPHERAL_IP_DEVICE_CIP_CIP_ASSEMBLY_IO_HPP_
#define PERIPHERAL_IP_DEVICE_CIP_CIP_ASSEMBLY_IO_HPP_

#include <memory>

#include "cip_assembly_io_def.hpp"
#include "../../ip_protocol/cip_message/cip_message_master.hpp"

using namespace orb_peripheral_cipmsg;

namespace orb_peripheral
{
class cip_assembly_io: public ip_base_device
{
public:
	static std::shared_ptr<cip_assembly_io> CIP_MESSAGE_IO(const orb_utility::IPv4_STRING ip, uint16_t port, int32_t sync_priority, int32_t sig_idx,
			int32_t timeout, int32_t interval, uint16_t input_Length, uint16_t output_length);
	cip_assembly_io(const orb_utility::IPv4_STRING ip, uint16_t port, int32_t sync_priority, int32_t sig_idx,
			int32_t timeout, int32_t interval, uint16_t input_Length, uint16_t output_length);
	virtual ~cip_assembly_io();
	virtual uint32_t get_device_switch() override;
	virtual void set_device_switch(uint32_t sw) override;

	void read_info(CIP_ASSEMBLY_IO_UNIT_INFO_T &info) const;
	uint16_t input_size_in_byte() const noexcept;
	uint16_t output_size_in_byte() const noexcept;
	void read_input_data(uint8_t* data, uint16_t &length, CIP_ASSEMBLY_IO_UNIT_DIAG_T &status);

	static const char* __data_sync_routine_name;
protected:
	pthread_t 											__sync_task{};
	static void* 										__sync_routine(void *host);
	pthread_mutex_t										__sync_access_mutex{};
	timer_t 											__sync_timer_id{};
	sigset_t											__sync_set{};

	master												__protocol;

	bool												__sync_task_terminate{false};
	bool												__tx_data_holding{false};

	CIP_ASSEMBLY_IO_UNIT_INFO_T							__info{};
	CIP_ASSEMBLY_IO_UNIT_DIAG_T							__diag{};

	uint8_t*											__input_data_ptr{nullptr};
	uint8_t*											__output_data_ptr{nullptr};
	uint8_t*											__input_data_backend_ptr{nullptr};
	uint8_t*											__output_data_backend_ptr{nullptr};

	void												__clean();
};


inline uint16_t cip_assembly_io::input_size_in_byte() const noexcept {return __info.input_size_in_byte;}
inline uint16_t cip_assembly_io::output_size_in_byte() const noexcept {return __info.output_size_in_byte;}

}






#endif /* PERIPHERAL_IP_DEVICE_CIP_CIP_ASSEMBLY_IO_HPP_ */
