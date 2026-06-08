/*
 * tools.cpp
 *
 *  Created on: 2026年2月15日
 *      Author: r2h
 */
#include <sys/sysinfo.h>

#include "tools.hpp"
namespace orb_utility
{
void timespec_diff(const struct timespec *t1, const struct timespec *t2, struct timespec *diff) noexcept
{
	// 纳秒差
	if (t2->tv_nsec < t1->tv_nsec) {
		// 纳秒不够，从秒借 1
		diff->tv_sec = t2->tv_sec - t1->tv_sec - 1;
		// 借的 1 秒 = 1,000,000,000 纳秒
		diff->tv_nsec = t2->tv_nsec + 1000000000 - t1->tv_nsec;
	} else {
		// 纳秒足够
		diff->tv_sec = t2->tv_sec - t1->tv_sec;
		diff->tv_nsec = t2->tv_nsec - t1->tv_nsec;
	}
}

void timespec_add(const struct timespec *t1, const struct timespec *t2, struct timespec *ret) noexcept
{
	ret->tv_sec = t1->tv_sec + t2->tv_sec;
	ret->tv_nsec = t1->tv_nsec + t2->tv_nsec;
	if (ret->tv_nsec >= 1000000000) {
		ret->tv_sec++;
		ret->tv_nsec -= 1000000000;
	}
}

int32_t timespec_compare(const struct timespec *t1, const struct timespec *t2) noexcept
{
	if (t1->tv_sec > t2->tv_sec) {
		return 1; // t1 > t2
	} else if (t1->tv_sec < t2->tv_sec) {
		return -1; // t1 < t2
	} else
		return t1->tv_nsec - t2->tv_nsec;
}

uint32_t timespec_to_us(const struct timespec *t) noexcept
{
	return t->tv_sec * 1000000 + (t->tv_nsec + 500)/1000;
}

uint32_t timespec_to_ms(const struct timespec *t) noexcept
{
	return t->tv_sec * 1000 + (t->tv_nsec + 500000)/1000000;
}
void ms_to_timespec(uint32_t ms, struct timespec *tspec) noexcept
{
	tspec->tv_sec = ms / 1000;
	tspec->tv_nsec = (ms % 1000) * 1000000;
}
void us_to_timespec(uint32_t us, struct timespec *tspec) noexcept
{
	tspec->tv_sec = us / 1000000;
	tspec->tv_nsec = (us % 1000000) * 1000;
}

void io_scan_cpu_set(cpu_set_t &set)
{
	CPU_ZERO(&set);
	CPU_SET(0, &set);
}

void others_cpu_set(cpu_set_t &set)
{
	CPU_ZERO(&set);
	if(get_nprocs() > 1)
	{
		for (auto i = 1; i < get_nprocs(); i++)
			CPU_SET(i, &set);
	}
	else
		CPU_SET(0, &set);
}

void default_cpu_set(cpu_set_t &set)
{
	CPU_ZERO(&set);
	for (auto i = 0; i < get_nprocs(); i++)
		CPU_SET(i, &set);
}

int __pthread_create__(pthread_t *__restrict __newthread,
			   const pthread_attr_t *__restrict __attr,
			   void *(*__start_routine) (void *), void *__restrict __arg)
{
#ifdef NonRT
	return pthread_create(__newthread, nullptr, __start_routine, __arg);
#else
	return pthread_create(__newthread, __attr, __start_routine, __arg);
#endif
}

int ppoll_remaining(struct pollfd *fds, nfds_t nfds, struct timespec *timeout, const __sigset_t *sigmask)
{
	if (timeout == nullptr)
		return ppoll(fds, nfds, NULL, sigmask);

	struct timespec deadline;
	clock_gettime(CLOCK_MONOTONIC, &deadline);
	deadline.tv_sec += timeout->tv_sec;
	deadline.tv_nsec += timeout->tv_nsec;
	if (deadline.tv_nsec >= 1000000000)
	{
		deadline.tv_sec++;
		deadline.tv_nsec -= 1000000000;
	}

	int ret = ppoll(fds, nfds, timeout, sigmask);

	struct timespec now;
	clock_gettime(CLOCK_MONOTONIC, &now);

	timeout->tv_sec = deadline.tv_sec - now.tv_sec;
	timeout->tv_nsec = deadline.tv_nsec - now.tv_nsec;
	if (timeout->tv_nsec < 0)
	{
		timeout->tv_sec--;
		timeout->tv_nsec += 1000000000;
	}
	if (timeout->tv_sec < 0) {
		timeout->tv_sec = 0;
		timeout->tv_nsec = 0;
	}

	return ret;
}
}
