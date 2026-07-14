/*
 * shm.cpp
 *
 *  Created on: 2026年6月23日
 *      Author: r2h
 */
#include <unistd.h>

#include <spdlog/fmt/fmt.h>
#include <tools/tools.hpp>
#include "shm.hpp"

namespace orb_utility
{
shm::shm(std::string_view shm_name, std::string_view sem_name, uint32_t size, int32_t retry, uint32_t slp): __shm_name{shm_name}, __sem_name{sem_name},__size_in_bytes{size}
{
	try
	{
		int32_t i = 0;
		while(true)
		{
			__sem_id = sem_open(__sem_name.c_str(), 0);
			if(__sem_id != SEM_FAILED)
				break;
			else
			{
				if(i++ == retry)
					break;
				else
					sleep(slp);
			}
		}

		if(__sem_id == SEM_FAILED)
			throw posix_api_ex(errno, fmt::format("Unable to open the semaphore with the specified name - {}.", sem_name));

		__shm_fd = shm_open(__shm_name.c_str(), O_RDWR, 0666);
		if(__shm_fd == -1)
			throw posix_api_ex(errno, fmt::format("Unable to open the shared memory with the specified name - {}.", shm_name));

		__buf_ptr = mmap(nullptr, size, PROT_READ|PROT_WRITE, MAP_SHARED, __shm_fd, 0);
		if(__buf_ptr == MAP_FAILED)
			throw posix_api_ex(errno, fmt::format("Unable to map file into memory with the specified name - {}.", shm_name));
	}
	catch(...)
	{
		__clean();
		throw;
	}
}

shm::~shm()
{
	__clean();
}

void shm::__clean()
{
	if(__sem_id != SEM_FAILED)
		sem_close(__sem_id);
	if(__buf_ptr != MAP_FAILED)
		munmap(__buf_ptr, __size_in_bytes);
	if(__shm_fd != -1)
		close(__shm_fd);

	__sem_id = SEM_FAILED;
	__buf_ptr = MAP_FAILED;
	__shm_fd = -1;
}

void shm::write(uint32_t offset, uint32_t size, uint8_t* buf, int32_t timeout)
{
	__sem_wait(timeout);

	try
	{
		if(offset >= __size_in_bytes || offset + size > __size_in_bytes)
			throw orbment_ex(error_classification_t::orbment, SHM_OUT_OF_RANGE,
					fmt::format("shm::write range: [{} - {}], available range: [{}, {}]", offset, offset + size - 1, 0, __size_in_bytes - 1));

		memcpy((uint8_t*)__buf_ptr + offset, buf, size);
		__sem_post();
	}
	catch(...)
	{
		__sem_post();
	}
}

void shm::clear(uint32_t offset, uint32_t size, int32_t timeout)
{
	__sem_wait(timeout);

	try
	{
		if(offset >= __size_in_bytes || offset + size > __size_in_bytes)
			throw orbment_ex(error_classification_t::orbment, SHM_OUT_OF_RANGE,
					fmt::format("shm::write range: [{} - {}], available range: [{}, {}]", offset, offset + size - 1, 0, __size_in_bytes - 1));

		memset((uint8_t*)__buf_ptr + offset, 0, size);
		__sem_post();
	}
	catch(...)
	{
		__sem_post();
	}
}

void shm::read(uint32_t offset, uint32_t size, uint8_t* buf, int32_t timeout)
{
	__sem_wait(timeout);

	try
	{
		if(offset >= __size_in_bytes || offset + size > __size_in_bytes)
			throw orbment_ex(error_classification_t::orbment, SHM_OUT_OF_RANGE,
					fmt::format("shm::read range: [{} - {}], available range: [{}, {}]", offset, offset + size - 1, 0, __size_in_bytes - 1));

		memcpy(buf, (uint8_t*)__buf_ptr + offset, size);
		__sem_post();
	}
	catch(...)
	{
		__sem_post();
	}
}

void shm::exchange(uint32_t rx_offset, uint32_t rx_size, uint8_t* rx_buf, uint32_t tx_offset, uint32_t tx_size, uint8_t* tx_buf, int32_t timeout)
{
	__sem_wait(timeout);

	try
	{
		if(rx_offset >= __size_in_bytes || rx_offset + rx_size > __size_in_bytes)
			throw orbment_ex(error_classification_t::orbment, SHM_OUT_OF_RANGE,
					fmt::format("shm::write range: [{} - {}], available range: [{}, {}]", rx_offset, rx_offset + rx_size - 1, 0, __size_in_bytes - 1));

		if(tx_offset >= __size_in_bytes || tx_offset + tx_size > __size_in_bytes)
			throw orbment_ex(error_classification_t::orbment, SHM_OUT_OF_RANGE,
					fmt::format("shm::read range: [{} - {}], available range: [{}, {}]", tx_offset, tx_offset + tx_size - 1, 0, __size_in_bytes - 1));

		memcpy((uint8_t*)__buf_ptr + rx_offset, rx_buf, rx_size);
		memcpy(tx_buf, (uint8_t*)__buf_ptr + tx_offset, tx_size);
		__sem_post();
	}
	catch(...)
	{
		__sem_post();
	}
}

void shm::__sem_wait(int32_t timeout)
{
	int ret = 0;
	timespec t;
	if(timeout < 0)
		ret = sem_wait(__sem_id);
	else if (timeout == 0)
		ret = sem_trywait(__sem_id);
	else
	{
		orb_utility::ms_to_timespec(timeout, &t);
		ret = sem_timedwait(__sem_id, &t);
	}

	if(ret != 0)
		throw posix_api_ex(errno, fmt::format("Unable to decrements (locks) the semaphore pointed by sem - {}.", __sem_name));
}

void shm::__sem_post()
{
	sem_post(__sem_id);
}

}
