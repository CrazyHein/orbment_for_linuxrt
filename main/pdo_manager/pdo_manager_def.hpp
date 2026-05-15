/*
 * pdo_manager_def.hpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */

#ifndef MAIN_PDO_MANAGER_PDO_MANAGER_DEF_HPP_
#define MAIN_PDO_MANAGER_PDO_MANAGER_DEF_HPP_

#include <map>
#include <unordered_map>
#include <string>
#include <vector>
#include <sstream>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "../device_helper/device_helper_def.hpp"

using namespace orb_common;

namespace orb_main
{
#define NOT_A_VALID_OBJECT_INDEX	(0xFFFFFFFF)

typedef struct PDO_INDEX
{
	DEVICE_SIDE_DATA_TYPE_T			variable_data_type;
	uint32_t						offset_in_bit;
}PDO_INDEX_T;

typedef struct PDO_MAPPING
{
	pthread_mutex_t*										lock;
	uint32_t												offset_in_word;
	uint32_t												size_in_word;
	uint32_t												actual_size_in_word;
	uint32_t												refresh_size_in_word;
	size_t													align;
	std::unordered_map<uint32_t, PDO_INDEX_T> 				ids;
	std::unordered_map<std::string, std::vector<uint32_t>> 	names;
	uint16_t												*objects;
	uint16_t												*work_space;
	PDO_MAPPING()
	{
		lock = nullptr;
		offset_in_word = 0;
		size_in_word = 0;
		actual_size_in_word = 0;
		refresh_size_in_word = 0;
		align = 2;
		objects = nullptr;
		work_space = nullptr;
	}
}PDO_MAPPING_T;

typedef enum class PDO_AREA : uint16_t
{
	TX_DIAGNOSTIC			= 0x0000,
	TX_BIT					= 0x0001,
	TX_BLOCK				= 0x0002,
	RX_CONTROL				= 0x0003,
	RX_BIT					= 0x0004,
	RX_BLOCK				= 0x0005
}PDO_AREA_T;

typedef struct PDO_AREA_MASK
{
	union
	{
		struct
		{
			uint32_t			tx_diagnostic 	: 1;
			uint32_t			tx_bit 			: 1;
			uint32_t			tx_block 		: 1;
			uint32_t			dummy 			: 1;
			uint32_t			rx_control 		: 1;
			uint32_t			rx_bit 			: 1;
			uint32_t			rx_block 		: 1;
		};
		uint32_t				raw_mask;
	};
	PDO_AREA_MASK()
	{
		raw_mask = 0;
	}
	inline void set_tx_all(){
		raw_mask |= 0x07;
	}
	inline void set_rx_all(){
		raw_mask |= 0x70;
	}
	inline void set_tx_user(){
		raw_mask |= 0x06;
	}
	inline void set_rx_user(){
		raw_mask |= 0x60;
	}
	inline void set_rx_ctrl(){
		raw_mask |= 0x10;
	}
	inline void set_tx_diag(){
		raw_mask |= 0x01;
	}
	inline void clr_all(){
		raw_mask = 0;
	}


}PDO_AREA_MASK_T;

//#define SET_ALL_TX_PDO_AREA_MASK(mask) (mask.raw_mask |= 0x07)
//#define SET_ALL_RX_PDO_AREA_MASK(mask) (mask.raw_mask |= 0x70)
//#define SET_USER_TX_PDO_AREA_MASK(mask) (mask.raw_mask |= 0x06)
//#define SET_USER_RX_PDO_AREA_MASK(mask) (mask.raw_mask |= 0x60)
//#define RESET_ALL_PDO_AREA_MASK(mask) (mask.raw_mask = 0)
//#define ALL_TX_PDO_AREA_MASK(mask) (mask.raw_mask = 0x07)
//#define ALL_RX_PDO_AREA_MASK(mask) (mask.raw_mask = 0x70)
//#define USER_TX_PDO_AREA_MASK(mask) (mask.raw_mask = 0x06)
//#define USER_RX_PDO_AREA_MASK(mask) (mask.raw_mask = 0x60)
//#define SYS_RX_PDO_AREA_MASK(mask) (mask.raw_mask = 0x10)

typedef enum class RESERVED_PDO_KEY : uint32_t
{
	CTRL_HOST_HEARTBEAT_COUNTER				= 0x00000004,
	CTRL_RX_HANDSHAKE_WORD_FOR_HOST			= 0x00000005,
	CTRL_TX_HANDSHAKE_WORD_FOR_HOST			= 0x00000006,

	DIAG_VARIABLE_CATALOGUE_MD5_HASH		= 0x80000001,
	DIAG_IO_LIST_MD5_HASH					= 0x80000002,
	DIAG_TASK_USER_PARAMETERS_MD5_HASH		= 0x80000003,
	DIAG_CONTROLLER_HEARTBEAT_COUNTER		= 0x80000004,
	DIAG_RX_HANDSHAKE_WORD_FOR_CONTROLLER	= 0x80000005,
	DIAG_TX_HANDSHAKE_WORD_FOR_CONTROLLER	= 0x80000006,
	DIAG_HOST_WATCHDOG_TRIGGER				= 0x80000007,

	CTRL_RECIPE_ENGINE_CONTROL_REQUEST		= 0x00000010,
	CTRL_RECIPE_ENGINE_INITIAL_STEP			= 0x00000011,

	DIAG_RECIPE_ENGINE_CONTROL_RESPONSE		= 0x80000010,
	DIAG_RECIPE_ENGINE_CONTROL_RESULT		= 0x80000011,
	DIAG_RECIPE_ENGINE_MILLISECOND_TICK		= 0x80000012,
	DIAG_RECIPE_ENGINE_CURRENT_STEP_ID		= 0x80000013,
	DIAG_RECIPE_ENGINE_CURRENT_STEP_ALIAS	= 0x80000014,
	DIAG_RECIPE_ENGINE_STATE				= 0x80000015,
	DIAG_RECIPE_ENGINE_USER_RETURN_CODE		= 0x80000016,
	DIAG_RECIPE_ENGINE_STEP_BEGIN_POINT		= 0x80000017,
	DIAG_RECIPE_ENGINE_STEP_DURATION_TIME	= 0x80000018,

	DIAG_RECIPE_ENGINE_EX_MILLISECOND_TICK	= 0x80000019,
	DIAG_RECIPE_ENGINE_EX_STEP_ID			= 0x8000001A,
	DIAG_RECIPE_ENGINE_EX_STEP_ALIAS		= 0x8000001B,
	DIAG_RECIPE_ENGINE_EX_STEP_BEGIN_POINT	= 0x8000001C,
	DIAG_RECIPE_ENGINE_EX_STEP_DURATION_TIME= 0x8000001D,

	DIAG_ORBMENT_VERSION_INFO				= 0x80000020,
	DIAG_ORBMENT_REVISION_INFO				= 0x80000021,
	DIAG_ORBMENT_BUILD_INFO					= 0x80000022,

	CTRL_ACTIVATE_DAQ_SERVICE				= 0x00000020,
	DIAG_DAQ_SERVICE_STATUS					= 0x80000020,

	DIAG_ACTIVATED_INTLK					= 0x80000050,

	CTRL_DELIMITER							= 0x00000090,
	DIAG_DELIMITER							= 0x80000090,

	DIAG_CONTROLLER_SMP_SCAN_PERIOD			= 0x800000A0,
	DIAG_CONTROLLER_MAX_SCAN_PERIOD			= 0x800000A1,
	DIAG_CONTROLLER_MIN_SCAN_PERIOD			= 0x800000A2,
	DIAG_CONTROLLER_SMP_SCAN_DUTY			= 0x800000A3,
	DIAG_CONTROLLER_MAX_SCAN_DUTY			= 0x800000A4,
	DIAG_CONTROLLER_MIN_SCAN_DUTY			= 0x800000A5,

	DIAG_ORBMENT_FEATURES					= 0x80001000,

	NOT_A_MANAGER_RESERVED_PDO_KEY			= 0xFFFFFFFF,
}RESERVED_PDO_KEY_T;

typedef struct RESERVED_PDO_INFO
{
	RESERVED_PDO_KEY_T 						key;
	DEVICE_SIDE_DATA_TYPE_T					type;
	PDO_AREA_T								area;
	uint32_t								size;
}RESERVED_PDO_INFO_T;

typedef struct CTRL_RECIPE_ENGINE_CONTROL_CMD
{
	union
	{
		struct
		{
			uint32_t			activate_recipe_engine 		: 1;
			uint32_t			shutdown_recipe_engine 		: 1;
			uint32_t			reset_recipe_engine 		: 1;
			uint32_t			goto_step_pos		 		: 1;
			uint32_t 			suspend_recipe_engine 		: 1;
			uint32_t 			resume_recipe_engine 		: 1;
			uint32_t			activate_recipe_engine_without_initialization : 1;
			uint32_t			reset_recipe_engine_without_initialization : 1;

		};
		uint32_t				raw_cmd_dword;
	};
	CTRL_RECIPE_ENGINE_CONTROL_CMD()
	{
		raw_cmd_dword = 0;
	}
}CTRL_RECIPE_ENGINE_CONTROL_CMD_T;


#define RECIPE_ENGINE_IS_ACTIVE(state)\
	((state != 0)&&(((R2H_ILINK::ENGINE_STATE_T*)state)->active == 1))

typedef struct PDO_MANAGER_FEATURES
{
	union
	{
		struct
		{
			uint32_t			pdo_manager_activated 		: 1;
			uint32_t			version_info_valid			: 1;
			uint32_t			host_heartbeat_counter		: 1;
			uint32_t			controller_heatbeat_counter : 1;
			uint32_t			variable_catalogue_hash		: 1;
			uint32_t			io_list_hash				: 1;
			uint32_t			task_user_parameters_hash	: 1;
			uint32_t			sync_rx_pdo_import			: 1;
			uint32_t			sync_tx_pdo_export			: 1;
			uint32_t			recipe_engine_ready			: 1;
			uint32_t			daq_service_ready			: 1;
			uint32_t			activated_interlock			: 1;
			uint32_t			diag_delimiter				: 1;
			uint32_t			ctrl_delimiter				: 1;
			uint32_t			sys_performance_valid		: 1;
		};
		uint32_t				raw_features_dword;
	};
	PDO_MANAGER_FEATURES()
	{
		raw_features_dword = 0;
	}
	std::string to_string()
	{
		std::stringstream temp;
		temp << "pdo_manager_activated(" << pdo_manager_activated << ") ";
		temp << "version_info_valid(" << version_info_valid << ") ";
		temp << "host_heartbeat_counter(" << host_heartbeat_counter << ") ";
		temp << "controller_heatbeat_counter(" << controller_heatbeat_counter << ") ";
		temp << "variable_catalogue_hash(" << variable_catalogue_hash << ") ";
		temp << "io_list_hash(" << io_list_hash << ") ";
		temp << "task_user_parameters_hash(" << task_user_parameters_hash << ") ";
		temp << "sync_rx_pdo_import(" << sync_rx_pdo_import << ") ";
		temp << "sync_tx_pdo_export(" << sync_tx_pdo_export << ") ";
		temp << "recipe_engine_ready(" << recipe_engine_ready << ") ";
		temp << "daq_service_ready(" << daq_service_ready << ") ";
		temp << "activated_interlock(" << activated_interlock << ") ";
		temp << "diag_delimiter(" << diag_delimiter << ") ";
		temp << "ctrl_delimiter(" << ctrl_delimiter << ") ";
		temp << "sys_performance_valid(" << sys_performance_valid << ") ";
		return temp.str();
	}
}PDO_MANAGER_FEATURES_T;

//typedef enum class PDO_MANAGER_INTERLOCK_IGNORE : uint32_t
//{
//	HARDWARE = 0x00000001,
//	EXCLUSIVE = 0x00000002,
//
//}PDO_MANAGER_INTERLOCK_IGNORE_T;
//
//typedef enum class PDO_MANAGER_INTERLOCK_ATTRIBUTE : uint32_t
//{
//	HARDWARE = 0x00000001,
//	EXCLUSIVE = 0x00000002,
//}PDO_MANAGER_INTERLOCK_ATTRIBUTE_T;

typedef enum class PDO_INTLK_ATTRIBUTE: uint32_t
{
	UNDEFINED			= 0x00000000,
	HARDWARE 			= 0x00000001,
	EXCLUSIVE 			= 0x00000002,
}PDO_INTLK_ATTRIBUTE_T;

typedef std::vector<std::tuple<PDO_AREA_T, std::string>> watchdog_output_registry;
typedef std::vector<std::tuple<PDO_INDEX_T, uint32_t, uint8_t*>> watchdog_output_addresses;


}
#endif /* MAIN_PDO_MANAGER_PDO_MANAGER_DEF_HPP_ */
