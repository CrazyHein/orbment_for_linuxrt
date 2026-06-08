/*
 * tools.hpp
 *
 *  Created on: 2026年2月15日
 *      Author: r2h
 */

#ifndef UTILITY_TOOLS_TOOLS_HPP_
#define UTILITY_TOOLS_TOOLS_HPP_

#include <time.h>
#include <stdint.h>
#include <pthread.h>
#include <poll.h>

namespace orb_utility
{
void timespec_diff(const struct timespec *t1, const struct timespec *t2, struct timespec *diff) noexcept;
void timespec_add(const struct timespec *t1, const struct timespec *t2, struct timespec *ret) noexcept;
int32_t timespec_compare(const struct timespec *t1, const struct timespec *t2) noexcept;
uint32_t timespec_to_us(const struct timespec *t) noexcept;
uint32_t timespec_to_ms(const struct timespec *t) noexcept;
void ms_to_timespec(uint32_t ms, struct timespec *tspec) noexcept;
void us_to_timespec(uint32_t us, struct timespec *tspec) noexcept;

void io_scan_cpu_set(cpu_set_t &set);
void others_cpu_set(cpu_set_t &set);
void default_cpu_set(cpu_set_t &set);


int __pthread_create__(pthread_t *__restrict __newthread,
			   const pthread_attr_t *__restrict __attr,
			   void *(*__start_routine) (void *), void *__restrict __arg);

int ppoll_remaining(struct pollfd *fds, nfds_t nfds, struct timespec *timeout, const __sigset_t *sigmask = nullptr);
}



#endif /* UTILITY_TOOLS_TOOLS_HPP_ */
