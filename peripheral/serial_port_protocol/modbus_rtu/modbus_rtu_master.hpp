/*
 * modbus_rtu_master.hpp
 *
 *  Created on: 2026年7月14日
 *      Author: r2h
 */

#ifndef PERIPHERAL_SERIAL_PORT_PROTOCOL_MODBUS_RTU_MODBUS_RTU_MASTER_HPP_
#define PERIPHERAL_SERIAL_PORT_PROTOCOL_MODBUS_RTU_MODBUS_RTU_MASTER_HPP_

#include <serial_port/serial_port.hpp>

#include "modbus_rtu_common.hpp"

namespace orb_peripheral_modbusrtu
{
class master
{
public:
	master(const char* port, orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db, orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb);
	master(int32_t dev);
	virtual ~master();

	EXCEPTION_CODE_T read_coils(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout);
	EXCEPTION_CODE_T read_discrete_inputs(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout);
	EXCEPTION_CODE_T read_holding_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout);
	EXCEPTION_CODE_T read_input_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout);

	EXCEPTION_CODE_T write_single_coil(uint8_t slv_idx, uint16_t addr, bool x, const timespec &timeout);
	EXCEPTION_CODE_T write_single_register(uint8_t slv_idx, uint16_t addr, uint16_t data, const timespec &timeout);
	EXCEPTION_CODE_T write_multiple_coils(uint8_t slv_idx, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, const timespec &timeout);
	EXCEPTION_CODE_T write_multiple_registers(uint8_t slv_idx, uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout);

	void set_port_clr_timeout(int32_t timeout) noexcept{
		__clr_timeout = timeout;
	}

private:
	uint8_t __buf[256]{};
	int32_t __dev_handle{-1};
	bool __ext_dev;
	int32_t __clr_timeout{5};

	size_t __build_master_read_request(uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num);
	void __send_master_read_request(uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, timespec *timeout);
	size_t __recv_slave_read_response(uint8_t *slv_idx, FUNC_CODE_T *func, EXCEPTION_CODE_T *exception_code, uint8_t *buf, size_t size, timespec *timeout);

	size_t __build_master_write_request(uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, uint8_t *buf, size_t size);
	void __send_master_write_request(uint8_t slv_idx, FUNC_CODE_T func, uint16_t addr, uint16_t num, uint8_t *buf, size_t size, timespec *timeout);
	void __recv_slave_write_response(uint8_t *slv_idx, FUNC_CODE_T *func, EXCEPTION_CODE_T *exception_code, uint16_t *addr, uint16_t *data, timespec *timeout);

	static constexpr uint16_t coil_on = 0xFF00;
	static constexpr uint16_t coil_off = 0x0000;
};
}
#endif /* PERIPHERAL_SERIAL_PORT_PROTOCOL_MODBUS_RTU_MODBUS_RTU_MASTER_HPP_ */
