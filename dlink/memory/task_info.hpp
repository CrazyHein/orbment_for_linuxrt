/*
 * task_info.hpp
 *
 *  Created on: 2026年2月7日
 *      Author: r2h
 */

#ifndef DLINK_MEMORY_TASK_INFO_HPP_
#define DLINK_MEMORY_TASK_INFO_HPP_

#include <pthread.h>
#include <vector>
#include <memory>
#include <tuple>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "common_def.hpp"
#include "segment.hpp"

using namespace orb_common;

namespace orb_dlink
{
inline int32_t TASK_INFO_HEAD_ADDR(){
	return (0);
}
inline uint16_t TASK_INFO_ADDR_TO_IDX(int32_t addr){
	return (addr-1);
}
inline int32_t MAKE_TASK_INFO_ADDR(uint16_t index){
	return (index+1);
}


class task_info_item
{
friend class task_info;
public:
	task_info_item(const SEGMENT_TASK_INFO_ITEM_T &item);
	task_info_item(const task_info_item&) = delete;
	task_info_item(task_info_item&&) = delete;
	task_info_item& operator=(const task_info_item&) = delete;
	task_info_item& operator=(task_info_item&&) = delete;
	~task_info_item();
private:
	SEGMENT_TASK_INFO_ITEM_T __item;
	pthread_mutex_t __lock;
};

class task_info : public segment
{
public:
	virtual int32_t host_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t host_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t device_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t device_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t host_can_read(int32_t start) noexcept override;
	virtual int32_t host_can_write(int32_t start) noexcept override;

public:
	task_info(const SEGMENT_TASK_INFO_HEAD_T &header);
	virtual ~task_info();
	void add_task_info(const SEGMENT_TASK_INFO_ITEM_T &item);
	void pop_task_info();
	uint32_t quantity_of_tasks() const;
private:
	SEGMENT_TASK_INFO_HEAD_T __task_info_header;
	std::vector<std::unique_ptr<task_info_item>> __task_info_items;
};

inline uint32_t task_info::quantity_of_tasks() const
{
	return __task_info_items.size();
}
}

#endif /* DLINK_MEMORY_TASK_INFO_HPP_ */
