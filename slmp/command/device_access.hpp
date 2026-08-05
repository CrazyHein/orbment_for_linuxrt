/*
 * device_access.hpp
 *
 *  Created on: 2026年3月20日
 *      Author: r2h
 */

#ifndef SLMP_COMMAND_DEVICE_ACCESS_HPP_
#define SLMP_COMMAND_DEVICE_ACCESS_HPP_

#include <vector>

#include "cmd_def.hpp"

#include "../memory/d_registers.hpp"

namespace orb_slmp
{
typedef enum class DEVICE_BINARY_CODE: uint8_t
{
	Dev_D				= 0xA8,
	Dev_M				= 0x90,
	Dev_W				= 0xB4
}DEVICE_BINARY_CODE_T;

typedef enum class RDEVICE_BINARY_CODE: uint16_t
{
	Dev_D				= 0x00A8,
	Dev_M				= 0x0090,
	Dev_W				= 0x00B4
}RDEVICE_BINARY_CODE_T;

typedef enum class NUMBER_OF_DEVICE_POINTS: uint16_t
{
	BATCH_READ_WORD_BINARY = 960,
	BATCH_WRITE_WORD_BINARY = 960,
	R_BLOCK_SIZE = 60,
	Q_BLOCK_SIZE = 120
}NUMBER_OF_DEVICE_POINTS_T;

#pragma pack(1)

typedef struct DEVICE_SPEC_BINARY
{
	uint8_t head[3];
	DEVICE_BINARY_CODE_T code;
	uint16_t num_of_points;
}DEVICE_SPEC_BINARY_T;

typedef struct RDEVICE_SPEC_BINARY
{
	uint32_t head;
	RDEVICE_BINARY_CODE_T code;
	uint16_t num_of_points;
}RDEVICE_SPEC_BINARY_T;

typedef struct DEVICE_BATCH_REQ_BINARY
{
	COMMAND_BINARY_T cmd;
	uint16_t sub;
	DEVICE_SPEC_BINARY_T dev_spec;
}DEVICE_BATCH_REQ_BINARY_T;

typedef struct RDEVICE_BATCH_REQ_BINARY
{
	COMMAND_BINARY_T cmd;
	uint16_t sub;
	RDEVICE_SPEC_BINARY_T dev_spec;
}RDEVICE_BATCH_REQ_BINARY_T;

typedef struct DEVICE_BLOCK_REQ_BINARY
{
	COMMAND_BINARY_T cmd;
	uint16_t sub;
	uint8_t num_of_word_device_blocks;
	uint8_t num_of_bit_deivce_blocks;
}DEVICE_BLOCK_REQ_BINARY_T;

typedef struct RDEVICE_BLOCK_REQ_BINARY
{
	COMMAND_BINARY_T cmd;
	uint16_t sub;
	uint8_t num_of_word_device_blocks;
	uint8_t num_of_bit_deivce_blocks;
}RDEVICE_BLOCK_REQ_BINARY_T;

#pragma pack()

typedef struct blocks_access_stub
{
	std::shared_ptr<d_registers> dev;
	memory_block_t addr;
	blocks_access_stub(const std::shared_ptr<d_registers>& device, size_t offset, size_t word_size, uint16_t* data_ptr):
		dev{device}, addr{offset, word_size, data_ptr}{}
}blocks_access_stub_t;

class device_access
{
public:
	device_access(const std::shared_ptr<d_registers> &d, const std::shared_ptr<d_registers> &w);
	uint16_t on_device_batch_read_binary(uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end) noexcept;
	uint16_t on_device_batch_write_binary(uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end) noexcept;
	uint16_t on_device_block_read_binary(uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end) noexcept;
	uint16_t on_device_block_write_binary(uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end) noexcept;
private:
	std::shared_ptr<d_registers> __dev_d;
	std::shared_ptr<d_registers> __dev_w;

	static constexpr size_t __limit_for_blks_num = (uint16_t)NUMBER_OF_DEVICE_POINTS_T::R_BLOCK_SIZE > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::Q_BLOCK_SIZE ?
			(uint16_t)NUMBER_OF_DEVICE_POINTS_T::R_BLOCK_SIZE : (uint16_t)NUMBER_OF_DEVICE_POINTS_T::Q_BLOCK_SIZE;

	std::vector<blocks_access_stub_t> __blocks_access_stubs{};

};

}
#endif /* SLMP_COMMAND_DEVICE_ACCESS_HPP_ */
