/*
 * cip_message_master.hpp
 *
 *  Created on: 2026年2月14日
 *      Author: r2h
 */

#ifndef PERIPHERAL_IP_PROTOCOL_CIP_MESSAGE_CIP_MESSAGE_MASTER_HPP_
#define PERIPHERAL_IP_PROTOCOL_CIP_MESSAGE_CIP_MESSAGE_MASTER_HPP_

#include <pthread.h>
#include <socket/socket.hpp>
#include "cip_message_def.hpp"

namespace orb_peripheral_cipmsg
{
class master
{
public:
	master(int32_t dev, pthread_mutex_t *ext_mutex);
	virtual ~master();

	void set_socket(int32_t dev);
	uint8_t get_attribute_single(uint16_t class_id, uint16_t instance_id, bool attribute, uint16_t attribute_id, uint8_t* data, uint16_t* length, const timespec &timeout);
	uint8_t get_assembly_input(uint8_t* data, uint16_t* length, const timespec &timeout);
private:
	int32_t __dev;
	pthread_mutex_t __mutex;
	pthread_mutex_t* __mutex_ptr{nullptr};
	bool __internal_mutex{false};
	uint16_t __transaction{0};

	COMMAND_T __command{};
	RESPONSE_T __response{};

	uint8_t __execute_service_code(uint8_t service_code, uint16_t class_id, uint16_t instance_id, bool attribute, uint16_t attribute_id, uint8_t* wdata, uint16_t wlength,
			uint8_t *size_of_additional, uint8_t *rdata, uint16_t *rlength, const timespec &timeout);
};
}





#endif /* PERIPHERAL_IP_PROTOCOL_CIP_MESSAGE_CIP_MESSAGE_MASTER_HPP_ */
