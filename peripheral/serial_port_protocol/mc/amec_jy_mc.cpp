/*
 * amec_jy_mc.cpp
 *
 *  Created on: 2026年7月17日
 *      Author: r2h
 */
#include <spdlog/fmt/fmt.h>
#include <spdlog/fmt/ranges.h>
#include <serial_port/serial_port.hpp>

#include "amec_jy_mc.hpp"

using namespace orb_utility;

namespace orb_peripheral_amecjy
{
mc_master::mc_master(const char* port,
				orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db,
				orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb): __ext_dev{false}
{
	__dev_handle = serial_port_open(port, br, db, sb, pb);
	__init_header();
}

mc_master::mc_master(int32_t dev): __dev_handle{dev}, __ext_dev{true}
{
	__init_header();
}

mc_master::~mc_master()
{
	if(__ext_dev == false)
		serial_port_close(__dev_handle);
	__dev_handle = -1;
}

uint16_t mc_master::read_batch(uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout)
{
	uint16_t ret{};
	if(size < num)
		throw orbment_ex(error_classification_t::orbment, AMECJY_MC_INSUFFICIENT_USER_BUF);
	auto len = __build_read_request(addr, num);

	try
	{
		timespec timeout_s = timeout;
		serial_port_send(__dev_handle, __buf, len, &timeout_s);
		auto rlen = __recv_message(&timeout_s);

		RSP_HEADER_T *rsp_header_ptr = (RSP_HEADER_T*)__buf;
		if(memcmp(rsp_header_ptr->ret, __ok, sizeof(__ok)) == 0 && rlen == num * 4)
		{
			for(size_t i = 0; i < num; ++i)
				buf[i] = __ascii_to_register_value(__buf + sizeof(RSP_HEADER_T) + i * 4);
			ret = 0;
		}
		else if(memcmp(rsp_header_ptr->ret, __err, sizeof(__err)) == 0 && rlen == sizeof(EXCEPTION_INFO_T))
		{
			EXCEPTION_RSP *exrsp_header_ptr = (EXCEPTION_RSP*)__buf;
			if(memcmp(exrsp_header_ptr->exception.cmd, __word_read, sizeof(__word_read)))
				throw orbment_ex(error_classification_t::orbment, AMECJY_MC_HEAD_MISMATCH, fmt::format("(Exception Response)Command word mismatch: {:#02x} vs {:#02x}.", __word_read, exrsp_header_ptr->exception.cmd));
			ret= __ascii_to_register_value(exrsp_header_ptr->exception.ec1);
		}
		else
			throw orbment_ex(error_classification_t::orbment, AMECJY_MC_ILLEGAL_FRAME, fmt::format("Received an illegal data frame: return code = {:#02x}, data_len = {}.", rsp_header_ptr->ret, rlen));

		return ret;
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

uint16_t mc_master::write_batch(uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout)
{
	uint16_t ret{};
	if(size < num)
		throw orbment_ex(error_classification_t::orbment, AMECJY_MC_INSUFFICIENT_USER_BUF);
	auto len = __build_write_request(addr, buf, num);

	try
	{
		timespec timeout_s = timeout;
		serial_port_send(__dev_handle, __buf, len, &timeout_s);
		auto rlen = __recv_message(&timeout_s);

		RSP_HEADER_T *rsp_header_ptr = (RSP_HEADER_T*)__buf;
		if(memcmp(rsp_header_ptr->ret, __ok, sizeof(__ok)) == 0 && rlen == 0)
			ret = 0;
		else if(memcmp(rsp_header_ptr->ret, __err, sizeof(__err)) == 0 && rlen == sizeof(EXCEPTION_INFO_T))
		{
			EXCEPTION_RSP *exrsp_header_ptr = (EXCEPTION_RSP*)__buf;
			if(memcmp(exrsp_header_ptr->exception.cmd, __word_write, sizeof(__word_write)))
				throw orbment_ex(error_classification_t::orbment, AMECJY_MC_HEAD_MISMATCH, fmt::format("(Exception Response)Command word mismatch: {:#02x} vs {:#02x}.", __word_write, exrsp_header_ptr->exception.cmd));
			ret= __ascii_to_register_value(exrsp_header_ptr->exception.ec1);
		}
		else
			throw orbment_ex(error_classification_t::orbment, AMECJY_MC_ILLEGAL_FRAME, fmt::format("Received an illegal data frame: return code = {:#02x}, data_len = {}.", rsp_header_ptr->ret, rlen));
		return ret;
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

uint16_t mc_master::set_temperature(DEV_CHANNEL_T ch, float temperature)
{
	uint16_t v = value_float_to_binary(temperature);
	if(ch == DEV_CHANNEL_T::CH1)
		return write_batch((uint16_t)register_address_t::ch1_temperature_sp, 1, &v, 1, __op_timeout);
	else
		return write_batch((uint16_t)register_address_t::ch2_temperature_sp, 1, &v, 1, __op_timeout);
}

uint16_t mc_master::set_high_warning(DEV_CHANNEL_T ch, float temperature)
{
	uint16_t v = value_float_to_binary(temperature);
	if(ch == DEV_CHANNEL_T::CH1)
		return write_batch((uint16_t)register_address_t::ch1_temperature_high_warning_sp, 1, &v, 1, __op_timeout);
	else
		return write_batch((uint16_t)register_address_t::ch2_temperature_high_warning_sp, 1, &v, 1, __op_timeout);
}

uint16_t mc_master::set_low_warning(DEV_CHANNEL_T ch, float temperature)
{
	uint16_t v = value_float_to_binary(temperature);
	if(ch == DEV_CHANNEL_T::CH1)
		return write_batch((uint16_t)register_address_t::ch1_temperature_low_warning_sp, 1, &v, 1, __op_timeout);
	else
		return write_batch((uint16_t)register_address_t::ch2_temperature_low_warning_sp, 1, &v, 1, __op_timeout);
}

uint16_t mc_master::get_status(DEV_CHANNEL_T ch, CHANNEL_OPERATION_STATUS_T* status)
{
	if(ch == DEV_CHANNEL_T::CH1)
		return read_batch((uint16_t)register_address_t::ch1_status, 1, (uint16_t*)status, 1, __op_timeout);
	else
		return read_batch((uint16_t)register_address_t::ch2_status, 1, (uint16_t*)status, 1, __op_timeout);
}

uint16_t mc_master::get_temperature(DEV_CHANNEL_T ch, float* temperature)
{
	uint16_t v, ret;
	if(ch == DEV_CHANNEL_T::CH1)
		ret = read_batch((uint16_t)register_address_t::ch1_temperature_pv, 1, &v, 1, __op_timeout);
	else
		ret = read_batch((uint16_t)register_address_t::ch2_temperature_pv, 1, &v, 1, __op_timeout);
	*temperature = value_binary_to_float(v);
	return ret;
}

uint16_t mc_master::get_coolant_flow(DEV_CHANNEL_T ch, float* flow)
{
	uint16_t v, ret;
	if(ch == DEV_CHANNEL_T::CH1)
		return read_batch((uint16_t)register_address_t::ch1_coolant_flow_pv, 1, &v, 1, __op_timeout);
	else
		return read_batch((uint16_t)register_address_t::ch2_coolant_flow_pv, 1, &v, 1, __op_timeout);
	*flow = value_binary_to_float(v);
	return ret;
}

uint16_t mc_master::get_resistivity(DEV_CHANNEL_T ch, uint16_t* resistivity)
{
	if(ch == DEV_CHANNEL_T::CH1)
		return read_batch((uint16_t)register_address_t::ch1_resistivity_pv, 1, (uint16_t*)resistivity, 1, __op_timeout);
	else
		return read_batch((uint16_t)register_address_t::ch2_resistivity_pv, 1, (uint16_t*)resistivity, 1, __op_timeout);
}

uint16_t mc_master::get_operation_status(DEV_CHANNEL_T ch, CHANNEL_OPERATION_STATUS_T* status)
{
	if(ch == DEV_CHANNEL_T::CH1)
		return read_batch((uint16_t)register_address_t::ch1_operation_status, 1, (uint16_t*)status, 1, __op_timeout);
	else
		return read_batch((uint16_t)register_address_t::ch2_operation_status, 1, (uint16_t*)status, 1, __op_timeout);
}

uint16_t mc_master::get_alarm_status(DEV_CHANNEL_T ch, CHANNEL_ALARM_STATUS_T* status)
{
	if(ch == DEV_CHANNEL_T::CH1)
		return read_batch((uint16_t)register_address_t::ch1_alarm_status, 1, (uint16_t*)status, 1, __op_timeout);
	else
		return read_batch((uint16_t)register_address_t::ch2_alarm_status, 1, (uint16_t*)status, 1, __op_timeout);
}

uint16_t mc_master::get_warning_status(DEV_CHANNEL_T ch, CHANNEL_WARNING_STATUS_T* status)
{
	if(ch == DEV_CHANNEL_T::CH1)
		return read_batch((uint16_t)register_address_t::ch1_warning_status, 1, (uint16_t*)status, 1, __op_timeout);
	else
		return read_batch((uint16_t)register_address_t::ch2_warning_status, 1, (uint16_t*)status, 1, __op_timeout);
}

void mc_master::__init_header()
{
	REQ_HEADER_T *req_ptr = (REQ_HEADER_T*)__buf;
	req_ptr->prefix.stx = __stx;
	__uint8_to_ascii(0x01, req_ptr->prefix.cpu_num);
	__uint8_to_ascii(0x01, req_ptr->prefix.station_num);
	req_ptr->wait_time = 0x33;
	req_ptr->sep = __sep;
}

size_t mc_master::__recv_message(timespec *timeout)
{
	recv_status_t status = recv_status_t::wait_stx;
	size_t received = 0;
	while(received < __buf_size && status != recv_status_t::corrupt && status != recv_status_t::completed)
	{
		serial_port_recv(__dev_handle, __buf + received, 1, timeout);
		switch(status)
		{
		case recv_status_t::wait_stx:
			if(__buf[received] == __stx)
			{
				received++;
				status = recv_status_t::wait_etx;
			}
			break;
		case recv_status_t::wait_etx:
			if(__buf[received] == __etx)
			{
				received++;
				status = recv_status_t::wait_cr;
			}
			else if(__buf[received] == __stx || __buf[received] == __cr)
			{
				received = 0;
				status = recv_status_t::corrupt;
			}
			break;
		case recv_status_t::wait_cr:
			if(__buf[received] == __cr)
			{
				received++;
				status = recv_status_t::completed;
			}
			else if(__buf[received] == __stx || __buf[received] == __etx)
			{
				received = 0;
				status = recv_status_t::corrupt;
			}
			break;
		default:
			break;
		}
	}

	if(status == recv_status_t::corrupt)
		throw orbment_ex(error_classification_t::orbment, AMECJY_MC_RECV_DATA_CORRUPTION);
	else if(status != recv_status_t::completed)
		throw orbment_ex(error_classification_t::orbment, AMECJY_MC_INSUFFICIENT_SYS_BUF, fmt::format("Received {} bytes but still did not receive the termination character.", received));

	if(received < sizeof(RSP_HEADER_T) + sizeof(SUFFIX_T))
		throw orbment_ex(error_classification_t::orbment, AMECJY_MC_ILLEGAL_FRAME, "The length of the data frame is too short.");
	else
	{
		uint8_t sum[2]{};
		__cal_sum(__buf, 1, received - sizeof(SUFFIX_T) - 1, sum);
		SUFFIX_T* sfx_ptr = (SUFFIX_T*)(__buf + received - sizeof(SUFFIX_T));
		if(memcmp(sfx_ptr->check_sum, sum, 2) != 0)
			throw orbment_ex(error_classification_t::orbment, AMECJY_MC_ILLEGAL_FRAME, "Frame checksum error.");
	}

	return received - sizeof(RSP_HEADER_T) - sizeof(SUFFIX_T);
}

size_t mc_master::__build_read_request(uint16_t addr, uint8_t num)
{
	if(num < 1 || num > __word_bacth_limit)
		throw orbment_ex(error_classification_t::orbment, AMECJY_MC_BATCH_SIZE_OUT_OF_RANGE,
				fmt::format("The number of registers for batch read operations should be [{}, {}].", 1, __word_bacth_limit));

	READ_REQ_T *req_ptr = (READ_REQ_T*)__buf;
	memcpy(req_ptr->header.cmd, __word_read, sizeof(__word_read));
	__reg_addr_to_ascii(addr, req_ptr->header.device_name);
	__uint8_to_ascii(num, req_ptr->header.device_num);
	__cal_sum(__buf, 1, sizeof(REQ_HEADER_T) - 1, req_ptr->suffix.check_sum);
	req_ptr->suffix.cr = __cr;
	req_ptr->suffix.etx = __etx;
	return sizeof(READ_REQ_T);
}

size_t mc_master::__build_write_request(uint16_t addr, uint16_t *buf, size_t size)
{
	if(size < 1 || size > __word_bacth_limit)
		throw orbment_ex(error_classification_t::orbment, AMECJY_MC_BATCH_SIZE_OUT_OF_RANGE,
				fmt::format("The number of registers for batch write operations should be [{}, {}].", 1, __word_bacth_limit));

	WRITE_REQ_HEADER *req_ptr = (WRITE_REQ_HEADER*)__buf;
	memcpy(req_ptr->header.cmd, __word_write, sizeof(__word_write));
	__reg_addr_to_ascii(addr, req_ptr->header.device_name);
	__uint8_to_ascii(size, req_ptr->header.device_num);
	req_ptr->sep2 = __sep;

	for(size_t i = 0; i < size; ++i)
		__register_value_to_ascii(buf[i], __buf + sizeof(WRITE_REQ_HEADER_T) + 4 * i);

	auto sfx_ptr = (SUFFIX_T*)(__buf + sizeof(WRITE_REQ_HEADER_T) + 4 * size);
	__cal_sum(__buf, 1, sizeof(WRITE_REQ_HEADER_T) + size * 4 - 1, sfx_ptr->check_sum);
	sfx_ptr->cr = __cr;
	sfx_ptr->etx = __etx;

	return sizeof(WRITE_REQ_HEADER_T) + 4 * size + sizeof(SUFFIX_T);
}

}
