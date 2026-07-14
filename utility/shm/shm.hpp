/*
 * shm.hpp
 *
 *  Created on: 2026年6月23日
 *      Author: r2h
 */

#ifndef UTILITY_SHM_SHM_HPP_
#define UTILITY_SHM_SHM_HPP_

#include <fcntl.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <sys/mman.h>

#include "../common/error_code.hpp"
#include "../common/exception.hpp"

using namespace orb_common;

namespace orb_utility
{
class shm
{
public:
	shm(std::string_view shm_name, std::string_view sem_name, uint32_t size, int32_t retry = 30, uint32_t slp = 1);
	virtual ~shm();

	shm(const shm&) = delete;
	shm(shm&&) = delete;
	shm& operator=(const shm&) = delete;
	shm& operator=(shm&&) = delete;

	void write(uint32_t offset, uint32_t size, uint8_t* buf, int32_t timeout = -1);
	void clear(uint32_t offset, uint32_t size, int32_t timeout = -1);
	void read(uint32_t offset, uint32_t size, uint8_t* buf, int32_t timeout = -1);
	void exchange(uint32_t rx_offset, uint32_t rx_size, uint8_t* rx_buf, uint32_t tx_offset, uint32_t tx_size, uint8_t* tx_buf, int32_t timeout = -1);
	uint32_t capacity() const noexcept{
		return __size_in_bytes;
	}
private:
	std::string __shm_name;
	std::string __sem_name;

	int __shm_fd{-1};
	sem_t *__sem_id{SEM_FAILED};

	uint32_t __size_in_bytes;
	void* __buf_ptr{MAP_FAILED};

	void __clean();
	void __sem_wait(int32_t timeout);
	void __sem_post();
};
}






#endif /* UTILITY_SHM_SHM_HPP_ */
