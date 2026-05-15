/*
 * pdo_manager.hpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */

#ifndef MAIN_PDO_MANAGER_PDO_MANAGER_HPP_
#define MAIN_PDO_MANAGER_PDO_MANAGER_HPP_

#include <map>
#include <tuple>
#include <memory>
#include <vector>
#include <tuple>
#include <iomanip>

#include <pugixml/pugixml.hpp>
#include <encryption/md5/md5.h>
#include <socket/socket.hpp>

#include "../../rdevices/base/r_base_device.hpp"
#include "../../peripheral/ip_device/base/ip_base_device.hpp"

#include "../device_helper/device_helper_def.hpp"
#include "../../rdevices/base/r_base_device.hpp"

#include "../user_parameters_def.hpp"
#include "../pdo_intlk/pdo_intlk.hpp"
#include "../data_acquisition/data_queue.hpp"
#include "../data_acquisition/daq_server.hpp"
#include "../../dlink/memory/task_info.hpp"
#include "../device_helper/device_helper.hpp"

#include "../../ilink/engine/engine.hpp"

#include "../../slmp/memory/d_registers.hpp"

#include "../logger/abstract_logger.hpp"

#include "pdo_manager_def.hpp"

using namespace pugi;
using namespace orb_parameters;

namespace orb_main
{
class pdo_manager
{
public:
	//pdo_manager();
	pdo_manager(const char* variable_catalogue, const char* io_list, ORBMENT_FUNCTION_MASK_T funcs, uint32_t daq_reserved_size_in_word,
			uint16_t daq_service_port, int32_t daq_listen_priority, int32_t daq_worker_priority, int32_t daq_recv_timeout, int32_t daq_send_timeout,
			const std::shared_ptr<orb_dlink::task_info> &task_info_segment,
			const std::shared_ptr<orb_slmp::d_registers> &dev_d, const std::shared_ptr<abstract_logger> &logger_ptr);
	virtual ~pdo_manager();

	int32_t num_of_pdos(PDO_AREA_T area) const noexcept;

	void file_md5_hash(MD5_HASH *variable_catalogue, MD5_HASH *io_list) const noexcept;
	PDO_MANAGER_FEATURES_T features() const noexcept;
	void bind_to_device_io_helper(const std::vector<std::shared_ptr<orb_devices::r_base_device>> &local_devices,
				const std::vector<std::shared_ptr<orb_peripheral::ip_base_device>> &remote_devices,
				std::vector<std::shared_ptr<device_io_helper>> &helpers);

	void import_rx_pdo(uint32_t us, uint32_t ms, uint32_t period_smp, uint32_t period_max, uint32_t period_min, uint32_t duty_smp, uint32_t duty_max, uint32_t duty_min,
			const std::shared_ptr<orb_ilink::engine> &engine) noexcept;
	void export_rx_pdo(uint32_t us) noexcept;
	void export_tx_pdo(uint32_t us, uint32_t ms, uint32_t period_smp, uint32_t period_max, uint32_t period_min, uint32_t duty_smp, uint32_t duty_max, uint32_t duty_min,
			const std::shared_ptr<orb_ilink::engine> &engine) noexcept;

	void push_tx_pdo(uint32_t us) noexcept;
	void push_rx_pdo(uint32_t us) noexcept;

	int32_t apply_intlks() noexcept;

	void write_reserved_pdo(RESERVED_PDO_KEY_T key, const void* data, uint32_t size);
	uint32_t read_reserved_pdo(RESERVED_PDO_KEY_T key, void* data, uint32_t size);
	void write_pdo(PDO_AREA_T area, uint32_t offset, uint32_t size, uint8_t* data);
	void read_pdo(PDO_AREA_T area, uint32_t offset, uint32_t size, uint8_t* data);

	void search_pdo(PDO_AREA_T area, uint32_t object_idx, PDO_INDEX_T &pdo_idx);
	uint32_t search_pdo(PDO_AREA_T area, const char* name, uint32_t *object_ids, uint32_t size) noexcept;

	uint8_t* unsafe_memory_ptr(PDO_AREA_T area, uint32_t object_idx, PDO_INDEX_T &pdo_idx);
	uint8_t* unsafe_memory_ptr(PDO_AREA_T area, const char* name, PDO_INDEX_T &pdo_idx);

	uint8_t* c_user_area_unsafe_memory_ptr(uint32_t object_idx, PDO_AREA_T &area, PDO_INDEX_T &pdo_idx) noexcept;
	const std::vector<bool>& unsafe_intlk_states() const noexcept;

	static uint8_t* static_c_user_area_unsafe_memory_ptr(void* handle, uint32_t object_idx, PDO_AREA_T &area, PDO_INDEX_T &pdo_idx) noexcept;
	static const std::vector<bool>& static_c_unsafe_intlk_states(void* handle) noexcept;

	uint32_t area_actual_size_in_word(PDO_AREA_T area) const noexcept;
	uint32_t area_refresh_size_in_word(PDO_AREA_T area) const noexcept;

	void register_watchdog_outputs(const watchdog_output_registry&);
	void set_watchdog_reload_value(uint32_t ms);
	uint32_t get_watchdog_reload_value() const noexcept;
//	static void* __ALIGNED_MALLOC(size_t required_bytes, size_t alignment) noexcept;
//	static void __ALIGNED_FREE(void *p) noexcept;

private:
	void __init_reserved_pdo_dict();
	void __init_pdo_type_info_dict();
	void __clean() noexcept;
	void __free_pdo_alloc() noexcept;
	void __data_type_info(const char* name, uint32_t &size_in_bit, DEVICE_SIDE_DATA_TYPE_T &data_type) noexcept;
	RESERVED_PDO_KEY_T __reserved_pdo_key(const char* name, PDO_AREA_T area, uint32_t size, DEVICE_SIDE_DATA_TYPE_T type) noexcept;
	void __pdo_info(PDO_AREA_T area, const xml_node &node, std::string &name, uint32_t &idx, uint32_t &size_in_bit, DEVICE_SIDE_DATA_TYPE_T &data_type, RESERVED_PDO_KEY_T &key);
	void __init_bit_area(const xml_node &node, PDO_AREA_T area);
	void __init_blk_area(const xml_node &node, PDO_AREA_T area);
	void __init_intlk_logics(const xml_node &node);
	void __init_interlock_target(const xml_node &node, std::shared_ptr<pdo_intlk_target> &target);
	std::shared_ptr<pdo_intlk_element> __init_interlock_statement(const xml_node &node, const std::shared_ptr<pdo_intlk_expr> &root);
	void __import_rx_pdo(PDO_AREA_MASK_T mask, uint32_t us) noexcept;
	void __export_rx_pdo(PDO_AREA_MASK_T mask, uint32_t us) noexcept;
	void __export_tx_pdo(PDO_AREA_MASK_T mask, uint32_t us, uint32_t period_smp, uint32_t period_max,uint32_t period_min, uint32_t duty_smp, uint32_t duty_max, uint32_t duty_min) noexcept;
	void __activate_features(ORBMENT_FUNCTION_MASK_T funcs) noexcept;
	void __init_file_hash(const char* variable_catalogue, const char* io_list);

	void __binding_area_to_device_io_helper(const xml_node &pdo_node, PDO_AREA_T area,
				const std::vector<std::shared_ptr<orb_devices::r_base_device>> &local_devices,
				const std::vector<std::shared_ptr<orb_peripheral::ip_base_device>> &remote_devices,
				std::vector<std::shared_ptr<device_io_helper>> &helpers);
private:
	xml_document __variable_catalogue_doc;
	xml_document __io_list_doc;

	xpath_variable_set __object_index_set;
	xpath_variable_set __variable_name_set;
	xpath_variable_set __module_reference_set;

	xpath_query *__variable_name_query{nullptr};
	xpath_query *__variable_data_type_query{nullptr};
	xpath_query *__object_binding_module_query{nullptr};
	xpath_query *__object_converter_up_scale_query{nullptr};
	xpath_query *__object_converter_down_scale_query{nullptr};
	xpath_query *__ext_module_id_query{nullptr};
	xpath_query *__ext_module_sw_query{nullptr};
	xpath_query *__ext_module_address_query{nullptr};
	xpath_query *__eth_module_id_query{nullptr};
	xpath_query *__eth_module_sw_query{nullptr};
	xpath_query *__eth_module_ip_query{nullptr};
	xpath_query *__eth_module_port_query{nullptr};

	PDO_MAPPING_T __pdo_areas[6]{};
	PDO_MAPPING_T* __tx_diagnostic_area{nullptr};
	PDO_MAPPING_T* __tx_bit_area{nullptr};
	PDO_MAPPING_T* __tx_block_area{nullptr};
	PDO_MAPPING_T* __rx_control_area{nullptr};
	PDO_MAPPING_T* __rx_bit_area{nullptr};
	PDO_MAPPING_T* __rx_block_area{nullptr};

	std::map<std::string, std::tuple<uint32_t, DEVICE_SIDE_DATA_TYPE_T>> __pdo_type_info_metas;

	std::map<RESERVED_PDO_KEY_T, PDO_INDEX_T> 	__reserved_pdo_ids;
	std::map<std::string, RESERVED_PDO_INFO_T> __reserved_pdo_metas;
	std::map<RESERVED_PDO_KEY_T, RESERVED_PDO_INFO_T> __reserved_pdo_metak;

	std::vector<std::shared_ptr<pdo_intlk_logic>> __intlk_logics;
	std::vector<bool> __intlk_logic_states;
	static const int32_t __max_nesting_level_of_logic = 5;

	std::map<uint32_t, std::tuple<int32_t, std::shared_ptr<orb_devices::r_base_device>>> __local_devices_lookup;
	std::map<uint64_t, std::tuple<int32_t, std::shared_ptr<orb_peripheral::ip_base_device>>> __remote_devices_lookup;

//	pthread_mutex_t* __pdo_locks[6];
//	pthread_mutex_t __tx_diag_pdo_lock{};
	pthread_mutex_t __tx_pdo_lock{};
//	pthread_mutex_t __tx_block_pdo_lock{};
//	pthread_mutex_t __rx_ctl_pdo_lock{};
	pthread_mutex_t __rx_pdo_lock{};
//	pthread_mutex_t __rx_block_pdo_lock{};
//	pthread_mutex_t __pdo_index_lock{};

	MD5_HASH __io_list_file_md5_hash{};
	MD5_HASH __variable_catalogue_file_md5_hash{};
	Md5Context __file_md5_context{};

	uint32_t* __controller_heartbeat_counter_unsafe_ptr{nullptr};
	uint32_t* __host_heartbeat_counter_unsafe_ptr{nullptr};
	uint16_t* __host_watchdog_trigger_unsafe_ptr{nullptr};

	uint32_t* __controller_smp_io_scan_period_unsafe_ptr{nullptr};
	uint32_t* __controller_max_io_scan_period_unsafe_ptr{nullptr};
	uint32_t* __controller_min_io_scan_period_unsafe_ptr{nullptr};
	uint32_t* __controller_smp_io_scan_duty_unsafe_ptr{nullptr};
	uint32_t* __controller_max_io_scan_duty_unsafe_ptr{nullptr};
	uint32_t* __controller_min_io_scan_duty_unsafe_ptr{nullptr};


	uint32_t __rx_host_handshake_offset{};
	uint32_t __rx_controller_handshake_offset{};
	uint16_t* __rx_host_handshake_unsafe_ptr{nullptr};
	uint16_t* __rx_controller_handshake_unsafe_ptr{nullptr};
	uint32_t __tx_host_handshake_offset{};
	uint32_t __tx_controller_handshake_offset{};
	uint16_t* __tx_host_handshake_unsafe_ptr{nullptr};
	uint16_t* __tx_controller_handshake_unsafe_ptr{nullptr};

	bool __tx_pdo_export_sync{false};
	bool __rx_pdo_import_sync{false};

	uint32_t* __rx_recipe_engine_control_request_unsafe_ptr{nullptr};
	uint32_t* __rx_recipe_engine_initial_step_unsafe_ptr{nullptr};
	uint32_t* __tx_recipe_engine_control_response_unsafe_ptr{nullptr};
	int32_t* __tx_recipe_engine_control_result_unsafe_ptr{nullptr};
	uint32_t* __tx_recipe_engine_millisecond_tick_unsafe_ptr{nullptr};
	uint32_t* __tx_recipe_engine_current_step_id_unsafe_ptr{nullptr};
	uint32_t* __tx_recipe_engine_current_step_alias_unsafe_ptr{nullptr};
	uint32_t* __tx_recipe_engine_state_unsafe_ptr{nullptr};
	int32_t* __tx_recipe_engine_user_return_unsafe_ptr{nullptr};
	uint32_t* __tx_recipe_engine_step_begin_point_unsafe_ptr{nullptr};
	uint32_t* __tx_recipe_engine_step_duration_time_unsafe_ptr{nullptr};

	uint32_t* __tx_recipe_engine_ex_millisecond_tick_unsafe_ptr{nullptr};
	uint32_t* __tx_recipe_engine_ex_step_id_unsafe_ptr{nullptr};
	uint32_t* __tx_recipe_engine_ex_step_alias_unsafe_ptr{nullptr};
	uint32_t* __tx_recipe_engine_ex_step_begin_point_unsafe_ptr{nullptr};
	uint32_t* __tx_recipe_engine_ex_step_duration_time_unsafe_ptr{nullptr};

	bool __recipe_engine_ready{false};
	bool __recipe_engine_activated{false};

	int32_t* __tx_activated_interlock_unsafe_ptr{nullptr};

	PDO_MANAGER_FEATURES_T __features{};

	std::shared_ptr<daq_data_queue> __daq_data_queue{nullptr};
	std::unique_ptr<daq_server> __daq_server{nullptr};
	uint16_t *__rx_activate_daq_service_unsafe_ptr{nullptr};
	uint16_t *__tx_daq_service_status_unsafe_ptr{nullptr};

	PDO_INTLK_ATTRIBUTE_T __intlk_ignore_mask{PDO_INTLK_ATTRIBUTE_T::UNDEFINED};
	bool __intlk_is_ignored(uint32_t attr) const noexcept;

	uint32_t __engine_activation_point{};

	const std::shared_ptr<orb_slmp::d_registers> __dev_d{nullptr};

	std::shared_ptr<abstract_logger> __logger;

	uint32_t __watchdog_reload_value{3000};
	uint32_t __watchdog_counter_value{3000};
	uint32_t __host_heartbeat_value_stub{};
	uint32_t __host_heartbeat_update_stub{};
	watchdog_output_addresses __watchdog_outputs{};
};

inline PDO_MANAGER_FEATURES_T pdo_manager::features() const noexcept
{
	return __features;
}

inline bool pdo_manager::__intlk_is_ignored(uint32_t attr) const noexcept
{
	return ((uint32_t)__intlk_ignore_mask & attr) != 0;
}

inline const std::vector<bool>& pdo_manager::unsafe_intlk_states() const noexcept
{
	return __intlk_logic_states;
}

inline uint32_t pdo_manager::get_watchdog_reload_value() const noexcept
{
	return __watchdog_reload_value;
}

}




#endif /* MAIN_PDO_MANAGER_PDO_MANAGER_HPP_ */
