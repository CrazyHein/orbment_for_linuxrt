/*
 * r_buffer_device.cpp
 *
 *  Created on: 2026年1月30日
 *      Author: r2h
 */
#include <spdlog/fmt/fmt.h>

#include "r_buffer_device.hpp"
#include "mxrl.h"

namespace orb_devices
{
r_buf_device::r_buf_device(uint32_t base, uint32_t size, R_MODEL_T id): r_xy_device(base, size, id, r_xy_access_mode_t::xy)
{

}

r_buf_device::~r_buf_device()
{

}

void r_buf_device::read_buffer(uint32_t offset, uint32_t size, uint16_t* data)
{
	int32_t ret = 0;
	uint32_t read = 0;
	while(read != size && ret == 0)
	{
		if(size - read > batch_size)
		{
			ret = MXRL_FromBuf(_base / 16, offset + read, batch_size, data + read, batch_size);
			read += batch_size;
		}
		else
		{
			ret = MXRL_FromBuf(_base / 16, offset + read, size - read, data + read, size - read);
			break;
		}
	}

	if(ret != 0)
	{
		auto temp = fmt::format( "MXRL_FromBuf(0x{:08x}, {}, {})", _base, offset, size);
		throw buf_access_ex(ret, temp);
	}
}

void r_buf_device::write_buffer(uint32_t offset, uint32_t size, uint16_t* data)
{
	int32_t ret = 0;
	uint32_t write = 0;
	while(write != size && ret == 0)
	{
		if(size - write > batch_size)
		{
			ret = MXRL_ToBuf(_base / 16, offset + write, batch_size, data + write);
			write += batch_size;
		}
		else
		{
			ret = MXRL_ToBuf(_base / 16, offset + write, size - write, data + write);
			break;
		}
	}

	if(ret != 0)
	{
		auto temp = fmt::format( "MXRL_ToBuf(0x{:08x}, {}, {})", _base, offset, size);
		throw buf_access_ex(ret, temp);
	}
}

}
