/*
 * modbus_tcp_common.hpp
 *
 *  Created on: 2026年7月16日
 *      Author: r2h
 */

#ifndef PERIPHERAL_IP_PROTOCOL_MODBUS_TCP_MODBUS_TCP_COMMON_HPP_
#define PERIPHERAL_IP_PROTOCOL_MODBUS_TCP_MODBUS_TCP_COMMON_HPP_

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"

using namespace orb_common;

namespace orb_peripheral_modbustcp
{
typedef enum class FUNC_CODE : uint8_t
{
	READ_COILS 					= 0x01,
	READ_DISCRETE_INPUTS 		= 0x02,
	READ_HOLDING_REGISTERS 		= 0x03,
	READ_INPUT_REGISTERS 		= 0x04,
	WRITE_SINGLE_COIL 			= 0x05,
	WRITE_SINGLE_REGISTER 		= 0x06,
	WRITE_MULTIPLE_COILS 		= 0x0F,
	WRITE_MULTIPLE_REGISTERS 	= 0x10

//	0x01 读线圈寄存器（Read Coils）：读取可读写的开关量状态，返回每个位的ON/OFF状态。
//	0x02 读离散输入（Read Discrete Inputs）：读取只读开关量状态。
//	0x03 读保持寄存器（Read Holding Registers）：读取可读写的寄存器值（2字节/寄存器）。
//	0x04 读输入寄存器（Read Input Registers）：读取只读寄存器值。
//	0x05 写单个线圈（Write Single Coil）：FF00H=ON，0000H=OFF。
//	0x06 写单个保持寄存器（Write Single Register）：写入2字节数据。
//	0x0F 写多个线圈（Write Multiple Coils）：批量设置多个开关量状态。
//	0x10 写多个保持寄存器（Write Multiple Registers）：批量写入多个寄存器值。
}FUNC_CODE_T;

typedef enum class EXCEPTION_CODE : uint8_t
{
	NO_ERROR									= 0x00,
	ILLEGAL_FUNCTION 							= 0x01,//非法功能 (Illegal Function)	从站不支持该功能码。
	ILLEGAL_DATA_ADDR 							= 0x02,//非法数据地址 (Illegal Data Address)	请求的寄存器或线圈地址超出从站允许的范围。
	ILLEGAL_DATA_VALUE 							= 0x03,//非法数据值 (Illegal Data Value)	请求的数据值（如数量、写入值）超出允许范围或格式不正确。
	SLAVE_DEVICE_FAILURE 						= 0x04,//从站故障 (Slave Device Failure)	从站在执行操作时发生无法恢复的错误（如硬件故障）。
	ACK 										= 0x05,//确认 (Acknowledge)	从站已接受请求，但需要较长时间处理，请稍后重发。
	SLAVE_DEVICE_BUSY 							= 0x06,//从站忙 (Slave Device Busy)	从站正在处理上一个命令，暂时无法接收新请求。
	MEMORY_PARITY_ERROR 						= 0x08,//内存奇偶校验错 (Memory Parity Error)	从站检测到存储区（如RAM/ROM）的奇偶校验错误。
	GATEWAY_PATH_UNAVAILABLE 					= 0x0A,//网关路径不可用 (Gateway Path Unavailable)	用于网关，表示路由路径不可达。
	GATEWAY_TARGET_DEVICE_FAILED_TO_RESPOND 	= 0x0B //网关目标设备无响应 (Gateway Target Device Failed to Respond)	用于网关，表示目标设备未在规定时间内响应。
}EXCEPTION_CODE_T;

#pragma pack(1)

typedef struct MBAP
{
	uint16_t trans_idx;
	uint16_t protocol;
	uint16_t length;
	uint8_t unit_idx;
}MBAP_T;

typedef struct PDU_HEADER
{
	FUNC_CODE_T func;
}PDU_HEADER_T;

typedef struct SLAVE_EXCEPTION_RSP_HEADER
{
	FUNC_CODE_T func;
	EXCEPTION_CODE_T code;
}SLAVE_EXCEPTION_RSP_HEADER_T;

typedef struct MASTER_READ_REQ_HEADER
{
	FUNC_CODE_T func;
	uint16_t addr;
	uint16_t num;
}MASTER_READ_REQ_HEADER_T;

typedef struct SLAVE_READ_RSP_HEADER
{
	FUNC_CODE_T func;
	uint8_t bytes;
}SLAVE_READ_RSP_HEADER_T;

typedef struct MASTER_WRITE_S_REQ_HEADER
{
	FUNC_CODE_T func;
	uint16_t addr;
}MASTER_WRITE_S_REQ_HEADER_T;

typedef struct MASTER_WRITE_M_REQ_HEADER
{
	FUNC_CODE_T func;
	uint16_t addr;
	uint16_t num;
	uint8_t bytes;
}MASTER_WRITE_M_REQ_HEADER_T;

typedef struct SLAVE_WRITE_RSP_HEADER
{
	FUNC_CODE_T func;
	uint16_t addr;
	union{
		uint16_t value;
		uint16_t num;
	};
}SLAVE_WRITE_RSP_HEADER_T;

#pragma pack()

class utility
{
public:
	static uint16_t swap_endian(uint16_t x){
		return  (x << 8) | (x >> 8);
	}

	static constexpr size_t read_word_bacth_limit = 125;
	static constexpr size_t read_discrete_bacth_limit = 125*16;
	static constexpr size_t write_word_bacth_limit = 123;
	static constexpr size_t write_discrete_bacth_limit = 123*16;
	static constexpr size_t datagram_length_limit = 260;
	static constexpr size_t pdu_length_up_limit = 253;
	static constexpr size_t pdu_length_down_limit = 1;
	static constexpr uint16_t protocol_identifier = 0x0000;
};

}
#endif /* PERIPHERAL_IP_PROTOCOL_MODBUS_TCP_MODBUS_TCP_COMMON_HPP_ */
