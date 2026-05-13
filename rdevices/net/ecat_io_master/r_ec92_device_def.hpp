/*
 * r_ec92_device_def.hpp
 *
 *  Created on: 2026年3月17日
 *      Author: r2h
 */

#ifndef RDEVICES_NET_ECAT_IO_MASTER_R_EC92_DEVICE_DEF_HPP_
#define RDEVICES_NET_ECAT_IO_MASTER_R_EC92_DEVICE_DEF_HPP_


#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"
#include "../../../common/r_models.hpp"

using namespace orb_common;

namespace orb_devices
{
#define R_EC92_DEV_BIT_SIZE							(32)

#define R_EC92_INPUT_DATA_SIZE_IN_WORD				(16384)
#define R_EC92_OUTPUT_DATA_SIZE_IN_WORD				(16384)

#define R_EC92_SALVES_CAPACITY						(128)
#define R_EC92_EVENTS_CAPACITY						(100)

#define R_EC92_SDO_DATA_SIZE_IN_WORD				(400)

#define R_EC92_CFG_NOT_COMPLETE						(0x0000)
#define R_EC92_CFG_COMPLETE							(0x0001)

#define R_EC92_SDO_NO_COMMAND	 					(0x0000)
#define R_EC92_SDO_UPLOAD_COMMAND 					(0x0001)
#define R_EC92_SDO_DOWNLOAD_COMMAND					(0x0002)

#define R_EC92_CONTROL_NO_COMMAND	 				(0x0000)
#define R_EC92_CONTROL_STOP_REQUEST 				(0x0001)
#define R_EC92_CONTROL_RESTART_REQUEST				(0x0002)

#define R_EC92_COM_STOPPED							(0x0000)
#define R_EC92_COM_COMMUNICATING					(0x0001)
#define R_EC92_COM_DISCONNECTION					(0x0002)

#define R_EC92_ESM_NONE								(0x0000)
#define R_EC92_ESM_INIT								(0x0001)
#define R_EC92_ESM_PREOP							(0x0002)
#define R_EC92_ESM_SAFEOP							(0x0004)
#define R_EC92_ESM_OP								(0x0008)

#pragma pack(2)
typedef union alignas(2) R_EC92_MASTER_ERROR
{
	uint16_t raw;
	struct
	{
		uint16_t configuration_exception : 1;
		uint16_t subdevice_mismatch : 1;
		uint16_t before_init : 1;
		uint16_t before_preop : 1;
		uint16_t before_safeop : 1;
		uint16_t before_op : 1;
		uint16_t tx_pdo_data_corruption : 1;
		uint16_t rx_pdo_data_corruption : 1;
		uint16_t cyclic_frame_missing : 1;
		uint16_t reserved09 : 1;
		uint16_t at_least_one_slave_not_in_expected_esm_state : 1;
		uint16_t reserved11 : 1;
		uint16_t reserved12 : 1;
		uint16_t reserved13 : 1;
		uint16_t reserved14 : 1;
		uint16_t reserved15 : 1;
	}details;
}R_EC92_MASTER_ERROR_T;

typedef union alignas(2) R_EC92_CABLE_ERROR
{
	uint16_t raw;
	struct
	{
		uint16_t cable_redundancy_not_activated : 1;
		uint16_t cable_redundancy_broken : 1;
		uint16_t reserved02 : 1;
		uint16_t reserved03 : 1;
		uint16_t reserved04 : 1;
		uint16_t reserved05 : 1;
		uint16_t reserved06 : 1;
		uint16_t reserved07 : 1;
		uint16_t reserved08 : 1;
		uint16_t reserved09 : 1;
		uint16_t reserved10 : 1;
		uint16_t reserved11 : 1;
		uint16_t reserved12 : 1;
		uint16_t reserved13 : 1;
		uint16_t reserved14 : 1;
		uint16_t reserved15 : 1;
	}details;
}R_EC92_CABLE_ERROR_T;

typedef union alignas(2) R_EC92_SLAVE_ERROR
{
	uint16_t raw;
	struct
	{
		uint16_t not_be_registered_in_eni : 1;
		uint16_t does_not_exist : 1;
		uint16_t before_init : 1;
		uint16_t before_preop : 1;
		uint16_t before_safeop : 1;
		uint16_t before_op : 1;
		uint16_t tx_pdo_data_incomplete : 1;
		uint16_t rx_pdo_data_incomplete : 1;
		uint16_t reserved08 : 1;
		uint16_t reserved09 : 1;
		uint16_t slave_not_in_expected_esm_state : 1;
		uint16_t reserved11 : 1;
		uint16_t reserved12 : 1;
		uint16_t reserved13 : 1;
		uint16_t reserved14 : 1;
		uint16_t reserved15 : 1;
	}details;
}R_EC92_SLAVE_ERROR_T;

typedef struct alignas(2) R_EC92_MASTER_DIAG_INFO
{
	uint16_t number_of_slaves_registered;
	uint16_t configuration_state;
	uint16_t communication_state;
	R_EC92_MASTER_ERROR_T master_error;
	R_EC92_CABLE_ERROR_T cable_error;
}R_EC92_MASTER_DIAG_INFO_T;

typedef struct alignas(2) R_EC92_EVENT
{
	uint32_t code;
	uint16_t year;
	uint16_t month;
	uint16_t day;
	uint16_t hour;
	uint16_t minute;
	uint16_t second;
	uint16_t millisecond0;
	uint16_t millisecond1;
}R_EC92_EVENT_T;

typedef union alignas(2) R_EC92_MASTER_ESM_REQUEST
{
	uint16_t raw;
	struct
	{
		uint16_t esm : 4;
		uint16_t reserved : 11;
		uint16_t set_slave_boot_esm_only : 1;
	}details;
}R_EC92_MASTER_ESM_REQUEST_T;

typedef R_EC92_MASTER_ESM_REQUEST R_EC92_MASTER_ESM_RESPONSE_T;

typedef union alignas(2) R_EC92_SLAVE_ESM_REQUEST
{
	uint16_t raw;
	struct
	{
		uint16_t esm : 4;
		uint16_t reserved0407 : 4;
		uint16_t always_initialize_slave : 1;
		uint16_t reserved0914 : 6;
		uint16_t set_slave_boot_esm_only : 1;
	}details;
}R_EC92_SLAVE_ESM_REQUEST_T;

typedef R_EC92_SLAVE_ESM_REQUEST_T R_EC92_SLAVE_ESM_RESPONSE_T;

typedef struct alignas(2) R_EC92_SDO_OBJECT
{
	uint16_t			slave_address;
	uint16_t			object_index;
	uint16_t			object_sub_index;
	uint32_t			data_size_in_byte;
	uint16_t			data[R_EC92_SDO_DATA_SIZE_IN_WORD];
}R_EC92_SDO_OBJECT_T;

typedef struct alignas(2) R_EC92_SLAVE_PDO_INFO
{
	uint16_t			slave_data_offset_in_word;
	uint16_t			slave_data_size_in_word;
}R_EC92_SLAVE_PDO_INFO_T;

#pragma pack()

typedef struct R_EC92_SLAVE_INDEX_INFO
{
	uint16_t slave_address;
	R_EC92_SLAVE_PDO_INFO_T rx_index;
	R_EC92_SLAVE_PDO_INFO_T tx_index;
}R_EC92_SLAVE_INDEX_INFO_T;
}


#endif /* RDEVICES_NET_ECAT_IO_MASTER_R_EC92_DEVICE_DEF_HPP_ */
