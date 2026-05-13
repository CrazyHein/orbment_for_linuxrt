/*
 * r_xy_device.hpp
 *
 *  Created on: 2026年1月29日
 *      Author: r2h
 */

#ifndef RDEVICES_XY_R_XY_DEVICE_HPP_
#define RDEVICES_XY_R_XY_DEVICE_HPP_

#include <stdint.h>
#include <memory>

#include "../base/r_base_device.hpp"

namespace orb_devices
{
typedef enum class r_xy_access_mode: uint8_t
{
	x_only	= 0x01,
	y_only 	= 0x02,
	xy 		= 0x03
}r_xy_access_mode_t;

class r_xy_device : public r_base_device
{
public:
	static std::shared_ptr<r_xy_device> RX10(uint32_t base);
	static std::shared_ptr<r_xy_device> RX40C7(uint32_t base);
	static std::shared_ptr<r_xy_device> RX41C4(uint32_t base);
	static std::shared_ptr<r_xy_device> RX42C4(uint32_t base);
	static std::shared_ptr<r_xy_device> RX40PC6H(uint32_t base);
	static std::shared_ptr<r_xy_device> RX40NC6H(uint32_t base);
	static std::shared_ptr<r_xy_device> RX41C6HS(uint32_t base);
	static std::shared_ptr<r_xy_device> RX61C6HS(uint32_t base);
	static std::shared_ptr<r_xy_device> RY10R2(uint32_t base);
	static std::shared_ptr<r_xy_device> RY40NT5P(uint32_t base);
	static std::shared_ptr<r_xy_device> RY41NT2P(uint32_t base);
	static std::shared_ptr<r_xy_device> RY41NT2H(uint32_t base);
	static std::shared_ptr<r_xy_device> RY42NT2P(uint32_t base);
	static std::shared_ptr<r_xy_device> RY40PT5P(uint32_t base);
	static std::shared_ptr<r_xy_device> RY41PT1P(uint32_t base);
	static std::shared_ptr<r_xy_device> RY41PT2H(uint32_t base);
	static std::shared_ptr<r_xy_device> RY42PT1P(uint32_t base);
	static std::shared_ptr<r_xy_device> RH42C4NT2P(uint32_t base);
	static std::shared_ptr<r_xy_device> RX40NC6S_TS_S(uint32_t base);

	virtual ~r_xy_device();

	void read_x_in_word(uint32_t idx, uint32_t size, uint16_t* result);
	void read_y_in_word(uint32_t idx, uint32_t size, uint16_t* result);
	void write_y_in_word(uint32_t idx, uint32_t size, uint16_t* data);

	bool read_x(uint32_t idx);
	bool read_y(uint32_t idx);
	void write_y(uint32_t idx, bool v);

	r_xy_access_mode_t access_mode() const noexcept;
public:
	r_xy_device(uint32_t base, uint32_t bits, R_MODEL_T id, r_xy_access_mode_t mode);
private:
	r_xy_access_mode_t __mode;
};

inline r_xy_access_mode_t r_xy_device::access_mode() const noexcept{
	return __mode;
}




}




#endif /* RDEVICES_XY_R_XY_DEVICE_HPP_ */
