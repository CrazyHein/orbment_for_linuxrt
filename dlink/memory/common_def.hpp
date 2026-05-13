/*
 * common_def.hpp
 *
 *  Created on: 2026年2月5日
 *      Author: r2h
 */

#ifndef DLINK_MEMORY_COMMON_DEF_HPP_
#define DLINK_MEMORY_COMMON_DEF_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

using namespace orb_common;

namespace orb_dlink
{
#define SYS_NAME_LENGTH 					(128)
#define SYS_CONTROL_IN_SIZE					(256)
#define SYS_CONTROL_OUT_SIZE				(256)
#define TASK_CONTROL_IN_SIZE				(256)
#define TASK_CONTROL_OUT_SIZE				(256)
#define NOT_A_HANDSHAKE_VALUE				(0)
#define TASK_NAME_LENGTH 					(64)

typedef enum class MEMORY_SEGMENT : uint8_t
{
	SYS_INFO 				= 0,
	DEVICE_IO 				= 1,
	USER_IO 				= 2,
	TASK_INFO 				= 3,
	SYS_CONTROL 			= 4,
	TASK_CONTROL 			= 5,

	NUN_OF_SEGMENTS 		= 6
}MEMORY_SEGMENT_T;

typedef enum class TASK_TYPE : uint16_t
{
	R2H_SERVICE 			= 1,
	COMMON_SERVICE 			= 2,
	PERIODIC 				= 3,
	SCAN 					= 4
}TASK_TYPE_T;

typedef enum class TASK_SCHED_POLICY : uint32_t
{
	FIFO 					= 1,
	RR 						= 2,
	SPORADIC 				= 3,
	OTHER 					= 4
}TASK_SCHED_POLICY_T;

#pragma pack(1)

typedef struct SEGMENT_SYS_INFO
{
	//R2H_CHAR						memory_segment_name[R2H_RINFO_MEMORY_SEGMENT_NAME_LENGTH];
	struct
	{
		char 					name[SYS_NAME_LENGTH];
		uint8_t					main_version;
		uint8_t					sub_version;
		uint32_t				build_data;	//0x07222017
		uint32_t				user_io_size_in_byte;
	}remote_system_info;
	struct
	{
		uint32_t				status_code;
	}remote_system_status;

}SEGMENT_SYS_INFO_T;

typedef struct SEGMENT_DEVICE_IO_HEAD
{
	uint32_t					quantity_of_devices;
}SEGMENT_DEVICE_IO_HEAD_T;

typedef struct SEGMENT_DEVICE_IO_ATTR
{
	uint16_t					id;
	uint16_t					type;
	uint32_t					io_address;
	uint32_t					memory_address;
	uint32_t					process_in_size;
	uint32_t					control_out_size;
	uint32_t					process_out_size;
	uint32_t					control_in_size;
}SEGMENT_DEVICE_IO_ATTR_T;

typedef struct SEGMENT_DEVICE_IO_STATUS
{
	int32_t						error_code;
	int64_t						i_refresh_sec;
	int32_t						i_refresh_nsec;
	int64_t						o_refresh_sec;
	int32_t						o_refresh_nsec;
}SEGMENT_DEVICE_IO_STATUS_T;

typedef struct SEGMENT_USER_IO_HEAD
{
	uint32_t					user_memory_size_in_byte;
}USER_IO_HEAD_T;

typedef struct SEGMENT_TASK_INFO_HEAD
{
	uint32_t					quantity_of_tasks;
}SEGMENT_TASK_INFO_HEAD_T;

typedef struct SEGMENT_TASK_INFO_ITEM
{
	uint16_t					index;
	TASK_TYPE_T					type;
	int32_t						error_code;
	char						name[TASK_NAME_LENGTH];
	union
	{
		struct
		{
			int32_t				priority_n;
			int32_t				priority_l;
			uint32_t			max_repl;
			uint32_t			repl_period_sec;
			uint32_t			repl_period_nsec;
			uint32_t			init_budget_sec;
			uint32_t			init_budget_nsec;
		}task_r2h_service_param;
		struct
		{
			TASK_SCHED_POLICY_T	policy;
			int32_t				priority;
		}task_common_service_param;
		struct
		{
			TASK_SCHED_POLICY_T	policy;
			int32_t				priority;
			uint32_t			period_time_sec;
			uint32_t			period_time_nsec;
			uint32_t			monitoring_time_sec;
			uint32_t			monitoring_time_nsec;
			uint32_t			max_monitoring_time_sec;
			uint32_t			max_monitoring_time_nsec;
			uint32_t			min_monitoring_time_sec;
			uint32_t			min_monitoring_time_nsec;
		}task_periodic_param;
		struct
		{
			TASK_SCHED_POLICY_T	policy;
			int32_t				priority;
			uint32_t			constant_scan_time_sec;
			uint32_t			constant_scan_time_nsec;
			uint32_t			monitoring_scan_time_sec;
			uint32_t			monitoring_scan_time_nsec;
			uint32_t			max_monitoring_scan_time_sec;
			uint32_t			max_monitoring_scan_time_nsec;
			uint32_t			min_monitoring_scan_time_sec;
			uint32_t			min_monitoring_scan_time_nsec;
		}task_scan_param;
	};
}SEGMENT_TASK_INFO_ITEM_T;

typedef struct SEGMENT_SYS_CONTROL_IN
{
	uint8_t 					host_handshake_byte;
	uint32_t					command;
	uint8_t						param[SYS_CONTROL_IN_SIZE];
}SEGMENT_SYS_CONTROL_IN_T;

typedef struct SEGMENT_SYS_CONTROL_OUT
{
	uint8_t 					device_handshake_byte;
	int32_t						result;
	uint8_t						data[SYS_CONTROL_OUT_SIZE];
}SEGMENT_SYS_CONTROL_OUT_T;


typedef struct SEGMENT_TASK_CONTROL_IN
{
	uint8_t 					host_handshake_byte;
	uint32_t					command;
	uint8_t						param[TASK_CONTROL_IN_SIZE];
}SEGMENT_TASK_CONTROL_IN_T;

typedef struct SEGMENT_TASK_CONTROL_OUT
{
	uint8_t 					device_handshake_byte;
	int32_t						result;
	uint8_t						data[TASK_CONTROL_OUT_SIZE];
}SEGMENT_TASK_CONTROL_OUT_T;


#pragma pack()

}

#endif /* DLINK_MEMORY_COMMON_DEF_HPP_ */
