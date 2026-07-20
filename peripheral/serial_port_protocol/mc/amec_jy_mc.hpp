/*
 * amec_jy_mc.hpp
 *
 *  Created on: 2026年7月17日
 *      Author: r2h
 */

#ifndef PERIPHERAL_SERIAL_PORT_PROTOCOL_MC_AMEC_JY_MC_HPP_
#define PERIPHERAL_SERIAL_PORT_PROTOCOL_MC_AMEC_JY_MC_HPP_

#include <math.h>
#include <algorithm>
#include <tools/tools.hpp>

#include "amec_jy_mc_def.hpp"

namespace orb_peripheral_amecjy
{
typedef struct CHANNEL_OPERATION_STATUS
{
	uint16_t RUN_STOP 				: 1;
	uint16_t REMOTE_LOCAL 			: 1;
	uint16_t WARNING				: 1;
	uint16_t ALARM					: 1;
}CHANNEL_OPERATION_STATUS_T;

typedef struct CHANNEL_ALARM_STATUS
{
	uint16_t COOLANT_LEVEL_HIGH 		: 1;
	uint16_t COOLANT_LEVEL_LOW 			: 1;
	uint16_t COOLANT_PRESSURE_HIGH		: 1;
	uint16_t COOLANT_PRESSURE_LOW		: 1;
	uint16_t PUMP_OVERLOAD 				: 1;
	uint16_t REFRIGERATION_CYCLE		: 1;
	uint16_t COOLANT_TEMPERATURE_LOW 	: 1;
	uint16_t COOLANT_TEMPERATURE_HIGH	: 1;
	uint16_t COOLING_WATER_CONDITION	: 1;
	uint16_t SEQUENCER_ERROR			: 1;
}CHANNEL_ALARM_STATUS_T;

typedef struct CHANNEL_WARNING_STATUS
{
	uint16_t COOLANT_LEVEL_LOW 				: 1;
	uint16_t COOLANT_TEMPERATURE_HIGH		: 1;
	uint16_t COOLANT_TEMPERATURE_LOW 		: 1;
	uint16_t COOLANT_FLOW_LOW 				: 1;
	uint16_t RESISTIVITY_LOW				: 1;
	uint16_t EX_PRESSURE					: 1;
	uint16_t LEAK_FAN						: 1;
	uint16_t COOLING_WATER_TEMPERATURE_LOW	: 1;
	uint16_t COOLING_WATER_TEMPERATURE_HIGH	: 1;
	uint16_t FAN							: 1;
}CHANNEL_WARNING_STATUS_T;

typedef enum class DEV_CHANNEL
{
	CH1,
	CH2
}DEV_CHANNEL_T;


class mc_master
{
typedef enum class recv_status
{
	wait_stx,
	wait_etx,
	wait_cr,
	completed,
	corrupt
}recv_status_t;

public:
	mc_master(const char* port,
			orb_utility::serial_port_baud_rate_t br, orb_utility::serial_port_data_bits_t db, orb_utility::serial_port_stop_bits_t sb, orb_utility::serial_port_parity_bit_t pb);
	mc_master(int32_t dev);
	virtual ~mc_master();

	uint16_t read_batch(uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout);
	uint16_t write_batch(uint16_t addr, uint16_t num, uint16_t *buf, size_t size, const timespec &timeout);

	uint16_t set_temperature(DEV_CHANNEL_T ch, float temperature);
	uint16_t set_high_warning(DEV_CHANNEL_T ch, float temperature);
	uint16_t set_low_warning(DEV_CHANNEL_T ch, float temperature);
	uint16_t get_status(DEV_CHANNEL_T ch, CHANNEL_OPERATION_STATUS_T* status);
	uint16_t get_temperature(DEV_CHANNEL_T ch, float* temperature);
	uint16_t get_coolant_flow(DEV_CHANNEL_T ch, float* flow);
	uint16_t get_resistivity(DEV_CHANNEL_T ch, uint16_t* resistivity);
	uint16_t get_operation_status(DEV_CHANNEL_T ch, CHANNEL_OPERATION_STATUS_T* status);
	uint16_t get_alarm_status(DEV_CHANNEL_T ch, CHANNEL_ALARM_STATUS_T* status);
	uint16_t get_warning_status(DEV_CHANNEL_T ch, CHANNEL_WARNING_STATUS_T* status);

	void set_port_clr_timeout(int32_t timeout) noexcept{
		__clr_timeout = timeout;
	}
	void set_port_op_timeout(int32_t timeout) noexcept{
		orb_utility::ms_to_timespec(timeout, &__op_timeout);
	}

	typedef enum class register_address : uint16_t
	{
		ch1_temperature_sp = 5000,
		ch1_temperature_high_warning_sp = 5001,
		ch1_temperature_low_warning_sp = 5002,
		ch1_status = 5004,
		ch1_temperature_pv = 5005,
		ch1_coolant_flow_pv = 5006,
		ch1_resistivity_pv = 5007,
		ch1_operation_status = 5010,
		ch1_alarm_status = 5011,
		ch1_warning_status = 5012,

		ch2_temperature_sp = 5000 + 20,
		ch2_temperature_high_warning_sp = 5001 + 20,
		ch2_temperature_low_warning_sp = 5002 + 20,
		ch2_status = 5004 + 20,
		ch2_temperature_pv = 5005 + 20,
		ch2_coolant_flow_pv = 5006 + 20,
		ch2_resistivity_pv = 5007 + 20,
		ch2_operation_status = 5010 + 20,
		ch2_alarm_status = 5011 + 20,
		ch2_warning_status = 5012 + 20
	}register_address_t;

private:
	static constexpr size_t __buf_size = 512;
	static constexpr size_t __word_bacth_limit = 64;
	static constexpr uint8_t __stx = 0x02;
	static constexpr uint8_t __etx = 0x03;
	static constexpr uint8_t __cr = 0x0D;
	static constexpr uint8_t __word_read[3] = {'W', 'R', 'D'};
	static constexpr uint8_t __word_write[3] = {'W', 'W', 'R'};
	static constexpr uint8_t __sep = ',';
	static constexpr uint8_t __ok[2] = {'O', 'K'};
	static constexpr uint8_t __err[2] = {'E', 'R'};



	static uint8_t __number_to_ascii(uint8_t x){
		return x > 9 ? x + 0x37 : x + 0x30;
	}

	static uint8_t __ascii_to_number(uint8_t c){
		 return c <= 0x39 ? c - 0x30 : c - 0x37;
	}

	static void __uint8_to_ascii(uint8_t x, uint8_t *buf){
		buf[0] = __number_to_ascii(x >> 4);
		buf[1] = __number_to_ascii(x & 0x0F);
	}

	static uint8_t __ascii_to_uint8(uint8_t *buf){
		return (__ascii_to_number(buf[0]) << 4) + __ascii_to_number(buf[1]);
	}

	static void __dev_addr_to_ascii(uint16_t addr, uint8_t* buf){
		buf[0] = 'D';
		buf[1] = __number_to_ascii(addr / 10000);
		buf[2] = __number_to_ascii((addr % 10000) / 1000);
		buf[3] = __number_to_ascii((addr % 1000) / 100);
		buf[4] = __number_to_ascii((addr % 100) / 10);
		buf[5] = __number_to_ascii(addr % 10);
	}

	static uint16_t __ascii_to_register_value(uint8_t* buf){
		return (__ascii_to_number(buf[0]) << 12) +
				(__ascii_to_number(buf[1]) << 8) +
				(__ascii_to_number(buf[2]) << 4) +
				(__ascii_to_number(buf[3]) << 0);
	}

	static void __register_value_to_ascii(uint16_t x, uint8_t *buf){
		buf[0] = __number_to_ascii((x & 0xF000) >> 12);
		buf[1] = __number_to_ascii((x & 0x0F00) >> 8);
		buf[2] = __number_to_ascii((x & 0x00F0) >> 4);
		buf[3] = __number_to_ascii((x & 0x000F) >> 0);
	}

	static void __cal_sum(uint8_t *buf, size_t from, size_t len, uint8_t *ret){
		uint8_t sum{};
		for(size_t i = from; i < from + len; ++i)
			sum += buf[i];
		__uint8_to_ascii(sum, ret);
	}

	static uint16_t value_float_to_binary(float x){
		auto v = std::clamp<float>(x, -3276.7, 3276.7);
		return v >= 0 ? (uint16_t)(v * 10) : 0x8000 | (uint16_t)fabs(v * 10);
	}

	static float value_binary_to_float(uint16_t x){
		return (x & 0x8000) == 0 ? x / 10.0 : 0 - (x & 0x7FFF) / 10.0;
	}

	void __init_header();
	size_t __recv_message(timespec *timeout);
	size_t __build_read_request(uint16_t addr, uint8_t num);
	size_t __build_write_request(uint16_t addr, uint16_t *buf, size_t size);

	uint8_t __buf[__buf_size]{};
	int32_t __dev_handle{-1};
	bool __ext_dev;
	int32_t __clr_timeout{5};
	timespec __op_timeout{5};
};


}

#endif /* PERIPHERAL_SERIAL_PORT_PROTOCOL_MC_AMEC_JY_MC_HPP_ */
