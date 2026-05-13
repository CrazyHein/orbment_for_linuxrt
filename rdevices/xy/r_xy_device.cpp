/*
 * r_xy_device.cpp
 *
 *  Created on: 2026年1月29日
 *      Author: r2h
 */
#include <spdlog/fmt/fmt.h>

#include "r_xy_device.hpp"
#include "mxrl.h"

namespace orb_devices
{
std::shared_ptr<r_xy_device> r_xy_device::RX10(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x10, R_MODEL_T::RX10, r_xy_access_mode_t::x_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RX40C7(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x10, R_MODEL_T::RX40C7, r_xy_access_mode_t::x_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RX41C4(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x20, R_MODEL_T::RX41C4, r_xy_access_mode_t::x_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RX42C4(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x40, R_MODEL_T::RX42C4, r_xy_access_mode_t::x_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RX40PC6H(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x10, R_MODEL_T::RX40PC6H, r_xy_access_mode_t::x_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RX40NC6H(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x10, R_MODEL_T::RX40NC6H, r_xy_access_mode_t::x_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RX41C6HS(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x20, R_MODEL_T::RX41C6HS, r_xy_access_mode_t::x_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RX61C6HS(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x20, R_MODEL_T::RX61C6HS, r_xy_access_mode_t::x_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RY10R2(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x10, R_MODEL_T::RY10R2, r_xy_access_mode_t::y_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RY40NT5P(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x10, R_MODEL_T::RY40NT5P, r_xy_access_mode_t::y_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RY41NT2P(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x20, R_MODEL_T::RY41NT2P, r_xy_access_mode_t::y_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RY41NT2H(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x20, R_MODEL_T::RY41NT2H, r_xy_access_mode_t::y_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RY42NT2P(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x40, R_MODEL_T::RY42NT2P, r_xy_access_mode_t::y_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RY40PT5P(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x10, R_MODEL_T::RY40PT5P, r_xy_access_mode_t::y_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RY41PT1P(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x20, R_MODEL_T::RY41PT1P, r_xy_access_mode_t::y_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RY41PT2H(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x20, R_MODEL_T::RY41PT2H, r_xy_access_mode_t::y_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RY42PT1P(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x40, R_MODEL_T::RY42PT1P, r_xy_access_mode_t::y_only);
}
std::shared_ptr<r_xy_device> r_xy_device::RH42C4NT2P(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x20, R_MODEL_T::RH42C4NT2P, r_xy_access_mode_t::xy);
}
std::shared_ptr<r_xy_device> r_xy_device::RX40NC6S_TS_S(uint32_t base)
{
	return std::make_shared<r_xy_device>(base, 0x10, R_MODEL_T::RX40NC6S_TS_S, r_xy_access_mode_t::x_only);
}


r_xy_device::r_xy_device(uint32_t base, uint32_t bits, R_MODEL_T id, r_xy_access_mode_t mode): r_base_device(base, bits, id), __mode(mode)
{

}
r_xy_device::~r_xy_device()
{

}


void r_xy_device::read_x_in_word(uint32_t idx, uint32_t size, uint16_t *result)
{
	if(idx + size > (_bits / 16))
	{
		auto temp = fmt::format("read_x_in_word: 0x{:08x} - 0x{:08x}", _base + idx*16, _base + (idx + size)*16 - 1);
		throw orbment_ex(error_classification_t::orbment, OUT_OF_XY_RANGE, temp);
	}
	if(((uint8_t)__mode & (uint8_t)r_xy_access_mode_t::x_only) == 0)
	{
		auto temp = fmt::format("read_x_in_word: M0x{:04x}", (uint16_t)_model_identifier);
		throw orbment_ex(error_classification_t::orbment, ILLEGAL_XY_ACCESS, temp);
	}

	auto ret = MXRL_ReadDevice(DevX, _base + idx*16, size, result, size);
	if(ret != 0)
	{
		auto temp = fmt::format("MXRL_ReadDevice(DevX, 0x{:08x}, 0x{:08x})", _base + idx*16, size);
		throw xy_access_ex(ret, temp);
	}
}
void r_xy_device::read_y_in_word(uint32_t idx, uint32_t size, uint16_t* result)
{
	if(idx + size > (_bits / 16))
	{
		auto temp = fmt::format("read_y_in_word: 0x{:08x} - 0x{:08x}", _base + idx*16, _base + (idx + size)*16 - 1);
		throw orbment_ex(error_classification_t::orbment, OUT_OF_XY_RANGE, temp);
	}
	if(((uint8_t)__mode & (uint8_t)r_xy_access_mode_t::y_only) == 0)
	{
		auto temp = fmt::format("read_y_in_word: M0x{:04x}", (uint16_t)_model_identifier);
		throw orbment_ex(error_classification_t::orbment, ILLEGAL_XY_ACCESS, temp);
	}
	auto ret = MXRL_ReadDevice(DevY, _base + idx*16, size, result, size);
	if(ret != 0)
	{
		auto temp = fmt::format("MXRL_ReadDevice(DevY, 0x{:08x}, 0x{:08x})", _base + idx*16, size);
		throw xy_access_ex(ret, temp);
	}
}
void r_xy_device::write_y_in_word(uint32_t idx, uint32_t size, uint16_t* data)
{
	if(idx + size > (_bits / 16))
	{
		auto temp = fmt::format("write_y_in_word: 0x{:08x} - 0x{:08x}", _base + idx*16, _base + (idx + size)*16 - 1);
		throw orbment_ex(error_classification_t::orbment, OUT_OF_XY_RANGE, temp);
	}
	if(((uint8_t)__mode & (uint8_t)r_xy_access_mode_t::y_only) == 0)
	{
		auto temp = fmt::format("write_y_in_word: M0x{:04x}", (uint16_t)_model_identifier);
		throw orbment_ex(error_classification_t::orbment, ILLEGAL_XY_ACCESS, temp);
	}
	auto ret = MXRL_WriteDevice(DevY, _base + idx*16, size, data);
	if(ret != 0)
	{
		auto temp = fmt::format("MXRL_WriteDevice(DevY, 0x{:08x}, 0x{:08x})", _base + idx*16, size);
		throw xy_access_ex(ret, temp);
	}
}

bool r_xy_device::read_x(uint32_t idx)
{
	uint16_t result = 0;
	read_x_in_word(idx/16, 1, &result);
	auto bits = idx % 16;
	return (result & (1 << bits)) == 0 ? false : true;
}
bool r_xy_device::read_y(uint32_t idx)
{
	uint16_t result = 0;
	read_y_in_word(idx/16, 1, &result);
	auto bits = idx % 16;
	return (result & (1 << bits)) == 0 ? false : true;
}
void r_xy_device::write_y(uint32_t idx, bool v)
{
	_device_write_lock(nullptr);
	try
	{
		uint16_t result = 0;
		auto bits = idx % 16;
		read_y_in_word(idx/16, 1, &result);
		if(v)
			result = (result | (1 << bits));
		else
			result = (result & ~(1 << bits));
		write_y_in_word(idx/16, 1, &result);
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}
}
