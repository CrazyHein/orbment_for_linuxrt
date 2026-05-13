/*
 * user_parameters_def.hpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */

#ifndef MAIN_USER_PARAMETERS_DEF_HPP_
#define MAIN_USER_PARAMETERS_DEF_HPP_

#include <cstring>
#include <sstream>
#include <iomanip>
#include <vector>
#include <map>

#include "../common/error_code.hpp"
#include "../common/exception.hpp"
#include "../common/r_models.hpp"
#include "../common/ip_models.hpp"

#include <socket/socket.hpp>
#include <encryption/rsa2048/rsa.h>
#include <spdlog/fmt/fmt.h>

using namespace orb_common;

namespace orb_parameters
{

#define RT_MIN_PRIORITY 				(1)
#define RT_MAX_PRIORITY 				(99)
#define RT_MIN_SIGNAL_IDX				(2)
#define RT_MAX_SIGNAL_IDX				(30)
#define LOG_MAX_QUEUE_DEPTH				(0xFFFF)
#define IO_SCAN_PRIORITY_DEFAULT		(51)//1
#define REMOTE_LINK_PRIORITY_DEFAULT	(48)
#define RLINK_PRIORITY_DEFAULT			(41)//2
#define DLINK_PRIORITY_DEFAULT			(40)//3
#define DEV_CONTROL_PRIORITY_DEFAULT	(30)//4
#define ILINK_PRIORITY_DEFAULT			(20)//5
#define LOGGER_PRIORITY_DEFAULT			(10)
#define SLMP_PRIORITY_DEFAULT			(21)

#define IO_SCAN_TASK_TIMER				(0)
#define DEV_CTRL_TASK_TIMER				(1)

#define SERIAL_NO_LENGTH				(16)


typedef enum class CLOCK_SOURCE : uint16_t
{
	BUILT_IN_HARDWARE_CLOCK				= 0x0001,
	INTER_MODULE_SYNC_CLOCK				= 0x0002,
	POSIX_SIGNAL_BASED_CLOCK			= 0x0003,
	LINUX_FD_BASED_CLOCK				= 0x0004
}CLOCK_SOURCE_T;

typedef enum class EVENT_LOGGER : uint16_t
{
	CCPU_LOGGER							= 0x0001,
	SPD_LOG								= 0x0002
}EVENT_LOGGER_T;

typedef struct EVENT_LOGGER_CFG
{
public:
	EVENT_LOGGER_CFG():
		async_task_posix_priority{__async_task_posix_priority},
		async_task_stack_size_in_byte{__async_task_stack_size_in_byte},
		async_message_queue_depth{__async_message_queue_depth}
	{
		__async_task_posix_priority = LOGGER_PRIORITY_DEFAULT;
		__async_task_stack_size_in_byte = 0;
		__async_message_queue_depth = 8192;
	}
	void set_priority(int32_t priority){
		if(priority < RT_MIN_PRIORITY || priority > RT_MAX_PRIORITY)
		{
			auto temp = fmt::format("EVENT_LOGGER RT Priority: [{}, {}].", RT_MIN_PRIORITY, RT_MAX_PRIORITY);
			throw orbment_ex(error_classification_t::orbment, PARAM_PRIORITY_OUT_OF_RANGE, temp);
		}
		__async_task_posix_priority = priority;
	}
	void set_stack(uint32_t stack_size){
		__async_task_stack_size_in_byte = stack_size;
	}
	void set_queue_depth(uint32_t queue_depth){
		if(queue_depth > LOG_MAX_QUEUE_DEPTH)
			throw orbment_ex(error_classification_t::orbment, PARAM_QUEUE_DEPTH_OUT_OF_RANGE, "The maximum depth of log queue is 0xffff.");
		__async_message_queue_depth = (uint16_t)queue_depth;
	}

public:
	const int32_t&						async_task_posix_priority;
	const uint32_t&						async_task_stack_size_in_byte;
	const uint16_t&						async_message_queue_depth;
private:
	int32_t 							__async_task_posix_priority;
	uint32_t							__async_task_stack_size_in_byte;
	uint16_t							__async_message_queue_depth;

}EVENT_LOGGER_CFG_T;

typedef struct DEVICE_IO_SCAN_CFG
{
public:
	DEVICE_IO_SCAN_CFG():
		task_posix_priority{__task_posix_priority},
		task_period_in_ms{__task_period_in_ms},
		task_clock_source{__task_clock_source},
		task_stack_size_in_byte{__task_stack_size_in_byte}
		{
			__task_posix_priority = IO_SCAN_PRIORITY_DEFAULT;
			__task_period_in_ms = 5;
			__task_clock_source = CLOCK_SOURCE_T::LINUX_FD_BASED_CLOCK;
			__task_stack_size_in_byte = 0;
		}
		void set_priority(int32_t priority){
			if(priority < RT_MIN_PRIORITY || priority > RT_MAX_PRIORITY)
			{
				auto temp = fmt::format("DEVICE_IO_SCAN RT Priority: [{}, {}].", RT_MIN_PRIORITY, RT_MAX_PRIORITY);
				throw orbment_ex(error_classification_t::orbment, PARAM_PRIORITY_OUT_OF_RANGE, temp);
			}
			__task_posix_priority = priority;
		}
		void set_period(uint32_t period){
			__task_period_in_ms = period;
		}
		void set_clock_source(const char* source){
			if(strcmp(source, "BUILT_IN_HARDWARE_CLOCK") == 0)
				__task_clock_source = CLOCK_SOURCE_T::BUILT_IN_HARDWARE_CLOCK;
			else if(strcmp(source, "INTER_MODULE_SYNC_CLOCK") == 0)
				__task_clock_source = CLOCK_SOURCE_T::INTER_MODULE_SYNC_CLOCK;
			else if(strcmp(source, "POSIX_SIGNAL_BASED_CLOCK") == 0)
				__task_clock_source = CLOCK_SOURCE_T::POSIX_SIGNAL_BASED_CLOCK;
			else if(strcmp(source, "LINUX_FD_BASED_CLOCK") == 0)
				__task_clock_source = CLOCK_SOURCE_T::LINUX_FD_BASED_CLOCK;
			else
				throw orbment_ex(error_classification_t::orbment, PARAM_UNKNOWN_CLOCK_SOURCE, source);
		}
		const char* get_clock_source_name()
		{
			switch(__task_clock_source)
			{
			case CLOCK_SOURCE_T::BUILT_IN_HARDWARE_CLOCK:
				return "BUILT_IN_HARDWARE_CLOCK";
			case CLOCK_SOURCE_T::INTER_MODULE_SYNC_CLOCK:
				return "INTER_MODULE_SYNC_CLOCK";
			case CLOCK_SOURCE_T::POSIX_SIGNAL_BASED_CLOCK:
				return "POSIX_SIGNAL_BASED_CLOCK";
			case CLOCK_SOURCE_T::LINUX_FD_BASED_CLOCK:
				return "LINUX_FD_BASED_CLOCK";
			default:
				throw orbment_ex(error_classification_t::orbment, PARAM_UNKNOWN_CLOCK_SOURCE);
			}
		}
		void set_stack(uint32_t stack){
			__task_stack_size_in_byte = stack;
		}
public:
	const int32_t&						task_posix_priority;
	const uint32_t&						task_period_in_ms;
	const CLOCK_SOURCE_T&				task_clock_source;
	const uint32_t&						task_stack_size_in_byte;
private:
	int32_t								__task_posix_priority;
	uint32_t							__task_period_in_ms;
	CLOCK_SOURCE_T						__task_clock_source;
	uint32_t							__task_stack_size_in_byte;

}DEVICE_IO_SCAN_CFG_T;

typedef struct DEVICE_CONTROL_CFG
{
public:
	DEVICE_CONTROL_CFG():
		task_posix_priority{__task_posix_priority},
		task_period_in_ms{__task_period_in_ms},
		task_stack_size_in_byte{__task_stack_size_in_byte}
	{
		__task_posix_priority = DEV_CONTROL_PRIORITY_DEFAULT;
		__task_period_in_ms = 100;
		__task_stack_size_in_byte = 0;
	}
	void set_priority(int32_t priority){
		if(priority < RT_MIN_PRIORITY || priority > RT_MAX_PRIORITY)
		{
			auto temp = fmt::format("DEVICE_CONTROL RT Priority: [{}, {}].", RT_MIN_PRIORITY, RT_MAX_PRIORITY);
			throw orbment_ex(error_classification_t::orbment, PARAM_PRIORITY_OUT_OF_RANGE, temp);
		}
		__task_posix_priority = priority;
	}
	void set_period(uint32_t period){
		__task_period_in_ms = period;
	}
	void set_stack(uint32_t stack){
		__task_stack_size_in_byte = stack;
	}
public:
	const int32_t&						task_posix_priority;
	const uint32_t&						task_period_in_ms;
	const uint32_t&						task_stack_size_in_byte;
private:
	int32_t								__task_posix_priority;
	uint32_t							__task_period_in_ms;
	uint32_t							__task_stack_size_in_byte;
}DEVICE_CONTROL_CFG_T;

typedef struct DLINK_SERVER_CFG
{
public:
	DLINK_SERVER_CFG():
		task_posix_priority(__task_posix_priority),
		server_port(__server_port),
		recv_timeout_in_ms(__recv_timeout_in_ms),
		send_timeout_in_ms(__send_timeout_in_ms),
		user_io_size_in_byte(__user_io_size_in_byte)
	{
		__task_posix_priority = DLINK_PRIORITY_DEFAULT;
		__server_port = 8366;
		__recv_timeout_in_ms = 20000;
		__send_timeout_in_ms = 20000;
		__user_io_size_in_byte = 0;
	}
	void set_priority(int32_t priority){
		if(priority < RT_MIN_PRIORITY || priority > RT_MAX_PRIORITY)
		{
			auto temp = fmt::format("DLINK_SERVER RT Priority: [{}, {}].", RT_MIN_PRIORITY, RT_MAX_PRIORITY);
			throw orbment_ex(error_classification_t::orbment, PARAM_PRIORITY_OUT_OF_RANGE, temp);
		}
		__task_posix_priority = priority;
	}
	void set_port(uint32_t port){
		if(port > 0xffff)
			throw orbment_ex(error_classification_t::orbment, PARAM_PORT_OUT_OF_RANGE);
		__server_port = (uint16_t)port;
	}
	void set_timeout(int32_t rtimeout, int32_t stimeout){
		if(rtimeout < 0 || stimeout < 0)
			throw orbment_ex(error_classification_t::orbment, PARAM_TIMEOUT_OUT_OF_RANGE);
		__recv_timeout_in_ms = rtimeout;
		__send_timeout_in_ms = stimeout;
	}
	void set_user_space(uint32_t user_space){
		__user_io_size_in_byte = user_space;
	}
public:
	const int32_t&						task_posix_priority;
	const uint16_t&						server_port;
	const int32_t&						recv_timeout_in_ms;
	const int32_t&						send_timeout_in_ms;
	const uint32_t&						user_io_size_in_byte;
private:
	int32_t								__task_posix_priority;
	uint16_t							__server_port;
	int32_t								__recv_timeout_in_ms;
	int32_t								__send_timeout_in_ms;
	uint32_t							__user_io_size_in_byte;
}DLINK_SERVER_CFG_T;

typedef struct RLINK_SERVER_CFG
{
public:
	RLINK_SERVER_CFG():
		task_posix_priority{__task_posix_priority},
		server_port{__server_port},
		recv_timeout_in_ms(__recv_timeout_in_ms),
		send_timeout_in_ms(__send_timeout_in_ms),
		reserved_memory_in_word(__reserved_memory_in_word),
		acquisition_rate(__acquisition_rate)
	{
		__task_posix_priority = RLINK_PRIORITY_DEFAULT;
		__server_port = 8368;
		__recv_timeout_in_ms = 5000;
		__send_timeout_in_ms = 10000;
		__reserved_memory_in_word = 1024 * 1024 * 8;
		__acquisition_rate = 1;
	}
	void set_priority(int32_t priority){
		if(priority < RT_MIN_PRIORITY || priority > RT_MAX_PRIORITY)
		{
			auto temp = fmt::format("RLINK_SERVER RT Priority: [{}, {}].", RT_MIN_PRIORITY, RT_MAX_PRIORITY);
			throw orbment_ex(error_classification_t::orbment, PARAM_PRIORITY_OUT_OF_RANGE, temp);
		}
		__task_posix_priority = priority;
	}
	void set_port(uint32_t port){
		if(port > 0xffff)
			throw orbment_ex(error_classification_t::orbment, PARAM_PORT_OUT_OF_RANGE);
		__server_port = (uint16_t)port;
	}
	void set_timeout(int32_t rtimeout, int32_t stimeout){
		if(rtimeout < 0 || stimeout < 0)
			throw orbment_ex(error_classification_t::orbment, PARAM_TIMEOUT_OUT_OF_RANGE);
		__recv_timeout_in_ms = rtimeout;
		__send_timeout_in_ms = stimeout;
	}
	void set_reserved(uint32_t reserved){
		__reserved_memory_in_word = reserved;
	}
	void set_daq_rate(uint32_t rate){
		if(rate == 0)
			throw orbment_ex(error_classification_t::orbment, PARAM_DAQ_RATE_OUT_OF_RANGE);
		__acquisition_rate = rate;
	}
public:
	const int32_t&						task_posix_priority;
	const uint16_t&						server_port;
	const int32_t&						recv_timeout_in_ms;
	const int32_t&						send_timeout_in_ms;
	const uint32_t&						reserved_memory_in_word;
	const uint32_t&						acquisition_rate;

private:
	int32_t								__task_posix_priority;
	uint16_t							__server_port;
	int32_t								__recv_timeout_in_ms;
	int32_t								__send_timeout_in_ms;
	uint32_t							__reserved_memory_in_word;
	uint32_t							__acquisition_rate;
}RLINK_SERVER_CFG_T;

typedef struct ILINK_SERVER_CFG
{
public:
	ILINK_SERVER_CFG():
		task_posix_priority{__task_posix_priority},
		server_port{__server_port},
		recv_timeout_in_ms(__recv_timeout_in_ms),
		send_timeout_in_ms(__send_timeout_in_ms),
		step_capacity(__step_capacity)
	{
		__task_posix_priority = ILINK_PRIORITY_DEFAULT;
		__server_port = 8367;
		__recv_timeout_in_ms = 300000;
		__send_timeout_in_ms = 300000;
		__step_capacity = 4096;
	}
	void set_priority(int32_t priority){
		if(priority < RT_MIN_PRIORITY || priority > RT_MAX_PRIORITY)
		{
			auto temp = fmt::format("ILINK_SERVER RT Priority: [{}, {}].", RT_MIN_PRIORITY, RT_MAX_PRIORITY);
			throw orbment_ex(error_classification_t::orbment, PARAM_PRIORITY_OUT_OF_RANGE, temp);
		}
		__task_posix_priority = priority;
	}
	void set_port(uint32_t port){
		if(port > 0xffff)
			throw orbment_ex(error_classification_t::orbment, PARAM_PORT_OUT_OF_RANGE);
		__server_port = (uint16_t)port;
	}
	void set_timeout(int32_t rtimeout, int32_t stimeout){
		if(rtimeout < 0 || stimeout < 0)
			throw orbment_ex(error_classification_t::orbment, PARAM_TIMEOUT_OUT_OF_RANGE);
		__recv_timeout_in_ms = rtimeout;
		__send_timeout_in_ms = stimeout;
	}
	void set_capacity(uint32_t capacity){
		__step_capacity = capacity;
	}
public:
	const int32_t&						task_posix_priority;
	const uint16_t&						server_port;
	const int32_t&						recv_timeout_in_ms;
	const int32_t&						send_timeout_in_ms;
	const uint32_t& 					step_capacity;
private:
	int32_t								__task_posix_priority;
	uint16_t							__server_port;
	int32_t								__recv_timeout_in_ms;
	int32_t								__send_timeout_in_ms;
	uint32_t 							__step_capacity;
}ILINK_SERVER_CFG_T;

typedef struct SLMP_SERVER_CFG
{
public:
	SLMP_SERVER_CFG():
		task_posix_priority{__task_posix_priority},
		server_port{__server_port},
		recv_timeout_in_ms(__recv_timeout_in_ms),
		send_timeout_in_ms(__send_timeout_in_ms),
		recv_buffer_size{__recv_buffer_size},
		send_buffer_size{__send_buffer_size},
		dev_d_size_in_word{__dev_d_size_in_word},
		dev_w_size_in_word{__dev_w_size_in_word}
	{
		__task_posix_priority = SLMP_PRIORITY_DEFAULT;
		__server_port = 5010;
		__recv_timeout_in_ms = 60000;
		__send_timeout_in_ms = 5000;
		__recv_buffer_size = 4096;
		__send_buffer_size = 4096;
		__dev_d_size_in_word = 1024*1024;
		__dev_w_size_in_word = 1024*1024;
	}
	void set_priority(int32_t priority){
		if(priority < RT_MIN_PRIORITY || priority > RT_MAX_PRIORITY)
		{
			auto temp = fmt::format("SLMP_SERVER RT Priority: [{}, {}].", RT_MIN_PRIORITY, RT_MAX_PRIORITY);
			throw orbment_ex(error_classification_t::orbment, PARAM_PRIORITY_OUT_OF_RANGE, temp);
		}
		__task_posix_priority = priority;
	}
	void set_port(uint32_t port){
		if(port > 0xffff)
			throw orbment_ex(error_classification_t::orbment, PARAM_PORT_OUT_OF_RANGE);
		__server_port = (uint16_t)port;
	}
	void set_timeout(int32_t rtimeout, int32_t stimeout){
		if(rtimeout < 0 || stimeout < 0)
			throw orbment_ex(error_classification_t::orbment, PARAM_TIMEOUT_OUT_OF_RANGE);
		__recv_timeout_in_ms = rtimeout;
		__send_timeout_in_ms = stimeout;
	}
	void set_buffer(uint32_t recv, uint32_t send){
		__recv_buffer_size = recv;
		__send_buffer_size = send;
	}
	void set_device(uint32_t dev_d, uint32_t dev_w){
		__dev_d_size_in_word = dev_d;
		__dev_w_size_in_word = dev_w;
	}

public:
	const int32_t&						task_posix_priority;
	const uint16_t&						server_port;
	const int32_t&						recv_timeout_in_ms;
	const int32_t&						send_timeout_in_ms;
	const uint32_t& 					recv_buffer_size;
	const uint32_t&						send_buffer_size;
	const uint32_t&						dev_d_size_in_word;
	const uint32_t&						dev_w_size_in_word;
private:
	int32_t								__task_posix_priority;
	uint16_t							__server_port;
	int32_t								__recv_timeout_in_ms;
	int32_t								__send_timeout_in_ms;
	uint32_t 							__recv_buffer_size;
	uint32_t							__send_buffer_size;
	uint32_t							__dev_d_size_in_word;
	uint32_t							__dev_w_size_in_word;
}SLMP_SERVER_CFG_T;


//typedef struct SUB_MODULE_CFG
//{
//	int32_t									sub_id;
//	int32_t 								input_data_offset; //master input
//	int32_t 								input_data_size;
//	int32_t 								output_data_offset;//master output
//	int32_t 								output_data_size;
//
//	SUB_MODULE_CFG()
//	{
//		sub_id = 0;
//		input_data_offset = 0;
//		input_data_size = 0;
//		output_data_offset = 0;
//		output_data_size = 0;
//	}
//	SUB_MODULE_CFG(int32_t id, int32_t input_offset, int32_t input_size, int32_t output_offset, int32_t output_size)
//	{
//		sub_id = id;
//		input_data_offset = input_offset;
//		input_data_size = input_size;
//		output_data_offset = output_offset;
//		output_data_size = output_size;
//	}
//}SUB_MODULE_CFG_T;

typedef struct CPU_CFG
{
public:
	CPU_CFG():addr{__addr}
	{
		__addr = 0x3E00;
	}
	void set_addr(uint32_t addr){
		if(addr > 0xFFFF)
			throw orbment_ex(error_classification_t::orbment, PARAM_CPU_ADDR_OUT_OF_RANGE);
		__addr = (uint16_t)addr;
	}
public:
	uint16_t& addr;
private:
	uint16_t __addr;
}CPU_CFG_T;

typedef struct LOCAL_MODULE_CFG
{
public:
	LOCAL_MODULE_CFG():
		r_id{__r_id}, r_sw{__r_sw}, r_addr{__r_addr}, r_bits{__r_bits},
		extra_input_data_offset_in_word{__extra_input_data_offset_in_word}, extra_input_data_size_in_word{__extra_input_data_size_in_word},
		extra_output_data_offset_in_word{__extra_output_data_offset_in_word}, extra_output_data_size_in_word{__extra_output_data_size_in_word}
	{
		__r_id = R_MODEL_T::R_DUMMY;
		__r_sw = 0;
		__r_addr= 0;
		__r_bits = 0;
		__extra_input_data_offset_in_word = 0;
		__extra_input_data_size_in_word = 0;
		__extra_output_data_offset_in_word = 0;
		__extra_output_data_size_in_word = 0;
	}
	void set_id(uint32_t id, uint32_t sw, uint32_t addr, uint32_t bits){
		if(id > 0xffff)
			throw orbment_ex(error_classification_t::orbment, PARAM_MODEL_ID_OUT_OF_RANGE);
		__r_id = (R_MODEL_T)id;
		__r_sw = sw;
		if(addr > 0xffff)
			throw orbment_ex(error_classification_t::orbment, PARAM_MODEL_ADDR_OUT_OF_RANGE);
		__r_addr = addr;
		if(bits > 0xffff)
			throw orbment_ex(error_classification_t::orbment, PARAM_MODEL_BITS_OUT_OF_RANGE);
		__r_bits = bits;
	}
	void set_refresh_range(int32_t input_data_offset_in_word, int32_t input_data_size_in_word, int32_t output_data_offset_in_word, int32_t output_data_size_in_word)
	{
		__extra_input_data_offset_in_word = input_data_offset_in_word;
		__extra_input_data_size_in_word = input_data_size_in_word;
		__extra_output_data_offset_in_word = output_data_offset_in_word;
		__extra_output_data_size_in_word = output_data_size_in_word;
	}
	void move_to_subs(std::map<std::string, int32_t> & fields)
	{
		subs.emplace_back(std::move(fields));
	}
public:
	const R_MODEL_T&			r_id;
	const uint32_t&				r_sw;
	const uint16_t&				r_addr;
	const uint16_t&				r_bits;
	const int32_t& 				extra_input_data_offset_in_word; //master input
	const int32_t& 				extra_input_data_size_in_word;
	const int32_t& 				extra_output_data_offset_in_word;//master output
	const int32_t& 				extra_output_data_size_in_word;
	std::vector<std::map<std::string, int32_t>> subs;
private:
	R_MODEL_T					__r_id;
	uint32_t					__r_sw;
	uint16_t					__r_addr;
	uint16_t					__r_bits;
	int32_t 					__extra_input_data_offset_in_word; //master input
	int32_t 					__extra_input_data_size_in_word;
	int32_t 					__extra_output_data_offset_in_word;//master output
	int32_t 					__extra_output_data_size_in_word;
}LOCAL_MODULE_CFG_T;

typedef struct REMOTE_MODULE_CFG
{
public:
	REMOTE_MODULE_CFG():
		ip_id{__ip_id}, ip_sw{__ip_sw}, ip_addr{__ip_addr}, ip_port{__ip_port}, ip_timeout{__ip_timeout}, ip_timer_idx{__ip_timer_idx},
		ip_interval{__ip_interval}, ip_priority{__ip_priority},
		input_data_offset_in_word{__input_data_offset_in_word}, input_data_size_in_word{__input_data_size_in_word},
		output_data_offset_in_word{__output_data_offset_in_word}, output_data_size_in_word{__output_data_size_in_word}
	{
		__ip_id = IP_MODEL_T::IP_DUMMY;
		__ip_sw = 0;
		memset(__ip_addr, 0, sizeof(ip_addr));
		strcpy(__ip_addr, "192.168.3.3");
		__ip_port = 5002;
		__ip_timeout = 1000;
		__ip_timer_idx = 0;
		__ip_interval = 100;
		__ip_priority = REMOTE_LINK_PRIORITY_DEFAULT;
		__input_data_offset_in_word = 0;
		__input_data_size_in_word = 256;
		__output_data_offset_in_word = 256;
		__output_data_size_in_word = 256;
	}
	void set_id(uint32_t id, uint32_t sw, const char* addr, uint32_t port){
		if(id > 0xffff)
			throw orbment_ex(error_classification_t::orbment, PARAM_MODEL_ID_OUT_OF_RANGE);
		__ip_id = (IP_MODEL_T)id;
		__ip_sw = sw;
		orb_utility::whether_ip_is_valid(addr);
		memset(__ip_addr, 0, sizeof(ip_addr));
		strcpy(__ip_addr, addr);
		if(port > 0xffff)
			throw orbment_ex(error_classification_t::orbment, PARAM_PORT_OUT_OF_RANGE);
		__ip_port = (uint16_t)port;
	}

	void set_timer(int32_t timeout, int32_t interval, int32_t timer_idx){
		if(timeout < 0)
			throw orbment_ex(error_classification_t::orbment, PARAM_TIMEOUT_OUT_OF_RANGE);
		__ip_timeout = timeout;
		if(timer_idx < RT_MIN_SIGNAL_IDX || timer_idx > RT_MAX_SIGNAL_IDX)
		{
			auto temp = fmt::format("REMOTE_MODULE Timer index: [{}, {}]", RT_MIN_SIGNAL_IDX, RT_MAX_SIGNAL_IDX);
			throw orbment_ex(error_classification_t::orbment, PARAM_TIMER_IDX_OUT_OF_RANGE, temp);
		}
		__ip_timer_idx = timer_idx;
		if(interval < 0)
			throw orbment_ex(error_classification_t::orbment, PARAM_TIMEOUT_OUT_OF_RANGE);
		__ip_interval = interval;
	}
	void set_priority(int32_t priority){
		if(priority < RT_MIN_PRIORITY || priority > RT_MAX_PRIORITY)
		{
			auto temp = fmt::format("REMOTE_MODULE RT Priority: [{}, {}].", RT_MIN_PRIORITY, RT_MAX_PRIORITY);
			throw orbment_ex(error_classification_t::orbment, PARAM_PRIORITY_OUT_OF_RANGE, temp);
		}
		__ip_priority = priority;
	}
	void set_refresh_range(int32_t input_data_offset_in_word, int32_t input_data_size_in_word, int32_t output_data_offset_in_word, int32_t output_data_size_in_word)
	{
		__input_data_offset_in_word = input_data_offset_in_word;
		__input_data_size_in_word = input_data_size_in_word;
		__output_data_offset_in_word = output_data_offset_in_word;
		__output_data_size_in_word = output_data_size_in_word;
	}

	void move_to_subs(std::map<std::string, int32_t> & fields)
	{
		subs.emplace_back(std::move(fields));
	}
public:
	const IP_MODEL_T&							ip_id;
	const uint32_t&								ip_sw;
	const orb_utility::IPv4_STRING&				ip_addr;
	const uint16_t& 							ip_port;
	const int32_t&								ip_timeout;
	const int32_t&								ip_timer_idx;
	const int32_t&								ip_interval;
	const int32_t&								ip_priority;
	const int32_t& 								input_data_offset_in_word;
	const int32_t& 								input_data_size_in_word;
	const int32_t& 								output_data_offset_in_word;
	const int32_t& 								output_data_size_in_word;
	std::vector<std::map<std::string, int32_t>> subs;
private:
	IP_MODEL_T									__ip_id;
	uint32_t									__ip_sw;
	orb_utility::IPv4_STRING					__ip_addr;
	uint16_t 									__ip_port;
	int32_t										__ip_timeout;
	int32_t										__ip_timer_idx;
	int32_t										__ip_interval;
	int32_t										__ip_priority;
	int32_t 									__input_data_offset_in_word;
	int32_t 									__input_data_size_in_word;
	int32_t 									__output_data_offset_in_word;
	int32_t 									__output_data_size_in_word;

}REMOTE_MODULE_CFG_T;

#pragma pack(1)

typedef struct ORBMENT_FUNCTION_MASK
{
	union
	{
		struct
		{
			uint32_t			rt_daq 		: 1;
			uint32_t			rt_rcp	 	: 1;
		};
		uint32_t				raw_mask;
	};
	ORBMENT_FUNCTION_MASK()
	{
		raw_mask = 0;
	}
	std::string to_string()
	{
		std::stringstream temp;
		temp << "rt_daq(" << rt_daq << ") ";
		temp << "rt_rcp(" << rt_rcp << ")";
		return temp.str();
	}
}ORBMENT_FUNCTION_MASK_T;


typedef struct LICENCE_ARRAY
{
	uint32_t								encrypted_length;
	uint8_t									encrypted_array[RSA_MAX_MODULUS_LEN];

	LICENCE_ARRAY()
	{
		encrypted_length = 0;
		memset(encrypted_array, 0, sizeof(encrypted_array));
	}
}LICENCE_ARRAY_T;

typedef struct AUTHORIZATION_CODE
{
	char									serial_no[SERIAL_NO_LENGTH];
	uint8_t									phy_ch1[ETH_ALEN];
	uint8_t									phy_ch2[ETH_ALEN];
	ORBMENT_FUNCTION_MASK_T 				function_mask;

	AUTHORIZATION_CODE()
	{
		clear();
	}
	void clear()
	{
		memset(serial_no, 0, sizeof(serial_no));
		memset(phy_ch1, 0, sizeof(phy_ch1));
		memset(phy_ch2, 0, sizeof(phy_ch2));
		function_mask.raw_mask = 0;
	}
}AUTHORIZATION_CODE_T;

#pragma pack()

}








#endif /* MAIN_USER_PARAMETERS_DEF_HPP_ */
