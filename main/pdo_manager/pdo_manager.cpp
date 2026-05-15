/*
 * pdo_manager.cpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */
#include <cstring>
#include <mxrl.h>
#include "pdo_manager.hpp"
#include "../orbment_constant_def.hpp"

namespace orb_main
{
pdo_manager::pdo_manager(const char* variable_catalogue, const char* io_list, ORBMENT_FUNCTION_MASK_T funcs, uint32_t daq_reserved_size_in_word,
			uint16_t daq_service_port, int32_t daq_listen_priority, int32_t daq_worker_priority, int32_t daq_recv_timeout, int32_t daq_send_timeout,
			const std::shared_ptr<orb_dlink::task_info> &task_info_segment,
			const std::shared_ptr<orb_slmp::d_registers> &dev_d, const std::shared_ptr<abstract_logger> &logger_ptr): __dev_d{dev_d}, __logger(logger_ptr)
{
	__tx_diagnostic_area = &__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC];
	__tx_bit_area = &__pdo_areas[(uint16_t)PDO_AREA_T::TX_BIT];
	__tx_block_area = &__pdo_areas[(uint16_t)PDO_AREA_T::TX_BLOCK];
	__rx_control_area = &__pdo_areas[(uint16_t)PDO_AREA_T::RX_CONTROL];
	__rx_bit_area = &__pdo_areas[(uint16_t)PDO_AREA_T::RX_BIT];
	__rx_block_area = &__pdo_areas[(uint16_t)PDO_AREA_T::RX_BLOCK];

	pthread_mutexattr_t  attr;
	pthread_mutexattr_init(&attr);
	pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
	pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
	try
	{
		__init_reserved_pdo_dict();
		__init_pdo_type_info_dict();

		auto ret = pthread_mutex_init(&__tx_pdo_lock, &attr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for tx_pdo.");
		ret = pthread_mutex_init(&__rx_pdo_lock, &attr);
		if(ret != 0)
			throw posix_api_ex(ret, "Fail to initialize lock for rx_pdo.");
//		ret = pthread_mutex_init(&__pdo_index_lock, &attr);
//		if(ret != 0)
//			throw posix_api_ex(ret, "Fail to initialize lock for pdo_idx.");


		__tx_diagnostic_area->lock = &__tx_pdo_lock;
		__tx_bit_area->lock = &__tx_pdo_lock;
		__tx_block_area->lock = &__tx_pdo_lock;
		__rx_control_area->lock = &__rx_pdo_lock;
		__rx_bit_area->lock = &__rx_pdo_lock;
		__rx_block_area->lock = &__rx_pdo_lock;

		__object_index_set.add("ObjectIndex", xpath_type_string);
		__variable_name_set.add("VariableName", xpath_type_string);
		__module_reference_set.add("ModuleReferenceName", xpath_type_string);

		__variable_name_query = new xpath_query("/AMECIOList/Objects/Object[Index = $ObjectIndex]/Name", &__object_index_set);
		__variable_data_type_query = new xpath_query("/AMECVariables/Variable[Name = $VariableName]/DataType", &__variable_name_set);

		__object_binding_module_query = new xpath_query("/AMECIOList/Objects/Object[Index = $ObjectIndex]/Binding/Module", &__object_index_set);
		__object_converter_up_scale_query = new xpath_query("/AMECIOList/Objects/Object[Index = $ObjectIndex]/Converter/UpScale", &__object_index_set);
		__object_converter_down_scale_query = new xpath_query("/AMECIOList/Objects/Object[Index = $ObjectIndex]/Converter/DownScale", &__object_index_set);

		__ext_module_id_query = new xpath_query("/AMECIOList/ControllerInfo/ExtensionModules/ExtensionModule[Name = $ModuleReferenceName]/ID", &__module_reference_set);
		__ext_module_sw_query = new xpath_query("/AMECIOList/ControllerInfo/ExtensionModules/ExtensionModule[Name = $ModuleReferenceName]/Switch", &__module_reference_set);
		__ext_module_address_query = new xpath_query("/AMECIOList/ControllerInfo/ExtensionModules/ExtensionModule[Name = $ModuleReferenceName]/Address", &__module_reference_set);
		__eth_module_id_query = new xpath_query("/AMECIOList/ControllerInfo/EthernetModules/EthernetModule[Name = $ModuleReferenceName]/ID", &__module_reference_set);
		__eth_module_sw_query = new xpath_query("/AMECIOList/ControllerInfo/EthernetModules/EthernetModule[Name = $ModuleReferenceName]/Switch", &__module_reference_set);
		__eth_module_ip_query = new xpath_query("/AMECIOList/ControllerInfo/EthernetModules/EthernetModule[Name = $ModuleReferenceName]/IP", &__module_reference_set);
		__eth_module_port_query = new xpath_query("/AMECIOList/ControllerInfo/EthernetModules/EthernetModule[Name = $ModuleReferenceName]/Port", &__module_reference_set);

		xml_parse_result result = __variable_catalogue_doc.load_file(variable_catalogue);
		if (result.status != status_ok)
			throw pugixml_ex(result.description());
		result = __io_list_doc.load_file(io_list);
		if (result.status != status_ok)
			throw pugixml_ex(result.description());

		xml_node pdoNode = __io_list_doc.select_node("/AMECIOList/TxPDO/BitArea").node();
		__init_bit_area(pdoNode, PDO_AREA_T::TX_BIT);

		pdoNode = __io_list_doc.select_node("/AMECIOList/TxPDO/BlockArea").node();
		__init_blk_area(pdoNode, PDO_AREA_T::TX_BLOCK);

		pdoNode = __io_list_doc.select_node("/AMECIOList/TxPDO/DiagArea").node();
		__init_blk_area(pdoNode, PDO_AREA_T::TX_DIAGNOSTIC);

		pdoNode = __io_list_doc.select_node("/AMECIOList/RxPDO/BitArea").node();
		__init_bit_area(pdoNode, PDO_AREA_T::RX_BIT);

		pdoNode = __io_list_doc.select_node("/AMECIOList/RxPDO/BlockArea").node();
		__init_blk_area(pdoNode, PDO_AREA_T::RX_BLOCK);

		pdoNode = __io_list_doc.select_node("/AMECIOList/RxPDO/ControlArea").node();
		__init_blk_area(pdoNode, PDO_AREA_T::RX_CONTROL);

		pdoNode = __io_list_doc.select_node("/AMECIOList/Interlocks").node();
		__init_intlk_logics(pdoNode);

		__init_file_hash(variable_catalogue, io_list);

		__activate_features(funcs);

		if(__features.daq_service_ready == 1)
		{
			orb_dlink::SEGMENT_TASK_INFO_ITEM_T item{};
			item.index = task_info_segment->quantity_of_tasks();
			item.type = orb_dlink::TASK_TYPE_T::COMMON_SERVICE;
			strcpy(item.name, RLINK_SERVICE_NAME);
			item.task_common_service_param.priority = daq_listen_priority;
			item.task_common_service_param.policy = orb_dlink::TASK_SCHED_POLICY_T::FIFO;
			task_info_segment->add_task_info(item);

			uint32_t frames = daq_reserved_size_in_word / (__tx_diagnostic_area->actual_size_in_word + __tx_bit_area->actual_size_in_word + __tx_block_area->actual_size_in_word +
													__rx_control_area->actual_size_in_word + __rx_bit_area->actual_size_in_word + __rx_block_area->actual_size_in_word + 4);
			if(frames < 2)
				frames = 2;
			__daq_data_queue = std::make_shared<daq_data_queue>(__tx_diagnostic_area->actual_size_in_word, __tx_bit_area->actual_size_in_word, __tx_block_area->actual_size_in_word,
						__rx_control_area->actual_size_in_word, __rx_bit_area->actual_size_in_word, __rx_block_area->actual_size_in_word, frames);

			auto temp = fmt::format("daq_data_queue(tx_diag_size={}, tx_bit_size={}, tx_blk_size={}, rx_ctl_size={}, rx_bit_size={}, rx_blk_size={}, frame_capacity={}) has been built.",
					__tx_diagnostic_area->actual_size_in_word, __tx_bit_area->actual_size_in_word, __tx_block_area->actual_size_in_word,
					__rx_control_area->actual_size_in_word, __rx_bit_area->actual_size_in_word,  __rx_block_area->actual_size_in_word, frames);
			logger_ptr->async_regist_event(error_classification_t::orbment, 0, "pdo_manager constructor", temp.c_str(), false);

			__daq_server = std::make_unique<daq_server>(nullptr, daq_service_port, __daq_data_queue, __variable_catalogue_file_md5_hash, __io_list_file_md5_hash,
					daq_listen_priority, daq_worker_priority, daq_recv_timeout, daq_send_timeout,
					task_info_segment, item, logger_ptr);
			__daq_server->start();

			temp = fmt::format("daq_server(port={}, listen_priority={}, worker_priority={}, recv_timeout={}, send_timeout={}) has been built and started.",
					daq_service_port, daq_listen_priority, daq_worker_priority, daq_recv_timeout, daq_send_timeout);
			logger_ptr->async_regist_event(error_classification_t::orbment, 0, "pdo_manager constructor", temp.c_str(), false);
		}


		pthread_mutexattr_destroy(&attr);
	}
	catch(pugi::xpath_exception& e)
	{
		pthread_mutexattr_destroy(&attr);
		__clean();
		throw pugixml_ex(e.what());
	}
	catch(...)
	{
		pthread_mutexattr_destroy(&attr);
		__clean();
		throw;
	}
}

pdo_manager::~pdo_manager()
{
	if(__daq_server != nullptr && __daq_server->status() == DAQ_SERVER_STATUS_T::RUNNING)
	{
		__daq_server->stop();
		__logger->async_regist_event(error_classification_t::orbment, 0, "pdo_manager destructor", "daq_server is stopped.", false);
	}
	__clean();
}


int32_t pdo_manager::num_of_pdos(PDO_AREA_T area) const noexcept
{
	return __pdo_areas[(uint16_t)area].ids.size();
}

void pdo_manager::file_md5_hash(MD5_HASH *variable_catalogue, MD5_HASH *io_list) const noexcept
{
	if(variable_catalogue != nullptr)
		memcpy(variable_catalogue, &__variable_catalogue_file_md5_hash, sizeof(MD5_HASH));
	if(io_list != nullptr)
		memcpy(io_list, &__io_list_file_md5_hash, sizeof(MD5_HASH));
}

void pdo_manager::import_rx_pdo(uint32_t us, uint32_t ms, uint32_t period_smp, uint32_t period_max,uint32_t period_min, uint32_t duty_smp, uint32_t duty_max, uint32_t duty_min,
		const std::shared_ptr<orb_ilink::engine> &engine) noexcept
{
//	pthread_mutex_lock(&__rx_pdo_lock);
//	pthread_mutex_lock(&__tx_pdo_lock);

	PDO_AREA_MASK_T mask{};
	bool cos = false;

	if(__recipe_engine_activated == false)
		mask.set_rx_all();
	else
		mask.set_rx_ctrl();

	if(__rx_pdo_import_sync)
	{
//		MXRL_ReadDevice(DevD, __rx_host_handshake_offset, 1, __rx_host_handshake_unsafe_ptr, 1);
		__dev_d->batch_read_in_word( __rx_host_handshake_offset, 1, __rx_host_handshake_unsafe_ptr, 1);

		if(*__rx_host_handshake_unsafe_ptr != *__rx_controller_handshake_unsafe_ptr)
		{
			__import_rx_pdo(mask, us);
			*__rx_controller_handshake_unsafe_ptr = *__rx_host_handshake_unsafe_ptr;
//			MXRL_WriteDevice(DevD, __rx_controller_handshake_offset, 1, __rx_controller_handshake_unsafe_ptr);
			__dev_d->batch_write_in_word(__rx_controller_handshake_offset, 1, __rx_controller_handshake_unsafe_ptr, 1);
		}
	}
	else
		__import_rx_pdo(mask, us);

	if(__features.host_heartbeat_counter)
	{
		if(__host_heartbeat_value_stub == *__host_heartbeat_counter_unsafe_ptr)
		{
			auto delta = ms - __host_heartbeat_update_stub;
			if(__watchdog_counter_value > delta)
				__watchdog_counter_value -= delta;
			else
				__watchdog_counter_value = 0;
		}
		else
			__watchdog_counter_value = __watchdog_reload_value;

		__host_heartbeat_value_stub = *__host_heartbeat_counter_unsafe_ptr;
		__host_heartbeat_update_stub = ms;
		*__host_watchdog_trigger_unsafe_ptr = __watchdog_counter_value == 0;
	}

	if(__recipe_engine_ready)
	{
		CTRL_RECIPE_ENGINE_CONTROL_CMD_T* pRequest = (CTRL_RECIPE_ENGINE_CONTROL_CMD_T*)__rx_recipe_engine_control_request_unsafe_ptr;
		CTRL_RECIPE_ENGINE_CONTROL_CMD_T* pResponse = (CTRL_RECIPE_ENGINE_CONTROL_CMD_T*)__tx_recipe_engine_control_response_unsafe_ptr;

		if(pRequest->raw_cmd_dword != pResponse->raw_cmd_dword)
		{
			if(pRequest->activate_recipe_engine == 1 && pResponse->activate_recipe_engine == 0)
			{
				*__tx_recipe_engine_control_result_unsafe_ptr =
						engine->c_activate(pthread_self(), *__rx_recipe_engine_initial_step_unsafe_ptr, ms, &__engine_activation_point, true);
				if(*__tx_recipe_engine_control_result_unsafe_ptr == ORBMENT_OK)
				{
					__recipe_engine_activated = true;
					__engine_activation_point = ms - __engine_activation_point;
					cos = true;
				}
			}
			if(pRequest->activate_recipe_engine_without_initialization == 1 && pResponse->activate_recipe_engine_without_initialization == 0)
			{
				*__tx_recipe_engine_control_result_unsafe_ptr =
						engine->c_activate(pthread_self(), *__rx_recipe_engine_initial_step_unsafe_ptr, 0, &__engine_activation_point, false);
				if(*__tx_recipe_engine_control_result_unsafe_ptr == ORBMENT_OK)
				{
					__recipe_engine_activated = true;
					__engine_activation_point = ms - __engine_activation_point;
					cos = true;
				}
			}
			else if(pRequest->shutdown_recipe_engine == 1 && pResponse->shutdown_recipe_engine == 0)
			{
				*__tx_recipe_engine_control_result_unsafe_ptr =
						engine->c_shutdown(pthread_self(), ms - __engine_activation_point);
				if(*__tx_recipe_engine_control_result_unsafe_ptr == ORBMENT_OK)
				{
					__recipe_engine_activated = false;
					cos = true;
				}
			}
			else if(pRequest->reset_recipe_engine == 1 && pResponse->reset_recipe_engine == 0)
			{
				*__tx_recipe_engine_control_result_unsafe_ptr =
						engine->c_reset(*__rx_recipe_engine_initial_step_unsafe_ptr, ms, &__engine_activation_point, true);
				if(*__tx_recipe_engine_control_result_unsafe_ptr == ORBMENT_OK)
				{
					__engine_activation_point = ms - __engine_activation_point;
					cos = true;
				}
			}
			else if(pRequest->reset_recipe_engine_without_initialization == 1 && pResponse->reset_recipe_engine_without_initialization == 0)
			{
				*__tx_recipe_engine_control_result_unsafe_ptr =
						engine->c_reset(*__rx_recipe_engine_initial_step_unsafe_ptr, 0, &__engine_activation_point, false);
				if(*__tx_recipe_engine_control_result_unsafe_ptr == ORBMENT_OK)
				{
					__engine_activation_point = ms - __engine_activation_point;
					cos = true;
				}
			}
			else if(pRequest->goto_step_pos == 1 && pResponse->goto_step_pos == 0)
			{
				*__tx_recipe_engine_control_result_unsafe_ptr =
						engine->c_goto(*__rx_recipe_engine_initial_step_unsafe_ptr, ms - __engine_activation_point);
				if(*__tx_recipe_engine_control_result_unsafe_ptr == ORBMENT_OK)
					cos = true;
			}
			else if(pRequest->suspend_recipe_engine == 1 && pResponse->suspend_recipe_engine == 0)
			{
				*__tx_recipe_engine_control_result_unsafe_ptr =  engine->c_suspend(ms - __engine_activation_point);
				if(*__tx_recipe_engine_control_result_unsafe_ptr == ORBMENT_OK)
					cos = true;
			}
			else if(pRequest->resume_recipe_engine == 1 && pResponse->resume_recipe_engine == 0)
			{
				*__tx_recipe_engine_control_result_unsafe_ptr =  engine->c_resume(ms - __engine_activation_point);
				if(*__tx_recipe_engine_control_result_unsafe_ptr == ORBMENT_OK)
					cos = true;
			}
			*pResponse = *pRequest;
		}
		if(__recipe_engine_activated && cos == false)
			engine->c_operate(orb_ilink::ENGINE_OPERATION_MODE_T::DEFAULT, ms - __engine_activation_point);
	}


//	pthread_mutex_unlock(&__tx_pdo_lock);
//	pthread_mutex_unlock(&__rx_pdo_lock);
}

void pdo_manager::export_rx_pdo(uint32_t us) noexcept
{
//	pthread_mutex_lock(&__rx_pdo_lock);
//	MXRL_WriteDevice(DevD, __rx_bit_area->offset_in_word, __rx_bit_area->refresh_size_in_word,  __rx_bit_area->objects);
//	MXRL_WriteDevice(DevD, __rx_block_area->offset_in_word, __rx_block_area->refresh_size_in_word, __rx_block_area->objects);
//	MXRL_WriteDevice(DevD, __rx_control_area->offset_in_word, __rx_control_area->refresh_size_in_word, __rx_control_area->objects);
	__dev_d->batch_write_in_word(__rx_bit_area->offset_in_word, __rx_bit_area->refresh_size_in_word,  __rx_bit_area->objects, __rx_bit_area->refresh_size_in_word);
	__dev_d->batch_write_in_word(__rx_block_area->offset_in_word, __rx_block_area->refresh_size_in_word, __rx_block_area->objects, __rx_block_area->refresh_size_in_word);
	__dev_d->batch_write_in_word(__rx_control_area->offset_in_word, __rx_control_area->refresh_size_in_word, __rx_control_area->objects, __rx_control_area->refresh_size_in_word);
//	pthread_mutex_unlock(&__rx_pdo_lock);
}

void pdo_manager::export_tx_pdo(uint32_t us, uint32_t ms, uint32_t period_smp, uint32_t period_max,uint32_t period_min, uint32_t duty_smp, uint32_t duty_max, uint32_t duty_min,
		const std::shared_ptr<orb_ilink::engine> &engine) noexcept
{
//	pthread_mutex_lock(&__rx_pdo_lock);
//	pthread_mutex_lock(&__tx_pdo_lock);

	PDO_AREA_MASK_T tx_mask{}, rx_mask{};

	tx_mask.set_tx_all();

	if(__recipe_engine_ready)
	{
		if(__recipe_engine_activated)
		{
			engine->c_engine_running_context(*(orb_ilink::ENGINE_STATE_T*)__tx_recipe_engine_state_unsafe_ptr, *__tx_recipe_engine_user_return_unsafe_ptr,
					*__tx_recipe_engine_millisecond_tick_unsafe_ptr,
					*__tx_recipe_engine_current_step_id_unsafe_ptr, *__tx_recipe_engine_current_step_alias_unsafe_ptr,
					*__tx_recipe_engine_step_begin_point_unsafe_ptr, *__tx_recipe_engine_step_duration_time_unsafe_ptr);

			engine->c_engine_exception_context(*__tx_recipe_engine_ex_millisecond_tick_unsafe_ptr,
					*__tx_recipe_engine_ex_step_id_unsafe_ptr, *__tx_recipe_engine_ex_step_alias_unsafe_ptr,
					*__tx_recipe_engine_ex_step_begin_point_unsafe_ptr, *__tx_recipe_engine_ex_step_duration_time_unsafe_ptr);

			rx_mask.set_rx_user();
//			__export_rx_pdo(rx_mask, us);
		}
		else
		{
			*__tx_recipe_engine_state_unsafe_ptr = 0;
			*__tx_recipe_engine_user_return_unsafe_ptr = 0;

			*__tx_recipe_engine_millisecond_tick_unsafe_ptr = 0;
			*__tx_recipe_engine_current_step_id_unsafe_ptr = 0;
			*__tx_recipe_engine_current_step_alias_unsafe_ptr = 0;
			*__tx_recipe_engine_step_begin_point_unsafe_ptr = 0;
			*__tx_recipe_engine_step_duration_time_unsafe_ptr = 0;

			*__tx_recipe_engine_ex_millisecond_tick_unsafe_ptr = 0;
			*__tx_recipe_engine_ex_step_id_unsafe_ptr = 0;
			*__tx_recipe_engine_ex_step_alias_unsafe_ptr = 0;
			*__tx_recipe_engine_ex_step_begin_point_unsafe_ptr = 0;
			*__tx_recipe_engine_ex_step_duration_time_unsafe_ptr = 0;
		}
	}

	if(__tx_pdo_export_sync)
	{
//		MXRL_ReadDevice(DevD, __tx_host_handshake_offset, 1, __tx_host_handshake_unsafe_ptr, 1);
		__dev_d->batch_read_in_word(__tx_host_handshake_offset, 1, __tx_host_handshake_unsafe_ptr, 1);

		if(*__tx_host_handshake_unsafe_ptr == *__tx_controller_handshake_unsafe_ptr)
		{
			__export_rx_pdo(rx_mask, us);
			__export_tx_pdo(tx_mask, us, period_smp, period_max, period_min, duty_smp, duty_max, duty_min);
			//__export_rx_pdo(rx_mask, counterMicros);
			(*__tx_controller_handshake_unsafe_ptr)++;
//			MXRL_WriteDevice(DevD, __tx_controller_handshake_offset, 1, __tx_controller_handshake_unsafe_ptr);
			__dev_d->batch_write_in_word(__tx_controller_handshake_offset, 1, __tx_controller_handshake_unsafe_ptr, 1);
		}
	}
	else
	{
		__export_rx_pdo(rx_mask, us);
		__export_tx_pdo(tx_mask, us, period_smp, period_max, period_min, duty_smp, duty_max, duty_min);
	}


//	pthread_mutex_unlock(&__tx_pdo_lock);
//	pthread_mutex_unlock(&__rx_pdo_lock);
}

void pdo_manager::push_tx_pdo(uint32_t us) noexcept
{
//	pthread_mutex_lock(&__tx_pdo_lock);
	if(__daq_data_queue)
		__daq_data_queue->push_tx_data(us, __tx_diagnostic_area->objects, __tx_bit_area->objects, __tx_block_area->objects);
//	pthread_mutex_unlock(&__tx_pdo_lock);
}

void pdo_manager::pdo_manager::push_rx_pdo(uint32_t us) noexcept
{
//	pthread_mutex_lock(&__rx_pdo_lock);
	if(__daq_data_queue)
		__daq_data_queue->push_rx_data(us, __rx_control_area->objects, __rx_bit_area->objects, __rx_block_area->objects);
//	pthread_mutex_unlock(&__rx_pdo_lock);
}

void pdo_manager::bind_to_device_io_helper(const std::vector<std::shared_ptr<orb_devices::r_base_device>> &local_devices,
			const std::vector<std::shared_ptr<orb_peripheral::ip_base_device>> &remote_devices,
			std::vector<std::shared_ptr<device_io_helper>> &helpers)
{

	try
	{
//		pthread_mutex_lock(&__rx_pdo_lock);
//		pthread_mutex_lock(&__tx_pdo_lock);

		__local_devices_lookup.clear();
		__remote_devices_lookup.clear();
		int32_t idx = 0;
		for(auto& iter: local_devices)
		{
			auto addr = std::get<0>(iter->get_address());
			__local_devices_lookup[addr] = std::make_tuple(idx, iter);
			idx++;
		}
		for(auto& iter: remote_devices)
		{
			__remote_devices_lookup[iter->addr()] = std::make_tuple(idx, iter);
			idx++;
		}
		for(auto& helper : helpers)
		{
			helper->clear_side_band_rx();
			helper->clear_side_band_tx();
			helper->set_side_band_rw_lock(nullptr, nullptr);
		}

		for(auto iter = local_devices.begin(); iter != local_devices.end(); ++iter)
			helpers[iter - local_devices.begin()]->set_side_band_rw_lock(&__tx_pdo_lock, &__rx_pdo_lock);
		for(auto iter = remote_devices.begin(); iter != remote_devices.end(); ++iter)
			helpers[local_devices.size() + (iter - remote_devices.begin())]->set_side_band_rw_lock(&__tx_pdo_lock, &__rx_pdo_lock);

		xml_node pdoNode = __io_list_doc.select_node("/AMECIOList/TxPDO/BitArea").node();
		__binding_area_to_device_io_helper(pdoNode, PDO_AREA_T::TX_BIT, local_devices, remote_devices, helpers);

		pdoNode = __io_list_doc.select_node("/AMECIOList/RxPDO/BitArea").node();
		__binding_area_to_device_io_helper(pdoNode, PDO_AREA_T::RX_BIT, local_devices, remote_devices, helpers);

		pdoNode = __io_list_doc.select_node("/AMECIOList/TxPDO/BlockArea").node();
		__binding_area_to_device_io_helper(pdoNode, PDO_AREA_T::TX_BLOCK, local_devices, remote_devices, helpers);

		pdoNode = __io_list_doc.select_node("/AMECIOList/RxPDO/BlockArea").node();
		__binding_area_to_device_io_helper(pdoNode, PDO_AREA_T::RX_BLOCK, local_devices, remote_devices, helpers);

		pdoNode = __io_list_doc.select_node("/AMECIOList/TxPDO/DiagArea").node();
		__binding_area_to_device_io_helper(pdoNode, PDO_AREA_T::TX_DIAGNOSTIC, local_devices, remote_devices, helpers);

		pdoNode = __io_list_doc.select_node("/AMECIOList/RxPDO/ControlArea").node();
		__binding_area_to_device_io_helper(pdoNode, PDO_AREA_T::RX_CONTROL, local_devices, remote_devices, helpers);

//		pthread_mutex_unlock(&__tx_pdo_lock);
//		pthread_mutex_unlock(&__rx_pdo_lock);
	}
	catch (pugi::xpath_exception &e)
	{
//		pthread_mutex_unlock(&__tx_pdo_lock);
//		pthread_mutex_unlock(&__rx_pdo_lock);
		throw pugixml_ex(e.what());
	}
	catch(...)
	{
//		pthread_mutex_unlock(&__tx_pdo_lock);
//		pthread_mutex_unlock(&__rx_pdo_lock);
		throw;
	}
}

int32_t pdo_manager::apply_intlks() noexcept
{
//	pthread_mutex_lock(&__rx_pdo_lock);
//	pthread_mutex_lock(&__tx_pdo_lock);

	int32_t res = -1;
	memset(__rx_bit_area->work_space, 0xFF, __rx_bit_area->actual_size_in_word * 2);
	for(auto iter = __intlk_logics.begin(); iter != __intlk_logics.end(); ++iter)
	{
		if(__intlk_is_ignored((*iter)->attr())) continue;
		if((*iter)->execute(__rx_bit_area->work_space) == true)
		{
			__intlk_logic_states[iter - __intlk_logics.begin()] = true;
			if(res == -1)
				res = iter - __intlk_logics.begin();
		}
		else
			__intlk_logic_states[iter - __intlk_logics.begin()] = false;
	}
	for(uint32_t i = 0; i < __rx_bit_area->actual_size_in_word; ++i)
		__rx_bit_area->objects[i] &= __rx_bit_area->work_space[i];

	if(__tx_activated_interlock_unsafe_ptr)
		*__tx_activated_interlock_unsafe_ptr = res;

	if(__watchdog_counter_value == 0)
	{
		for(auto &r : __watchdog_outputs)
		{
			auto ptr = std::get<2>(r);
			auto idx = std::get<0>(r);
			if(idx.variable_data_type == DEVICE_SIDE_DATA_TYPE_T::BIT)
				*ptr = (uint8_t)((*ptr) & ~(1 << (idx.offset_in_bit % 8)));
			else
				memset(ptr, 0, std::get<1>(r) / 8);
		}
	}

//	pthread_mutex_unlock(&__tx_pdo_lock);
//	pthread_mutex_unlock(&__rx_pdo_lock);
	return res;
}

void pdo_manager::write_reserved_pdo(RESERVED_PDO_KEY_T key, const void* data, uint32_t size)
{
	if(__reserved_pdo_ids.find(key) == __reserved_pdo_ids.end())
		throw orbment_ex(error_classification_t::orbment, PDO_RESERVED_KEY_NOT_EXIST);

	auto& idx = __reserved_pdo_ids[key];
	auto& info = __reserved_pdo_metak[key];
	auto& mapping = __pdo_areas[(uint16_t)info.area];

	if(info.size != size*8)
		throw orbment_ex(error_classification_t::orbment, PDO_BUFFER_SPACE_MISMATCH, "The provided buffer size does not match the specified PDO size.");

//	pthread_mutex_lock(mapping.lock);
	memcpy((uint8_t*)(mapping.objects) + idx.offset_in_bit / 8, data, size);
//	pthread_mutex_unlock(mapping.lock);
}

uint32_t pdo_manager::read_reserved_pdo(RESERVED_PDO_KEY_T key, void* data, uint32_t size)
{
	if(__reserved_pdo_ids.find(key) == __reserved_pdo_ids.end())
		throw orbment_ex(error_classification_t::orbment, PDO_RESERVED_KEY_NOT_EXIST);

	auto& idx = __reserved_pdo_ids[key];
	auto& info = __reserved_pdo_metak[key];
	auto& mapping = __pdo_areas[(uint16_t)info.area];

	if(info.size > size*8)
		throw orbment_ex(error_classification_t::orbment, PDO_INSUFFICIENT_BUFFER_SPACE, "The provided buffer is insufficient to accommodate the specified PDO.");

//	pthread_mutex_lock(mapping.lock);
	memcpy(data, (uint8_t*)(mapping.objects) + idx.offset_in_bit / 8, info.size / 8);
//	pthread_mutex_unlock(mapping.lock);
	return info.size / 8;
}

void pdo_manager::write_pdo(PDO_AREA_T area, uint32_t offset, uint32_t size, uint8_t* data)
{
	auto& mapping = __pdo_areas[(uint16_t)area];
	if(offset + size > mapping.actual_size_in_word * 2)
		throw orbment_ex(error_classification_t::orbment, PDO_INSUFFICIENT_AREA_SIZE, "The specified area is insufficient to accommodate the data that needs to be written.");

//	pthread_mutex_lock(mapping.lock);
	memcpy((uint8_t*)(mapping.objects) + offset, data, size);
	if(area == PDO_AREA_T::RX_BIT)
		apply_intlks();
//	pthread_mutex_unlock(mapping.lock);
}

void pdo_manager::read_pdo(PDO_AREA_T area, uint32_t offset, uint32_t size, uint8_t* data)
{
	auto& mapping = __pdo_areas[(uint16_t)area];
	if(offset + size > mapping.actual_size_in_word * 2)
		throw orbment_ex(error_classification_t::orbment, PDO_INSUFFICIENT_AREA_SIZE, "The specified area does not have sufficient data available for reading.");

//	pthread_mutex_lock(mapping.lock);
	memcpy(data, (uint8_t*)(mapping.objects) + offset, size);
//	pthread_mutex_unlock(mapping.lock);
}

void pdo_manager::search_pdo(PDO_AREA_T area, uint32_t object_idx, PDO_INDEX_T &pdo_idx)
{
	auto& mapping = __pdo_areas[(uint16_t)area];
	auto iter = mapping.ids.find(object_idx);

	if(iter == mapping.ids.end())
	{
		auto temp = fmt::format("search_pdo({}, 0x{:08x})", (uint16_t)area, object_idx);
		throw orbment_ex(error_classification_t::orbment, PDO_NO_OBJECT_WITH_S_ID, temp);
	}
	pdo_idx = iter->second;
}

uint32_t pdo_manager::search_pdo(PDO_AREA_T area, const char* name, uint32_t *object_ids, uint32_t size) noexcept
{
	auto& mapping = __pdo_areas[(uint16_t)area];
	auto iter1 = mapping.names.find(name);
	uint32_t c = 0;
	if(iter1 != mapping.names.end())
	{
		for(auto iter2 = iter1->second.begin(); iter2 != iter1->second.end(); ++iter2, ++c)
		{
			if(c < size)
				object_ids[c] = *iter2;
			else
				break;
		}
		return c;
	}
	else
		return 0;
}

uint8_t* pdo_manager::unsafe_memory_ptr(PDO_AREA_T area, uint32_t object_idx, PDO_INDEX_T &pdo_idx)
{
	search_pdo(area, object_idx, pdo_idx);
	return (uint8_t*)(__pdo_areas[(uint16_t)area].objects) + pdo_idx.offset_in_bit/8;
}

uint8_t* pdo_manager::unsafe_memory_ptr(PDO_AREA_T area, const char* name, PDO_INDEX_T &pdo_idx)
{
	uint32_t ids[1]{};
	auto ret = search_pdo(area, name, ids, 1);

	if(ret == 0)
	{
		auto temp = fmt::format("search_pdo({}, {})", (uint16_t)area, name);
		throw orbment_ex(error_classification_t::orbment, PDO_NO_OBJECT_WITH_S_NAME, temp);
	}
	if(ret > 1)
	{
		auto temp = fmt::format("search_pdo({}, {})", (uint16_t)area, name);
		throw orbment_ex(error_classification_t::orbment, PDO_MULTI_OBJECTS_WITH_S_NAME, temp);
	}

	return unsafe_memory_ptr(area, ids[0], pdo_idx);
}

uint8_t* pdo_manager::c_user_area_unsafe_memory_ptr(uint32_t object_idx, PDO_AREA_T &area, PDO_INDEX_T &pdo_idx) noexcept
{
	uint8_t* ret = nullptr;
	for(int i = 0; i < 6 ; ++i)
	{
		if(i == 0 || i == 3)
			continue;
		auto& mapping = __pdo_areas[i];
		auto iter = mapping.ids.find(object_idx);
		if(iter == mapping.ids.end())
			continue;
		else
		{
			area = (PDO_AREA_T)i;
			pdo_idx = iter->second;
			ret = (uint8_t*)(mapping.objects) + pdo_idx.offset_in_bit/8;
			break;
		}
	}
	return ret;
}

uint8_t* pdo_manager::static_c_user_area_unsafe_memory_ptr(void* handle, uint32_t object_idx, PDO_AREA_T &area, PDO_INDEX_T &pdo_idx) noexcept
{
	return ((pdo_manager*)handle)->c_user_area_unsafe_memory_ptr(object_idx, area, pdo_idx);
}

const std::vector<bool>& pdo_manager::static_c_unsafe_intlk_states(void* handle) noexcept
{
	return ((pdo_manager*)handle)->unsafe_intlk_states();
}

uint32_t pdo_manager::area_actual_size_in_word(PDO_AREA_T area) const noexcept
{
	return __pdo_areas[(uint16_t)area].actual_size_in_word;
}

uint32_t pdo_manager::area_refresh_size_in_word(PDO_AREA_T area) const noexcept
{
	return __pdo_areas[(uint16_t)area].refresh_size_in_word;
}

void pdo_manager::register_watchdog_outputs(const watchdog_output_registry& reg)
{
	if(__features.host_heartbeat_counter == 0)
		throw orbment_ex(error_classification_t::orbment, PDO_FEATURE_NOT_ACTIVATED, "host_heartbeat_counter has not been activated.");

	for(auto& r : reg)
	{
		if(std::get<0>(r) != PDO_AREA_T::RX_BIT && std::get<0>(r) != PDO_AREA_T::RX_BLOCK)
		{
			auto temp = fmt::format("The watchdog output(given ({}, {}) can only be located in the RX_BIT or RX_BLOCK area.", (uint16_t)std::get<0>(r), std::get<1>(r));
			throw orbment_ex(error_classification_t::orbment, PDO_INVALID_PARAMETERS, temp);
		}
		PDO_INDEX_T idx;
		auto ptr = unsafe_memory_ptr(std::get<0>(r), std::get<1>(r).c_str(), idx);
		auto size = device_io_helper::data_size_in_bit(idx.variable_data_type);
		__watchdog_outputs.emplace_back(idx, size, ptr);
	}
}

void pdo_manager::set_watchdog_reload_value(uint32_t ms)
{
	if(__features.host_heartbeat_counter == 0)
		throw orbment_ex(error_classification_t::orbment, PDO_FEATURE_NOT_ACTIVATED, "host_heartbeat_counter has not been activated.");
	if(ms == 0)
		throw orbment_ex(error_classification_t::orbment, PDO_INVALID_PARAMETERS, "The watchdog reload value must be greater than zero.");
	__watchdog_reload_value = ms;
	__watchdog_counter_value = ms;
}

void pdo_manager::__init_reserved_pdo_dict()
{
	__reserved_pdo_metas.clear();
	__reserved_pdo_metak.clear();

	RESERVED_PDO_INFO_T info = {RESERVED_PDO_KEY_T::DIAG_VARIABLE_CATALOGUE_MD5_HASH,  DEVICE_SIDE_DATA_TYPE_T::FINGERPRINT,  PDO_AREA_T::TX_DIAGNOSTIC, sizeof(MD5_HASH)*8};
	__reserved_pdo_metas["Variable Catalogue File MD5 Hash"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_IO_LIST_MD5_HASH,  DEVICE_SIDE_DATA_TYPE_T::FINGERPRINT,  PDO_AREA_T::TX_DIAGNOSTIC, sizeof(MD5_HASH)*8};
	__reserved_pdo_metas["IO List File MD5 Hash"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_TASK_USER_PARAMETERS_MD5_HASH,  DEVICE_SIDE_DATA_TYPE_T::FINGERPRINT,  PDO_AREA_T::TX_DIAGNOSTIC, sizeof(MD5_HASH)*8};
	__reserved_pdo_metas["Task User Parameters File MD5 Hash"] = info;
	__reserved_pdo_metak[info.key] = info;


	info = {RESERVED_PDO_KEY_T::DIAG_RX_HANDSHAKE_WORD_FOR_CONTROLLER,  DEVICE_SIDE_DATA_TYPE_T::USHORT,  PDO_AREA_T::TX_DIAGNOSTIC, 16};
	__reserved_pdo_metas["Rx Handshake Word for Controller"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::CTRL_RX_HANDSHAKE_WORD_FOR_HOST,  DEVICE_SIDE_DATA_TYPE_T::USHORT,  PDO_AREA_T::RX_CONTROL, 16};
	__reserved_pdo_metas["Rx Handshake Word for Host"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_TX_HANDSHAKE_WORD_FOR_CONTROLLER,  DEVICE_SIDE_DATA_TYPE_T::USHORT,  PDO_AREA_T::TX_DIAGNOSTIC, 16};
	__reserved_pdo_metas["Tx Handshake Word for Controller"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::CTRL_TX_HANDSHAKE_WORD_FOR_HOST,  DEVICE_SIDE_DATA_TYPE_T::USHORT,  PDO_AREA_T::RX_CONTROL, 16};
	__reserved_pdo_metas["Tx Handshake Word for Host"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_CONTROLLER_HEARTBEAT_COUNTER,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Controller Heartbeat Counter"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::CTRL_HOST_HEARTBEAT_COUNTER,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::RX_CONTROL, 32};
	__reserved_pdo_metas["Host Heartbeat Counter"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_HOST_WATCHDOG_TRIGGER,  DEVICE_SIDE_DATA_TYPE_T::USHORT,  PDO_AREA_T::TX_DIAGNOSTIC, 16};
	__reserved_pdo_metas["Host Watchdog Trigger"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::CTRL_RECIPE_ENGINE_CONTROL_REQUEST,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::RX_CONTROL, 32};
	__reserved_pdo_metas["Recipe Engine Control Request"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::CTRL_RECIPE_ENGINE_INITIAL_STEP,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::RX_CONTROL, 32};
	__reserved_pdo_metas["Recipe Engine Initial Step"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_CONTROL_RESPONSE,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Control Response"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_CONTROL_RESULT,  DEVICE_SIDE_DATA_TYPE_T::INT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Control Result"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_MILLISECOND_TICK,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Millisecond Tick"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_CURRENT_STEP_ID,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Current Step"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_CURRENT_STEP_ALIAS,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Current Alias"] = info;
	__reserved_pdo_metak[info.key] = info;


	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_STATE,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine State"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_USER_RETURN_CODE,  DEVICE_SIDE_DATA_TYPE_T::INT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine User Return Code"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_STEP_BEGIN_POINT,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Step Begin Point"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_STEP_DURATION_TIME,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Step Duration Time"] = info;
	__reserved_pdo_metak[info.key] = info;

	//Exception Context
	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_EX_MILLISECOND_TICK,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Exception Millisecond Tick"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_EX_STEP_ID,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Exception Step"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_EX_STEP_ALIAS,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Exception Alias"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_EX_STEP_BEGIN_POINT,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Exception Step Begin Point"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_EX_STEP_DURATION_TIME,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Recipe Engine Exception Step Duration Time"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_ORBMENT_VERSION_INFO,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Orbment Runtime Version"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_ORBMENT_REVISION_INFO,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Orbment Runtime Revision"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_ORBMENT_BUILD_INFO,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Orbment Runtime Build"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_ORBMENT_FEATURES,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Orbment Runtime Features"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::CTRL_ACTIVATE_DAQ_SERVICE,  DEVICE_SIDE_DATA_TYPE_T::USHORT,  PDO_AREA_T::RX_CONTROL, 16};
	__reserved_pdo_metas["Activate DAQ Service"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_DAQ_SERVICE_STATUS,  DEVICE_SIDE_DATA_TYPE_T::USHORT,  PDO_AREA_T::TX_DIAGNOSTIC, 16};
	__reserved_pdo_metas["DAQ Service Status"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_ACTIVATED_INTLK,  DEVICE_SIDE_DATA_TYPE_T::INT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Activated Interlock"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_DELIMITER,  DEVICE_SIDE_DATA_TYPE_T::USHORT,  PDO_AREA_T::TX_DIAGNOSTIC, 16};
	__reserved_pdo_metas["[SYSTEM:7331_53DIAG3]"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::CTRL_DELIMITER,  DEVICE_SIDE_DATA_TYPE_T::USHORT,  PDO_AREA_T::RX_CONTROL, 16};
	__reserved_pdo_metas["[SYSTEM:7331_53CTRL3]"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_CONTROLLER_SMP_SCAN_PERIOD,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Controller Scan Period SMP"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_CONTROLLER_MAX_SCAN_PERIOD,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Controller Scan Period MAX"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_CONTROLLER_MIN_SCAN_PERIOD,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Controller Scan Period MIN"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_CONTROLLER_SMP_SCAN_DUTY,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Controller Scan Duty SMP"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_CONTROLLER_MAX_SCAN_DUTY,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Controller Scan Duty MAX"] = info;
	__reserved_pdo_metak[info.key] = info;

	info = {RESERVED_PDO_KEY_T::DIAG_CONTROLLER_MIN_SCAN_DUTY,  DEVICE_SIDE_DATA_TYPE_T::UINT,  PDO_AREA_T::TX_DIAGNOSTIC, 32};
	__reserved_pdo_metas["Controller Scan Duty MIN"] = info;
	__reserved_pdo_metak[info.key] = info;
}

void pdo_manager::__init_pdo_type_info_dict()
{
	__pdo_type_info_metas.clear();

	__pdo_type_info_metas["BIT"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::BIT), DEVICE_SIDE_DATA_TYPE_T::BIT);
	__pdo_type_info_metas["BYTE"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::BYTE), DEVICE_SIDE_DATA_TYPE_T::BYTE);
	__pdo_type_info_metas["SBYTE"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::SBYTE), DEVICE_SIDE_DATA_TYPE_T::SBYTE);
	__pdo_type_info_metas["SHORT"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::SHORT), DEVICE_SIDE_DATA_TYPE_T::SHORT);
	__pdo_type_info_metas["USHORT"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::USHORT), DEVICE_SIDE_DATA_TYPE_T::USHORT);
	__pdo_type_info_metas["INT"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::INT), DEVICE_SIDE_DATA_TYPE_T::INT);
	__pdo_type_info_metas["UINT"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::UINT), DEVICE_SIDE_DATA_TYPE_T::UINT);
	__pdo_type_info_metas["FLOAT"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::FLOAT), DEVICE_SIDE_DATA_TYPE_T::FLOAT);
	__pdo_type_info_metas["DOUBLE"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::DOUBLE), DEVICE_SIDE_DATA_TYPE_T::DOUBLE);

	__pdo_type_info_metas["FIXEDPOINT3201"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::FP3201), DEVICE_SIDE_DATA_TYPE_T::FP3201);
	__pdo_type_info_metas["FIXEDPOINT3202"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::FP3202), DEVICE_SIDE_DATA_TYPE_T::FP3202);
	__pdo_type_info_metas["FIXEDPOINT6401"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::FP6401), DEVICE_SIDE_DATA_TYPE_T::FP6401);
	__pdo_type_info_metas["FIXEDPOINT6402"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::FP6402), DEVICE_SIDE_DATA_TYPE_T::FP6402);
	__pdo_type_info_metas["FIXEDPOINT6404"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::FP6404), DEVICE_SIDE_DATA_TYPE_T::FP6404);

	__pdo_type_info_metas["FINGERPRINT"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::FINGERPRINT), DEVICE_SIDE_DATA_TYPE_T::FINGERPRINT);

	__pdo_type_info_metas["ECAT_CIA402_DEFAULT_TX"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::ECT_CIA402_DEFAULT_TX), DEVICE_SIDE_DATA_TYPE_T::ECT_CIA402_DEFAULT_TX);
	__pdo_type_info_metas["ECAT_CIA402_DEFAULT_RX"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::ECT_CIA402_DEFAULT_RX), DEVICE_SIDE_DATA_TYPE_T::ECT_CIA402_DEFAULT_RX);
	__pdo_type_info_metas["DEVICENET_MFC_DEFAULT_TX"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::DN_MFC_DEFAULT_TX), DEVICE_SIDE_DATA_TYPE_T::DN_MFC_DEFAULT_TX);
	__pdo_type_info_metas["DEVICENET_MFC_DEFAULT_RX"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::DN_MFC_DEFAULT_RX), DEVICE_SIDE_DATA_TYPE_T::DN_MFC_DEFAULT_RX);
	__pdo_type_info_metas["DEVICENET_UPC_DEFAULT_TX"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::DN_UPC_DEFAULT_TX), DEVICE_SIDE_DATA_TYPE_T::DN_UPC_DEFAULT_TX);
	__pdo_type_info_metas["DEVICENET_UPC_DEFAULT_RX"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::DN_UPC_DEFAULT_RX), DEVICE_SIDE_DATA_TYPE_T::DN_UPC_DEFAULT_RX);
	__pdo_type_info_metas["DEVICENET_FRC_DEFAULT_TX"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::DN_FRC_DEFAULT_TX), DEVICE_SIDE_DATA_TYPE_T::DN_FRC_DEFAULT_TX);
	__pdo_type_info_metas["DEVICENET_FRC_DEFAULT_RX"] = std::tuple(device_io_helper::data_size_in_bit(DEVICE_SIDE_DATA_TYPE_T::DN_FRC_DEFAULT_RX), DEVICE_SIDE_DATA_TYPE_T::DN_FRC_DEFAULT_RX);
}


void pdo_manager::__clean() noexcept
{
	if(__variable_name_query) {
		delete __variable_name_query;
		__variable_name_query = nullptr;
	}
	if(__variable_data_type_query) {
		delete __variable_data_type_query;
		__variable_data_type_query = nullptr;
	}
	if(__object_binding_module_query) {
		delete __object_binding_module_query;
		__object_binding_module_query = nullptr;
	}
	if(__object_converter_up_scale_query) {
		delete __object_converter_up_scale_query;
		__object_converter_up_scale_query = nullptr;
	}
	if(__object_converter_down_scale_query) {
		delete __object_converter_down_scale_query;
		__object_converter_down_scale_query = nullptr;
	}
	if(__ext_module_id_query) {
		delete __ext_module_id_query;
		__ext_module_id_query = nullptr;
	}
	if(__ext_module_sw_query) {
		delete __ext_module_sw_query;
		__ext_module_sw_query = nullptr;
	}
	if(__ext_module_address_query) {
		delete __ext_module_address_query;
		__ext_module_address_query = nullptr;
	}
	if(__eth_module_id_query) {
		delete __eth_module_id_query;
		__eth_module_id_query = nullptr;
	}
	if(__eth_module_sw_query) {
		delete __eth_module_sw_query;
		__eth_module_sw_query = nullptr;
	}
	if(__eth_module_ip_query) {
		delete __eth_module_ip_query;
		__eth_module_ip_query = nullptr;
	}
	if(__eth_module_port_query) {
		delete __eth_module_port_query;
		__eth_module_port_query = nullptr;
	}

	__free_pdo_alloc();
}

void pdo_manager::__free_pdo_alloc() noexcept
{
	pthread_mutex_destroy(&__tx_pdo_lock);
	pthread_mutex_destroy(&__rx_pdo_lock);
//	pthread_mutex_destroy(&__pdo_index_lock);
//	__pdo_locks[6] = {};
//	__tx_diag_pdo_lock = {};
	__tx_pdo_lock = {};
//	__tx_block_pdo_lock = {};
//	__rx_ctl_pdo_lock = {};
	__rx_pdo_lock = {};
//	__rx_block_pdo_lock = {};
//	__pdo_index_lock = {};

	__tx_diagnostic_area->lock = nullptr;
	__tx_bit_area->lock = nullptr;
	__tx_block_area->lock = nullptr;
	__rx_control_area->lock = nullptr;
	__rx_bit_area->lock = nullptr;
	__rx_block_area->lock = nullptr;

	if(__tx_diagnostic_area->objects){
//		__ALIGNED_FREE(__tx_diagnostic_area->objects);
//		operator delete[](__tx_diagnostic_area->objects, std::align_val_t{__tx_diagnostic_area->align});
		delete[] __tx_diagnostic_area->objects;
		__tx_diagnostic_area->objects = nullptr;
	}
	__tx_diagnostic_area->ids.clear();
	__tx_diagnostic_area->names.clear();
	__tx_diagnostic_area->lock = nullptr;
	__tx_diagnostic_area->size_in_word = 0;
	__tx_diagnostic_area->actual_size_in_word = 0;
	__tx_diagnostic_area->refresh_size_in_word = 0;
	__tx_diagnostic_area->offset_in_word = 0;

	if(__tx_bit_area->objects){
		delete[] __tx_bit_area->objects;
		__tx_bit_area->objects = nullptr;}
	__tx_bit_area->ids.clear();
	__tx_bit_area->names.clear();
	__tx_bit_area->lock = nullptr;
	__tx_bit_area->size_in_word = 0;
	__tx_bit_area->actual_size_in_word = 0;
	__tx_bit_area->refresh_size_in_word = 0;
	__tx_bit_area->offset_in_word = 0;

	if(__tx_block_area->objects){
//		__ALIGNED_FREE(__tx_block_area->objects);
//		operator delete[](__tx_block_area->objects, std::align_val_t{__tx_block_area->align});
		delete[] __tx_block_area->objects;
		__tx_block_area->objects = nullptr;
	}
	__tx_block_area->ids.clear();
	__tx_block_area->names.clear();
	__tx_block_area->lock = nullptr;
	__tx_block_area->size_in_word = 0;
	__tx_block_area->actual_size_in_word = 0;
	__tx_block_area->refresh_size_in_word = 0;
	__tx_block_area->offset_in_word = 0;

	if(__rx_control_area->objects){
//		__ALIGNED_FREE(__rx_control_area->objects);
//		operator delete[](__rx_control_area->objects, std::align_val_t{__rx_control_area->align});
		delete[] __rx_control_area->objects;
		__rx_control_area->objects = nullptr;
	}
	__rx_control_area->ids.clear();
	__rx_control_area->names.clear();
	__rx_control_area->lock = nullptr;
	__rx_control_area->size_in_word = 0;
	__rx_control_area->actual_size_in_word = 0;
	__rx_control_area->refresh_size_in_word = 0;
	__rx_control_area->offset_in_word = 0;

	if(__rx_bit_area->objects){
		delete[] __rx_bit_area->objects;
		__rx_bit_area->objects = nullptr;
	}
	if(__rx_bit_area->work_space){
		delete[] __rx_bit_area->work_space;
		__rx_bit_area->work_space = nullptr;
	}
	__rx_bit_area->ids.clear();
	__rx_bit_area->names.clear();
	__rx_bit_area->lock = nullptr;
	__rx_bit_area->size_in_word = 0;
	__rx_bit_area->actual_size_in_word = 0;
	__rx_bit_area->refresh_size_in_word = 0;
	__rx_bit_area->offset_in_word = 0;

	if(__rx_block_area->objects){
//		__ALIGNED_FREE(__rx_block_area->objects);
//		operator delete[](__rx_block_area->objects, std::align_val_t{__rx_block_area->align});
		delete[] __rx_block_area->objects;
		__rx_block_area->objects = nullptr;
	}
	__rx_block_area->ids.clear();
	__rx_block_area->names.clear();
	__rx_block_area->lock = nullptr;
	__rx_block_area->size_in_word = 0;
	__rx_block_area->actual_size_in_word = 0;
	__rx_block_area->refresh_size_in_word = 0;
	__rx_block_area->offset_in_word = 0;

	__intlk_logics.clear();
	__intlk_logics.shrink_to_fit();
	__intlk_logic_states.clear();
	__intlk_logic_states.shrink_to_fit();

	__reserved_pdo_ids.clear();
}

void pdo_manager::__data_type_info(const char* name, uint32_t &size_in_bit, DEVICE_SIDE_DATA_TYPE_T &data_type) noexcept
{
	auto ret = __pdo_type_info_metas.find(name);
	if(ret != __pdo_type_info_metas.end())
	{
		size_in_bit = std::get<0>(ret->second);
		data_type = std::get<1>(ret->second);
	}
	else
	{
		size_in_bit = 0;
		data_type = DEVICE_SIDE_DATA_TYPE_T::NONE;
	}
}

RESERVED_PDO_KEY_T pdo_manager::__reserved_pdo_key(const char* name, PDO_AREA_T area, uint32_t size, DEVICE_SIDE_DATA_TYPE_T type) noexcept
{
	auto iter = __reserved_pdo_metas.find(name);
	if(iter != __reserved_pdo_metas.end() && iter->second.type == type && iter->second.area == area && iter->second.size == size)
		return iter->second.key;
	else
		return RESERVED_PDO_KEY_T::NOT_A_MANAGER_RESERVED_PDO_KEY;
}

void pdo_manager::__pdo_info(PDO_AREA_T area, const xml_node &node, std::string &name, uint32_t &idx, uint32_t &size_in_bit, DEVICE_SIDE_DATA_TYPE_T &data_type, RESERVED_PDO_KEY_T &key)
{
	idx = NOT_A_VALID_OBJECT_INDEX;
	size_in_bit = 0;
	data_type = DEVICE_SIDE_DATA_TYPE_T::NONE;
	try
	{
		idx = node.text().as_uint(NOT_A_VALID_OBJECT_INDEX);
		if(idx == NOT_A_VALID_OBJECT_INDEX)
		{
			auto temp = fmt::format("Unable to convert the text into a valid PDO ID:\nAR={} ID={}", (uint16_t)area,  node.text().get());
			throw orbment_ex(error_classification_t::orbment, PDO_INVALID_OBJECT_INDEX, temp);
		}
		__object_index_set.set("ObjectIndex", node.text().get());
		xml_node objectNameNode = __io_list_doc.select_node(*__variable_name_query).node();
		if(objectNameNode.type() == node_element)
		{
			__variable_name_set.set("VariableName", objectNameNode.text().get());
			xml_node objectTypeNode = __variable_catalogue_doc.select_node(*__variable_data_type_query).node();

			if(objectTypeNode.type() == node_element)
			{
				__data_type_info(objectTypeNode.text().get(), size_in_bit, data_type);
				if(size_in_bit == 0)
				{
					auto temp = fmt::format("The data type of the variable is not supported:\nAR={} ID={}", (uint16_t)area,  node.text().get());
					throw orbment_ex(error_classification_t::orbment, PDO_UNSUPPORTED_VARIABLE_TYPE, temp);
				}
				key = __reserved_pdo_key(objectNameNode.text().get(), area, size_in_bit, data_type);
				name = objectNameNode.text().get();
			}
			else
			{;
				auto temp = fmt::format("Unable to find the variable with the specified NAME:\nAR={} ID={} NA={}", (uint16_t)area,  node.text().get(), objectNameNode.text().get());
				throw orbment_ex(error_classification_t::orbment, PDO_VARIABLE_NOT_FOUND_IN_CAT, temp);
			}
		}
		else
		{
			auto temp = fmt::format("Unable to find the object with the specified ID:\nAR={} ID={}", (uint16_t)area, node.text().get());
			throw orbment_ex(error_classification_t::orbment, PDO_NO_OBJECT_WITH_S_ID, temp);
		}
	}
	catch (xpath_exception& e)
	{
		throw pugixml_ex(e.what());
	}
}

void pdo_manager::__init_bit_area(const xml_node &node, PDO_AREA_T area)
{
	PDO_MAPPING_T *pArea = &__pdo_areas[(uint16_t)area];
	RESERVED_PDO_KEY_T key;
	std::string name;
	try
	{
		if(node.type() == node_element)
		{
			pArea->offset_in_word = node.attribute("WordOffset").as_uint();
			pArea->size_in_word = node.attribute("WordSize").as_uint();
			uint32_t totalBit = 0, sizeInBit, objectIndex;
			PDO_INDEX_T index;

			for (xml_node o = node.first_child(); o; o = o.next_sibling())
			{
				if (o.type() != node_element || strcmp(o.name(), "Index") != 0)
					throw orbment_ex(error_classification_t::orbment, PDO_INVALID_OBJECT_NODE);

				__pdo_info(area, o, name, objectIndex, sizeInBit, index.variable_data_type, key);
				if(pArea->ids.find(objectIndex) != pArea->ids.end())
				{
					auto temp = fmt::format("Find multiple PDOs with the specified ID:\nAR={}, ID=0x{:08x} NA={} DT={}",
							(uint16_t)area, objectIndex, name, (uint32_t)index.variable_data_type);
					throw orbment_ex(error_classification_t::orbment, PDO_DUPLICATED_OBJECT_INDEX, temp);
				}
				if(sizeInBit == 1 && index.variable_data_type == DEVICE_SIDE_DATA_TYPE_T::BIT)
				{
					index.offset_in_bit = totalBit;
					pArea->ids[objectIndex] = index;
					pArea->names[name].push_back(objectIndex);
					if(key != RESERVED_PDO_KEY_T::NOT_A_MANAGER_RESERVED_PDO_KEY && index.offset_in_bit % 16 == 0)
						__reserved_pdo_ids[key] = index;
					totalBit += sizeInBit;
				}
				else
				{
					auto temp = fmt::format("This area can only store variables of the BIT type:\nAR={} ID=0x{:08x} NA={} DT={}",
							(uint16_t)area, objectIndex, name, (uint32_t)index.variable_data_type);
					throw orbment_ex(error_classification_t::orbment, PDO_INCOMPATIBLE_VARIABLE_TYPE, temp);
				}
			}

			pArea->actual_size_in_word = (totalBit/16 + (totalBit%16 == 0 ?0:1));
			pArea->refresh_size_in_word = pArea->actual_size_in_word;
			if(pArea->size_in_word >= pArea->actual_size_in_word)
			{
				pArea->objects = new uint16_t[pArea->actual_size_in_word];
				memset(pArea->objects, 0, 2*pArea->actual_size_in_word);
				if(area == PDO_AREA_T::RX_BIT)
				{
					pArea->work_space = new uint16_t[pArea->actual_size_in_word];
					memset(pArea->work_space, 0, 2*pArea->actual_size_in_word);
				}
				else
					pArea->work_space = nullptr;
			}
			else
				throw orbment_ex(error_classification_t::orbment, PDO_INSUFFICIENT_AREA_SIZE);
		}
		else
			throw orbment_ex(error_classification_t::orbment, PDO_INVALID_AREA_NODE);
	}
	catch(...)
	{
		throw;
	}
}

void pdo_manager::__init_blk_area(const xml_node &node, PDO_AREA_T area)
{
	PDO_MAPPING_T *pArea = &__pdo_areas[(uint16_t)area];
	RESERVED_PDO_KEY_T key;
	std::string name;
	size_t align = 2;
	try
	{
		if(node.type() == node_element)
		{
			pArea->offset_in_word = node.attribute("WordOffset").as_uint();
			pArea->size_in_word = node.attribute("WordSize").as_uint();
			uint32_t sizeInByte = 0, sizeInBit, objectIndex;
			PDO_INDEX_T index;

			for (xml_node o = node.first_child(); o; o = o.next_sibling())
			{
				if (o.type() != node_element || strcmp(o.name(), "Index") != 0)
					throw orbment_ex(error_classification_t::orbment, PDO_INVALID_OBJECT_NODE);

				__pdo_info(area, o, name, objectIndex, sizeInBit, index.variable_data_type, key);
				if(pArea->ids.find(objectIndex) != pArea->ids.end())
				{
					auto temp = fmt::format("Find multiple PDOs with the specified ID:\nAR={}, ID=0x{:08x} NA={} DT={}",
							(uint16_t)area, objectIndex, name, (uint32_t)index.variable_data_type);
					throw orbment_ex(error_classification_t::orbment, PDO_DUPLICATED_OBJECT_INDEX, temp);
				}
				if(sizeInBit == 1 || index.variable_data_type == DEVICE_SIDE_DATA_TYPE_T::BIT)
				{
					auto temp = fmt::format("This area can only store variables of the nBIT type:\nAR={} ID=0x{:08x} NA={} DT={}",
							(uint16_t)area, objectIndex, name, (uint32_t)index.variable_data_type);
					throw orbment_ex(error_classification_t::orbment, PDO_INCOMPATIBLE_VARIABLE_TYPE, temp);
				}

				if(device_io_helper::data_align_in_byte(index.variable_data_type) > align)
					align = device_io_helper::data_align_in_byte(index.variable_data_type);

				if(sizeInByte%device_io_helper::data_align_in_byte(index.variable_data_type) != 0)
					sizeInByte += device_io_helper::data_align_in_byte(index.variable_data_type) -
									(sizeInByte)%device_io_helper::data_align_in_byte(index.variable_data_type);

				index.offset_in_bit = sizeInByte*8;
				pArea->ids[objectIndex] = index;
				pArea->names[name].push_back(objectIndex);
				if(key != RESERVED_PDO_KEY_T::NOT_A_MANAGER_RESERVED_PDO_KEY && index.offset_in_bit % 16 == 0)
					__reserved_pdo_ids[key] = index;
				sizeInByte += (sizeInBit/8 + (sizeInBit%8 == 0 ?0:1));
			}

			pArea->actual_size_in_word = sizeInByte/2 + sizeInByte%2;
			pArea->refresh_size_in_word = pArea->actual_size_in_word;
			if(pArea->size_in_word >= pArea->actual_size_in_word)
			{
				pArea->align = align > __STDCPP_DEFAULT_NEW_ALIGNMENT__  ? align : __STDCPP_DEFAULT_NEW_ALIGNMENT__;
//				pArea->objects = (uint16_t*)__ALIGNED_MALLOC(pArea->actual_size_in_word*2, align);//new R2H_UINT16[pArea->actual_size_in_word];
				pArea->objects = new(std::align_val_t{pArea->align}) uint16_t[pArea->actual_size_in_word];
				if(pArea->objects == nullptr)
					throw orbment_ex(error_classification_t::orbment, PDO_OUT_OF_RAM_RESOURCE);
				memset(pArea->objects, 0, 2*pArea->actual_size_in_word);
			}
			else
				throw orbment_ex(error_classification_t::orbment, PDO_INSUFFICIENT_AREA_SIZE);
		}
		else
			throw orbment_ex(error_classification_t::orbment, PDO_INVALID_AREA_NODE);
	}
	catch(...)
	{
		throw;
	}
}

void pdo_manager::__init_intlk_logics(const xml_node &node)
{
	std::shared_ptr<pdo_intlk_target> target_ptr = nullptr;
	std::shared_ptr<pdo_intlk_element> element_ptr = nullptr;
	std::shared_ptr<pdo_intlk_logic> logic_ptr = nullptr;
	try
	{
		if(node.type() == node_element)
		{
			__intlk_ignore_mask = (PDO_INTLK_ATTRIBUTE_T)(node.attribute("IgnoredAttribute").as_uint());
			for (xml_node o = node.first_child(); o; o = o.next_sibling())
			{
				if (o.type() != node_element || strcmp(o.name(), "Interlock") != 0)
					throw orbment_ex(error_classification_t::orbment, PDO_INVALID_INTLK_NODE);

				for(xml_node t = o.first_child(); t; t = t.next_sibling())
				{
					if(strcmp(t.name(), "Target") == 0)
					{
						if(target_ptr)
							target_ptr = nullptr;
						target_ptr = std::make_shared<pdo_intlk_target>(__rx_bit_area->objects);
						__init_interlock_target(t, target_ptr);
					}else if(strcmp(t.name(), "Statement") == 0)
					{
						if(element_ptr)
							element_ptr = nullptr;
						element_ptr = __init_interlock_statement(t.first_child(), nullptr);
					}
				}
				if(target_ptr && element_ptr && element_ptr->type() == INTLK_LOGIC_ELEMENT_TYPE_T::EXPRESSION)
				{
					logic_ptr = std::make_shared<pdo_intlk_logic>(o.attribute("Attr").as_uint(), target_ptr, std::static_pointer_cast<pdo_intlk_expr>(element_ptr));
					target_ptr = nullptr;
					element_ptr = nullptr;
					__intlk_logics.push_back(logic_ptr);
					__intlk_logic_states.push_back(false);
					logic_ptr = nullptr;
				}
				else
					throw orbment_ex(error_classification_t::orbment, PDO_INVALID_INTK_LOGIC_EXPR);
			}
		}
		else
			throw orbment_ex(error_classification_t::orbment, PDO_INVALID_INTLKS_NODE);
	}
	catch(...)
	{
		throw;
	}
}

void pdo_manager::__init_interlock_target(const xml_node &node, std::shared_ptr<pdo_intlk_target> &target)
{
	try
	{
		if(node.type() != node_element)
			throw orbment_ex(error_classification_t::orbment, PDO_INVALID_INTK_TARGET_NODE);
		for (xml_node o = node.first_child(); o; o = o.next_sibling())
		{
			if (o.type() != node_element || strcmp(o.name(), "Index") != 0)
				throw orbment_ex(error_classification_t::orbment, PDO_INVALID_OBJECT_NODE);
			uint32_t objectIndex = o.text().as_uint(NOT_A_VALID_OBJECT_INDEX);
			auto iter = __rx_bit_area->ids.find(objectIndex);
			if(iter != __rx_bit_area->ids.end())
			{
				target->target_bits().push_back(iter->second.offset_in_bit);
				continue;
			}
			auto temp = fmt::format("Unable to find the pdo with the specified ID in rx_bit_area:\nAR=Intlk ID={}",  o.text().get());
			throw orbment_ex(error_classification_t::orbment, PDO_NO_PDO_WITH_S_ID, temp);
		}
	}
	catch(...)
	{
		throw;
	}
}

std::shared_ptr<pdo_intlk_element> pdo_manager::__init_interlock_statement(const xml_node &node, const std::shared_ptr<pdo_intlk_expr> &root)
{
	std::shared_ptr<pdo_intlk_expr> expr = nullptr;
	std::shared_ptr<pdo_intlk_element> inner = nullptr;
	try
	{
		if(node.type() != node_element)
			throw orbment_ex(error_classification_t::orbment, PDO_INVALID_INTK_STATEMENT_NODE);

		xml_node innerNode;
		if(root != nullptr)
		{
			if(root->layer() == __max_nesting_level_of_logic)
				throw orbment_ex(error_classification_t::orbment, PDO_INTK_LOGIC_LAYER_OUT_OF_RANGE);
		}
		if(strcmp(node.name(), "Index") == 0)
		{
			if(root == nullptr)
				throw orbment_ex(error_classification_t::orbment, PDO_INVALID_INTK_LOGIC_EXPR);
			uint32_t objectIndex = node.text().as_uint(NOT_A_VALID_OBJECT_INDEX);
			auto iter = __tx_bit_area->ids.find(objectIndex);
			if(iter != __tx_bit_area->ids.end())
				return std::make_shared<pdo_intlk_operand>(__tx_bit_area->objects, iter->second.offset_in_bit, root);
			else
			{
				iter = __rx_bit_area->ids.find(objectIndex);
				if(iter != __rx_bit_area->ids.end())
					return std::make_shared<pdo_intlk_operand>(__rx_bit_area->objects, iter->second.offset_in_bit, root);
			}
			auto temp = fmt::format("Unable to find the pdo with the specified ID in tx_bit_area and rx_bit_area:\nAR=Intlk ID={}", node.text().get());
			throw orbment_ex(error_classification_t::orbment, PDO_NO_PDO_WITH_S_ID, temp);
		}else if(strcmp(node.name(), "NOT") == 0)
		{
			expr = std::make_shared<pdo_intlk_expr>(INTLK_LOGIC_OPERATOR_T::NOT, root);
			for(innerNode = node.first_child(); innerNode; innerNode = innerNode.next_sibling())
			{
				inner = __init_interlock_statement(innerNode, expr);
				if(expr->logic_elements().size() == 0)
				{
					expr->logic_elements().push_back(inner);
					inner = nullptr;
				}
				else
					throw orbment_ex(error_classification_t::orbment, PDO_INVALID_INTK_LOGIC_EXPR);
			}
			return expr;
		}else if(strcmp(node.name(), "AND") == 0)
		{
			expr = std::make_shared<pdo_intlk_expr>(INTLK_LOGIC_OPERATOR_T::AND, root);
			for(innerNode = node.first_child(); innerNode; innerNode = innerNode.next_sibling())
			{
				inner = __init_interlock_statement(innerNode, expr);
				expr->logic_elements().push_back(inner);
				inner = nullptr;
			}
			return expr;
		}else if(strcmp(node.name(), "OR") == 0)
		{
			expr = std::make_shared<pdo_intlk_expr>(INTLK_LOGIC_OPERATOR_T::OR, root);
			for(innerNode = node.first_child(); innerNode; innerNode = innerNode.next_sibling())
			{
				inner = __init_interlock_statement(innerNode, expr);
				expr->logic_elements().push_back(inner);
				inner = nullptr;
			}
			return expr;
		}else if(strcmp(node.name(), "NAND") == 0)
		{
			expr = std::make_shared<pdo_intlk_expr>(INTLK_LOGIC_OPERATOR_T::NAND, root);
			for(innerNode = node.first_child(); innerNode; innerNode = innerNode.next_sibling())
			{
				inner = __init_interlock_statement(innerNode, expr);
				expr->logic_elements().push_back(inner);
				inner = nullptr;
			}
			return expr;
		}else if(strcmp(node.name(), "NOR") == 0)
		{
			expr = std::make_shared<pdo_intlk_expr>(INTLK_LOGIC_OPERATOR_T::NOR, root);
			for(innerNode = node.first_child(); innerNode; innerNode = innerNode.next_sibling())
			{
				inner = __init_interlock_statement(innerNode, expr);
				expr->logic_elements().push_back(inner);
				inner = nullptr;
			}
			return expr;
		}else if(strcmp(node.name(), "XOR") == 0)
		{
			expr = std::make_shared<pdo_intlk_expr>(INTLK_LOGIC_OPERATOR_T::XOR, root);
			for(innerNode = node.first_child(); innerNode; innerNode = innerNode.next_sibling())
			{
				inner = __init_interlock_statement(innerNode, expr);
				expr->logic_elements().push_back(inner);
				inner = nullptr;
			}
			return expr;
		}
		else
			return nullptr;

	}
	catch(...)
	{
		throw;
	}
}

void pdo_manager::__activate_features(ORBMENT_FUNCTION_MASK_T funcs) noexcept
{
	auto iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_VARIABLE_CATALOGUE_MD5_HASH);
	if(iter != __reserved_pdo_ids.end())
	{
		uint8_t *pData = (uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC].objects) + iter->second.offset_in_bit/8;
		memcpy(pData, &__variable_catalogue_file_md5_hash, sizeof(MD5_HASH));
	}

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_IO_LIST_MD5_HASH);
	if(iter != __reserved_pdo_ids.end())
	{
		uint8_t *pData = (uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC].objects) + iter->second.offset_in_bit/8;
		memcpy(pData, &__io_list_file_md5_hash, sizeof(MD5_HASH));
	}

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_CONTROLLER_HEARTBEAT_COUNTER);
	if(iter != __reserved_pdo_ids.end())
	{
		__controller_heartbeat_counter_unsafe_ptr = (uint32_t*)((uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC].objects) + iter->second.offset_in_bit/8);
		*__controller_heartbeat_counter_unsafe_ptr = 0;
	}
	else
	{
		__controller_heartbeat_counter_unsafe_ptr = nullptr;
	}

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::CTRL_HOST_HEARTBEAT_COUNTER);
	if(iter != __reserved_pdo_ids.end())
	{
		__host_heartbeat_counter_unsafe_ptr = (uint32_t*)((uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::RX_CONTROL].objects) + iter->second.offset_in_bit/8);
		*__host_heartbeat_counter_unsafe_ptr = 0;
	}
	else
	{
		__host_heartbeat_counter_unsafe_ptr = nullptr;
	}

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_HOST_WATCHDOG_TRIGGER);
	if(iter != __reserved_pdo_ids.end())
	{
		__host_watchdog_trigger_unsafe_ptr = (uint16_t*)((uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC].objects) + iter->second.offset_in_bit/8);
		*__host_watchdog_trigger_unsafe_ptr = 0;
	}
	else
	{
		__host_watchdog_trigger_unsafe_ptr = nullptr;
	}

	__rx_pdo_import_sync = false;
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RX_HANDSHAKE_WORD_FOR_CONTROLLER);
	if(iter != __reserved_pdo_ids.end())
	{
		__rx_controller_handshake_offset = __tx_diagnostic_area->offset_in_word + iter->second.offset_in_bit/16;
		__rx_controller_handshake_unsafe_ptr = __tx_diagnostic_area->objects + iter->second.offset_in_bit/16;
		iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::CTRL_RX_HANDSHAKE_WORD_FOR_HOST);
		if(iter != __reserved_pdo_ids.end())
		{
			__rx_host_handshake_offset = __rx_control_area->offset_in_word + iter->second.offset_in_bit/16;
			__rx_host_handshake_unsafe_ptr = __rx_control_area->objects + iter->second.offset_in_bit/16;
			__rx_pdo_import_sync = true;
		}
	}

	__tx_pdo_export_sync = false;
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_TX_HANDSHAKE_WORD_FOR_CONTROLLER);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_controller_handshake_offset = __tx_diagnostic_area->offset_in_word + iter->second.offset_in_bit/16;
		__tx_controller_handshake_unsafe_ptr = __tx_diagnostic_area->objects + iter->second.offset_in_bit/16;
		iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::CTRL_TX_HANDSHAKE_WORD_FOR_HOST);
		if(iter != __reserved_pdo_ids.end())
		{
			__tx_host_handshake_offset = __rx_control_area->offset_in_word + iter->second.offset_in_bit/16;
			__tx_host_handshake_unsafe_ptr = __rx_control_area->objects + iter->second.offset_in_bit/16;
			__tx_pdo_export_sync = true;
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Recipe Engine
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	__recipe_engine_ready = false;
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::CTRL_RECIPE_ENGINE_CONTROL_REQUEST);
	if(iter != __reserved_pdo_ids.end())
	{
		__rx_recipe_engine_control_request_unsafe_ptr = (uint32_t*)((uint8_t*)__rx_control_area->objects + iter->second.offset_in_bit/8);
		*__rx_recipe_engine_control_request_unsafe_ptr = 0;
	}
	else
		__rx_recipe_engine_control_request_unsafe_ptr = 0;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::CTRL_RECIPE_ENGINE_INITIAL_STEP);
	if(iter != __reserved_pdo_ids.end())
	{
		__rx_recipe_engine_initial_step_unsafe_ptr = (uint32_t*)((uint8_t*)__rx_control_area->objects + iter->second.offset_in_bit/8);
		*__rx_recipe_engine_initial_step_unsafe_ptr = 0;
	}
	else
		__rx_recipe_engine_initial_step_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_CONTROL_RESPONSE);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_control_response_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_control_response_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_control_response_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_CONTROL_RESULT);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_control_result_unsafe_ptr = (int32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_control_result_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_control_result_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_MILLISECOND_TICK);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_millisecond_tick_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_millisecond_tick_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_millisecond_tick_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_CURRENT_STEP_ID);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_current_step_id_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_current_step_id_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_current_step_id_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_CURRENT_STEP_ALIAS);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_current_step_alias_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_current_step_alias_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_current_step_alias_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_STATE);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_state_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_state_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_state_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_USER_RETURN_CODE);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_user_return_unsafe_ptr = (int32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_user_return_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_user_return_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_STEP_BEGIN_POINT);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_step_begin_point_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_step_begin_point_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_step_begin_point_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_STEP_DURATION_TIME);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_step_duration_time_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_step_duration_time_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_step_duration_time_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_EX_MILLISECOND_TICK);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_ex_millisecond_tick_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_ex_millisecond_tick_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_ex_millisecond_tick_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_EX_STEP_ID);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_ex_step_id_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_ex_step_id_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_ex_step_id_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_EX_STEP_ALIAS);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_ex_step_alias_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_ex_step_alias_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_ex_step_alias_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_EX_STEP_BEGIN_POINT);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_ex_step_begin_point_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_ex_step_begin_point_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_ex_step_begin_point_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_RECIPE_ENGINE_EX_STEP_DURATION_TIME);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_recipe_engine_ex_step_duration_time_unsafe_ptr = (uint32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_recipe_engine_ex_step_duration_time_unsafe_ptr = 0;
	}
	else
		__tx_recipe_engine_ex_step_duration_time_unsafe_ptr = nullptr;

	__recipe_engine_ready = funcs.rt_rcp == 1 &&
							__rx_recipe_engine_control_request_unsafe_ptr &&
							__rx_recipe_engine_initial_step_unsafe_ptr &&
							__tx_recipe_engine_control_response_unsafe_ptr &&
							__tx_recipe_engine_control_result_unsafe_ptr &&
							__tx_recipe_engine_millisecond_tick_unsafe_ptr &&
							__tx_recipe_engine_current_step_id_unsafe_ptr &&
							__tx_recipe_engine_current_step_alias_unsafe_ptr &&
							__tx_recipe_engine_state_unsafe_ptr &&
							__tx_recipe_engine_user_return_unsafe_ptr &&
							__tx_recipe_engine_step_begin_point_unsafe_ptr &&
							__tx_recipe_engine_step_duration_time_unsafe_ptr &&
							__tx_recipe_engine_ex_millisecond_tick_unsafe_ptr &&
							__tx_recipe_engine_ex_step_id_unsafe_ptr &&
							__tx_recipe_engine_ex_step_alias_unsafe_ptr &&
							__tx_recipe_engine_ex_step_begin_point_unsafe_ptr &&
							__tx_recipe_engine_ex_step_duration_time_unsafe_ptr;
	__recipe_engine_activated = false;

	//DAQ Service
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::CTRL_ACTIVATE_DAQ_SERVICE);
	if(iter != __reserved_pdo_ids.end())
	{
		__rx_activate_daq_service_unsafe_ptr = (uint16_t*)((uint8_t*)__rx_control_area->objects + iter->second.offset_in_bit/8);
		*__rx_activate_daq_service_unsafe_ptr = 0;
	}
	else
		__rx_activate_daq_service_unsafe_ptr = nullptr;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_DAQ_SERVICE_STATUS);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_daq_service_status_unsafe_ptr = (uint16_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_daq_service_status_unsafe_ptr = 0;
	}
	else
		__tx_daq_service_status_unsafe_ptr = nullptr;

	//Activated Interlock
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_ACTIVATED_INTLK);
	if(iter != __reserved_pdo_ids.end())
	{
		__tx_activated_interlock_unsafe_ptr = (int32_t*)((uint8_t*)__tx_diagnostic_area->objects + iter->second.offset_in_bit/8);
		*__tx_activated_interlock_unsafe_ptr = -1;
	}
	else
		__tx_activated_interlock_unsafe_ptr = nullptr;

	//Customized refresh range
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_DELIMITER);
	if(iter != __reserved_pdo_ids.end())
		__tx_diagnostic_area->refresh_size_in_word = iter->second.offset_in_bit / 16;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::CTRL_DELIMITER);
	if(iter != __reserved_pdo_ids.end())
		__rx_control_area->refresh_size_in_word = iter->second.offset_in_bit / 16;

	//performance
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_CONTROLLER_SMP_SCAN_PERIOD);
	if(iter != __reserved_pdo_ids.end())
	{
		__controller_smp_io_scan_period_unsafe_ptr = (uint32_t*)((uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC].objects) + iter->second.offset_in_bit/8);
		*__controller_smp_io_scan_period_unsafe_ptr = 0;
	}
	else
	{
		__controller_smp_io_scan_period_unsafe_ptr = nullptr;
	}
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_CONTROLLER_MAX_SCAN_PERIOD);
	if(iter != __reserved_pdo_ids.end())
	{
		__controller_max_io_scan_period_unsafe_ptr = (uint32_t*)((uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC].objects) + iter->second.offset_in_bit/8);
		*__controller_max_io_scan_period_unsafe_ptr = 0;
	}
	else
	{
		__controller_max_io_scan_period_unsafe_ptr = nullptr;
	}
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_CONTROLLER_MIN_SCAN_PERIOD);
	if(iter != __reserved_pdo_ids.end())
	{
		__controller_min_io_scan_period_unsafe_ptr = (uint32_t*)((uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC].objects) + iter->second.offset_in_bit/8);
		*__controller_min_io_scan_period_unsafe_ptr = 0;
	}
	else
	{
		__controller_min_io_scan_period_unsafe_ptr = nullptr;
	}
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_CONTROLLER_SMP_SCAN_DUTY);
	if(iter != __reserved_pdo_ids.end())
	{
		__controller_smp_io_scan_duty_unsafe_ptr = (uint32_t*)((uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC].objects) + iter->second.offset_in_bit/8);
		*__controller_smp_io_scan_duty_unsafe_ptr = 0;
	}
	else
	{
		__controller_smp_io_scan_duty_unsafe_ptr = nullptr;
	}
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_CONTROLLER_MAX_SCAN_DUTY);
	if(iter != __reserved_pdo_ids.end())
	{
		__controller_max_io_scan_duty_unsafe_ptr = (uint32_t*)((uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC].objects) + iter->second.offset_in_bit/8);
		*__controller_max_io_scan_duty_unsafe_ptr = 0;
	}
	else
	{
		__controller_max_io_scan_duty_unsafe_ptr = nullptr;
	}
	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_CONTROLLER_MIN_SCAN_DUTY);
	if(iter != __reserved_pdo_ids.end())
	{
		__controller_min_io_scan_duty_unsafe_ptr = (uint32_t*)((uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC].objects) + iter->second.offset_in_bit/8);
		*__controller_min_io_scan_duty_unsafe_ptr = 0;
	}
	else
	{
		__controller_min_io_scan_duty_unsafe_ptr = nullptr;
	}

	//Features
	__features.raw_features_dword = 0;
	__features.pdo_manager_activated = 1;
	__features.version_info_valid = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_ORBMENT_VERSION_INFO) != __reserved_pdo_ids.end() &&
									__reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_ORBMENT_REVISION_INFO) != __reserved_pdo_ids.end() &&
									__reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_ORBMENT_BUILD_INFO) != __reserved_pdo_ids.end();
	__features.host_heartbeat_counter = __host_heartbeat_counter_unsafe_ptr != 0 && __host_watchdog_trigger_unsafe_ptr != 0;
	__features.controller_heatbeat_counter = __controller_heartbeat_counter_unsafe_ptr != 0;
	__features.variable_catalogue_hash = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_VARIABLE_CATALOGUE_MD5_HASH) != __reserved_pdo_ids.end();
	__features.io_list_hash = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_IO_LIST_MD5_HASH) != __reserved_pdo_ids.end();
	__features.task_user_parameters_hash = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_TASK_USER_PARAMETERS_MD5_HASH) != __reserved_pdo_ids.end();
	__features.sync_rx_pdo_import = __rx_pdo_import_sync;
	__features.sync_tx_pdo_export = __tx_pdo_export_sync;
	__features.recipe_engine_ready = __recipe_engine_ready;
	__features.daq_service_ready = funcs.rt_daq == 1 &&__rx_activate_daq_service_unsafe_ptr != 0 && __tx_daq_service_status_unsafe_ptr != 0;
	__features.activated_interlock = __tx_activated_interlock_unsafe_ptr != 0;
	__features.diag_delimiter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_DELIMITER) != __reserved_pdo_ids.end();
	__features.ctrl_delimiter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::CTRL_DELIMITER) != __reserved_pdo_ids.end();
	__features.sys_performance_valid = __controller_smp_io_scan_period_unsafe_ptr != 0 && __controller_max_io_scan_period_unsafe_ptr != 0 && __controller_min_io_scan_period_unsafe_ptr != 0 &&
			__controller_smp_io_scan_duty_unsafe_ptr != 0 && __controller_max_io_scan_duty_unsafe_ptr != 0 && __controller_min_io_scan_duty_unsafe_ptr != 0;

	iter = __reserved_pdo_ids.find(RESERVED_PDO_KEY_T::DIAG_ORBMENT_FEATURES);
	if(iter != __reserved_pdo_ids.end())
	{
		uint8_t *pData = (uint8_t*)(__pdo_areas[(uint16_t)PDO_AREA_T::TX_DIAGNOSTIC].objects) + iter->second.offset_in_bit/8;
		memcpy(pData, &__features, sizeof(__features));
	}
}

void pdo_manager::__init_file_hash(const char* variable_catalogue, const char* io_list)
{
	uint8_t buffer[1024];
	size_t readSize = 0;

	Md5Initialise(&__file_md5_context);

	FILE* fd = fopen(variable_catalogue, "rb");
	if(fd == 0)
		throw orbment_ex(error_classification_t::orbment, PDO_CATALOGUE_NOT_FOUND);
	do
	{
		readSize = fread(buffer, 1, sizeof(buffer), fd);
		Md5Update(&__file_md5_context, buffer, readSize);
	}while(readSize != 0);
	fclose(fd);

	Md5Finalise(&__file_md5_context, &__variable_catalogue_file_md5_hash);


	Md5Initialise(&__file_md5_context);

	fd = fopen(io_list, "rb");
	if(fd == 0)
		throw orbment_ex(error_classification_t::orbment, PDO_IO_LIST_NOT_FOUND);
	do
	{
		readSize = fread(buffer, 1, sizeof(buffer), fd);
		Md5Update(&__file_md5_context, buffer, readSize);
	}while(readSize != 0);
	fclose(fd);

	Md5Finalise(&__file_md5_context, &__io_list_file_md5_hash);
}

//void* pdo_manager::__ALIGNED_MALLOC(size_t required_bytes, size_t alignment) noexcept
//{
//	void *p1;
//	void **p2;
//	size_t offset = alignment - 1 + sizeof(void*);
//	if((p1 = (void*)malloc(required_bytes + offset)) == nullptr)
//		return nullptr;
//	p2=(void**)(((size_t)(p1)+offset)&~(alignment-1));
//	p2[-1]=p1;
//	return p2;
//}
//
//void pdo_manager::__ALIGNED_FREE(void *p) noexcept
//{
//    void* p1 = ((void**)p)[-1];         // get the pointer to the buffer we allocated
//    free( p1 );
//}

void pdo_manager::__binding_area_to_device_io_helper(const xml_node &pdo_node, PDO_AREA_T area,
			const std::vector<std::shared_ptr<orb_devices::r_base_device>> &local_devices,
			const std::vector<std::shared_ptr<orb_peripheral::ip_base_device>> &remote_devices,
			std::vector<std::shared_ptr<device_io_helper>> &helpers)
{
	uint16_t nodeID, nodeAddress;
	uint32_t nodeSW;
	bool result = false;

	if(pdo_node.type() != node_element)
		throw orbment_ex(error_classification_t::orbment, PDO_INVALID_AREA_NODE);

	PDO_MAPPING_T *pArea = &__pdo_areas[(uint16_t)area];
	try
	{
//		for(auto iter = local_devices.begin(); iter != local_devices.end(); ++iter)
//			helpers[iter - local_devices.begin()]->set_side_band_rw_lock(&__tx_pdo_lock, &__rx_pdo_lock);
//		for(auto iter = remote_devices.begin(); iter != remote_devices.end(); ++iter)
//			helpers[local_devices.size() + (iter - remote_devices.begin())]->set_side_band_rw_lock(&__tx_pdo_lock, &__rx_pdo_lock);

		for (xml_node o = pdo_node.first_child(); o; o = o.next_sibling())
		{
			if (o.type() != node_element || strcmp(o.name(), "Index") != 0)
				throw orbment_ex(error_classification_t::orbment, PDO_INVALID_OBJECT_NODE);

			auto iter = pArea->ids.find(o.text().as_uint());
			PDO_INDEX_T pdoIndex = iter->second;
			__object_index_set.set("ObjectIndex", o.text().get());
			xml_node module = __io_list_doc.select_node(*__object_binding_module_query).node();
			xml_node channel = module.next_sibling();
			xml_node up = __io_list_doc.select_node(*__object_converter_up_scale_query).node();
			xml_node down = __io_list_doc.select_node(*__object_converter_down_scale_query).node();

			if(module.type() == node_element && channel.type() == node_element)
			{
				__module_reference_set.set("ModuleReferenceName", module.text().get());
				xml_node id = __io_list_doc.select_node(*__ext_module_id_query).node();
				xml_node sw = __io_list_doc.select_node(*__ext_module_sw_query).node();
				xml_node address = __io_list_doc.select_node(*__ext_module_address_query).node();
				if(id.type() == node_element && sw.type() == node_element && address.type() == node_element)
				{
					nodeID = id.text().as_uint();
					nodeSW = sw.text().as_uint();
					nodeAddress = address.text().as_uint();

					auto iter = __local_devices_lookup.find(nodeAddress);

					if(iter != __local_devices_lookup.end() &&
							(uint16_t)std::get<1>(iter->second)->device_model_identifier() == nodeID &&
							std::get<1>(iter->second)->get_device_switch() == nodeSW)
					{
						switch(area)
						{
						case PDO_AREA_T::TX_BIT:
							result = helpers[std::get<0>(iter->second)]->append_side_band_tx(
																	channel.name(), pdoIndex.variable_data_type,
																	channel.text().as_uint(),
																	pdoIndex.offset_in_bit%16,
																	up.text().as_double(), down.text().as_double(),
																	pArea->objects + pdoIndex.offset_in_bit/16);
							break;
						case PDO_AREA_T::TX_BLOCK:
						case PDO_AREA_T::TX_DIAGNOSTIC:
							result =helpers[std::get<0>(iter->second)]->append_side_band_tx(
																	channel.name(), pdoIndex.variable_data_type,
																	channel.text().as_uint(),
																	0, up.text().as_double(), down.text().as_double(),
																	(uint8_t*)(pArea->objects) + pdoIndex.offset_in_bit/8);
							break;
						case PDO_AREA_T::RX_BIT:
							result = helpers[std::get<0>(iter->second)]->append_side_band_rx(
																	channel.name(), pdoIndex.variable_data_type,
																	channel.text().as_uint(),
																	pdoIndex.offset_in_bit%16,
																	up.text().as_double(), down.text().as_double(),
																	pArea->objects + pdoIndex.offset_in_bit/16);
							break;
						case PDO_AREA_T::RX_BLOCK:
						case PDO_AREA_T::RX_CONTROL:
							result = helpers[std::get<0>(iter->second)]->append_side_band_rx(
																	channel.name(), pdoIndex.variable_data_type,
																	channel.text().as_uint(),
																	0, up.text().as_double(), down.text().as_double(),
																	(uint8_t*)(pArea->objects) + pdoIndex.offset_in_bit/8);
							break;
						default:
							result = false;
							break;
						}
						if(result == false)
						{
							auto temp = fmt::format("AR={} ID={} DT={} MD={} CH={}[{}][{},{}]",
									(uint16_t)area, o.text().get(), (uint32_t)pdoIndex.variable_data_type, module.text().get(), channel.name(), channel.text().get(), down.text().get(), up.text().get());
							throw orbment_ex(error_classification_t::orbment, PDO_UNSUPPORTED_IO_BINDING, temp);
						}
					}
					else
					{
						auto temp = fmt::format("AR={} MD={} ID={} SW={} AD={}", (uint16_t)area, module.text().get(), id.text().get(), sw.text().get(), address.text().get());
						throw orbment_ex(error_classification_t::orbment, PDO_BINDING_MODULE_DEV_NOT_FOUND, temp);
					}
				}
				else
				{
					id = __io_list_doc.select_node(*__eth_module_id_query).node();
					sw = __io_list_doc.select_node(*__eth_module_sw_query).node();
					xml_node ip = __io_list_doc.select_node(*__eth_module_ip_query).node();
					xml_node port = __io_list_doc.select_node(*__eth_module_port_query).node();
					if(id.type() == node_element && sw.type() == node_element &&
							ip.type() == node_element &&
							port.type() == node_element)
					{
						nodeID = id.text().as_uint();
						nodeSW = sw.text().as_uint();
						nodeAddress = port.text().as_uint();

						auto iter = __remote_devices_lookup.find(orb_utility::make_ip_port_address(ip.text().get(), nodeAddress));
						if(iter != __remote_devices_lookup.end() &&
								(uint16_t)std::get<1>(iter->second)->device_model_identifier() == nodeID &&
								std::get<1>(iter->second)->get_device_switch() == nodeSW)
						{
							switch(area)
							{
							case PDO_AREA_T::TX_BIT:
								result = helpers[std::get<0>(iter->second)]->append_side_band_tx(
																		channel.name(), pdoIndex.variable_data_type,
																		channel.text().as_uint(),
																		pdoIndex.offset_in_bit%16,
																		up.text().as_double(), down.text().as_double(),
																		pArea->objects + pdoIndex.offset_in_bit/16);
								break;
							case PDO_AREA_T::TX_BLOCK:
							case PDO_AREA_T::TX_DIAGNOSTIC:
								result = helpers[std::get<0>(iter->second)]->append_side_band_tx(
																		channel.name(), pdoIndex.variable_data_type,
																		channel.text().as_uint(),
																		0, up.text().as_double(), down.text().as_double(),
																		(uint8_t*)(pArea->objects) + pdoIndex.offset_in_bit/8);
								break;
							case PDO_AREA_T::RX_BIT:
								result = helpers[std::get<0>(iter->second)]->append_side_band_rx(
																		channel.name(), pdoIndex.variable_data_type,
																		channel.text().as_uint(),
																		pdoIndex.offset_in_bit%16,
																		up.text().as_double(), down.text().as_double(),
																		pArea->objects + pdoIndex.offset_in_bit/16);
								break;
							case PDO_AREA_T::RX_BLOCK:
							case PDO_AREA_T::RX_CONTROL:
								result = helpers[std::get<0>(iter->second)]->append_side_band_rx(
																		channel.name(), pdoIndex.variable_data_type,
																		channel.text().as_uint(),
																		0, up.text().as_double(), down.text().as_double(),
																		(uint8_t*)(pArea->objects) + pdoIndex.offset_in_bit/8);
								break;
							default:
								result = false;
								break;
							}

							if(result == false)
							{
								auto temp = fmt::format("AR={} ID={} DT={} MD={} CH={}[{}][{},{}]",
										(uint16_t)area, o.text().get(), (uint32_t)pdoIndex.variable_data_type, module.text().get(), channel.name(), channel.text().get(), down.text().get(), up.text().get());

								throw orbment_ex(error_classification_t::orbment, PDO_UNSUPPORTED_IO_BINDING, temp);
							}
						}
						else
						{
							auto temp = fmt::format("AR={} MD={} ID={} SW={} IP={}:{}", (uint16_t)area, module.text().get(), id.text().get(), sw.text().get(), ip.text().get(), port.text().get());
							throw orbment_ex(error_classification_t::orbment, PDO_BINDING_MODULE_DEV_NOT_FOUND, temp);
						}
					}
					else
					{
						auto temp = fmt::format("AR={} ID={} DT={} MD={} CH={}[{}][{},{}]",
								(uint16_t)area, o.text().get(),  (uint32_t)pdoIndex.variable_data_type, module.text().get(), channel.name(), channel.text().get(), down.text().get(), up.text().get());
						throw orbment_ex(error_classification_t::orbment, PDO_BINDING_MODULE_NAME_NOT_FOUND, temp);
					}
				}
			}
		}

	}
	catch (pugi::xpath_exception &e)
	{
		throw pugixml_ex(e.what());
	}
}

void pdo_manager::__import_rx_pdo(PDO_AREA_MASK_T mask, uint32_t us) noexcept
{
	if(mask.rx_control)
//		MXRL_ReadDevice(DevD, __rx_control_area->offset_in_word, __rx_control_area->refresh_size_in_word,
//				__rx_control_area->objects, __rx_control_area->refresh_size_in_word);
		__dev_d->batch_read_in_word(__rx_control_area->offset_in_word, __rx_control_area->refresh_size_in_word,
				__rx_control_area->objects, __rx_control_area->refresh_size_in_word);
	if(mask.rx_bit)
//		MXRL_ReadDevice(DevD, __rx_bit_area->offset_in_word, __rx_bit_area->refresh_size_in_word,
//				__rx_bit_area->objects, __rx_bit_area->refresh_size_in_word);
		__dev_d->batch_read_in_word(__rx_bit_area->offset_in_word, __rx_bit_area->refresh_size_in_word,
				__rx_bit_area->objects, __rx_bit_area->refresh_size_in_word);

	if(mask.rx_block)
//		MXRL_ReadDevice(DevD, __rx_block_area->offset_in_word, __rx_block_area->refresh_size_in_word,
//				__rx_block_area->objects, __rx_block_area->refresh_size_in_word);
		__dev_d->batch_read_in_word(__rx_block_area->offset_in_word, __rx_block_area->refresh_size_in_word,
				__rx_block_area->objects, __rx_block_area->refresh_size_in_word);
}

void pdo_manager::__export_rx_pdo(PDO_AREA_MASK_T mask, uint32_t us) noexcept
{
	if(mask.rx_bit)
//		MXRL_WriteDevice(DevD, __rx_bit_area->offset_in_word, __rx_bit_area->refresh_size_in_word,
//				__rx_bit_area->objects);
		__dev_d->batch_write_in_word(__rx_bit_area->offset_in_word, __rx_bit_area->refresh_size_in_word,
				__rx_bit_area->objects, __rx_bit_area->refresh_size_in_word);
	if(mask.rx_block)
//		MXRL_WriteDevice(DevD, __rx_block_area->offset_in_word, __rx_block_area->refresh_size_in_word,
//				__rx_block_area->objects);
		__dev_d->batch_write_in_word(__rx_block_area->offset_in_word, __rx_block_area->refresh_size_in_word,
				__rx_block_area->objects, __rx_block_area->refresh_size_in_word);
	if(mask.rx_control)
//		MXRL_WriteDevice(DevD, __rx_control_area->offset_in_word, __rx_control_area->refresh_size_in_word,
//				__rx_control_area->objects);
		__dev_d->batch_write_in_word( __rx_control_area->offset_in_word, __rx_control_area->refresh_size_in_word,
				__rx_control_area->objects, __rx_control_area->refresh_size_in_word);
}

void pdo_manager::__export_tx_pdo(PDO_AREA_MASK_T mask, uint32_t us, uint32_t period_smp, uint32_t period_max,uint32_t period_min, uint32_t duty_smp, uint32_t duty_max, uint32_t duty_min) noexcept
{
	if(__features.controller_heatbeat_counter)
		(*__controller_heartbeat_counter_unsafe_ptr)++;
	if(__features.sys_performance_valid)
	{
		*__controller_smp_io_scan_period_unsafe_ptr = period_smp;
		*__controller_max_io_scan_period_unsafe_ptr = period_max;
		*__controller_min_io_scan_period_unsafe_ptr = period_min;
		*__controller_smp_io_scan_duty_unsafe_ptr = duty_smp;
		*__controller_max_io_scan_duty_unsafe_ptr = duty_max;
		*__controller_min_io_scan_duty_unsafe_ptr = duty_min;
	}

	if(mask.tx_bit)
//		MXRL_WriteDevice(DevD, __tx_bit_area->offset_in_word, __tx_bit_area->refresh_size_in_word,
//				__tx_bit_area->objects);
		__dev_d->batch_write_in_word(__tx_bit_area->offset_in_word, __tx_bit_area->refresh_size_in_word,
				__tx_bit_area->objects, __tx_bit_area->refresh_size_in_word);
	if(mask.tx_block)
//		MXRL_WriteDevice(DevD, __tx_block_area->offset_in_word, __tx_block_area->refresh_size_in_word,
//				__tx_block_area->objects);
		__dev_d->batch_write_in_word(__tx_block_area->offset_in_word, __tx_block_area->refresh_size_in_word,
				__tx_block_area->objects, __tx_block_area->refresh_size_in_word);
	if(mask.tx_diagnostic)
//		MXRL_WriteDevice(DevD, __tx_diagnostic_area->offset_in_word, __tx_diagnostic_area->refresh_size_in_word,
//				__tx_diagnostic_area->objects);
		__dev_d->batch_write_in_word(__tx_diagnostic_area->offset_in_word, __tx_diagnostic_area->refresh_size_in_word,
				__tx_diagnostic_area->objects, __tx_diagnostic_area->refresh_size_in_word);
}

}
