/*
 * capacitor.cpp
 *
 *  Created on: 2026年7月23日
 *      Author: r2h
 */
#include <cstring>

#include "capacitor.hpp"

using namespace orb_utility;

namespace orb_peripheral_comet
{
ua4_master::ua4_master(const char* port,
				orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db,
				orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb): __ext_dev{false}
{
	__dev_handle = serial_port_open(port, br, db, sb, pb);
}

ua4_master::ua4_master(int32_t dev): __dev_handle{dev}, __ext_dev{true}
{

}

ua4_master::~ua4_master()
{
	if(__ext_dev == false)
		serial_port_close(__dev_handle);
	__dev_handle = -1;
}

UA4_EXECUTION_STATUS_T ua4_master::trigger_full_reference_run(uint8_t address, const timespec &timeout)
{
	return __move(address, UA4_COMMAND_T::TRIGGER_FULL_REFERENCE_RUN, nullptr, 0, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::trigger_go_to_capacitance(uint8_t address, uint16_t capacitance, const timespec &timeout)
{
	uint8_t parameters[2] = {(uint8_t)(capacitance >> 8), (uint8_t)(capacitance & 0x00ff)};
	return __move(address, UA4_COMMAND_T::TRIGGER_GO_TO_CAPACITANCE, parameters, 2, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::trigger_go_to_full_step_position(uint8_t address, uint16_t steps, const timespec &timeout)
{
	uint8_t parameters[2] = {(uint8_t)(steps >> 8), (uint8_t)(steps & 0x00ff)};
	return __move(address, UA4_COMMAND_T::TRIGGER_GO_TO_FULL_STEP_POS, parameters, 2, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::trigger_go_to_full_steps(uint8_t address, int16_t steps, const timespec &timeout)
{
	uint8_t parameters[2] = {(uint8_t)(steps >> 8), (uint8_t)(steps & 0x00ff)};
	return __move(address, UA4_COMMAND_T::TRIGGER_GO_TO_FULL_STEPS, parameters, 2, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::trigger_go_to_cmin(uint8_t address, const timespec &timeout)
{
	return __move(address, UA4_COMMAND_T::TRIGGER_GO_TO_CMIN, nullptr, 0, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::trigger_go_to_cmax(uint8_t address, const timespec &timeout)
{
	return __move(address, UA4_COMMAND_T::TRIGGER_GO_TO_CMAX, nullptr, 0, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::trigger_go_to_micro_step_position(uint8_t address, uint32_t steps, const timespec &timeout)
{
	uint8_t parameters[4] = {	(uint8_t)((steps >> 24) & 0xff), (uint8_t)((steps >> 16) & 0xff),
								(uint8_t)((steps >> 8) & 0xff),  (uint8_t)((steps >> 0) & 0xff)};
	return __move(address, UA4_COMMAND_T::TRIGGER_GO_TO_MICRO_STEP_POS, parameters, 4, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::trigger_go_to_micro_steps(uint8_t address, int32_t steps, const timespec &timeout)
{
	uint8_t parameters[4] = {	(uint8_t)((steps >> 24) & 0xff), (uint8_t)((steps >> 16) & 0xff),
								(uint8_t)((steps >> 8) & 0xff),  (uint8_t)((steps >> 0) & 0xff)};
	return __move(address, UA4_COMMAND_T::TRIGGER_GO_TO_MICRO_STEPS, parameters, 4, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::trigger_go_to_stored_position(uint8_t address, uint8_t idx, const timespec &timeout)
{
	return __move(address, UA4_COMMAND_T::TRIGGER_GO_TO_STORED_POSITION, &idx, 1, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::check_command_execution_status(uint8_t address, UA4_COMMAND_T command, const timespec &timeout)
{
	auto len = __build_cmd(address, (UA4_COMMAND_T)((uint16_t)command + 1), nullptr, 0);
	__ack_mv_done.set_address(address);
	__ack_mv_in_progress.set_address(address);
	__ack_mv_not_triggered.set_address(address);

	timespec timeout_s = timeout;

	try
	{
		serial_port_send(__dev_handle, __tx_buf, len, &timeout_s);
		serial_port_recv(__dev_handle, __rx_buf, sizeof(UA4_MOVE_ACK_T), &timeout_s);

		if(memcmp(&__ack_mv_done, __rx_buf, sizeof(UA4_MOVE_ACK_T)) == 0)
			return UA4_EXECUTION_STATUS_T::DONE;
		else if(memcmp(&__ack_mv_in_progress, __rx_buf, sizeof(UA4_MOVE_ACK_T))  == 0)
			return UA4_EXECUTION_STATUS_T::IN_PROGRESS;
		else if(memcmp(&__ack_mv_not_triggered, __rx_buf, sizeof(UA4_MOVE_ACK_T))  == 0)
			return UA4_EXECUTION_STATUS_T::NOT_TRIGGERED;
		else
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

UA4_EXECUTION_STATUS_T ua4_master::set_acceleration_speed_idx(uint8_t address, uint8_t acc_idx, uint8_t start_idx, uint8_t drv_idx, const timespec &timeout)
{
	uint8_t parameters[2]{acc_idx, (uint8_t)((start_idx << 4) | drv_idx)};
	return __set(address, UA4_COMMAND_T::SET_ACCELERATION_SPEED_IDX, parameters, 2, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::set_current(uint8_t address, uint8_t idle, uint8_t drive, const timespec &timeout)
{
	uint8_t parameters[2]{idle, drive};
	return __set(address, UA4_COMMAND_T::SET_CURRENT, parameters, 2, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::set_slave_address(uint8_t address, uint8_t slv_idx, const timespec &timeout)
{
	uint8_t parameters[1]{slv_idx};
	return __set(address, UA4_COMMAND_T::SET_SLAVE_ADDR, parameters, 1, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::set_baud_rate(uint8_t address, UA4_BAUD_RATE_T rs232, UA4_BAUD_RATE_T rs485, const timespec &timeout)
{
	uint8_t parameters[2]{(uint8_t)rs232, (uint8_t)rs485};
	return __set(address, UA4_COMMAND_T::SET_BAUD_RATE, parameters, 2, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::set_lower_customer_limit(uint8_t address, uint16_t limit, const timespec &timeout)
{
	uint8_t parameters[2]{(uint8_t)(limit >> 8), (uint8_t)(limit & 0x00ff)};
	return __set(address, UA4_COMMAND_T::SET_LOWER_CUSTOMER_LIMIT, parameters, 2, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::set_upper_customer_limit(uint8_t address, uint16_t limit, const timespec &timeout)
{
	uint8_t parameters[2]{(uint8_t)(limit >> 8), (uint8_t)(limit & 0x00ff)};
	return __set(address, UA4_COMMAND_T::SET_UPPER_CUSTOMER_LIMIT, parameters, 2, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::store_indexed_position(uint8_t address, uint8_t idx, uint16_t steps, const timespec &timeout)
{
	uint8_t parameters[3]{idx, (uint8_t)(steps >> 8), (uint8_t)(steps & 0x00ff)};
	return __set(address, UA4_COMMAND_T::STORE_INDEXED_POS, parameters, 3, timeout);
}

UA4_EXECUTION_STATUS_T ua4_master::get_acutal_capacitance(uint8_t address, uint16_t *cap, const timespec &timeout)
{
	uint8_t temp[2]{};
	auto status = __get(address, UA4_COMMAND_T::GET_ACTUAL_CAPACITANCE, nullptr, 0, temp, 2, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		*cap = (temp[0] << 8) | (temp[1]);
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_acutal_full_step_position(uint8_t address, uint16_t *pos, const timespec &timeout)
{
	uint8_t temp[2]{};
	auto status = __get(address, UA4_COMMAND_T::GET_ACUTAL_FULL_STEP_POS, nullptr, 0, temp, 2, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		*pos = (temp[0] << 8) | (temp[1]);
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_min_capacitance(uint8_t address, uint16_t *cap, const timespec &timeout)
{
	uint8_t temp[2]{};
	auto status = __get(address, UA4_COMMAND_T::GET_MIN_CAPACITANCE, nullptr, 0, temp, 2, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		*cap = (temp[0] << 8) | (temp[1]);
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_max_capacitance(uint8_t address, uint16_t *cap, const timespec &timeout)
{
	uint8_t temp[2]{};
	auto status = __get(address, UA4_COMMAND_T::GET_MAX_CAPACITANCE, nullptr, 0, temp, 2, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		*cap = (temp[0] << 8) | (temp[1]);
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_min_full_step_position(uint8_t address, uint16_t *pos, const timespec &timeout)
{
	uint8_t temp[2]{};
	auto status = __get(address, UA4_COMMAND_T::GET_MIN_FULL_STEP_POS, nullptr, 0, temp, 2, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		*pos = (temp[0] << 8) | (temp[1]);
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_max_full_step_position(uint8_t address, uint16_t *pos, const timespec &timeout)
{
	uint8_t temp[2]{};
	auto status = __get(address, UA4_COMMAND_T::GET_MAX_FULL_STEP_POS, nullptr, 0, temp, 2, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		*pos = (temp[0] << 8) | (temp[1]);
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_acceleration_speed(uint8_t address, uint8_t *acc, uint8_t *drv, const timespec &timeout)
{
	uint8_t temp[2]{};
	auto status = __get(address, UA4_COMMAND_T::GET_ACCELERATION_SPEED_IDX, nullptr, 0, temp, 2, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
	{
		*acc = temp[0];
		*drv = temp[1];
	}
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_status(uint8_t address, UA4_ERROR_T *error, const timespec &timeout)
{
	uint8_t temp[2]{};
	auto status = __get(address, UA4_COMMAND_T::GET_STATUS, nullptr, 0, temp, 2, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		memcpy(error, &temp[0], 1);
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_c_curve_indexed_full_step_capacitance(uint8_t address, uint16_t idx, uint16_t *full_steps, uint16_t *cap, const timespec &timeout)
{
	uint8_t parameters[2]{(uint8_t)(idx >> 8), (uint8_t)(idx & 0x00ff)};
	uint8_t temp[6]{};
	auto status = __get(address, UA4_COMMAND_T::GET_C_CURVE_INDEXED_FULL_STEP_CAPACITANCE, parameters, 2, temp, 6, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
	{
		if(memcmp(parameters, temp, sizeof(parameters)) != 0)
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
		*full_steps = (temp[2] << 8) | (temp[3]);
		*cap = (temp[4] << 8) | (temp[5]);
	}
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_temperature(uint8_t address, int8_t *temperature, const timespec &timeout)
{
	uint8_t temp[1]{};
	auto status = __get(address, UA4_COMMAND_T::GET_CONTROLLER_TEMPERATURE, nullptr, 0, temp, 1, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		*temperature = (int8_t)temp[0];
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_micro_step_position(uint8_t address, uint32_t *steps, const timespec &timeout)
{
	uint8_t temp[4]{};
	auto status = __get(address, UA4_COMMAND_T::GET_MICRO_STEP_POS, nullptr, 0, temp, 4, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		*steps = (temp[0] << 24) + (temp[1] << 16) + (temp[2] << 8) + temp[3];
	return status;
}

std::tuple<UA4_EXECUTION_STATUS_T, std::string> ua4_master::get_firmware_version(uint8_t address, const timespec &timeout)
{
	uint8_t temp[11]{};
	auto status = __get(address, UA4_COMMAND_T::GET_FIRMWARE_VERSION, nullptr, 0, temp, 11, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		return std::tuple<UA4_EXECUTION_STATUS_T, std::string>(status, std::string((const char*)temp, sizeof(temp)));
	else
		return std::tuple<UA4_EXECUTION_STATUS_T, std::string>(status, "");

}

std::tuple<UA4_EXECUTION_STATUS_T, std::string> ua4_master::get_serial_number(uint8_t address, const timespec &timeout)
{
	uint8_t temp[8]{};
	auto status = __get(address, UA4_COMMAND_T::GET_SERIAL_NUMBER, nullptr, 0, temp, 8, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		return std::tuple<UA4_EXECUTION_STATUS_T, std::string>(status, std::string((const char*)temp, sizeof(temp)));
	else
		return std::tuple<UA4_EXECUTION_STATUS_T, std::string>(status, "");
}

UA4_EXECUTION_STATUS_T ua4_master::get_cmin_nom(uint8_t address, uint16_t *cap, const timespec &timeout)
{
	uint8_t temp[2]{};
	auto status = __get(address, UA4_COMMAND_T::GET_CMIN_NOM, nullptr, 0, temp, 2, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		*cap = (temp[0] << 8) | (temp[1]);
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_cmax_nom(uint8_t address, uint16_t *cap, const timespec &timeout)
{
	uint8_t temp[2]{};
	auto status = __get(address, UA4_COMMAND_T::GET_CMAX_NOM, nullptr, 0, temp, 2, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
		*cap = (temp[0] << 8) | (temp[1]);
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_lower_customer_limit(uint8_t address, uint16_t *cap, const timespec &timeout)
{
	uint8_t parameters[1]{0x01};
	uint8_t temp[3]{};
	auto status = __get(address, UA4_COMMAND_T::GET_LIMIT, parameters, 1, temp, 3, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
	{
		if(temp[0] != parameters[0])
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
		*cap = (temp[1] << 8) | (temp[2]);
	}
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_upper_customer_limit(uint8_t address, uint16_t *cap, const timespec &timeout)
{
	uint8_t parameters[1]{0x02};
	uint8_t temp[3]{};
	auto status = __get(address, UA4_COMMAND_T::GET_LIMIT, parameters, 1, temp, 3, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
	{
		if(temp[0] != parameters[0])
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
		*cap = (temp[1] << 8) | (temp[2]);
	}
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_lower_factory_limit(uint8_t address, uint16_t *cap, const timespec &timeout)
{
	uint8_t parameters[1]{0x03};
	uint8_t temp[3]{};
	auto status = __get(address, UA4_COMMAND_T::GET_LIMIT, parameters, 1, temp, 3, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
	{
		if(temp[0] != parameters[0])
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
		*cap = (temp[1] << 8) | (temp[2]);
	}
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_upper_factory_limit(uint8_t address, uint16_t *cap, const timespec &timeout)
{
	uint8_t parameters[1]{0x04};
	uint8_t temp[3]{};
	auto status = __get(address, UA4_COMMAND_T::GET_LIMIT, parameters, 1, temp, 3, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
	{
		if(temp[0] != parameters[0])
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
		*cap = (temp[1] << 8) | (temp[2]);
	}
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_preset_capacitance(uint8_t address, uint16_t *cap, const timespec &timeout)
{
	uint8_t parameters[1]{0x00};
	uint8_t temp[3]{};
	auto status = __get(address, UA4_COMMAND_T::GET_PRESET, parameters, 1, temp, 3, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
	{
		if(temp[0] != parameters[0])
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
		*cap = (temp[1] << 8) | (temp[2]);
	}
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_preset_full_step_position(uint8_t address, uint16_t *steps, const timespec &timeout)
{
	uint8_t parameters[1]{0x01};
	uint8_t temp[3]{};
	auto status = __get(address, UA4_COMMAND_T::GET_PRESET, parameters, 1, temp, 3, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
	{
		if(temp[0] != parameters[0])
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
		*steps = (temp[1] << 8) | (temp[2]);
	}
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::get_stored_full_step_position(uint8_t address, uint8_t idx, uint16_t *steps, const timespec &timeout)
{
	uint8_t parameters[1]{idx};
	uint8_t temp[3]{};
	auto status = __get(address, UA4_COMMAND_T::GET_STORED_FULL_STEP_POS, parameters, 1, temp, 3, timeout);

	if(status == UA4_EXECUTION_STATUS_T::APPROVED)
	{
		if(temp[0] != parameters[0])
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
		*steps = (temp[1] << 8) | (temp[2]);
	}
	return status;
}

UA4_EXECUTION_STATUS_T ua4_master::__move(uint8_t address, UA4_COMMAND_T command, uint8_t* parameters, size_t size, const timespec &timeout)
{
	auto len = __build_cmd(address, command, parameters, size);
	__ack_mv_approved.set_address(address);
	__ack_mv_approved_with_warning.set_address(address);
	__ack_mv_not_approved.set_address(address);

	timespec timeout_s = timeout;

	try
	{
		serial_port_send(__dev_handle, __tx_buf, len, &timeout_s);
		serial_port_recv(__dev_handle, __rx_buf, sizeof(UA4_MOVE_ACK_T), &timeout_s);

		if(memcmp(&__ack_mv_approved, __rx_buf, sizeof(UA4_MOVE_ACK_T)) == 0)
			return UA4_EXECUTION_STATUS_T::APPROVED;
		else if(memcmp(&__ack_mv_approved_with_warning, __rx_buf, sizeof(UA4_MOVE_ACK_T))  == 0)
			return UA4_EXECUTION_STATUS_T::APPROVED_WITH_WARNING;
		else if(memcmp(&__ack_mv_not_approved, __rx_buf, sizeof(UA4_MOVE_ACK_T))  == 0)
			return UA4_EXECUTION_STATUS_T::NOT_APPROVED;
		else
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

UA4_EXECUTION_STATUS_T ua4_master::__set(uint8_t address, UA4_COMMAND_T command, uint8_t* parameters, size_t size, const timespec &timeout)
{
	auto len = __build_cmd(address, command, parameters, size);
	UA4_SET_ACK_T ack{command, address};

	timespec timeout_s = timeout;

	try
	{
		serial_port_send(__dev_handle, __tx_buf, len, &timeout_s);
		serial_port_recv(__dev_handle, __rx_buf, sizeof(UA4_SET_ACK_T), &timeout_s);

		if(memcmp(&ack, __rx_buf, sizeof(UA4_SET_ACK_T)) == 0)
			return UA4_EXECUTION_STATUS_T::APPROVED;
		else
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

UA4_EXECUTION_STATUS_T ua4_master::__get(uint8_t address, UA4_COMMAND_T command, uint8_t* parameters, size_t psize, uint8_t *ret, size_t rsize, const timespec &timeout)
{
	auto slen = __build_cmd(address, command, parameters, psize);
	size_t rlen = sizeof(UA4_PREFIX) + sizeof(UA4_COMMAND_T) + rsize + sizeof(UA4_SUFFIX_T);

	timespec timeout_s = timeout;

	try
	{
		serial_port_send(__dev_handle, __tx_buf, slen, &timeout_s);
		serial_port_recv(__dev_handle, __rx_buf, rlen, &timeout_s);
		uint8_t crc{};
		__cal_sum(__rx_buf, 0, rlen - 1, &crc);

		if(memcmp(__tx_buf, __rx_buf, sizeof(UA4_PREFIX) + sizeof(UA4_COMMAND_T)) == 0 && crc == __rx_buf[rlen - 1])
		{
			memcpy(ret, __rx_buf + sizeof(UA4_PREFIX) + sizeof(UA4_COMMAND_T), rsize);
			return UA4_EXECUTION_STATUS_T::APPROVED;
		}
		else
			throw orbment_ex(error_classification_t::orbment, COMET_ACK_NOT_MATCH, "The received frame does not meet the expectations.");
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

size_t ua4_master::__build_cmd(uint8_t *buf, uint8_t address, UA4_COMMAND_T command, uint8_t* data, size_t size)
{
	((UA4_PREFIX_T*)buf)->addr = address;
	*(buf + sizeof(UA4_PREFIX_T)) = ((uint16_t)command) >> 8;
	*(buf + sizeof(UA4_PREFIX_T) + 1) = ((uint16_t)command) & 0x00ff;
	for(size_t idx = 0; idx < size; ++idx)
		*(buf + sizeof(UA4_PREFIX_T) + sizeof(UA4_COMMAND_T) + idx) = *(data + idx);

	__cal_sum(buf, 0, sizeof(UA4_PREFIX_T) + sizeof(UA4_COMMAND_T) + size, buf + sizeof(UA4_PREFIX_T) + sizeof(UA4_COMMAND_T) + size);
	return sizeof(UA4_PREFIX_T) + sizeof(UA4_COMMAND_T) + size + 1;
}

}
