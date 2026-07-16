/*
 * modbus_rtu_master.cpp
 *
 *  Created on: 2026年7月14日
 *      Author: r2h
 */
#include <string.h>
#include <spdlog/fmt/fmt.h>
#include "modbus_rtu_master.hpp"

using namespace orb_utility;

namespace orb_peripheral_modbusrtu
{
master::master(const char* port,
		orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db,
		orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb): __ext_dev{false}
{
	__dev_handle = serial_port_open(port, br, db, sb, pb);
}

master::master(int32_t dev): __dev_handle{dev}, __ext_dev{true}
{

}

master::~master()
{
	if(__ext_dev == false)
		serial_port_close(__dev_handle);
	__dev_handle = -1;
}


EXCEPTION_CODE_T master::read_coils(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout)
{
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};

	try
	{
		timespec timeout_s = timeout;

		__send_master_read_request(slv_idx, FUNC_CODE_T::READ_COILS, addr, num, &timeout_s);
		auto data_len = __recv_slave_read_response(&r_slv_idx, &r_func_code, &ret, buf, size, &timeout_s);

		if(ret == EXCEPTION_CODE_T::NO_ERROR && data_len != (size_t)(num / 8 + (num % 8 == 0? 0: 1)))
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("read_coils expected number of data bytes: {} vs actual number of received data bytes: {}", num / 8 + (num % 8 == 0? 0: 1), data_len));
		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::READ_COILS)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("read_coils req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::READ_COILS, r_slv_idx, (uint8_t)r_func_code));
		return ret;
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

EXCEPTION_CODE_T master::read_discrete_inputs(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout)
{
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};

	try
	{
		timespec timeout_s = timeout;

		__send_master_read_request(slv_idx, FUNC_CODE_T::READ_DISCRETE_INPUTS, addr, num, &timeout_s);
		auto data_len = __recv_slave_read_response(&r_slv_idx, &r_func_code, &ret, buf, size, &timeout_s);

		if(ret == EXCEPTION_CODE_T::NO_ERROR && data_len != (size_t)(num / 8 + (num % 8 == 0? 0: 1)))
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("read_discrete_inputs expected number of data bytes: {} vs actual number of received data bytes: {}", num / 8 + (num % 8 == 0? 0: 1), data_len));
		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::READ_DISCRETE_INPUTS)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("read_discrete_inputs req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::READ_DISCRETE_INPUTS, r_slv_idx, (uint8_t)r_func_code));
		return ret;
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

EXCEPTION_CODE_T master::read_holding_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout)
{
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};

	try
	{
		timespec timeout_s = timeout;

		__send_master_read_request(slv_idx, FUNC_CODE_T::READ_HOLDING_REGISTERS, addr, num, &timeout_s);
		auto data_len = __recv_slave_read_response(&r_slv_idx, &r_func_code, &ret, (uint8_t*)buf, size * 2, &timeout_s);

		if(ret == EXCEPTION_CODE_T::NO_ERROR && data_len != num * 2)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("read_holding_registers expected number of data bytes: {} vs actual number of received data bytes: {}", num * 2, data_len));
		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::READ_HOLDING_REGISTERS)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("read_holding_registers req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::READ_HOLDING_REGISTERS, r_slv_idx, (uint8_t)r_func_code));
		return ret;
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

EXCEPTION_CODE_T master::read_input_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout)
{
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};

	try
	{
		timespec timeout_s = timeout;

		__send_master_read_request(slv_idx, FUNC_CODE_T::READ_INPUT_REGISTERS, addr, num, &timeout_s);
		auto data_len = __recv_slave_read_response(&r_slv_idx, &r_func_code, &ret, (uint8_t*)buf, size * 2, &timeout_s);

		if(ret == EXCEPTION_CODE_T::NO_ERROR && data_len != num * 2)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("read_input_registers expected number of data bytes: {} vs actual number of received data bytes: {}", num * 2, data_len));
		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::READ_INPUT_REGISTERS)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("read_input_registers req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::READ_INPUT_REGISTERS, r_slv_idx, (uint8_t)r_func_code));
		return ret;
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

EXCEPTION_CODE_T master::write_single_coil(uint8_t slv_idx, uint16_t addr, bool x, const timespec &timeout)
{
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	uint16_t r_addr{};
	uint16_t r_data{};

	try
	{
		timespec timeout_s = timeout;

		uint16_t v = x? coil_on : coil_off;

		__send_master_write_request(slv_idx, FUNC_CODE_T::WRITE_SINGLE_COIL, addr, 0, (uint8_t*)&v, 2, &timeout_s);
		__recv_slave_write_response(&r_slv_idx, &r_func_code, &ret, &r_addr, &r_data, &timeout_s);

		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::WRITE_SINGLE_COIL)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("write_single_coil req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::WRITE_SINGLE_COIL, r_slv_idx, (uint8_t)r_func_code));
		if(ret == EXCEPTION_CODE_T::NO_ERROR && (r_addr != addr || r_data != v))
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("write_single_coil req addr data: {} - {:04x}, rsp addr data: {} - {:04x}.", addr, v, r_addr, r_data));

		return ret;
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

EXCEPTION_CODE_T master::write_single_register(uint8_t slv_idx, uint16_t addr, uint16_t data, const timespec &timeout)
{
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	uint16_t r_addr{};
	uint16_t r_data{};

	try
	{
		timespec timeout_s = timeout;

		__send_master_write_request(slv_idx, FUNC_CODE_T::WRITE_SINGLE_REGISTER, addr, 0, (uint8_t*)&data, 2, &timeout_s);
		__recv_slave_write_response(&r_slv_idx, &r_func_code, &ret, &r_addr, &r_data, &timeout_s);

		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::WRITE_SINGLE_REGISTER)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("write_single_register req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::WRITE_SINGLE_REGISTER, r_slv_idx, (uint8_t)r_func_code));
		if(ret == EXCEPTION_CODE_T::NO_ERROR && (r_addr != addr || r_data != data))
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("write_single_register req addr data: {} - {:04x}, rsp addr data: {} - {:04x}.", addr, data, r_addr, r_data));

		return ret;
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

EXCEPTION_CODE_T master::write_multiple_coils(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout)
{
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	uint16_t r_addr{};
	uint16_t r_num{};

	try
	{
		timespec timeout_s = timeout;

		__send_master_write_request(slv_idx, FUNC_CODE_T::WRITE_MULTIPLE_COILS, addr, num, buf, size, &timeout_s);
		__recv_slave_write_response(&r_slv_idx, &r_func_code, &ret, &r_addr, &r_num, &timeout_s);

		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::WRITE_MULTIPLE_COILS)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("write_multiple_coils req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::WRITE_MULTIPLE_COILS, r_slv_idx, (uint8_t)r_func_code));
		if(ret == EXCEPTION_CODE_T::NO_ERROR && (r_addr != addr || r_num != num))
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("write_multiple_coils req addr num: {} - {}, rsp addr num: {} - {}.", addr, num, r_addr, r_num));

		return ret;
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}
EXCEPTION_CODE_T master::write_multiple_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout)
{
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	uint16_t r_addr{};
	uint16_t r_num{};

	try
	{
		timespec timeout_s = timeout;

		__send_master_write_request(slv_idx, FUNC_CODE_T::WRITE_MULTIPLE_REGISTERS, addr, num, (uint8_t*)buf, size * 2, &timeout_s);
		__recv_slave_write_response(&r_slv_idx, &r_func_code, &ret, &r_addr, &r_num, &timeout_s);

		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::WRITE_MULTIPLE_REGISTERS)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("write_multiple_registers req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::WRITE_MULTIPLE_REGISTERS, r_slv_idx, (uint8_t)r_func_code));
		if(ret == EXCEPTION_CODE_T::NO_ERROR && (r_addr != addr || r_num != num))
			throw orbment_ex(error_classification_t::orbment, MB_RTU_HEAD_MISMATCH,
					fmt::format("write_multiple_registers req addr num: {} - {}, rsp addr num: {} - {}.", addr, num, r_addr, r_num));

		return ret;
	}
	catch(...)
	{
		serial_port_clr(__dev_handle, __clr_timeout);
		throw;
	}
}

size_t master::__build_master_read_request(uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num)
{
	size_t ret = 0;
	MASTER_READ_REQ_HEADER_T *req_header_ptr = (MASTER_READ_REQ_HEADER_T*)__buf;
	switch(func)
	{
	case FUNC_CODE_T::READ_COILS:
		ret = sizeof(MASTER_READ_REQ_HEADER_T);
		break;
	case FUNC_CODE_T::READ_DISCRETE_INPUTS:
		ret = sizeof(MASTER_READ_REQ_HEADER_T);
		break;
	case FUNC_CODE_T::READ_HOLDING_REGISTERS:
		ret = sizeof(MASTER_READ_REQ_HEADER_T);
		break;
	case FUNC_CODE_T::READ_INPUT_REGISTERS:
		ret = sizeof(MASTER_READ_REQ_HEADER_T);
		break;
	default:
		throw orbment_ex(error_classification_t::orbment, MB_RTU_UNKNOWN_FUNC_CODE, fmt::format("Given function code: {}.", (uint8_t)func));
	}

	if(ret + 2 > sizeof(__buf))
		throw orbment_ex(error_classification_t::orbment, MB_RTU_INSUFFICIENT_SYS_BUF);
	req_header_ptr->slv_idx = slv_idx;
	req_header_ptr->func = func;
	req_header_ptr->addr = utility::swap_endian(addr);
	req_header_ptr->num = utility::swap_endian(num);

	auto crc = utility::cal_crc16(__buf, ret);
	*(uint16_t*)(__buf + ret) = crc;

	return ret + 2;
}

void master::__send_master_read_request(uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, timespec *timeout)
{
	auto len = __build_master_read_request(slv_idx, func, addr, num);
	serial_port_send(__dev_handle, __buf, len, timeout);
}

size_t master::__recv_slave_read_response(uint8_t *slv_idx, FUNC_CODE_T *func, EXCEPTION_CODE_T *exception_code, uint8_t *buf, size_t size, timespec *timeout)
{
	SLAVE_READ_RSP_HEADER_T *rsp_header_ptr = (SLAVE_READ_RSP_HEADER_T*)__buf;
	size_t rlen{}, data_len{};
	uint16_t rcrc{};
	bool swap = false;

	serial_port_recv(__dev_handle, __buf, sizeof(SLAVE_READ_RSP_HEADER_T), timeout);
	*slv_idx = rsp_header_ptr->slv_idx;
	*func = rsp_header_ptr->func;

	if(rsp_header_ptr->func == FUNC_CODE_T::READ_HOLDING_REGISTERS || rsp_header_ptr->func == FUNC_CODE_T::READ_INPUT_REGISTERS)
		swap = true;

	if(((uint8_t)rsp_header_ptr->func & 0x80) != 0)
	{
		serial_port_recv(__dev_handle, __buf + sizeof(SLAVE_READ_RSP_HEADER_T), 2, timeout);
		rlen = sizeof(SLAVE_READ_RSP_HEADER_T);
		rcrc = *(uint16_t*)(__buf + sizeof(SLAVE_READ_RSP_HEADER_T));
		data_len = 0;
		utility::chk_crc16(__buf, rlen, rcrc);
		*func = (FUNC_CODE_T)((uint8_t)(*func)  & 0x7F);
		*exception_code = (EXCEPTION_CODE_T)rsp_header_ptr->bytes;
	}
	else
	{
		if(rsp_header_ptr->bytes > utility::word_bacth_limit * 2)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_INSUFFICIENT_SYS_BUF, fmt::format("rsp_header_ptr->bytes = {}.", rsp_header_ptr->bytes));
		if(rsp_header_ptr->bytes < 1)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_ILLEGAL_FRAME, fmt::format("rsp_header_ptr->bytes = {}.", rsp_header_ptr->bytes));
		if(rsp_header_ptr->bytes > size)
			throw orbment_ex(error_classification_t::orbment, MB_RTU_INSUFFICIENT_USER_BUF, fmt::format("rsp_header_ptr->bytes = {}.", rsp_header_ptr->bytes));
		serial_port_recv(__dev_handle, __buf + sizeof(SLAVE_READ_RSP_HEADER_T), rsp_header_ptr->bytes + 2, timeout);
		rlen = sizeof(SLAVE_READ_RSP_HEADER_T) + rsp_header_ptr->bytes;
		rcrc = *(uint16_t*)(__buf + sizeof(SLAVE_READ_RSP_HEADER_T) + rsp_header_ptr->bytes);
		data_len = rsp_header_ptr->bytes;
		utility::chk_crc16(__buf, rlen, rcrc);
		*exception_code = (EXCEPTION_CODE_T)0;
		if(swap == false)
			memcpy(buf, __buf + sizeof(SLAVE_READ_RSP_HEADER_T), rsp_header_ptr->bytes);
		else
		{
			uint16_t *buf_ptr = (uint16_t*)(__buf + sizeof(SLAVE_READ_RSP_HEADER_T));
			uint16_t *data_ptr = (uint16_t*)buf;
			for(size_t idx = 0; idx < data_len / 2; ++idx)
				data_ptr[idx] = utility::swap_endian(buf_ptr[idx]);
		}
	}

	return data_len;
}

size_t master::__build_master_write_request(uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, uint8_t *buf, size_t size)
{
	size_t ret = 0;
	size_t data_len = 0;
	size_t head_len = 0;
	bool swap = false;
	MASTER_WRITE_S_REQ_HEADER_T *req_s_header_ptr = (MASTER_WRITE_S_REQ_HEADER_T*)__buf;
	MASTER_WRITE_M_REQ_HEADER_T *req_m_header_ptr = (MASTER_WRITE_M_REQ_HEADER_T*)__buf;
	switch(func)
	{
	case FUNC_CODE_T::WRITE_SINGLE_COIL:
		data_len = 2;
		ret = sizeof(MASTER_WRITE_S_REQ_HEADER_T) + data_len;
		head_len = sizeof(MASTER_WRITE_S_REQ_HEADER_T);
		swap = true;
		break;
	case FUNC_CODE_T::WRITE_SINGLE_REGISTER:
		data_len = 2;
		ret = sizeof(MASTER_WRITE_S_REQ_HEADER_T) + data_len;
		head_len = sizeof(MASTER_WRITE_S_REQ_HEADER_T);
		swap = true;
		break;
	case FUNC_CODE_T::WRITE_MULTIPLE_COILS:
		data_len = (size_t)(num / 8 + (num % 8 == 0? 0: 1));
		ret = sizeof(MASTER_WRITE_M_REQ_HEADER_T) + data_len;
		head_len = sizeof(MASTER_WRITE_M_REQ_HEADER_T);
		req_m_header_ptr->num = utility::swap_endian(num);
		req_m_header_ptr->bytes = data_len;
		break;
	case FUNC_CODE_T::WRITE_MULTIPLE_REGISTERS:
		data_len = num * 2;
		ret = sizeof(MASTER_WRITE_M_REQ_HEADER_T) + data_len;
		head_len = sizeof(MASTER_WRITE_M_REQ_HEADER_T);
		req_m_header_ptr->num = utility::swap_endian(num);
		req_m_header_ptr->bytes = data_len;
		swap = true;
		break;
	default:
		throw orbment_ex(error_classification_t::orbment, MB_RTU_UNKNOWN_FUNC_CODE, fmt::format("Given function code: {}.", (uint8_t)func));
	}

	if(data_len > size)
		throw orbment_ex(error_classification_t::orbment, MB_RTU_INSUFFICIENT_USER_BUF);
	if(ret + 2 > sizeof(__buf))
		throw orbment_ex(error_classification_t::orbment, MB_RTU_INSUFFICIENT_SYS_BUF);
	req_s_header_ptr->slv_idx = slv_idx;
	req_s_header_ptr->func = func;
	req_s_header_ptr->addr = utility::swap_endian(addr);

	if(swap == false)
		memcpy(__buf + head_len, buf, data_len);
	else
	{
		uint16_t *buf_ptr = (uint16_t*)(__buf + head_len);
		uint16_t *data_ptr = (uint16_t*)buf;
		for(size_t idx = 0; idx < data_len/2; ++idx)
			buf_ptr[idx] = utility::swap_endian(data_ptr[idx]);
	}

	auto crc = utility::cal_crc16(__buf, ret);
	*(uint16_t*)(__buf + ret) = crc;

	return ret + 2;
}

void master::__send_master_write_request(uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, timespec *timeout)
{
	auto len = __build_master_write_request(slv_idx, func, addr, num, buf, size);
	serial_port_send(__dev_handle, __buf, len, timeout);
}

void master::__recv_slave_write_response(uint8_t *slv_idx, FUNC_CODE_T *func, EXCEPTION_CODE_T *exception_code, uint16_t *addr, uint16_t *data, timespec *timeout)
{
	size_t rlen{};
	uint16_t rcrc{};

	COMMON_HEADER_T *common_header_ptr = (COMMON_HEADER_T*)__buf;
	SLAVE_EXCEPTION_RSP_HEADER_T *exception_rsp_ptr =  (SLAVE_EXCEPTION_RSP_HEADER_T*)__buf;
	SLAVE_WRITE_RSP_HEADER_T *rsp_header_ptr = (SLAVE_WRITE_RSP_HEADER_T*)__buf;
	serial_port_recv(__dev_handle, __buf, sizeof(COMMON_HEADER_T), timeout);
	*slv_idx = common_header_ptr->slv_idx;
	*func = common_header_ptr->func;

	if(((uint8_t)common_header_ptr->func & 0x80) != 0)
	{
		serial_port_recv(__dev_handle, __buf + sizeof(COMMON_HEADER_T), sizeof(SLAVE_EXCEPTION_RSP_HEADER_T) - sizeof(COMMON_HEADER_T) + 2, timeout);
		rlen = sizeof(SLAVE_EXCEPTION_RSP_HEADER_T);
		rcrc = *(uint16_t*)(__buf + sizeof(SLAVE_EXCEPTION_RSP_HEADER_T));
		utility::chk_crc16(__buf, rlen, rcrc);
		*func = (FUNC_CODE_T)((uint8_t)(*func)  & 0x7F);
		*exception_code = exception_rsp_ptr->code;
	}
	else
	{
		serial_port_recv(__dev_handle, __buf + sizeof(COMMON_HEADER_T), sizeof(SLAVE_WRITE_RSP_HEADER_T) - sizeof(COMMON_HEADER_T) + 2, timeout);
		rlen = sizeof(SLAVE_WRITE_RSP_HEADER_T);
		rcrc = *(uint16_t*)(__buf + sizeof(SLAVE_WRITE_RSP_HEADER_T));
		utility::chk_crc16(__buf, rlen, rcrc);
		*exception_code = (EXCEPTION_CODE_T)0;
		*addr = utility::swap_endian(rsp_header_ptr->addr);
		*data = utility::swap_endian(rsp_header_ptr->value);
	}
}

}
