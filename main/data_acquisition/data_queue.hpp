/*
 * data_queue.hpp
 *
 *  Created on: 2026年2月11日
 *      Author: r2h
 */

#ifndef MAIN_DATA_ACQUISITION_DATA_QUEUE_HPP_
#define MAIN_DATA_ACQUISITION_DATA_QUEUE_HPP_

#include <pthread.h>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"


using namespace orb_common;

namespace orb_main
{
class daq_data_queue
{
public:
	daq_data_queue(uint32_t diag_size_in_word, uint32_t tx_bit_size_in_word, uint32_t tx_blk_size_in_word,
			uint32_t ctrl_size_in_word, uint32_t rx_bit_size_in_word, uint32_t rx_blk_size_in_word, uint32_t frame_capacity);
	virtual ~daq_data_queue();
	bool push_tx_data(uint32_t tick, uint16_t* diag_data, uint16_t* tx_bit_data, uint16_t* tx_block_data);
	bool push_rx_data(uint32_t tick, uint16_t* ctrl_data, uint16_t* rx_bit_data, uint16_t* rx_block_data);
	bool pop_tx_data(uint32_t* tick, uint16_t* diag_data, uint16_t* tx_bit_data, uint16_t* tx_block_data);
	bool pop_rx_data(uint32_t* tick, uint16_t* ctrl_data, uint16_t* rx_bit_data, uint16_t* rx_block_data);
	uint32_t tx_frame_count();
	uint32_t rx_frame_count();
	void discard_tx_data();
	void discard_rx_data();
	void discard_tx_data(uint32_t num_of_frames);
	void discard_rx_data(uint32_t num_of_frames);
	void reset(int32_t bias);
	uint32_t direct_tx_data_memory(uint32_t expected_frames, uint16_t** ptr0, uint32_t &frame_count0, uint16_t** ptr1, uint32_t &frame_count1, uint32_t& residual_frames, uint32_t& corrupted);
	uint32_t direct_rx_data_memory(uint32_t expected_frames, uint16_t** ptr0, uint32_t &frame_count0, uint16_t** ptr1, uint32_t &frame_count1, uint32_t& residual_frames, uint32_t& corrupted);

	uint32_t diag_size_in_word() const;
	uint32_t tx_bit_size_in_word() const;
	uint32_t tx_blk_size_in_word() const;
	uint32_t tx_frame_size_in_word() const;
	uint32_t ctrl_size_in_word() const;
	uint32_t rx_bit_size_in_word() const;
	uint32_t rx_blk_size_in_word() const;
	uint32_t rx_frame_size_in_word() const;
	uint32_t frame_capacity() const;

	bool tx_is_full();
	bool tx_is_empty();
	bool rx_is_full();
	bool rx_is_empty();

	uint32_t read_tx_raw(uint16_t* data, uint32_t size, uint32_t& residual_words, uint32_t& corrupted);
	uint32_t read_rx_raw(uint16_t* data, uint32_t size, uint32_t& residual_words, uint32_t& corrupted);
private:
	uint32_t __diag_size_in_word, __tx_bit_size_in_word, __tx_blk_size_in_word;
	uint32_t __diag_size_in_byte, __tx_bit_size_in_byte, __tx_blk_size_in_byte;
	uint32_t __ctrl_size_in_word, __rx_bit_size_in_word, __rx_blk_size_in_word;
	uint32_t __ctrl_size_in_byte, __rx_bit_size_in_byte, __rx_blk_size_in_byte;
	uint32_t __tx_frame_size_in_word, __rx_frame_size_in_word;
	uint32_t __tx_data_buffer_size_in_word;
	uint32_t __rx_data_buffer_size_in_word;
	uint32_t __frame_capacity;
	uint32_t __tx_frame_count;
	uint32_t __rx_frame_count;

	uint32_t __tx_frame_corrupted, __rx_frame_corrupted;

	uint16_t** __tx_frame_tick_ptrs;
	uint16_t** __tx_frame_diag_ptrs;
	uint16_t** __tx_frame_bit_ptrs;
	uint16_t** __tx_frame_blk_ptrs;
	uint16_t* __tx_data_frame_array;
	uint16_t** __rx_frame_tick_ptrs;
	uint16_t** __rx_frame_ctrl_ptrs;
	uint16_t** __rx_frame_bit_ptrs;
	uint16_t** __rx_frame_blk_ptrs;
	uint16_t* __rx_data_frame_array;

	uint32_t __tx_consumer_position, __tx_producer_position;
	uint32_t __rx_consumer_position, __rx_producer_position;

	int32_t __clock_bias;

	pthread_mutex_t __tx_mutex;
	pthread_mutex_t __rx_mutex;

	void __clean();
};

inline uint32_t daq_data_queue::diag_size_in_word() const { return __diag_size_in_word; }
inline uint32_t daq_data_queue::tx_bit_size_in_word() const { return __tx_bit_size_in_word; }
inline uint32_t daq_data_queue::tx_blk_size_in_word() const { return __tx_blk_size_in_word; }
inline uint32_t daq_data_queue::ctrl_size_in_word() const { return __ctrl_size_in_word; }
inline uint32_t daq_data_queue::rx_bit_size_in_word() const { return __rx_bit_size_in_word; }
inline uint32_t daq_data_queue::rx_blk_size_in_word() const { return __rx_blk_size_in_word; }
inline uint32_t daq_data_queue::frame_capacity() const { return __frame_capacity; }
inline uint32_t daq_data_queue::tx_frame_size_in_word() const { return __tx_frame_size_in_word; }
inline uint32_t daq_data_queue::rx_frame_size_in_word() const { return __rx_frame_size_in_word; }
}







#endif /* MAIN_DATA_ACQUISITION_DATA_QUEUE_HPP_ */
