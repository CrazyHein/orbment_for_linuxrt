/*
 * device_io.cpp
 *
 *  Created on: 2026年2月7日
 *      Author: r2h
 */
#include <cstring>
#include "device_io.hpp"

namespace orb_dlink
{
device_io_item::device_io_item(const SEGMENT_DEVICE_IO_ATTR_T &attr): _dev_status{},
		_process_in(nullptr), _control_out(nullptr), _process_out(nullptr), _control_in(nullptr)
{
//	memset(&_dev_status, 0, sizeof(SEGMENT_DEVICE_IO_STATUS_T));
	memcpy(&__dev_attribute, &attr,sizeof(SEGMENT_DEVICE_IO_ATTR_T));

	try
	{
		_process_in = new uint8_t[__dev_attribute.process_in_size];
		memset(_process_in, 0, __dev_attribute.process_in_size);

		_process_out = new uint8_t[__dev_attribute.process_out_size];
		memset(_process_out, 0, __dev_attribute.process_out_size);

		_control_out = new uint8_t[__dev_attribute.control_out_size];
		memset(_control_out, 0, __dev_attribute.control_out_size);

		_control_in = new uint8_t[__dev_attribute.control_in_size];
		memset(_control_in, 0, __dev_attribute.control_in_size);

		pthread_mutexattr_t  mutexattr;
		pthread_mutexattr_init(&mutexattr);
		pthread_mutexattr_setprotocol(&mutexattr, PTHREAD_PRIO_INHERIT);
		pthread_mutexattr_settype(&mutexattr, PTHREAD_MUTEX_RECURSIVE);

		auto ret = pthread_mutex_init(&__lock, &mutexattr);
		pthread_mutexattr_destroy(&mutexattr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for dlink device io item.");
	}
	catch(...)
	{
		if(_process_in)
			delete[] _process_in;
		if(_process_out)
			delete[] _process_out;
		if(_control_out)
			delete[] _control_out;
		if(_control_in)
			delete[] _control_in;
		throw;
	}
}

device_io_item::~device_io_item()
{
	if(_process_in)
		delete[] _process_in;
	if(_process_out)
		delete[] _process_out;
	if(_control_out)
		delete[] _control_out;
	if(_control_in)
		delete[] _control_in;
	pthread_mutex_destroy(&__lock);
}

int32_t device_io_item::__adaptive_data_reading(int32_t offset, int32_t length, uint8_t* data,
		const uint8_t* source, int32_t capacity)
{
	int32_t ret = 0;
	if(offset < capacity)
	{
		if(offset + length > capacity)
			ret = capacity - offset;
		else
			ret = length;

		pthread_mutex_lock(&__lock);
		memcpy(data, source + offset, ret);
		pthread_mutex_unlock(&__lock);
	}
	return ret;
}

int32_t device_io_item::__adaptive_data_writing(int32_t offset, int32_t length, const uint8_t* data,
		uint8_t* destination, int32_t capacity)
{
	int32_t ret = 0;
	if(offset < capacity)
	{
		if(offset + length > capacity)
			ret = capacity - offset;
		else
			ret = length;

		pthread_mutex_lock(&__lock);
		memcpy(destination + offset, data, ret);
		pthread_mutex_unlock(&__lock);
	}
	return ret;
}

int32_t device_io_item::read_attribute(int32_t offset, int32_t length, uint8_t* data)
{
	return __adaptive_data_reading(offset, length, data, (uint8_t*)&__dev_attribute, sizeof(SEGMENT_DEVICE_IO_ATTR_T));
}

int32_t device_io_item::read_status(int32_t offset, int32_t length, uint8_t* data)
{
	return __adaptive_data_reading(offset, length, data, (uint8_t*)&_dev_status, sizeof(SEGMENT_DEVICE_IO_STATUS_T));
}

int32_t device_io_item::read_process_in(int32_t offset, int32_t length, uint8_t* data)
{
	return __adaptive_data_reading(offset, length, data, _process_in, __dev_attribute.process_in_size);
}

int32_t device_io_item::read_control_out(int32_t offset, int32_t length, uint8_t* data)
{
	return __adaptive_data_reading(offset, length, data, _control_out, __dev_attribute.control_out_size);
}

int32_t device_io_item::read_process_out(int32_t offset, int32_t length, uint8_t* data)
{
	return __adaptive_data_reading(offset, length, data, _process_out, __dev_attribute.process_out_size);
}

int32_t device_io_item::read_control_in(int32_t offset, int32_t length, uint8_t* data)
{
	return __adaptive_data_reading(offset, length, data, _control_in, __dev_attribute.control_in_size);
}

int32_t device_io_item::write_attribute(int32_t offset, int32_t length, const uint8_t* data)
{
	return __adaptive_data_writing(offset, length, data, (uint8_t*)&__dev_attribute, sizeof(SEGMENT_DEVICE_IO_ATTR_T));
}

int32_t device_io_item::write_status(int32_t offset, int32_t length, const uint8_t* data)
{
	return __adaptive_data_writing(offset, length, data, (uint8_t*)&_dev_status, sizeof(SEGMENT_DEVICE_IO_STATUS_T));
}

int32_t device_io_item::write_process_in(int32_t offset, int32_t length, const uint8_t* data)
{
	return __adaptive_data_writing(offset, length, data, _process_in, __dev_attribute.process_in_size);
}

int32_t device_io_item::write_control_out(int32_t offset, int32_t length, const uint8_t* data)
{
	return __adaptive_data_writing(offset, length, data, _control_out, __dev_attribute.control_out_size);
}

int32_t device_io_item::write_process_out(int32_t offset, int32_t length, const uint8_t* data)
{
	return __adaptive_data_writing(offset, length, data, _process_out, __dev_attribute.process_out_size);
}

int32_t device_io_item::write_control_in(int32_t offset, int32_t length, const uint8_t* data)
{
	return __adaptive_data_writing(offset, length, data, _control_in, __dev_attribute.control_in_size);
}

device_io::device_io(const SEGMENT_DEVICE_IO_HEAD_T &header)
{
	__device_io_items.reserve(header.quantity_of_devices);
	__device_io_header.quantity_of_devices = 0;
}

device_io::~device_io()
{

}

void device_io::add_device_io_image(const SEGMENT_DEVICE_IO_ATTR_T &attr)
{
	__device_io_items.push_back(std::make_unique<device_io_item>(attr));
	__device_io_header.quantity_of_devices++;
}

void device_io::clear_device_io_images()
{
	__device_io_items.clear();
	__device_io_items.shrink_to_fit();
	__device_io_header.quantity_of_devices = 0;
}

int32_t device_io::host_write(int32_t start, int32_t length, const uint8_t *data)
{
	DEVICE_IO_REGION_MASK_T region;
	region.io_mask = DEVICE_IO_ADDR_TO_REGION(start);
	uint16_t idx = DEVICE_IO_ADDR_TO_IDX(start);
	if(region.attribute || region.control_out || region.process_in || region.header)
		throw orbment_ex(error_classification_t::orbment, DLINK_MEMORY_ACCESS_DENIED, "Host can not write header/attribute/process_in/control_out regions.");
	if(__device_io_items.size() <= idx )
		return 0;

	int32_t left = length;
	int32_t ret = 0;
	if(region.process_out && left > 0)
	{
		auto batch = __device_io_items[idx]->write_process_out(0, left, data);
		left -= batch;
		ret += batch;
	}
	if(region.control_in && left > 0)
	{
		auto batch = __device_io_items[idx]->write_control_in(0, left, data + ret);
		left -= batch;
		ret += batch;
	}
	return ret;
}

int32_t device_io::host_read(int32_t start, int32_t length, uint8_t *data)
{
	DEVICE_IO_REGION_MASK_T region;
	region.io_mask = DEVICE_IO_ADDR_TO_REGION(start);
	uint16_t idx = DEVICE_IO_ADDR_TO_IDX(start);

	if(__device_io_items.size() <= idx )
		return 0;

	int32_t left = length;
	int32_t ret = 0;
	if(region.header && left > 0)
	{
		auto batch = left >  (int32_t)sizeof(SEGMENT_DEVICE_IO_HEAD_T) ? (int32_t)sizeof(SEGMENT_DEVICE_IO_HEAD_T) : left;
		memcpy(data, &__device_io_header, batch);
		ret += batch;
		left -= batch;
	}
	if(region.attribute && left > 0)
	{
		auto batch = __device_io_items[idx]->read_attribute(0, left, data + ret);
		ret += batch;
		left -= batch;
	}
	if(region.status && left > 0)
	{
		auto batch = __device_io_items[idx]->read_status(0, left, data + ret);
		ret += batch;
		left -= batch;
	}
	if(region.process_in && left > 0)
	{
		auto batch = __device_io_items[idx]->read_process_in(0, left, data + ret);
		ret += batch;
		left -= batch;
	}
	if(region.control_out && left > 0)
	{
		auto batch = __device_io_items[idx]->read_control_out(0, left, data + ret);
		ret += batch;
		left -= batch;
	}
	if(region.process_out && left > 0)
	{
		auto batch = __device_io_items[idx]->read_process_out(0, left, data + ret);
		ret += batch;
		left -= batch;
	}
	if(region.control_in && left > 0)
	{
		auto batch = __device_io_items[idx]->read_control_in(0, left, data + ret);
		ret += batch;
		left -= batch;
	}
	return ret;
}

int32_t device_io::device_write(int32_t start, int32_t length, const uint8_t *data)
{
	DEVICE_IO_REGION_MASK_T region;
	region.io_mask = DEVICE_IO_ADDR_TO_REGION(start);
	uint16_t idx = DEVICE_IO_ADDR_TO_IDX(start);

	if(region.header == 1 || region.attribute == 1)
		throw orbment_ex(error_classification_t::orbment, DLINK_MEMORY_ACCESS_DENIED, "Device can not write header/attribute regions.");
	else if(__device_io_items.size() <= idx )
		return 0;

	int32_t left = length;
	int32_t ret = 0;
	if(region.status && left > 0)
	{
		auto batch = __device_io_items[idx]->write_status(0, left, data + ret);
		ret += batch;
		left -= batch;
	}
	if(region.process_in && left > 0)
	{
		auto batch = __device_io_items[idx]->write_process_in(0, left, data + ret);
		ret += batch;
		left -= batch;
	}
	if(region.control_out && left > 0)
	{
		auto batch = __device_io_items[idx]->write_control_out(0, left, data + ret);
		ret += batch;
		left -= batch;
	}
	if(region.process_out && left > 0)
	{
		auto batch = __device_io_items[idx]->write_process_out(0, left, data + ret);
		ret += batch;
		left -= batch;
	}
	if(region.control_in && left > 0)
	{
		auto batch = __device_io_items[idx]->write_control_in(0, left, data + ret);
		ret += batch;
		left -= batch;
	}
	return ret;
}

int32_t device_io::device_read(int32_t start, int32_t length, uint8_t *data)
{
	return host_read(start, length, data);
}

int32_t device_io::host_can_read(int32_t start) noexcept
{
//	DEVICE_IO_REGION_MASK_T region_header_only{};
//	region_header_only.header = 1;
	DEVICE_IO_REGION_MASK_T region;
	region.io_mask = DEVICE_IO_ADDR_TO_REGION(start);
//	if(region_header_only.io_mask == region.io_mask)
//		return sizeof(SEGMENT_DEVICE_IO_HEAD_T);
//	else
	{
		uint16_t idx = DEVICE_IO_ADDR_TO_IDX(start);
		if(__device_io_items.size() <= idx )
			return 0;
		uint32_t ret = 0;
		if(region.header)
			ret += sizeof(SEGMENT_DEVICE_IO_HEAD_T);
		if(region.attribute)
			ret += sizeof(SEGMENT_DEVICE_IO_ATTR_T);
		if(region.status)
			ret += sizeof(SEGMENT_DEVICE_IO_STATUS_T);
		if(region.process_in)
			ret += __device_io_items[idx]->process_in_size();
		if(region.control_out)
			ret += __device_io_items[idx]->control_out_size();
		if(region.process_out)
			ret += __device_io_items[idx]->process_out_size();
		if(region.control_in)
			ret += __device_io_items[idx]->control_in_size();
		return ret;
	}
}

int32_t device_io::host_can_write(int32_t start) noexcept
{
	DEVICE_IO_REGION_MASK_T region;
	region.io_mask = DEVICE_IO_ADDR_TO_REGION(start);
	uint16_t idx = DEVICE_IO_ADDR_TO_IDX(start);
	if(region.attribute || region.control_out || region.process_in || region.header)
		return 0;
//		throw orbment_ex(error_classification_t::orbment, DLINK_MEMORY_ACCESS_DENIED, "Host can not write header/attribute/process_in/control_out regions.");
	if(__device_io_items.size() <= idx )
		return 0;
	uint32_t ret = 0;
	if(region.process_out)
		ret += __device_io_items[idx]->process_out_size();
	if(region.control_in)
		ret += __device_io_items[idx]->control_in_size();
	return (int32_t)ret;
}



































}
