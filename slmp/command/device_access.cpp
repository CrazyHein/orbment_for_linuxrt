/*
 * device_access.cpp
 *
 *  Created on: 2026年3月21日
 *      Author: r2h
 */
#include <memory>

#include "device_access.hpp"

namespace orb_slmp
{

device_access::device_access(const std::shared_ptr<d_registers> &d, const std::shared_ptr<d_registers> &w): __dev_d{d}, __dev_w{w}
{

}


uint16_t device_access::on_device_batch_read_binary(uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end) noexcept
{
	end = (0xFFFF & ORBMENT_OK);
	GENERAL_COMMAND_BINARY_T* cmd = (GENERAL_COMMAND_BINARY_T*)req_buffer;
	DEVICE_BATCH_REQ_BINARY_T *qcmd =  (DEVICE_BATCH_REQ_BINARY_T*)cmd;
	RDEVICE_BATCH_REQ_BINARY_T *rcmd = (RDEVICE_BATCH_REQ_BINARY_T*)cmd;
	size_t head;
	if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::ACCESS_IN_BIT)
	{
		end = 0xFFFF & SLMP_UNSUPPORTED_COMMAND;
		return 0;
	}
	else if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::DEV_EXT_SPECIFICATION)
	{
		end = 0xFFFF & SLMP_UNSUPPORTED_COMMAND;
		return 0;
	}
	if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::R_DEVICE_DEDICATION)
	{
		if(req_size != sizeof(RDEVICE_BATCH_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		else if(rcmd->dev_spec.num_of_points > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::BATCH_READ_WORD_BINARY)
		{
			end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
			return 0;
		}
		head = rcmd->dev_spec.head;
		switch(rcmd->dev_spec.code)
		{
		case RDEVICE_BINARY_CODE_T::Dev_D:
			end = __dev_d->batch_read_in_word(head, rcmd->dev_spec.num_of_points, (uint16_t*)rsp_buffer, rsp_size/2);
			if(end == 0)
				return rcmd->dev_spec.num_of_points * 2;
			else
				return 0;
		case RDEVICE_BINARY_CODE_T::Dev_W:
			end = __dev_w->batch_read_in_word(head, rcmd->dev_spec.num_of_points, (uint16_t*)rsp_buffer, rsp_size/2);
			if(end == 0)
				return rcmd->dev_spec.num_of_points * 2;
			else
				return 0;
		default:
			end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
			return 0;
		}
	}
	else
	{
		if(req_size != sizeof(DEVICE_BATCH_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		else if(qcmd->dev_spec.num_of_points > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::BATCH_READ_WORD_BINARY)
		{
			end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
			return 0;
		}
		head = qcmd->dev_spec.head[0] + (qcmd->dev_spec.head[1]<<8) + (qcmd->dev_spec.head[2]<<16);
		switch(qcmd->dev_spec.code)
		{
		case DEVICE_BINARY_CODE_T::Dev_D:
			end = __dev_d->batch_read_in_word(head, qcmd->dev_spec.num_of_points, (uint16_t*)rsp_buffer, rsp_size/2);
			if(end == 0)
				return qcmd->dev_spec.num_of_points * 2;
			else
				return 0;
		case DEVICE_BINARY_CODE_T::Dev_W:
			end = __dev_w->batch_read_in_word(head, qcmd->dev_spec.num_of_points, (uint16_t*)rsp_buffer, rsp_size/2);
			if(end == 0)
				return qcmd->dev_spec.num_of_points * 2;
			else
				return 0;
		default:
			end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
			return 0;
		}
	}
}

uint16_t device_access::on_device_batch_write_binary(uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end) noexcept
{
	end = (0xFFFF & ORBMENT_OK);
	GENERAL_COMMAND_BINARY_T* cmd = (GENERAL_COMMAND_BINARY_T*)req_buffer;
	DEVICE_BATCH_REQ_BINARY_T *qcmd =  (DEVICE_BATCH_REQ_BINARY_T*)cmd;
	RDEVICE_BATCH_REQ_BINARY_T *rcmd = (RDEVICE_BATCH_REQ_BINARY_T*)cmd;
	size_t head;
	if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::ACCESS_IN_BIT )
	{
		end = 0xFFFF & SLMP_UNSUPPORTED_COMMAND;
		return 0;
	}
	else if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::DEV_EXT_SPECIFICATION)
	{
		end = 0xFFFF & SLMP_UNSUPPORTED_COMMAND;
		return 0;
	}
	if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::R_DEVICE_DEDICATION)
	{
		if(req_size < sizeof(RDEVICE_BATCH_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		else if(rcmd->dev_spec.num_of_points > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::BATCH_WRITE_WORD_BINARY)
		{
			end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
			return 0;
		}
		head = rcmd->dev_spec.head;
		if(req_size != rcmd->dev_spec.num_of_points*2 + sizeof(RDEVICE_BATCH_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		switch(rcmd->dev_spec.code)
		{
		case RDEVICE_BINARY_CODE_T::Dev_D:
			end = __dev_d->batch_write_in_word(head, rcmd->dev_spec.num_of_points, (uint16_t*)(req_buffer + sizeof(RDEVICE_BATCH_REQ_BINARY_T)), rcmd->dev_spec.num_of_points);
			return 0;
		case RDEVICE_BINARY_CODE_T::Dev_W:
			end = __dev_w->batch_write_in_word(head, rcmd->dev_spec.num_of_points, (uint16_t*)(req_buffer + sizeof(RDEVICE_BATCH_REQ_BINARY_T)), rcmd->dev_spec.num_of_points);
			return 0;
		default:
			end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
			return 0;
		}
	}
	else
	{
		if(req_size < sizeof(DEVICE_BATCH_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		else if(qcmd->dev_spec.num_of_points > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::BATCH_WRITE_WORD_BINARY)
		{
			end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
			return 0;
		}
		head = qcmd->dev_spec.head[0] + (qcmd->dev_spec.head[1]<<8) + (qcmd->dev_spec.head[2]<<16);
		if(req_size != qcmd->dev_spec.num_of_points*2 + sizeof(DEVICE_BATCH_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		switch(qcmd->dev_spec.code)
		{
		case DEVICE_BINARY_CODE_T::Dev_D:
			end = __dev_d->batch_write_in_word(head, qcmd->dev_spec.num_of_points,  (uint16_t*)(req_buffer + sizeof(DEVICE_BATCH_REQ_BINARY_T)), qcmd->dev_spec.num_of_points);
			return 0;
		case DEVICE_BINARY_CODE_T::Dev_W:
			end = __dev_w->batch_write_in_word(head, qcmd->dev_spec.num_of_points,  (uint16_t*)(req_buffer + sizeof(DEVICE_BATCH_REQ_BINARY_T)), qcmd->dev_spec.num_of_points);
			return 0;
		default:
			end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
			return 0;
		}
	}
}

uint16_t device_access::on_device_block_read_binary(uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end) noexcept
{
	end = (0xFFFF & ORBMENT_OK);
	GENERAL_COMMAND_BINARY_T* cmd = (GENERAL_COMMAND_BINARY_T*)req_buffer;
	DEVICE_BLOCK_REQ_BINARY_T *qcmd =  (DEVICE_BLOCK_REQ_BINARY_T*)cmd;
	RDEVICE_BLOCK_REQ_BINARY_T *rcmd = (RDEVICE_BLOCK_REQ_BINARY_T*)cmd;
	size_t head, bytes = 0;
	if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::ACCESS_IN_BIT )
	{
		end = 0xFFFF & SLMP_UNSUPPORTED_COMMAND;
		return 0;
	}
	else if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::DEV_EXT_SPECIFICATION)
	{
		end = 0xFFFF & SLMP_UNSUPPORTED_COMMAND;
		return 0;
	}
	if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::R_DEVICE_DEDICATION)
	{
		if(req_size < sizeof(RDEVICE_BLOCK_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		uint16_t numBlocks = rcmd->num_of_word_device_blocks + rcmd->num_of_bit_deivce_blocks;
		if(numBlocks > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::R_BLOCK_SIZE)
		{
			end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
			return 0;
		}else if(req_size != numBlocks * sizeof(RDEVICE_SPEC_BINARY_T) + sizeof(RDEVICE_BLOCK_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		for(size_t i = 0; i < rcmd->num_of_word_device_blocks; ++i)
		{
			RDEVICE_SPEC_BINARY_T *spec = (RDEVICE_SPEC_BINARY_T*)(req_buffer + sizeof(RDEVICE_BLOCK_REQ_BINARY_T) + i * sizeof(RDEVICE_SPEC_BINARY_T));
			std::shared_ptr<d_registers> dev = nullptr;
			switch(spec->code)
			{
			case RDEVICE_BINARY_CODE_T::Dev_D:
				dev = __dev_d;
				break;
			case RDEVICE_BINARY_CODE_T::Dev_W:
				dev = __dev_w;
				break;
			default:
				end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
				return 0;
			}
			head = spec->head;
			if(spec->num_of_points * 2 + bytes > rsp_size)
			{
				end = 0xFFFF & SLMP_INSUFFICIENT_BUFFER_SPACE;
				return 0;
			}
			__memory_block.offset = head;
			__memory_block.word_size = spec->num_of_points;
			__memory_block.data_ptr = (uint16_t*)(rsp_buffer + bytes);
			end = dev->block_read(&__memory_block, 1);
			if(end == (0xFFFF & ORBMENT_OK))
				bytes += spec->num_of_points * 2;
			else
				return 0;

			if(bytes > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::BATCH_READ_WORD_BINARY * 2)
			{
				end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
				return 0;
			}
		}
		for(size_t i = rcmd->num_of_word_device_blocks; i < numBlocks; ++i)
		{
			end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
			return 0;
		}
		return bytes;
	}
	else
	{
		if(req_size < sizeof(DEVICE_BLOCK_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		uint16_t numBlocks = qcmd->num_of_word_device_blocks + qcmd->num_of_bit_deivce_blocks;
		if(numBlocks > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::Q_BLOCK_SIZE)
		{
			end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
			return 0;
		}else if(req_size != numBlocks * sizeof(DEVICE_SPEC_BINARY_T) + sizeof(DEVICE_BLOCK_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		for(size_t i = 0; i < qcmd->num_of_word_device_blocks; ++i)
		{
			DEVICE_SPEC_BINARY_T *spec = (DEVICE_SPEC_BINARY_T*)(req_buffer + sizeof(DEVICE_BLOCK_REQ_BINARY_T) + i * sizeof(DEVICE_SPEC_BINARY_T));
			std::shared_ptr<d_registers> dev = nullptr;
			switch(spec->code)
			{
			case DEVICE_BINARY_CODE_T::Dev_D:
				dev = __dev_d;
				break;
			case DEVICE_BINARY_CODE_T::Dev_W:
				dev = __dev_w;
				break;
			default:
				end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
				return 0;
			}
			head = spec->head[0] + (spec->head[1]<<8) + (spec->head[2]<<16);
			if(spec->num_of_points * 2 + bytes > rsp_size)
			{
				end = 0xFFFF & SLMP_INSUFFICIENT_BUFFER_SPACE;
				return 0;
			}
			__memory_block.offset = head;
			__memory_block.word_size = spec->num_of_points;
			__memory_block.data_ptr = (uint16_t*)(rsp_buffer + bytes);
			end = dev->block_read(&__memory_block, 1);
			if(end == (0xFFFF & ORBMENT_OK))
				bytes += spec->num_of_points * 2;
			else
				return 0;

			if(bytes > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::BATCH_READ_WORD_BINARY * 2)
			{
				end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
				return 0;
			}
		}
		for(size_t i = qcmd->num_of_word_device_blocks; i < numBlocks; ++i)
		{
			end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
			return 0;
		}
		return bytes;
	}
}

uint16_t device_access::on_device_block_write_binary(uint8_t* req_buffer, uint16_t req_size, uint8_t* rsp_buffer, uint16_t rsp_size, uint16_t& end) noexcept
{
	end = (0xFFFF & ORBMENT_OK);
	GENERAL_COMMAND_BINARY_T* cmd = (GENERAL_COMMAND_BINARY_T*)req_buffer;
	DEVICE_BLOCK_REQ_BINARY_T *qcmd =  (DEVICE_BLOCK_REQ_BINARY_T*)cmd;
	RDEVICE_BLOCK_REQ_BINARY_T *rcmd = (RDEVICE_BLOCK_REQ_BINARY_T*)cmd;
	size_t head, bytes = 0;
	if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::ACCESS_IN_BIT )
	{
		end = 0xFFFF & SLMP_UNSUPPORTED_COMMAND;
		return 0;
	}
	else if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::DEV_EXT_SPECIFICATION)
	{
		end = 0xFFFF & SLMP_UNSUPPORTED_COMMAND;
		return 0;
	}
	if(cmd->sub & (uint16_t)SUB_COMMAND_BINARY_T::R_DEVICE_DEDICATION)
	{
		if(req_size < sizeof(RDEVICE_BLOCK_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		uint16_t numBlocks = rcmd->num_of_word_device_blocks + rcmd->num_of_bit_deivce_blocks;
		if(numBlocks > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::R_BLOCK_SIZE)
		{
			end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
			return 0;
		}
		for(size_t i = 0; i < rcmd->num_of_word_device_blocks; ++i)
		{
			if(req_size < sizeof(RDEVICE_BLOCK_REQ_BINARY_T) + (i + 1) * sizeof(RDEVICE_SPEC_BINARY_T) + bytes)
			{
				end = 0xFFFF & SLMP_INVALID_COMMAND;
				return 0;
			}
			RDEVICE_SPEC_BINARY_T *spec = (RDEVICE_SPEC_BINARY_T*)(req_buffer + sizeof(RDEVICE_BLOCK_REQ_BINARY_T) + i * sizeof(RDEVICE_SPEC_BINARY_T) + bytes);
			std::shared_ptr<d_registers> dev = nullptr;
			switch(spec->code)
			{
			case RDEVICE_BINARY_CODE_T::Dev_D:
				dev = __dev_d;
				break;
			case RDEVICE_BINARY_CODE_T::Dev_W:
				dev = __dev_w;
				break;
			default:
				end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
				return 0;
			}
			head = spec->head;
			if(spec->num_of_points * 2 + sizeof(RDEVICE_BLOCK_REQ_BINARY_T) + (i + 1) * sizeof(RDEVICE_SPEC_BINARY_T) + bytes > req_size)
			{
				end = 0xFFFF & SLMP_INVALID_COMMAND;
				return 0;
			}
			__memory_block.offset = head;
			__memory_block.word_size = spec->num_of_points;
			__memory_block.data_ptr = (uint16_t*)((uint8_t*)spec + sizeof(RDEVICE_SPEC_BINARY_T));
			end = dev->block_write(&__memory_block, 1);
			if(end == (0xFFFF & ORBMENT_OK))
				bytes += spec->num_of_points * 2;
			else
				return 0;

			if(bytes > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::BATCH_WRITE_WORD_BINARY * 2)
			{
				end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
				return 0;
			}
		}
		for(size_t i = rcmd->num_of_word_device_blocks; i < numBlocks; ++i)
		{
			end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
			return 0;
		}
		return 0;
	}
	else
	{
		if(req_size < sizeof(DEVICE_BLOCK_REQ_BINARY_T))
		{
			end = 0xFFFF & SLMP_INVALID_COMMAND;
			return 0;
		}
		uint16_t numBlocks = qcmd->num_of_word_device_blocks + qcmd->num_of_bit_deivce_blocks;
		if(numBlocks > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::Q_BLOCK_SIZE)
		{
			end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
			return 0;
		}
		for(size_t i = 0; i < qcmd->num_of_word_device_blocks; ++i)
		{
			if(req_size < sizeof(DEVICE_BLOCK_REQ_BINARY_T) + (i + 1) * sizeof(DEVICE_SPEC_BINARY_T) + bytes)
			{
				end = 0xFFFF & SLMP_INVALID_COMMAND;
				return 0;
			}
			DEVICE_SPEC_BINARY_T *spec =  (DEVICE_SPEC_BINARY_T*)(req_buffer + sizeof(DEVICE_BLOCK_REQ_BINARY_T) + i * sizeof(DEVICE_SPEC_BINARY_T) + bytes);
			std::shared_ptr<d_registers> dev = nullptr;
			switch(spec->code)
			{
			case DEVICE_BINARY_CODE_T::Dev_D:
				dev = __dev_d;
				break;
			case DEVICE_BINARY_CODE_T::Dev_W:
				dev = __dev_w;
				break;
			default:
				end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
				return 0;
			}
			head = spec->head[0] + (spec->head[1]<<8) + (spec->head[2]<<16);
			if(spec->num_of_points * 2 + sizeof(DEVICE_BLOCK_REQ_BINARY_T) + (i + 1) * sizeof(DEVICE_SPEC_BINARY_T) + bytes > req_size)
			{
				end = 0xFFFF & SLMP_INVALID_COMMAND;
				return 0;
			}
			__memory_block.offset = head;
			__memory_block.word_size = spec->num_of_points;
			__memory_block.data_ptr = (uint16_t*)((uint8_t*)spec + sizeof(DEVICE_SPEC_BINARY_T));
			end = dev->block_write(&__memory_block, 1);
			if(end == (0xFFFF & ORBMENT_OK))
				bytes += spec->num_of_points * 2;
			else
				return 0;

			if(bytes > (uint16_t)NUMBER_OF_DEVICE_POINTS_T::BATCH_WRITE_WORD_BINARY * 2)
			{
				end = 0xFFFF & SLMP_DEV_NUM_OUT_OF_RANGE;
				return 0;
			}
		}
		for(size_t i = qcmd->num_of_word_device_blocks; i < numBlocks; ++i)
		{
			end = 0xFFFF & SLMP_DEV_CODE_OUT_OF_RANGE;
			return 0;
		}
		return 0;
	}
}

}
