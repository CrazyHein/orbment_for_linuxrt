/*
 * capacitor.hpp
 *
 *  Created on: 2026年7月21日
 *      Author: r2h
 */

#ifndef PERIPHERAL_SERIAL_PORT_PROTOCOL_COMET_CAPACITOR_HPP_
#define PERIPHERAL_SERIAL_PORT_PROTOCOL_COMET_CAPACITOR_HPP_

#include <tuple>
#include <serial_port/serial_port.hpp>

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"

using namespace orb_common;

namespace orb_peripheral_comet
{
typedef enum class UA4_COMMAND : uint16_t
{
	TRIGGER_FULL_REFERENCE_RUN					= 0x1000,
	TRIGGER_GO_TO_CAPACITANCE					= 0x2000,
	TRIGGER_GO_TO_FULL_STEP_POS					= 0x2100,
	TRIGGER_GO_TO_FULL_STEPS					= 0x2200,
	TRIGGER_GO_TO_CMIN							= 0x2300,
	TRIGGER_GO_TO_CMAX							= 0x2400,
	TRIGGER_GO_TO_MICRO_STEP_POS				= 0x2500,
	TRIGGER_GO_TO_MICRO_STEPS					= 0x2600,
	TRIGGER_GO_TO_STORED_POSITION				= 0x2700,

	SET_ACCELERATION_SPEED_IDX					= 0x4300,
	SET_CURRENT									= 0x4500,
	SET_SLAVE_ADDR								= 0x6000,
	SET_BAUD_RATE								= 0x6100,
	SET_LOWER_CUSTOMER_LIMIT					= 0x7201,
	SET_UPPER_CUSTOMER_LIMIT					= 0x7202,
	STORE_INDEXED_POS							= 0x7500,

	GET_ACTUAL_CAPACITANCE						= 0x4001,
	GET_ACUTAL_FULL_STEP_POS					= 0x4002,
	GET_MIN_CAPACITANCE							= 0x4010,
	GET_MAX_CAPACITANCE							= 0x4011,
	GET_MIN_FULL_STEP_POS						= 0x4012,
	GET_MAX_FULL_STEP_POS						= 0x4013,
	GET_ACCELERATION_SPEED_IDX					= 0x4021,
	GET_STATUS									= 0x4022,
	GET_C_CURVE_INDEXED_FULL_STEP_CAPACITANCE	= 0x4030,
	GET_CONTROLLER_TEMPERATURE					= 0x4032,
	GET_MICRO_STEP_POS							= 0x4036,
	GET_FIRMWARE_VERSION						= 0x4061,
	GET_SERIAL_NUMBER							= 0x4062,
	GET_CMIN_NOM								= 0x4070,
	GET_CMAX_NOM								= 0x4071,
	GET_LIMIT									= 0x4072,
	GET_PRESET									= 0x4073,
	GET_STORED_FULL_STEP_POS					= 0x4075
}UA4_COMMAND_T;

typedef enum class UA4_BAUD_RATE : uint8_t
{
	BR9600		= 0,
	BR14400		= 1,
	BR19200		= 2,
	BR28800		= 3,
	BR38400		= 4,
	BR57600		= 5,
	BR76800		= 6,
	BR115200	= 7
}UA4_BAUD_RATE_T;

#pragma pack(1)

typedef struct UA4_PREFIX
{
	uint8_t stx;
	uint8_t addr;
	UA4_PREFIX(uint8_t address = 0x21){
		stx = 0xAA;
		addr = address;
	}
	uint8_t sum(){
		return stx + addr;
	}
}UA4_PREFIX_T;

typedef struct UA4_SUFFIX
{
	uint8_t sum;
}UA4_SUFFIX_T;

typedef enum class UA4_EXECUTION_STATUS : uint8_t
{
	APPROVED				= 0x50,
	DONE 					= 0x51,
	IN_PROGRESS				= 0x52,
	NOT_TRIGGERED			= 0x53,
	APPROVED_WITH_WARNING	= 0x93,
	NOT_APPROVED			= 0x94
}UA4_EXECUTION_STATUS_T;

typedef struct UA4_MOVE_ACK_T
{
	UA4_PREFIX prefix;
	uint8_t cmd[1];
	UA4_SUFFIX_T suffix;
	UA4_MOVE_ACK_T(UA4_EXECUTION_STATUS_T status = UA4_EXECUTION_STATUS_T::DONE, uint8_t address = 0x21): prefix{address}{
		cmd[0] = (uint8_t)status;
		suffix.sum = prefix.sum() + cmd[0];
	}
	void set_address(uint8_t address){
		prefix.addr = address;
		suffix.sum = prefix.sum() + cmd[0];
	}
}UA4_MOVE_ACK_T_T;

typedef struct UA4_SET_ACK
{
	UA4_PREFIX prefix;
	uint8_t cmd[2];
	UA4_SUFFIX_T suffix;
	UA4_SET_ACK(UA4_COMMAND_T command = UA4_COMMAND_T::SET_ACCELERATION_SPEED_IDX, uint8_t address = 0x21): prefix{address}{
		cmd[0] = (uint8_t)command >> 8;
		cmd[1] = (uint8_t)command & 0xff;
		suffix.sum = prefix.sum() + cmd[0] + cmd[1];
	}
}UA4_SET_ACK_T;

typedef struct UA4_ERROR
{
	uint8_t OCA 	: 1;
	uint8_t OCB 	: 1;
	uint8_t OCHS 	: 1;
	uint8_t UV 		: 1;
	uint8_t OT		: 1;
	uint8_t RESET	: 1;
}UA4_ERROR_T;


#pragma pack()


class ua4_master
{
public:
	ua4_master(const char* port,
			orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db, orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb);
	ua4_master(int32_t dev);
	virtual ~ua4_master();

	UA4_EXECUTION_STATUS_T trigger_full_reference_run(uint8_t address, const timespec &timeout);
	UA4_EXECUTION_STATUS_T trigger_go_to_capacitance(uint8_t address, uint16_t capacitance, const timespec &timeout);
	UA4_EXECUTION_STATUS_T trigger_go_to_full_step_position(uint8_t address, uint16_t steps, const timespec &timeout);
	UA4_EXECUTION_STATUS_T trigger_go_to_full_steps(uint8_t address, int16_t steps, const timespec &timeout);
	UA4_EXECUTION_STATUS_T trigger_go_to_cmin(uint8_t address, const timespec &timeout);
	UA4_EXECUTION_STATUS_T trigger_go_to_cmax(uint8_t address, const timespec &timeout);
	UA4_EXECUTION_STATUS_T trigger_go_to_micro_step_position(uint8_t address, uint32_t steps, const timespec &timeout);
	UA4_EXECUTION_STATUS_T trigger_go_to_micro_steps(uint8_t address, int32_t steps, const timespec &timeout);
	UA4_EXECUTION_STATUS_T trigger_go_to_stored_position(uint8_t address, uint8_t idx, const timespec &timeout);

	UA4_EXECUTION_STATUS_T check_command_execution_status(uint8_t address, UA4_COMMAND_T command, const timespec &timeout);

	UA4_EXECUTION_STATUS_T set_acceleration_speed_idx(uint8_t address, uint8_t acc_idx, uint8_t start_idx, uint8_t drv_idx, const timespec &timeout);
	UA4_EXECUTION_STATUS_T set_current(uint8_t address, uint8_t idle, uint8_t drive, const timespec &timeout);
	UA4_EXECUTION_STATUS_T set_slave_address(uint8_t address, uint8_t slv_idx, const timespec &timeout);
	UA4_EXECUTION_STATUS_T set_baud_rate(uint8_t address, UA4_BAUD_RATE_T rs232, UA4_BAUD_RATE_T rs485, const timespec &timeout);
	UA4_EXECUTION_STATUS_T set_lower_customer_limit(uint8_t address, uint16_t limit, const timespec &timeout);
	UA4_EXECUTION_STATUS_T set_upper_customer_limit(uint8_t address, uint16_t limit, const timespec &timeout);
	UA4_EXECUTION_STATUS_T store_indexed_position(uint8_t address, uint8_t idx, uint16_t steps, const timespec &timeout);

	UA4_EXECUTION_STATUS_T get_acutal_capacitance(uint8_t address, uint16_t *cap, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_acutal_full_step_position(uint8_t address, uint16_t *pos, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_min_capacitance(uint8_t address, uint16_t *cap, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_max_capacitance(uint8_t address, uint16_t *cap, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_min_full_step_position(uint8_t address, uint16_t *pos, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_max_full_step_position(uint8_t address, uint16_t *pos, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_acceleration_speed(uint8_t address, uint8_t *acc, uint8_t *drv, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_status(uint8_t address, UA4_ERROR_T *error, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_c_curve_indexed_full_step_capacitance(uint8_t address, uint16_t idx, uint16_t *full_steps, uint16_t *cap, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_temperature(uint8_t address, int8_t *temperature, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_micro_step_position(uint8_t address, uint32_t *steps, const timespec &timeout);
	std::tuple<UA4_EXECUTION_STATUS_T, std::string> get_firmware_version(uint8_t address, const timespec &timeout);
	std::tuple<UA4_EXECUTION_STATUS_T, std::string> get_serial_number(uint8_t address, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_cmin_nom(uint8_t address, uint16_t *cap, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_cmax_nom(uint8_t address, uint16_t *cap, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_lower_customer_limit(uint8_t address, uint16_t *cap, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_upper_customer_limit(uint8_t address, uint16_t *cap, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_lower_factory_limit(uint8_t address, uint16_t *cap, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_upper_factory_limit(uint8_t address, uint16_t *cap, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_preset_capacitance(uint8_t address, uint16_t *cap, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_preset_full_step_position(uint8_t address, uint16_t *steps, const timespec &timeout);
	UA4_EXECUTION_STATUS_T get_stored_full_step_position(uint8_t address, uint8_t idx, uint16_t *steps, const timespec &timeout);

	void set_port_clr_timeout(int32_t timeout) noexcept{
		__clr_timeout = timeout;
	}

private:
	int32_t __dev_handle{-1};
	bool __ext_dev;
	int32_t __clr_timeout{5};

	UA4_MOVE_ACK_T __ack_mv_done{UA4_EXECUTION_STATUS_T::DONE};
	UA4_MOVE_ACK_T __ack_mv_in_progress{UA4_EXECUTION_STATUS_T::IN_PROGRESS};
	UA4_MOVE_ACK_T __ack_mv_not_triggered{UA4_EXECUTION_STATUS_T::NOT_TRIGGERED};

	UA4_MOVE_ACK_T __ack_mv_approved{UA4_EXECUTION_STATUS_T::APPROVED};
	UA4_MOVE_ACK_T __ack_mv_approved_with_warning{UA4_EXECUTION_STATUS_T::APPROVED_WITH_WARNING};
	UA4_MOVE_ACK_T __ack_mv_not_approved{UA4_EXECUTION_STATUS_T::NOT_APPROVED};


	uint8_t __tx_buf[16]{}, __rx_buf[16]{};

	size_t __build_cmd(uint8_t address, UA4_COMMAND_T command, uint8_t* data, size_t size){
		return __build_cmd(__tx_buf, address, command, data, size);
	}

	UA4_EXECUTION_STATUS_T __move(uint8_t address, UA4_COMMAND_T command, uint8_t* parameters, size_t size, const timespec &timeout);
	UA4_EXECUTION_STATUS_T __set(uint8_t address, UA4_COMMAND_T command, uint8_t* parameters, size_t size, const timespec &timeout);
	UA4_EXECUTION_STATUS_T __get(uint8_t address, UA4_COMMAND_T command, uint8_t* parameters, size_t psize, uint8_t *ret, size_t rsize, const timespec &timeout);

	static size_t __build_cmd(uint8_t *buf, uint8_t address, UA4_COMMAND_T command, uint8_t* data, size_t size);

	static void __cal_sum(uint8_t *buf, size_t from, size_t len, uint8_t *ret){
		uint8_t sum{};
		for(size_t i = from; i < from + len; ++i)
			sum += buf[i];
		*ret = sum;;
	}
};



}
#endif /* PERIPHERAL_SERIAL_PORT_PROTOCOL_COMET_CAPACITOR_HPP_ */
