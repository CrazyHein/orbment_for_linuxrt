/*
 * modbus_tcp_master.cpp
 *
 *  Created on: 2026年7月16日
 *      Author: r2h
 */
#include <spdlog/fmt/fmt.h>

#include "modbus_tcp_master.hpp"

namespace orb_peripheral_modbustcp
{
master::master(int32_t dev, pthread_mutex_t *ext_mutex): __dev(dev), __mutex_ptr(ext_mutex)
{
	if(ext_mutex == nullptr)
	{
		pthread_mutexattr_t  attr;
		pthread_mutexattr_init(&attr);
		pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
		pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

		auto ret = pthread_mutex_init(&__mutex, &attr);
		pthread_mutexattr_destroy(&attr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for modbus_tcp_master.");
		__mutex_ptr = &__mutex;
		__internal_mutex = true;
	}
}

master:: ~master()
{
	if(__internal_mutex)
		pthread_mutex_destroy(&__mutex);
}

void master::set_socket(int32_t dev)
{
	pthread_mutex_lock(__mutex_ptr);
	__dev = dev;
	pthread_mutex_unlock(__mutex_ptr);
}

void master::set_port_clr_timeout(int32_t timeout) noexcept
{
	pthread_mutex_lock(__mutex_ptr);
	__clr_timeout = timeout;
	pthread_mutex_unlock(__mutex_ptr);
}

EXCEPTION_CODE_T master::read_coils(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout)
{
	uint16_t r_transaction{};
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	try
	{
		pthread_mutex_lock(__mutex_ptr);

		timespec timeout_s = timeout;

		__send_master_read_request(__transaction, slv_idx, FUNC_CODE_T::READ_COILS, addr, num, &timeout_s);
		auto data_len = __recv_slave_read_response(&r_transaction, &r_slv_idx, &r_func_code, &ret, buf, size, &timeout_s);

		if(__transaction != r_transaction)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_coils expected transaction idx: {} vs actual transaction idx received: {}", __transaction, r_transaction));

		__transaction++;

		if(ret == EXCEPTION_CODE_T::NO_ERROR && data_len != (size_t)(num / 8 + (num % 8 == 0? 0: 1)))
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_coils expected number of data bytes: {} vs actual number of received data bytes: {}", num / 8 + (num % 8 == 0? 0: 1), data_len));
		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::READ_COILS)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_coils req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::READ_COILS, r_slv_idx, (uint8_t)r_func_code));

		pthread_mutex_unlock(__mutex_ptr);
		return ret;
	}
	catch(socket_driver_ex&)
	{
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
	catch(orbment_ex &)
	{
		orb_utility::socket_clr(__dev, __clr_timeout);
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
}

EXCEPTION_CODE_T master::read_discrete_inputs(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout)
{
	uint16_t r_transaction{};
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	try
	{
		pthread_mutex_lock(__mutex_ptr);

		timespec timeout_s = timeout;

		__send_master_read_request(__transaction, slv_idx, FUNC_CODE_T::READ_DISCRETE_INPUTS, addr, num, &timeout_s);
		auto data_len = __recv_slave_read_response(&r_transaction, &r_slv_idx, &r_func_code, &ret, buf, size, &timeout_s);

		if(__transaction != r_transaction)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_discrete_inputs expected transaction idx: {} vs actual transaction idx received: {}", __transaction, r_transaction));

		__transaction++;

		if(ret == EXCEPTION_CODE_T::NO_ERROR && data_len != (size_t)(num / 8 + (num % 8 == 0? 0: 1)))
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_discrete_inputs expected number of data bytes: {} vs actual number of received data bytes: {}", num / 8 + (num % 8 == 0? 0: 1), data_len));
		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::READ_DISCRETE_INPUTS)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_discrete_inputs req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::READ_DISCRETE_INPUTS, r_slv_idx, (uint8_t)r_func_code));

		pthread_mutex_unlock(__mutex_ptr);
		return ret;
	}
	catch(socket_driver_ex&)
	{
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
	catch(orbment_ex &)
	{
		orb_utility::socket_clr(__dev, __clr_timeout);
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
}

EXCEPTION_CODE_T master::read_holding_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout)
{
	uint16_t r_transaction{};
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	try
	{
		pthread_mutex_lock(__mutex_ptr);

		timespec timeout_s = timeout;

		__send_master_read_request(__transaction, slv_idx, FUNC_CODE_T::READ_HOLDING_REGISTERS, addr, num, &timeout_s);
		auto data_len = __recv_slave_read_response(&r_transaction, &r_slv_idx, &r_func_code, &ret, (uint8_t*)buf, size * 2, &timeout_s);

		if(__transaction != r_transaction)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_holding_registers expected transaction idx: {} vs actual transaction idx received: {}", __transaction, r_transaction));

		__transaction++;


		if(ret == EXCEPTION_CODE_T::NO_ERROR && data_len != num * 2)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_holding_registers expected number of data bytes: {} vs actual number of received data bytes: {}", num * 2, data_len));
		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::READ_HOLDING_REGISTERS)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_holding_registers req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::READ_HOLDING_REGISTERS, r_slv_idx, (uint8_t)r_func_code));

		pthread_mutex_unlock(__mutex_ptr);
		return ret;
	}
	catch(socket_driver_ex&)
	{
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
	catch(orbment_ex &)
	{
		orb_utility::socket_clr(__dev, __clr_timeout);
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
}

EXCEPTION_CODE_T master::read_input_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout)
{
	uint16_t r_transaction{};
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	try
	{
		pthread_mutex_lock(__mutex_ptr);

		timespec timeout_s = timeout;

		__send_master_read_request(__transaction, slv_idx, FUNC_CODE_T::READ_INPUT_REGISTERS, addr, num, &timeout_s);
		auto data_len = __recv_slave_read_response(&r_transaction, &r_slv_idx, &r_func_code, &ret, (uint8_t*)buf, size * 2, &timeout_s);

		if(__transaction != r_transaction)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_input_registers expected transaction idx: {} vs actual transaction idx received: {}", __transaction, r_transaction));

		__transaction++;


		if(ret == EXCEPTION_CODE_T::NO_ERROR && data_len != num * 2)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_input_registers expected number of data bytes: {} vs actual number of received data bytes: {}", num * 2, data_len));
		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::READ_INPUT_REGISTERS)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("read_input_registers req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::READ_INPUT_REGISTERS, r_slv_idx, (uint8_t)r_func_code));

		pthread_mutex_unlock(__mutex_ptr);
		return ret;
	}
	catch(socket_driver_ex&)
	{
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
	catch(orbment_ex &)
	{
		orb_utility::socket_clr(__dev, __clr_timeout);
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
}

EXCEPTION_CODE_T master::write_single_coil(uint8_t slv_idx, uint16_t addr, bool x, const timespec &timeout)
{
	uint16_t r_transaction{};
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	uint16_t r_addr{};
	uint16_t r_data{};

	try
	{
		pthread_mutex_lock(__mutex_ptr);

		timespec timeout_s = timeout;

		uint16_t v = x? coil_on : coil_off;

		__send_master_write_request(__transaction, slv_idx, FUNC_CODE_T::WRITE_SINGLE_COIL, addr, 0, (uint8_t*)&v, 2, &timeout_s);
		__recv_slave_write_response(&r_transaction, &r_slv_idx, &r_func_code, &ret, &r_addr, &r_data, &timeout_s);

		if(__transaction != r_transaction)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_single_coil expected transaction idx: {} vs actual transaction idx received: {}", __transaction, r_transaction));

		__transaction++;

		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::WRITE_SINGLE_COIL)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_single_coil req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::WRITE_SINGLE_COIL, r_slv_idx, (uint8_t)r_func_code));
		if(ret == EXCEPTION_CODE_T::NO_ERROR && (r_addr != addr || r_data != v))
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_single_coil req addr data: {} - {:04x}, rsp addr data: {} - {:04x}.", addr, v, r_addr, r_data));

		pthread_mutex_unlock(__mutex_ptr);
		return ret;
	}
	catch(socket_driver_ex&)
	{
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
	catch(orbment_ex &)
	{
		orb_utility::socket_clr(__dev, __clr_timeout);
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
}

EXCEPTION_CODE_T master::write_single_register(uint8_t slv_idx, uint16_t addr, uint16_t data, const timespec &timeout)
{
	uint16_t r_transaction{};
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	uint16_t r_addr{};
	uint16_t r_data{};

	try
	{
		pthread_mutex_lock(__mutex_ptr);

		timespec timeout_s = timeout;

		__send_master_write_request(__transaction, slv_idx, FUNC_CODE_T::WRITE_SINGLE_REGISTER, addr, 0, (uint8_t*)&data, 2, &timeout_s);
		__recv_slave_write_response(&r_transaction, &r_slv_idx, &r_func_code, &ret, &r_addr, &r_data, &timeout_s);

		if(__transaction != r_transaction)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_single_register expected transaction idx: {} vs actual transaction idx received: {}", __transaction, r_transaction));

		__transaction++;

		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::WRITE_SINGLE_REGISTER)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_single_register req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::WRITE_SINGLE_REGISTER, r_slv_idx, (uint8_t)r_func_code));
		if(ret == EXCEPTION_CODE_T::NO_ERROR && (r_addr != addr || r_data != data))
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_single_register req addr data: {} - {:04x}, rsp addr data: {} - {:04x}.", addr, data, r_addr, r_data));

		pthread_mutex_unlock(__mutex_ptr);
		return ret;
	}
	catch(socket_driver_ex&)
	{
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
	catch(orbment_ex &)
	{
		orb_utility::socket_clr(__dev, __clr_timeout);
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
}

EXCEPTION_CODE_T master::write_multiple_coils(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout)
{
	uint16_t r_transaction{};
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	uint16_t r_addr{};
	uint16_t r_num{};

	try
	{
		pthread_mutex_lock(__mutex_ptr);

		timespec timeout_s = timeout;

		__send_master_write_request(__transaction, slv_idx, FUNC_CODE_T::WRITE_MULTIPLE_COILS, addr, num, buf, size, &timeout_s);
		__recv_slave_write_response(&r_transaction, &r_slv_idx, &r_func_code, &ret, &r_addr, &r_num, &timeout_s);

		if(__transaction != r_transaction)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_single_register expected transaction idx: {} vs actual transaction idx received: {}", __transaction, r_transaction));

		__transaction++;

		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::WRITE_MULTIPLE_COILS)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_multiple_coils req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::WRITE_MULTIPLE_COILS, r_slv_idx, (uint8_t)r_func_code));
		if(ret == EXCEPTION_CODE_T::NO_ERROR && (r_addr != addr || r_num != num))
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_multiple_coils req addr num: {} - {}, rsp addr num: {} - {}.", addr, num, r_addr, r_num));

		pthread_mutex_unlock(__mutex_ptr);
		return ret;
	}
	catch(socket_driver_ex&)
	{
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
	catch(orbment_ex &)
	{
		orb_utility::socket_clr(__dev, __clr_timeout);
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
}

EXCEPTION_CODE_T master::write_multiple_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout)
{
	uint16_t r_transaction{};
	uint8_t r_slv_idx{};
	FUNC_CODE_T r_func_code{};
	EXCEPTION_CODE_T ret{EXCEPTION_CODE_T::NO_ERROR};
	uint16_t r_addr{};
	uint16_t r_num{};

	try
	{
		pthread_mutex_lock(__mutex_ptr);

		timespec timeout_s = timeout;

		__send_master_write_request(__transaction, slv_idx, FUNC_CODE_T::WRITE_MULTIPLE_REGISTERS, addr, num, (uint8_t*)buf, size * 2, &timeout_s);
		__recv_slave_write_response(&r_transaction, &r_slv_idx, &r_func_code, &ret, &r_addr, &r_num, &timeout_s);

		if(__transaction != r_transaction)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_single_register expected transaction idx: {} vs actual transaction idx received: {}", __transaction, r_transaction));

		__transaction++;

		if(r_slv_idx != slv_idx || r_func_code != FUNC_CODE_T::WRITE_MULTIPLE_REGISTERS)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_multiple_registers req slv_idx func: {} - {}, rsp slv_idx func: {} - {}.", slv_idx, (uint8_t)FUNC_CODE_T::WRITE_MULTIPLE_REGISTERS, r_slv_idx, (uint8_t)r_func_code));
		if(ret == EXCEPTION_CODE_T::NO_ERROR && (r_addr != addr || r_num != num))
			throw orbment_ex(error_classification_t::orbment, MB_TCP_HEAD_MISMATCH,
					fmt::format("write_multiple_registers req addr num: {} - {}, rsp addr num: {} - {}.", addr, num, r_addr, r_num));

		pthread_mutex_unlock(__mutex_ptr);
		return ret;
	}
	catch(socket_driver_ex&)
	{
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
	catch(orbment_ex &)
	{
		orb_utility::socket_clr(__dev, __clr_timeout);
		pthread_mutex_unlock(__mutex_ptr);
		throw;
	}
}

size_t master::__recv_pdu(uint16_t* trans_idx, uint8_t *slv_idx, timespec *timeout)
{
	MBAP_T *mbap_ptr = (MBAP_T*)__buf;
	orb_utility::socket_recv(__dev, __buf, sizeof(MBAP_T), timeout);
	*trans_idx = mbap_ptr->trans_idx;
	*slv_idx = mbap_ptr->unit_idx;
	size_t pdu_len = utility::swap_endian(mbap_ptr->length) - 1;

	if(mbap_ptr->protocol != utility::protocol_identifier)
		throw orbment_ex(error_classification_t::orbment, MB_TCP_UNKNOWN_PROTOCOL_ID, fmt::format("Received protocol_identifier: {:04x}.", mbap_ptr->protocol));
	if(pdu_len > utility::pdu_length_up_limit || pdu_len < utility::pdu_length_down_limit)
		throw orbment_ex(error_classification_t::orbment, MB_TCP_INVALID_PDU_DATA_LENGTH, fmt::format("Received pdu length: {}, valid length range: [{}, {}].", mbap_ptr->length, utility::pdu_length_down_limit, utility::pdu_length_up_limit));

	orb_utility::socket_recv(__dev, __buf + sizeof(MBAP_T), pdu_len, timeout);
	return pdu_len;

}

size_t master::__build_master_read_request(uint16_t trans_idx, uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num)
{
	size_t ret = 0;
	MBAP_T *mbap_ptr = (MBAP_T*)__buf;
	mbap_ptr->trans_idx = trans_idx;
	mbap_ptr->protocol = utility::protocol_identifier;
	mbap_ptr->unit_idx = slv_idx;
	switch(func)
	{
	case FUNC_CODE_T::READ_COILS:
		mbap_ptr->length = utility::swap_endian(sizeof(MASTER_READ_REQ_HEADER_T) + 1);
		ret = sizeof(MBAP_T) + sizeof(MASTER_READ_REQ_HEADER_T);
		break;
	case FUNC_CODE_T::READ_DISCRETE_INPUTS:
		mbap_ptr->length = utility::swap_endian(sizeof(MASTER_READ_REQ_HEADER_T) + 1);
		ret = sizeof(MBAP_T) + sizeof(MASTER_READ_REQ_HEADER_T);
		break;
	case FUNC_CODE_T::READ_HOLDING_REGISTERS:
		mbap_ptr->length = utility::swap_endian(sizeof(MASTER_READ_REQ_HEADER_T) + 1);
		ret = sizeof(MBAP_T) + sizeof(MASTER_READ_REQ_HEADER_T);
		break;
	case FUNC_CODE_T::READ_INPUT_REGISTERS:
		mbap_ptr->length = utility::swap_endian(sizeof(MASTER_READ_REQ_HEADER_T) + 1);
		ret = sizeof(MBAP_T) + sizeof(MASTER_READ_REQ_HEADER_T);
		break;
	default:
		throw orbment_ex(error_classification_t::orbment, MB_TCP_UNKNOWN_FUNC_CODE, fmt::format("Given function code: {}.", (uint8_t)func));
	}
	MASTER_READ_REQ_HEADER_T *req_header_ptr = (MASTER_READ_REQ_HEADER_T*)(__buf + sizeof(MBAP_T));
	req_header_ptr->func = func;
	req_header_ptr->addr = utility::swap_endian(addr);
	req_header_ptr->num = utility::swap_endian(num);

	return ret;
}

void master::__send_master_read_request(uint16_t trans_idx, uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, timespec *timeout)
{
	auto len = __build_master_read_request(trans_idx, slv_idx, func, addr, num);
	orb_utility::socket_send(__dev, __buf,  len, timeout);
}

size_t master::__recv_slave_read_response(uint16_t* trans_idx, uint8_t *slv_idx, FUNC_CODE_T *func, EXCEPTION_CODE_T *exception_code, uint8_t *buf, size_t size, timespec *timeout)
{
	SLAVE_READ_RSP_HEADER_T *rsp_header_ptr = (SLAVE_READ_RSP_HEADER_T*)(__buf + sizeof(MBAP_T));
	size_t data_len{};
	bool swap = false;

	auto pdu_length = __recv_pdu(trans_idx, slv_idx, timeout);

	if(pdu_length < sizeof(SLAVE_READ_RSP_HEADER_T))
		throw orbment_ex(error_classification_t::orbment, MB_TCP_INVALID_PDU_DATA_LENGTH,
				fmt::format("Received pdu length: {}, SLAVE_READ_RSP/SLAVE_EXCEPTION_RSP length should be {} at least.", pdu_length, sizeof(SLAVE_READ_RSP_HEADER_T)));

	*func = rsp_header_ptr->func;
	if(rsp_header_ptr->func == FUNC_CODE_T::READ_HOLDING_REGISTERS || rsp_header_ptr->func == FUNC_CODE_T::READ_INPUT_REGISTERS)
		swap = true;

	if(((uint8_t)rsp_header_ptr->func & 0x80) != 0)
	{
		if(pdu_length != sizeof(SLAVE_EXCEPTION_RSP_HEADER_T))
			throw orbment_ex(error_classification_t::orbment, MB_TCP_INVALID_PDU_DATA_LENGTH,
				fmt::format("Received pdu length: {}, SLAVE_EXCEPTION_RSP length should be {}.", pdu_length, sizeof(SLAVE_EXCEPTION_RSP_HEADER_T)));

		data_len = 0;
		*func = (FUNC_CODE_T)((uint8_t)(*func)  & 0x7F);
		*exception_code = (EXCEPTION_CODE_T)rsp_header_ptr->bytes;
	}
	else
	{
		if(rsp_header_ptr->bytes < 1)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_ILLEGAL_PARAMETERS, fmt::format("rsp_header_ptr->bytes = {}.", rsp_header_ptr->bytes));
		if(rsp_header_ptr->bytes != pdu_length - sizeof(SLAVE_READ_RSP_HEADER_T))
			throw orbment_ex(error_classification_t::orbment, MB_TCP_ILLEGAL_PARAMETERS, fmt::format("rsp_header_ptr->bytes = {}, bytes left in received message = {}.", rsp_header_ptr->bytes, pdu_length - sizeof(SLAVE_READ_RSP_HEADER_T)));
		if(rsp_header_ptr->bytes > size)
			throw orbment_ex(error_classification_t::orbment, MB_TCP_INSUFFICIENT_USER_BUF, fmt::format("rsp_header_ptr->bytes = {}.", rsp_header_ptr->bytes));

		data_len = rsp_header_ptr->bytes;
		*exception_code = (EXCEPTION_CODE_T)0;
		if(swap == false)
			memcpy(buf, __buf + sizeof(MBAP_T) + sizeof(SLAVE_READ_RSP_HEADER_T), rsp_header_ptr->bytes);
		else
		{
			uint16_t *buf_ptr = (uint16_t*)(__buf + sizeof(MBAP_T) + sizeof(SLAVE_READ_RSP_HEADER_T));
			uint16_t *data_ptr = (uint16_t*)buf;
			for(size_t idx = 0; idx < data_len / 2; ++idx)
				data_ptr[idx] = utility::swap_endian(buf_ptr[idx]);
		}
	}
	return data_len;
}

size_t master::__build_master_write_request(uint16_t trans_idx, uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, uint8_t *buf, size_t size)
{
	size_t ret = 0;
	size_t data_len = 0;
	size_t head_len = 0;
	bool swap = false;
	MBAP_T *mbap_ptr = (MBAP_T*)__buf;
	mbap_ptr->trans_idx = trans_idx;
	mbap_ptr->protocol = utility::protocol_identifier;
	mbap_ptr->unit_idx = slv_idx;

	MASTER_WRITE_S_REQ_HEADER_T *req_s_header_ptr = (MASTER_WRITE_S_REQ_HEADER_T*)(__buf + sizeof(MBAP_T));
	MASTER_WRITE_M_REQ_HEADER_T *req_m_header_ptr = (MASTER_WRITE_M_REQ_HEADER_T*)(__buf + sizeof(MBAP_T));

	switch(func)
	{
	case FUNC_CODE_T::WRITE_SINGLE_COIL:
		data_len = 2;
		ret = sizeof(MBAP_T) + sizeof(MASTER_WRITE_S_REQ_HEADER_T) + data_len;
		head_len = sizeof(MBAP_T) + sizeof(MASTER_WRITE_S_REQ_HEADER_T);
		mbap_ptr->length = utility::swap_endian(sizeof(MASTER_WRITE_S_REQ_HEADER_T) + data_len + 1);
		swap = true;
		break;
	case FUNC_CODE_T::WRITE_SINGLE_REGISTER:
		data_len = 2;
		ret = sizeof(MBAP_T) + sizeof(MASTER_WRITE_S_REQ_HEADER_T) + data_len;
		head_len = sizeof(MBAP_T) + sizeof(MASTER_WRITE_S_REQ_HEADER_T);
		mbap_ptr->length = utility::swap_endian(sizeof(MASTER_WRITE_S_REQ_HEADER_T) + data_len + 1);
		swap = true;
		break;
	case FUNC_CODE_T::WRITE_MULTIPLE_COILS:
		data_len = (size_t)(num / 8 + (num % 8 == 0? 0: 1));
		ret = sizeof(MBAP_T) + sizeof(MASTER_WRITE_M_REQ_HEADER_T) + data_len;
		head_len = sizeof(MBAP_T) + sizeof(MASTER_WRITE_M_REQ_HEADER_T);
		mbap_ptr->length = utility::swap_endian(sizeof(MASTER_WRITE_M_REQ_HEADER_T) + data_len + 1);
		req_m_header_ptr->num = utility::swap_endian(num);
		req_m_header_ptr->bytes = data_len;
		break;
	case FUNC_CODE_T::WRITE_MULTIPLE_REGISTERS:
		data_len = num * 2;
		ret = sizeof(MBAP_T) + sizeof(MASTER_WRITE_M_REQ_HEADER_T) + data_len;
		head_len = sizeof(MBAP_T) + sizeof(MASTER_WRITE_M_REQ_HEADER_T);
		mbap_ptr->length = utility::swap_endian(sizeof(MASTER_WRITE_M_REQ_HEADER_T) + data_len + 1);
		req_m_header_ptr->num = utility::swap_endian(num);
		req_m_header_ptr->bytes = data_len;
		swap = true;
		break;
	default:
		throw orbment_ex(error_classification_t::orbment, MB_TCP_UNKNOWN_FUNC_CODE, fmt::format("Given function code: {}.", (uint8_t)func));
	}

	if(data_len > size)
		throw orbment_ex(error_classification_t::orbment, MB_TCP_INSUFFICIENT_USER_BUF);
	if(ret > sizeof(__buf))
		throw orbment_ex(error_classification_t::orbment, MB_TCP_INSUFFICIENT_SYS_BUF);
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

	return ret;
}

void master::__send_master_write_request(uint16_t trans_idx, uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, timespec *timeout)
{
	auto len = __build_master_write_request(trans_idx, slv_idx, func, addr, num, buf, size);
	orb_utility::socket_send(__dev, __buf, len, timeout);
}

void master::__recv_slave_write_response(uint16_t* trans_idx, uint8_t *slv_idx, FUNC_CODE_T *func, EXCEPTION_CODE_T *exception_code, uint16_t *addr, uint16_t *data, timespec *timeout)
{
	PDU_HEADER_T *pdu_header_ptr = (PDU_HEADER_T*)(__buf + sizeof(MBAP_T));
	SLAVE_EXCEPTION_RSP_HEADER_T *exception_rsp_ptr =  (SLAVE_EXCEPTION_RSP_HEADER_T*)(__buf + sizeof(MBAP_T));
	SLAVE_WRITE_RSP_HEADER_T *rsp_header_ptr = (SLAVE_WRITE_RSP_HEADER_T*)(__buf + sizeof(MBAP_T));
	auto pdu_length = __recv_pdu(trans_idx, slv_idx, timeout);

	if(pdu_length < sizeof(PDU_HEADER))
		throw orbment_ex(error_classification_t::orbment, MB_TCP_INVALID_PDU_DATA_LENGTH,
				fmt::format("Received pdu length: {}, PDU_HEADER length should be {} at least.", pdu_length, sizeof(PDU_HEADER)));

	*func = pdu_header_ptr->func;
	if(((uint8_t)pdu_header_ptr->func & 0x80) != 0)
	{
		if(pdu_length != sizeof(SLAVE_EXCEPTION_RSP_HEADER_T))
			throw orbment_ex(error_classification_t::orbment, MB_TCP_INVALID_PDU_DATA_LENGTH,
				fmt::format("Received pdu length: {}, SLAVE_EXCEPTION_RSP length should be {}.", pdu_length, sizeof(SLAVE_EXCEPTION_RSP_HEADER_T)));

		*func = (FUNC_CODE_T)((uint8_t)(*func)  & 0x7F);
		*exception_code = exception_rsp_ptr->code;
	}
	else
	{
		if(pdu_length != sizeof(SLAVE_WRITE_RSP_HEADER_T))
			throw orbment_ex(error_classification_t::orbment, MB_TCP_INVALID_PDU_DATA_LENGTH,
				fmt::format("Received pdu length: {}, SLAVE_WRITE_RSP_HEADER_T length should be {}.", pdu_length, sizeof(SLAVE_WRITE_RSP_HEADER_T)));

		*addr = utility::swap_endian(rsp_header_ptr->addr);
		*data = utility::swap_endian(rsp_header_ptr->value);
	}
}

}
