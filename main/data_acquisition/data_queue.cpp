/*
 * data_queue.cpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */
#include <cstring>
#include "data_queue.hpp"

namespace orb_main
{
daq_data_queue::daq_data_queue(uint32_t diag_size_in_word, uint32_t tx_bit_size_in_word, uint32_t tx_blk_size_in_word,
		uint32_t ctrl_size_in_word, uint32_t rx_bit_size_in_word, uint32_t rx_blk_size_in_word, uint32_t frame_capacity):
			__diag_size_in_word(diag_size_in_word), __tx_bit_size_in_word(tx_bit_size_in_word), __tx_blk_size_in_word(tx_blk_size_in_word),
			__ctrl_size_in_word(ctrl_size_in_word), __rx_bit_size_in_word(rx_bit_size_in_word), __rx_blk_size_in_word(rx_blk_size_in_word),
			__tx_frame_size_in_word(diag_size_in_word + tx_bit_size_in_word + tx_blk_size_in_word + 2),
			__rx_frame_size_in_word(ctrl_size_in_word + rx_bit_size_in_word + rx_blk_size_in_word + 2),
			__tx_data_buffer_size_in_word((diag_size_in_word + tx_bit_size_in_word + tx_blk_size_in_word + 2)* frame_capacity),
			__rx_data_buffer_size_in_word((ctrl_size_in_word + rx_bit_size_in_word + rx_blk_size_in_word + 2)* frame_capacity),
			__frame_capacity(frame_capacity), __tx_frame_count(0), __rx_frame_count(0),
			__tx_frame_corrupted(0), __rx_frame_corrupted(0),
			__tx_frame_tick_ptrs{nullptr}, __tx_frame_diag_ptrs{nullptr}, __tx_frame_bit_ptrs{nullptr}, __tx_frame_blk_ptrs{nullptr}, __tx_data_frame_array{nullptr},
			__rx_frame_tick_ptrs{nullptr}, __rx_frame_ctrl_ptrs{nullptr}, __rx_frame_bit_ptrs{nullptr}, __rx_frame_blk_ptrs{nullptr}, __rx_data_frame_array{nullptr},
			__tx_consumer_position(0), __tx_producer_position(0), __rx_consumer_position(0), __rx_producer_position(0),
			__clock_bias(0),
			__tx_mutex{}, __rx_mutex{}
{
	uint16_t* data = nullptr;
	uint16_t** addr = nullptr;
	pthread_mutexattr_t  attr;
	try
	{
		pthread_mutexattr_init(&attr);
		pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
		pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

		auto ret = pthread_mutex_init(&__tx_mutex, &attr);
		if (ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for daq tx_data.");
		ret = pthread_mutex_init(&__rx_mutex, &attr);
		pthread_mutexattr_destroy(&attr);
		if (ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for daq rx_data.");

		data = new uint16_t[__tx_data_buffer_size_in_word];
		__tx_data_frame_array = data;
		memset(__tx_data_frame_array, 0, __tx_data_buffer_size_in_word * sizeof(uint16_t));
		data = 0;

		addr = new uint16_t * [__frame_capacity];
		__tx_frame_tick_ptrs = addr;
		memset(__tx_frame_tick_ptrs, 0, sizeof(uint16_t*) * __frame_capacity);
		addr = 0;

		addr = new uint16_t * [__frame_capacity];
		__tx_frame_diag_ptrs = addr;
		memset(__tx_frame_diag_ptrs, 0, sizeof(uint16_t*) * __frame_capacity);
		addr = 0;

		addr = new uint16_t * [__frame_capacity];
		__tx_frame_bit_ptrs = addr;
		memset(__tx_frame_bit_ptrs, 0, sizeof(uint16_t*) * __frame_capacity);
		addr = 0;

		addr = new uint16_t * [__frame_capacity];
		__tx_frame_blk_ptrs = addr;
		memset(__tx_frame_blk_ptrs, 0, sizeof(uint16_t*) * __frame_capacity);
		addr = 0;

		for (uint32_t i = 0; i < __frame_capacity; ++i)
		{
			__tx_frame_tick_ptrs[i] = __tx_data_frame_array + i * (diag_size_in_word + tx_bit_size_in_word + tx_blk_size_in_word + 2);
			__tx_frame_diag_ptrs[i] = __tx_frame_tick_ptrs[i] + 2;
			__tx_frame_bit_ptrs[i] = __tx_frame_diag_ptrs[i] + __diag_size_in_word;
			__tx_frame_blk_ptrs[i] = __tx_frame_bit_ptrs[i] + __tx_bit_size_in_word;
		}

		data = new uint16_t[__rx_data_buffer_size_in_word];
		__rx_data_frame_array = data;
		memset(__rx_data_frame_array, 0, __rx_data_buffer_size_in_word * sizeof(uint16_t));
		data = 0;

		addr = new uint16_t * [__frame_capacity];
		__rx_frame_tick_ptrs = addr;
		memset(__rx_frame_tick_ptrs, 0, sizeof(uint16_t*) * __frame_capacity);
		addr = 0;

		addr = new uint16_t * [__frame_capacity];
		__rx_frame_ctrl_ptrs = addr;
		memset(__rx_frame_ctrl_ptrs, 0, sizeof(uint16_t*) * __frame_capacity);
		addr = 0;

		addr = new uint16_t * [__frame_capacity];
		__rx_frame_bit_ptrs = addr;
		memset(__rx_frame_bit_ptrs, 0, sizeof(uint16_t*) * __frame_capacity);
		addr = 0;

		addr = new uint16_t * [__frame_capacity];
		__rx_frame_blk_ptrs = addr;
		memset(__rx_frame_blk_ptrs, 0, sizeof(uint16_t*) * __frame_capacity);

		for (uint32_t i = 0; i < __frame_capacity; ++i)
		{
			__rx_frame_tick_ptrs[i] = __rx_data_frame_array + i * (ctrl_size_in_word + rx_bit_size_in_word + rx_blk_size_in_word + 2);
			__rx_frame_ctrl_ptrs[i] = __rx_frame_tick_ptrs[i] + 2;
			__rx_frame_bit_ptrs[i] = __rx_frame_ctrl_ptrs[i] + __ctrl_size_in_word;
			__rx_frame_blk_ptrs[i] = __rx_frame_bit_ptrs[i] + __rx_bit_size_in_word;
		}

		__diag_size_in_byte = __diag_size_in_word * sizeof(uint16_t);
		__tx_bit_size_in_byte = __tx_bit_size_in_word * sizeof(uint16_t);
		__tx_blk_size_in_byte = __tx_blk_size_in_word * sizeof(uint16_t);
		__ctrl_size_in_byte = __ctrl_size_in_word * sizeof(uint16_t);
		__rx_bit_size_in_byte = __rx_bit_size_in_word * sizeof(uint16_t);
		__rx_blk_size_in_byte = __rx_blk_size_in_word * sizeof(uint16_t);
	}
	catch (orbment_ex&)
	{
		if (addr)
			delete[] addr;
		if (data)
			delete[] data;
		__clean();
		throw;
	}
	catch(...)
	{
		if (addr)
			delete[] addr;
		if (data)
			delete[] data;
		__clean();
		throw;
	}
}

daq_data_queue::~daq_data_queue()
{
	__clean();
}




void daq_data_queue::__clean()
{
	pthread_mutex_destroy(&__tx_mutex);
	pthread_mutex_destroy(&__rx_mutex);

	if (__tx_data_frame_array)
		delete[] __tx_data_frame_array;
	if (__tx_frame_tick_ptrs)
		delete[] __tx_frame_tick_ptrs;
	if (__tx_frame_diag_ptrs)
		delete[] __tx_frame_diag_ptrs;
	if (__tx_frame_bit_ptrs)
		delete[] __tx_frame_bit_ptrs;
	if (__tx_frame_blk_ptrs)
		delete[] __tx_frame_blk_ptrs;

	if (__rx_data_frame_array)
		delete[] __rx_data_frame_array;
	if (__rx_frame_tick_ptrs)
		delete[] __rx_frame_tick_ptrs;
	if (__rx_frame_ctrl_ptrs)
		delete[] __rx_frame_ctrl_ptrs;
	if (__rx_frame_bit_ptrs)
		delete[] __rx_frame_bit_ptrs;
	if (__rx_frame_blk_ptrs)
		delete[] __rx_frame_blk_ptrs;
}

bool daq_data_queue::push_tx_data(uint32_t tick, uint16_t* diag_data, uint16_t* tx_bit_data, uint16_t* tx_block_data)
{
	bool res = false;
	pthread_mutex_lock(&__tx_mutex);
	if (__tx_frame_count != __frame_capacity)
	{
		uint32_t t = tick + __clock_bias;
		memcpy(__tx_frame_tick_ptrs[__tx_producer_position], &t, sizeof(uint32_t));
		if (diag_data)
			memcpy(__tx_frame_diag_ptrs[__tx_producer_position], diag_data, __diag_size_in_byte);
		else
			memset(__tx_frame_diag_ptrs[__tx_producer_position], 0, __diag_size_in_byte);
		if (tx_bit_data)
			memcpy(__tx_frame_bit_ptrs[__tx_producer_position], tx_bit_data, __tx_bit_size_in_byte);
		else
			memset(__tx_frame_bit_ptrs[__tx_producer_position], 0, __tx_bit_size_in_byte);
		if (tx_block_data)
			memcpy(__tx_frame_blk_ptrs[__tx_producer_position], tx_block_data, __tx_blk_size_in_byte);
		else
			memset(__tx_frame_blk_ptrs[__tx_producer_position], 0, __tx_blk_size_in_byte);
		__tx_producer_position = (__tx_producer_position + 1) % __frame_capacity;
		__tx_frame_count++;
		res = true;
	}
	else
		__tx_frame_corrupted++;
	pthread_mutex_unlock(&__tx_mutex);
	return res;
}

bool daq_data_queue::push_rx_data(uint32_t tick, uint16_t* ctrl_data, uint16_t* rx_bit_data, uint16_t* rx_block_data)
{
	bool res = false;
	pthread_mutex_lock(&__rx_mutex);
	if (__rx_frame_count != __frame_capacity)
	{
		uint32_t t = tick + __clock_bias;
		memcpy(__rx_frame_tick_ptrs[__rx_producer_position], &t, sizeof(uint32_t));
		if (ctrl_data)
			memcpy(__rx_frame_ctrl_ptrs[__rx_producer_position], ctrl_data, __ctrl_size_in_byte);
		else
			memset(__rx_frame_ctrl_ptrs[__rx_producer_position], 0, __ctrl_size_in_byte);
		if (rx_bit_data)
			memcpy(__rx_frame_bit_ptrs[__rx_producer_position], rx_bit_data, __rx_bit_size_in_byte);
		else
			memset(__rx_frame_bit_ptrs[__rx_producer_position], 0, __rx_bit_size_in_byte);
		if (rx_block_data)
			memcpy(__rx_frame_blk_ptrs[__rx_producer_position], rx_block_data, __rx_blk_size_in_byte);
		else
			memset(__rx_frame_blk_ptrs[__rx_producer_position], 0, __rx_blk_size_in_byte);
		__rx_producer_position = (__rx_producer_position + 1) % __frame_capacity;
		__rx_frame_count++;
		res = true;
	}
	else
		__rx_frame_corrupted++;
	pthread_mutex_unlock(&__rx_mutex);
	return res;
}

bool daq_data_queue::pop_tx_data(uint32_t* tick, uint16_t* diag_data, uint16_t* tx_bit_data, uint16_t* tx_block_data)
{
	bool res = false;
	pthread_mutex_lock(&__tx_mutex);
	if (__tx_frame_count != 0)
	{
		if (tick)
			memcpy(tick, __tx_frame_tick_ptrs[__tx_consumer_position], sizeof(uint32_t));
		if (diag_data)
			memcpy(diag_data, __tx_frame_diag_ptrs[__tx_consumer_position], __diag_size_in_byte);
		if (tx_bit_data)
			memcpy(tx_bit_data, __tx_frame_bit_ptrs[__tx_consumer_position], __tx_bit_size_in_byte);
		if (tx_block_data)
			memcpy(tx_block_data, __tx_frame_blk_ptrs[__tx_consumer_position], __tx_blk_size_in_byte);
		__tx_consumer_position = (__tx_consumer_position + 1) % __frame_capacity;
		__tx_frame_count--;
		res = true;
	}
	pthread_mutex_unlock(&__tx_mutex);
	return res;
}

bool daq_data_queue::pop_rx_data(uint32_t* tick, uint16_t* ctrl_data, uint16_t* rx_bit_data, uint16_t* rx_block_data)
{
	bool res = false;
	pthread_mutex_lock(&__rx_mutex);
	if (__rx_frame_count != 0)
	{
		if (tick)
			memcpy(tick, __rx_frame_tick_ptrs[__rx_consumer_position], sizeof(uint32_t));
		if (ctrl_data)
			memcpy(ctrl_data, __rx_frame_ctrl_ptrs[__rx_consumer_position], __ctrl_size_in_byte);
		if (rx_bit_data)
			memcpy(rx_bit_data, __rx_frame_bit_ptrs[__rx_consumer_position], __rx_bit_size_in_byte);
		if (rx_block_data)
			memcpy(rx_block_data, __rx_frame_blk_ptrs[__rx_consumer_position], __rx_blk_size_in_byte);
		__rx_consumer_position = (__rx_consumer_position + 1) % __frame_capacity;
		__rx_frame_count--;
		res = true;
	}
	pthread_mutex_unlock(&__rx_mutex);
	return res;
}

uint32_t daq_data_queue::tx_frame_count()
{
	uint32_t ret = 0;
	pthread_mutex_lock(&__tx_mutex);
	ret = __tx_frame_count;
	pthread_mutex_unlock(&__tx_mutex);
	return ret;
}

uint32_t daq_data_queue::rx_frame_count()
{
	uint32_t ret = 0;
	pthread_mutex_lock(&__rx_mutex);
	ret = __rx_frame_count;
	pthread_mutex_unlock(&__rx_mutex);
	return ret;
}

void daq_data_queue::discard_tx_data()
{
	pthread_mutex_lock(&__tx_mutex);
	__tx_consumer_position = __tx_producer_position;
	__tx_frame_count = 0;
	__tx_frame_corrupted = 0;
	pthread_mutex_unlock(&__tx_mutex);
}

void daq_data_queue::discard_rx_data()
{
	pthread_mutex_lock(&__rx_mutex);
	__rx_consumer_position = __rx_producer_position;
	__rx_frame_count = 0;
	__rx_frame_corrupted = 0;
	pthread_mutex_unlock(&__rx_mutex);
}

void daq_data_queue::discard_tx_data(uint32_t num_of_frames)
{
	pthread_mutex_lock(&__tx_mutex);
	if (num_of_frames < __tx_frame_count)
	{
		__tx_consumer_position = (__tx_consumer_position + num_of_frames) % __frame_capacity;
		__tx_frame_count -= num_of_frames;
	}
	else
	{
		__tx_consumer_position = __tx_producer_position;
		__tx_frame_count = 0;
	}
	pthread_mutex_unlock(&__tx_mutex);
}

void daq_data_queue::discard_rx_data(uint32_t num_of_frames)
{
	pthread_mutex_lock(&__rx_mutex);
	if (num_of_frames < __rx_frame_count)
	{
		__rx_consumer_position = (__rx_consumer_position + num_of_frames) % __frame_capacity;
		__rx_frame_count -= num_of_frames;
	}
	else
	{
		__rx_consumer_position = __rx_producer_position;
		__rx_frame_count = 0;
	}
	pthread_mutex_unlock(&__rx_mutex);
}

void daq_data_queue::reset(int32_t bias)
{
	pthread_mutex_lock(&__tx_mutex);
	pthread_mutex_lock(&__rx_mutex);

	__tx_consumer_position = __tx_producer_position;
	__tx_frame_count = 0;
	__tx_frame_corrupted = 0;

	__rx_consumer_position = __rx_producer_position;
	__rx_frame_count = 0;
	__rx_frame_corrupted = 0;

	__clock_bias = bias;

	pthread_mutex_unlock(&__tx_mutex);
	pthread_mutex_unlock(&__rx_mutex);
}

uint32_t daq_data_queue::direct_tx_data_memory(uint32_t expected_frames, uint16_t** ptr0, uint32_t &frame_count0, uint16_t** ptr1, uint32_t &frame_count1, uint32_t& residual_frames, uint32_t& corrupted)
{
	pthread_mutex_lock(&__tx_mutex);
	uint32_t forward = __frame_capacity - __tx_consumer_position;
	uint32_t ret = 0;
	if (expected_frames > __tx_frame_count)
	{
		ret = __tx_frame_count;
		residual_frames = 0;
	}
	else
	{
		ret = expected_frames;
		residual_frames = __tx_frame_count - expected_frames;
	}

	if (ret != 0)
	{
		*ptr0 = __tx_frame_tick_ptrs[__tx_consumer_position];
		if (forward < ret)
		{
			frame_count0 = forward;
			*ptr1 = __tx_frame_tick_ptrs[0];
			frame_count1 = ret - forward;
		}
		else
		{
			frame_count0 = ret;
			*ptr1 = 0;
			frame_count1 = 0;
		}
	}
	else
	{
		*ptr0 = 0;
		frame_count0 = 0;
		*ptr1 = 0;
		frame_count1 = 0;
	}
	corrupted = __tx_frame_corrupted;
	pthread_mutex_unlock(&__tx_mutex);
	return ret;
}

uint32_t daq_data_queue::direct_rx_data_memory(uint32_t expected_frames, uint16_t** ptr0, uint32_t &frame_count0, uint16_t** ptr1, uint32_t &frame_count1, uint32_t& residual_frames, uint32_t& corrupted)
{
	pthread_mutex_lock(&__rx_mutex);
	uint32_t forward = __frame_capacity - __rx_consumer_position;
	uint32_t ret = 0;
	if (expected_frames > __rx_frame_count)
	{
		ret = __rx_frame_count;
		residual_frames = 0;
	}
	else
	{
		ret = expected_frames;
		residual_frames = __rx_frame_count - expected_frames;
	}

	if (ret != 0)
	{
		*ptr0 = __rx_frame_tick_ptrs[__rx_consumer_position];
		if (forward < ret)
		{
			frame_count0 = forward;
			*ptr1 = __rx_frame_tick_ptrs[0];
			frame_count1 = ret - forward;
		}
		else
		{
			frame_count0 = ret;
			*ptr1 = 0;
			frame_count1 = 0;
		}
	}
	else
	{
		*ptr0 = 0;
		frame_count0 = 0;
		*ptr1 = 0;
		frame_count1 = 0;
	}
	corrupted = __rx_frame_corrupted;
	pthread_mutex_unlock(&__rx_mutex);
	return ret;
}

bool daq_data_queue::tx_is_full()
{
	bool res = false;
	pthread_mutex_lock(&__tx_mutex);
	res = __tx_frame_count == __frame_capacity;
	pthread_mutex_unlock(&__tx_mutex);
	return res;
}

bool daq_data_queue::tx_is_empty()
{
	bool res = false;
	pthread_mutex_lock(&__tx_mutex);
	res = __tx_frame_count == 0;
	pthread_mutex_unlock(&__tx_mutex);
	return res;
}

bool daq_data_queue::rx_is_full()
{
	bool res = false;
	pthread_mutex_lock(&__rx_mutex);
	res = __rx_frame_count == __frame_capacity;
	pthread_mutex_unlock(&__rx_mutex);
	return res;
}

bool daq_data_queue::rx_is_empty()
{
	bool res = false;
	pthread_mutex_lock(&__rx_mutex);
	res = __rx_frame_count == 0;
	pthread_mutex_unlock(&__rx_mutex);
	return res;
}

uint32_t daq_data_queue::read_tx_raw(uint16_t* data, uint32_t size, uint32_t& residual_words, uint32_t& corrupted)
{
	pthread_mutex_lock(&__tx_mutex);
	uint32_t forward = (__frame_capacity - __tx_consumer_position) * __tx_frame_size_in_word;
	uint32_t ret = 0;
	if (size > __tx_frame_count * __tx_frame_size_in_word)
	{
		ret = __tx_frame_count * __tx_frame_size_in_word;
		residual_words = 0;
	}
	else
	{
		ret = size;
		residual_words = __tx_frame_count * __tx_frame_size_in_word - size;
	}

	if (ret != 0)
	{
		if (forward < ret)
		{
			memcpy(data, __tx_frame_tick_ptrs[__tx_consumer_position], forward * sizeof(uint16_t));
			memcpy(data + forward, __tx_frame_tick_ptrs[0], (ret - forward) * sizeof(uint16_t));
		}
		else
			memcpy(data, __tx_frame_tick_ptrs[__tx_consumer_position], ret * sizeof(uint16_t));
	}
	corrupted = __tx_frame_corrupted;
	pthread_mutex_unlock(&__tx_mutex);
	return ret;
}

uint32_t daq_data_queue::read_rx_raw(uint16_t* data, uint32_t size, uint32_t& residual_words, uint32_t& corrupted)
{
	pthread_mutex_lock(&__rx_mutex);
	uint32_t forward = (__frame_capacity - __rx_consumer_position) * __rx_frame_size_in_word;
	uint32_t ret = 0;
	if (size > __rx_frame_count * __rx_frame_size_in_word)
	{
		ret = __rx_frame_count * __rx_frame_size_in_word;
		residual_words = 0;
	}
	else
	{
		ret = size;
		residual_words = __rx_frame_count * __rx_frame_size_in_word - size;
	}

	if (ret != 0)
	{
		if (forward < ret)
		{
			memcpy(data, __rx_frame_tick_ptrs[__rx_consumer_position], forward * sizeof(uint16_t));
			memcpy(data + forward, __rx_frame_tick_ptrs[0], (ret - forward) * sizeof(uint16_t));
		}
		else
			memcpy(data, __rx_frame_tick_ptrs[__rx_consumer_position], ret * sizeof(uint16_t));
	}
	corrupted = __rx_frame_corrupted;
	pthread_mutex_unlock(&__rx_mutex);
	return ret;
}

}
