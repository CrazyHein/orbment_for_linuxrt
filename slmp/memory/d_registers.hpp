/*
 * d_registers.hpp
 *
 *  Created on: 2026年3月20日
 *      Author: r2h
 */

#ifndef SLMP_MEMORY_D_REGISTERS_HPP_
#define SLMP_MEMORY_D_REGISTERS_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"

#include "memory_def.hpp"

using namespace orb_common;

namespace orb_slmp
{

class d_registers
{
public:
	explicit d_registers(const char* name, size_t size_in_word = 1024 * 1024);
	virtual ~d_registers();

	uint16_t batch_check(size_t offset, size_t size, uint16_t buffer_size) noexcept;
	uint16_t batch_read_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept;
	uint16_t batch_write_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept;
	uint16_t batch_read_in_word_(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept;
	uint16_t batch_write_in_word_(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept;

	uint16_t block_check(const memory_block_t *blks, size_t num_of_blks) noexcept;
	uint16_t block_read(memory_block_t *blks, size_t num_of_blks) noexcept;
	uint16_t block_write(const memory_block_t *blks, size_t num_of_blks) noexcept;
	uint16_t block_read_(memory_block_t *blks, size_t num_of_blks) noexcept;
	uint16_t block_write_(const memory_block_t *blks, size_t num_of_blks) noexcept;

	size_t size() const noexcept{
		return __data_size;
	}
	std::string name() const{
		return __name;
	}
private:
	pthread_mutex_t __registers_op_mutex{};
	size_t __data_size{};
	std::string __name;
	uint16_t* __data_ptr = nullptr;

	void __clean() noexcept;
};



}







#endif /* SLMP_MEMORY_D_REGISTERS_HPP_ */
