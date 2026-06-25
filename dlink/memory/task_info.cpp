/*
 * task_info.cpp
 *
 *  Created on: 2026年2月7日
 *      Author: r2h
 */
#include <cstring>
#include "task_info.hpp"

namespace orb_dlink
{
task_info_item::task_info_item(const SEGMENT_TASK_INFO_ITEM_T &item)
{
	memcpy(&__item, &item, sizeof(SEGMENT_TASK_INFO_ITEM_T));
	pthread_mutexattr_t  attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

	auto ret = pthread_mutex_init(&__lock, &attr);
	pthread_mutexattr_destroy(&attr);
	if(ret != 0)
		throw posix_api_ex(ret, "Fail to initialize lock for dlink task info item.");
}

task_info_item::~task_info_item()
{
	pthread_mutex_destroy(&__lock);
}


task_info::task_info(const SEGMENT_TASK_INFO_HEAD_T &header)
{
	__task_info_header.quantity_of_tasks = 0;
	__task_info_items.reserve(header.quantity_of_tasks);
}

task_info::~task_info()
{
}



void task_info::add_task_info(const SEGMENT_TASK_INFO_ITEM_T &item)
{
	__task_info_items.push_back(std::make_unique<task_info_item>(item));
	__task_info_header.quantity_of_tasks++;
}

void task_info::pop_task_info()
{
	__task_info_items.pop_back();
	__task_info_header.quantity_of_tasks--;
}

int32_t task_info::host_write(int32_t start, int32_t length, const uint8_t *data)
{
	return 0;
}
int32_t task_info::host_read(int32_t start, int32_t length, uint8_t *data)
{
	int32_t max = host_can_read(start);
	if(max == 0)
		return 0;
	int32_t ret = max > length ? length : max;
	if(start == TASK_INFO_HEAD_ADDR())
		memcpy(data, &__task_info_header, ret);
	else
	{
		int32_t idx = TASK_INFO_ADDR_TO_IDX(start);
		pthread_mutex_lock(&(__task_info_items[idx]->__lock));
		memcpy(data, &(__task_info_items[idx]->__item), ret);
		pthread_mutex_unlock(&(__task_info_items[idx]->__lock));
	}
	return ret;
}
int32_t task_info::device_write(int32_t start, int32_t length, const uint8_t *data)
{
	if(start == TASK_INFO_HEAD_ADDR())
		return 0;
	else if(__task_info_items.size() > (uint32_t)TASK_INFO_ADDR_TO_IDX(start))
	{
		int32_t ret =  sizeof(SEGMENT_TASK_INFO_ITEM_T) > (uint32_t)length ? length : sizeof(SEGMENT_TASK_INFO_ITEM_T);
		int32_t idx = TASK_INFO_ADDR_TO_IDX(start);
		pthread_mutex_lock(&(__task_info_items[idx]->__lock));
		memcpy(&(__task_info_items[idx]->__item), data, ret);
		pthread_mutex_unlock(&(__task_info_items[idx]->__lock));
		return ret;
	}
	else
		return 0;
}
int32_t task_info::device_read(int32_t start, int32_t length, uint8_t *data)
{
	return host_read(start, length, data);
}
int32_t task_info::host_can_read(int32_t start) noexcept
{
	if(start == TASK_INFO_HEAD_ADDR())
		return sizeof(SEGMENT_TASK_INFO_HEAD_T);
	else if(__task_info_items.size() > (uint32_t)TASK_INFO_ADDR_TO_IDX(start))
		return sizeof(SEGMENT_TASK_INFO_ITEM_T);
	else
		return 0;
}
int32_t task_info::host_can_write(int32_t start) noexcept
{
	return 0;
}

}
