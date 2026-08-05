/*
 * d_regisiters.cpp
 *
 *  Created on: 2026年3月20日
 *      Author: r2h
 */
#include <pthread.h>
#include <cstring>
#include <sstream>

#include <spdlog/fmt/fmt.h>

#include "d_registers.hpp"

namespace orb_slmp
{

d_registers::d_registers(const char* name, size_t size_in_word):__data_size{size_in_word}, __name{name}
{
	pthread_mutexattr_t attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

	try
	{
		auto ret = pthread_mutex_init(&__registers_op_mutex, &attr);
		pthread_mutexattr_destroy(&attr);
		if(ret != 0)
		{
			auto temp = fmt::format("Fail to initialize lock for data registers({}) memory.", name);
			throw posix_api_ex(ret, temp);
		}
		__data_ptr = new uint16_t[size_in_word]{};
	}
	catch(...)
	{
		__clean();
		throw;
	}
}


d_registers::~d_registers()
{
	__clean();
}

void d_registers::__clean() noexcept
{
	pthread_mutex_destroy(&__registers_op_mutex);
	if(__data_ptr != nullptr)
		delete[] __data_ptr;
}

uint16_t d_registers::batch_check(size_t offset, size_t size, uint16_t buffer_size) noexcept
{
	if(offset + size > __data_size || offset >= __data_size)
		return 0xFFFF & SLMP_DEV_ADDR_OUT_OF_RANGE;
	if(size > buffer_size)
		return 0xFFFF & SLMP_INSUFFICIENT_BUFFER_SPACE;

	return 0xFFFF & ORBMENT_OK;
}

uint16_t d_registers::batch_read_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept
{
	auto ret = batch_check(offset, size, buffer_size);
	if(ret != (0xFFFF & ORBMENT_OK))
		return ret;

	return batch_read_in_word_(offset, size, buffer_ptr, buffer_size);
}

uint16_t d_registers::batch_write_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept
{
	auto ret = batch_check(offset, size, buffer_size);
	if(ret != (0xFFFF & ORBMENT_OK))
		return ret;

	return batch_write_in_word_(offset, size, buffer_ptr, buffer_size);
}

uint16_t d_registers::batch_read_in_word_(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept
{
	pthread_mutex_lock(&__registers_op_mutex);
	memcpy(buffer_ptr, __data_ptr + offset, size * 2);
	pthread_mutex_unlock(&__registers_op_mutex);
	return 0xFFFF & ORBMENT_OK;
}

uint16_t d_registers::batch_write_in_word_(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept
{
	pthread_mutex_lock(&__registers_op_mutex);
	memcpy(__data_ptr + offset, buffer_ptr, size * 2);
	pthread_mutex_unlock(&__registers_op_mutex);
	return 0xFFFF & ORBMENT_OK;
}

uint16_t d_registers::block_check(const memory_block_t *blks, size_t num_of_blks) noexcept
{
	for(size_t i = 0; i < num_of_blks; ++i)
	{
		auto blk = blks + i;
		if(blk->offset + blk->word_size > __data_size || blk->offset >= __data_size)
			return 0xFFFF & SLMP_DEV_ADDR_OUT_OF_RANGE;
	}
	return 0xFFFF & ORBMENT_OK;
}

uint16_t d_registers::block_read(memory_block_t *blks, size_t num_of_blks) noexcept
{
	auto ret = block_check(blks, num_of_blks);
	if(ret != (0xFFFF & ORBMENT_OK))
		return ret;

	return block_read_(blks, num_of_blks);
}

uint16_t d_registers::block_write(const memory_block_t *blks, size_t num_of_blks) noexcept
{
	auto ret = block_check(blks, num_of_blks);
	if(ret != (0xFFFF & ORBMENT_OK))
		return ret;

	return block_write_(blks, num_of_blks);
}

uint16_t d_registers::block_read_(memory_block_t *blks, size_t num_of_blks) noexcept
{
	pthread_mutex_lock(&__registers_op_mutex);
	for(size_t i = 0; i < num_of_blks; ++i)
	{
		auto blk = blks + i;
		memcpy(blk->data_ptr, __data_ptr + blk->offset, blk->word_size * 2);
	}
	pthread_mutex_unlock(&__registers_op_mutex);
	return 0xFFFF & ORBMENT_OK;
}

uint16_t d_registers::block_write_(const memory_block_t *blks, size_t num_of_blks) noexcept
{
	pthread_mutex_lock(&__registers_op_mutex);
	for(size_t i = 0; i < num_of_blks; ++i)
	{
		auto blk = blks + i;
		memcpy(__data_ptr + blk->offset, blk->data_ptr, blk->word_size * 2);
	}
	pthread_mutex_unlock(&__registers_op_mutex);
	return 0xFFFF & ORBMENT_OK;
}

}
