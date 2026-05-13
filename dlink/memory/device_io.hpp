/*
 * device_io.hpp
 *
 *  Created on: 2026年2月7日
 *      Author: r2h
 */

#ifndef DLINK_MEMORY_DEVICE_IO_HPP_
#define DLINK_MEMORY_DEVICE_IO_HPP_

#include <pthread.h>
#include <memory>
#include <vector>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "segment.hpp"
#include "common_def.hpp"

using namespace orb_common;

namespace orb_dlink
{

typedef union DEVICE_IO_REGION_MASK
{
	struct
	{
		uint16_t	header		 	: 1;
		uint16_t	attribute 		: 1;
		uint16_t	status 			: 1;
		uint16_t	process_in 		: 1;
		uint16_t	control_out 	: 1;
		uint16_t	process_out 	: 1;
		uint16_t	control_in		: 1;
	};
	uint16_t 		io_mask;
}DEVICE_IO_REGION_MASK_T;

inline uint16_t DEVICE_IO_ADDR_TO_IDX(int32_t address){
	return((uint16_t)(address>>16));
}
inline uint16_t  DEVICE_IO_ADDR_TO_REGION(int32_t address){
	return ((uint16_t)(address&0x0000FFFF));
}
inline int32_t MAKE_DEVICE_IO_ADDR(uint16_t index ,DEVICE_IO_REGION_MASK_T region){
	return ((int32_t)((index<<16) + region.io_mask));
}

class device_io_item
{
private:
	SEGMENT_DEVICE_IO_ATTR_T 	__dev_attribute;
	pthread_mutex_t 			__lock;
	int32_t __adaptive_data_reading(int32_t offset, int32_t length, uint8_t* data,
			const uint8_t* source, int32_t capacity);
	int32_t __adaptive_data_writing(int32_t offset, int32_t length, const uint8_t* data,
			uint8_t* destination, int32_t capacity);

protected:
	SEGMENT_DEVICE_IO_STATUS_T _dev_status;
	uint8_t* _process_in;
	uint8_t* _control_out;
	uint8_t* _process_out;
	uint8_t* _control_in;
public:
	device_io_item(const SEGMENT_DEVICE_IO_ATTR_T &attr);
	device_io_item(const device_io_item&) = delete;
	device_io_item(device_io_item&&) = delete;
	device_io_item& operator=(const device_io_item&) = delete;
	device_io_item& operator=(device_io_item&&) = delete;
	~device_io_item();

	int32_t read_attribute(int32_t offset, int32_t length, uint8_t* data);
	int32_t read_status(int32_t offset, int32_t length, uint8_t* data);
	int32_t read_process_in(int32_t offset, int32_t length, uint8_t* data);
	int32_t read_control_out(int32_t offset, int32_t length, uint8_t* data);
	int32_t read_process_out(int32_t offset, int32_t length, uint8_t* data);
	int32_t read_control_in(int32_t offset, int32_t length, uint8_t* data);
	int32_t write_attribute(int32_t offset, int32_t length, const uint8_t* data);
	int32_t write_status(int32_t offset, int32_t length, const uint8_t* data);
	int32_t write_process_in(int32_t offset, int32_t length, const uint8_t* data);
	int32_t write_control_out(int32_t offset, int32_t length, const uint8_t* data);
	int32_t write_process_out(int32_t offset, int32_t length, const uint8_t* data);
	int32_t write_control_in(int32_t offset, int32_t length, const uint8_t* data);
	uint32_t process_in_size() const;
	uint32_t control_out_size() const;
	uint32_t process_out_size() const;
	uint32_t control_in_size() const;
};

inline 	uint32_t device_io_item::process_in_size() const
{
	return __dev_attribute.process_in_size;
}
inline uint32_t device_io_item::control_out_size() const
{
	return __dev_attribute.control_out_size;
}
inline uint32_t device_io_item::process_out_size() const
{
	return __dev_attribute.process_out_size;
}
inline uint32_t device_io_item::control_in_size() const
{
	return __dev_attribute.control_in_size;
}

class device_io: public segment
{
public:
	virtual int32_t host_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t host_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t device_write(int32_t start, int32_t length, const uint8_t *data) override;
	virtual int32_t device_read(int32_t start, int32_t length, uint8_t *data) override;
	virtual int32_t host_can_read(int32_t start) noexcept override;
	virtual int32_t host_can_write(int32_t start) noexcept override;

public:
	device_io(const SEGMENT_DEVICE_IO_HEAD_T &header);
	virtual ~device_io();
	void add_device_io_image(const SEGMENT_DEVICE_IO_ATTR_T &attr);
	void clear_device_io_images();
	uint32_t quantity_of_io_images() const;
private:
	SEGMENT_DEVICE_IO_HEAD_T __device_io_header;
	std::vector<std::unique_ptr<device_io_item>> __device_io_items;
};

inline uint32_t device_io::quantity_of_io_images() const
{
	return __device_io_items.size();
}



}
#endif /* DLINK_MEMORY_DEVICE_IO_HPP_ */
