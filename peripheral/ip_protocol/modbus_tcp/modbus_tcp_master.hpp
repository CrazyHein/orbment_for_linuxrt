/*
 * modbus_tcp_master.hpp
 *
 *  Created on: 2026年7月16日
 *      Author: r2h
 */

#ifndef PERIPHERAL_IP_PROTOCOL_MODBUS_TCP_MODBUS_TCP_MASTER_HPP_
#define PERIPHERAL_IP_PROTOCOL_MODBUS_TCP_MODBUS_TCP_MASTER_HPP_

#include <pthread.h>
#include <socket/socket.hpp>

#include "modbus_tcp_common.hpp"

namespace orb_peripheral_modbustcp
{
class master
{
public:
	master(int32_t dev, pthread_mutex_t *ext_mutex);
	virtual ~master();

	void set_socket(int32_t dev);
	void set_port_clr_timeout(int32_t timeout) noexcept;

	EXCEPTION_CODE_T read_coils(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout);
	EXCEPTION_CODE_T read_discrete_inputs(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout);
	EXCEPTION_CODE_T read_holding_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout);
	EXCEPTION_CODE_T read_input_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout);

	EXCEPTION_CODE_T write_single_coil(uint8_t slv_idx, uint16_t addr, bool x, const timespec &timeout);
	EXCEPTION_CODE_T write_single_register(uint8_t slv_idx, uint16_t addr, uint16_t data, const timespec &timeout);
	EXCEPTION_CODE_T write_multiple_coils(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout);
	EXCEPTION_CODE_T write_multiple_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout);

private:
	uint8_t __buf[utility::datagram_length_limit]{};
	int32_t __dev;
	pthread_mutex_t __mutex;
	pthread_mutex_t* __mutex_ptr{nullptr};
	bool __internal_mutex{false};
	uint16_t __transaction{0};
	int32_t __clr_timeout{1000};

	size_t __recv_pdu(uint16_t* trans_idx, uint8_t *slv_idx, timespec *timeout);

	size_t __build_master_read_request(uint16_t trans_idx, uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num);
	void __send_master_read_request(uint16_t trans_idx, uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, timespec *timeout);
	size_t __recv_slave_read_response(uint16_t* trans_idx, uint8_t *slv_idx, FUNC_CODE_T *func, EXCEPTION_CODE_T *exception_code, uint8_t *buf, size_t size, timespec *timeout);

	size_t __build_master_write_request(uint16_t trans_idx, uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, uint8_t *buf, size_t size);
	void __send_master_write_request(uint16_t trans_idx, uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, timespec *timeout);
	void __recv_slave_write_response(uint16_t* trans_idx, uint8_t *slv_idx, FUNC_CODE_T *func, EXCEPTION_CODE_T *exception_code, uint16_t *addr, uint16_t *data, timespec *timeout);

	static constexpr uint16_t coil_on = 0xFF00;
	static constexpr uint16_t coil_off = 0x0000;
};




}
#endif /* PERIPHERAL_IP_PROTOCOL_MODBUS_TCP_MODBUS_TCP_MASTER_HPP_ */
