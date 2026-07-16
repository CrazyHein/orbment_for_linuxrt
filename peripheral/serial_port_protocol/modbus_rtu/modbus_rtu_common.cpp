/*
 * modbus_rtu_common.cpp
 *
 *  Created on: 2026年7月14日
 *      Author: r2h
 */
#include "modbus_rtu_common.hpp"

namespace orb_peripheral_modbusrtu
{
uint16_t utility::cal_crc16(uint8_t *buffer, uint8_t size)
{
	uint16_t crc = 0xffff;//0xff与数据异或就相当于取反，故只需要一开始把CRC初始值设置为0xffff即可
	uint8_t index;
	for (int i = 0; i < size ; ++i)
	{
		index = (crc & 0xFF)^ buffer[i];//取上一字节的CRC低八位，与本字节异或
		crc >>= 8;//取上一字节的高八位
		crc ^= auchCRC[index];//与查表后的结果异或
	}
	return crc;
}

void utility::chk_crc16(uint8_t *buffer, uint8_t size, uint16_t crc)
{
	auto res = cal_crc16(buffer, size);
	if(res != crc)
		throw orbment_ex(error_classification_t::orbment, MB_RTU_CRC_CHECK_FAILED);
}






}
