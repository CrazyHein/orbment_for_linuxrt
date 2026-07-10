/*
 * io_control.cpp
 *
 *  Created on: 2026年2月21日
 *      Author: r2h
 */
#include <sys/sysinfo.h>
#include <sys/timerfd.h>
#include <signal.h>
#include <limits>

#include <driver/driver.hpp>
#include <tools/tools.hpp>

#include "io_control.hpp"
#include "../orbment_constant_def.hpp"

#include "../device_helper/device_helpers.hpp"

namespace orb_main
{
io_control::io_control(const startup_parameters &param, const char* variable_catalogue, const char* io_list,
				LOCAL_DEVICE_INIT local_dev_init, REMOTE_DEVICE_INIT remote_dev_init, USER_IO_PRE_PROCESS io_pre_process, USER_IO_PROCESS io_process,
				CPU_SET io_scan_set, CPU_SET others_set, CPU_SET default_set, const std::shared_ptr<abstract_logger> &logger_ptr):
		__logger{logger_ptr}, __orbment_function{param.function_mask()},
		__cpu_configuration{param.cpu_configuration}, __io_scan_task_configuration{param.io_scan_task_configuration}, __dev_control_task_configuration{param.dev_control_task_configuration},
		__dlink_server_configuration{param.dlink_server_configuration}, __rlink_server_configuration{param.rlink_server_configuration}, __ilink_server_configuration(param.ilink_server_configuration),
		__slmp_server_configuration{param.slmp_server_configuration},
		__io_scan_task_timer_idx{param.io_scan_task_timer_idx()}, __device_control_task_timer_idx{param.dev_control_task_timer_idx()},
		_local_dev_init_routine{local_dev_init}, _remote_dev_init_routine{remote_dev_init}, _user_io_pre_process_routine{io_pre_process}, _user_io_process_routine{io_process}
{
	if(param.lic_passed() == false)
		throw orbment_ex(error_classification_t::orbment, VAILID_LIC_NOT_FOUND);

	__logger->async_regist_event(error_classification_t::orbment, 0, "io_control constructor", "License verification successful", false);
	auto temp = fmt::format("Authorized advanced functions: {}", param.function_mask().to_string());
	__logger->async_regist_event(error_classification_t::orbment, 0, "io_control constructor", temp, false);

	uint8_t *localprocessin{nullptr}, *localprocessout{nullptr};
#ifdef MXRL
	orb_devices::R_A_DEV_CHANNEL_MASK_T mask;
	mask.mask_value = 0xFF;
#endif

	if(io_scan_set != nullptr)
		io_scan_set(__io_scan_cpuset);
	else
		orb_utility::io_scan_cpu_set(__io_scan_cpuset);

	if(others_set != nullptr)
		others_set(__others_cpuset);
	else
		orb_utility::others_cpu_set(__others_cpuset);

	if(default_set != nullptr)
		default_set(__default_cpuset);
	else
		orb_utility::default_cpu_set(__default_cpuset);

	pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__others_cpuset);
	try
	{
		pthread_mutexattr_t  attr;
		pthread_mutexattr_init(&attr);
		pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
		pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

//		auto ret = pthread_mutex_init(&__device_io_scan_task_mutex, &attr);
//		if(ret != 0)
//		{
//			pthread_mutexattr_destroy(&attr);
//			throw posix_api_ex(ret, "Fail to initialize lock for device_io_scan_task.");
//		}
//		pthread_mutex_init(&__device_control_task_mutex, &attr);
//		if(ret != 0)
//		{
//			pthread_mutexattr_destroy(&attr);
//			throw posix_api_ex(ret, "Fail to initialize lock for device_control_task.");
//		}
//		pthread_mutexattr_destroy(&attr);

		auto ret = pthread_mutex_init(&__io_control_op_mutex, &attr);
		pthread_mutexattr_destroy(&attr);
		if(ret != 0)
		{
			throw posix_api_ex(ret, "Fail to initialize lock for io_control operation.");
		}


		__locals_ptr = std::make_shared<local_device_vector>();
		__locals_ptr->reserve(param.local_modules.size());
		__remotes_ptr = std::make_shared<remote_device_vector>();
		__remotes_ptr->reserve(param.remote_modules.size());

		orb_dlink::SEGMENT_SYS_INFO_T sysInfo{};
		strncpy(sysInfo.remote_system_info.name, ORBMENT_NAME, SYS_NAME_LENGTH - 1);
		sysInfo.remote_system_info.main_version = ORBMENT_MAIN_VERSION;
		sysInfo.remote_system_info.sub_version = ORBMENT_SUB_VERSION;
		sysInfo.remote_system_info.build_data = ORBMENT_BUILD_DATE;
		sysInfo.remote_system_info.user_io_size_in_byte = param.dlink_server_configuration.user_io_size_in_byte;
		sysInfo.remote_system_status.status_code = 0;
		__dl_sys_info_ptr = std::make_shared<orb_dlink::sys_info>(sysInfo);
		__sys_status_helper.bind_to_dLink_system_info_object(__dl_sys_info_ptr);

		orb_dlink::SEGMENT_DEVICE_IO_HEAD_T deviceIOHead{};
		deviceIOHead.quantity_of_devices = param.local_modules.size() + param.remote_modules.size();
		__dl_device_io_ptr = std::make_shared<orb_dlink::device_io>(deviceIOHead);

		orb_dlink::SEGMENT_TASK_INFO_HEAD_T taskInfohead;
		taskInfohead.quantity_of_tasks = NUM_OF_BUILT_IN_TASKS;
		__dl_task_info_ptr = std::make_shared<orb_dlink::task_info>(taskInfohead);

		orb_dlink::SEGMENT_TASK_INFO_ITEM_T	taskInfoItem{};
		taskInfoItem.index = __dl_task_info_ptr->quantity_of_tasks();
		taskInfoItem.type = orb_dlink::TASK_TYPE_T::R2H_SERVICE;
		strncpy(taskInfoItem.name, DLINK_SERVICE_NAME, TASK_NAME_LENGTH - 1);
		taskInfoItem.task_r2h_service_param.priority_n = param.dlink_server_configuration.task_posix_priority;
		__dl_task_info_ptr->add_task_info(taskInfoItem);

		taskInfoItem = {0};
		taskInfoItem.index = __dl_task_info_ptr->quantity_of_tasks();
		taskInfoItem.type = orb_dlink::TASK_TYPE_T::COMMON_SERVICE;
		strncpy(taskInfoItem.name, SLMP_SERVICE_NAME, TASK_NAME_LENGTH - 1);
		taskInfoItem.task_common_service_param.priority = param.slmp_server_configuration.task_posix_priority;
		taskInfoItem.task_common_service_param.policy =  orb_dlink::TASK_SCHED_POLICY_T::FIFO;
		__dl_task_info_ptr->add_task_info(taskInfoItem);

		__task_info_item_for_ioscan = {0};
		__task_info_item_for_ioscan.index = __dl_task_info_ptr->quantity_of_tasks();
		__task_info_item_for_ioscan.type = orb_dlink::TASK_TYPE_T::PERIODIC;
		strncpy(__task_info_item_for_ioscan.name, DEVICE_IO_SCAN_NAME, TASK_NAME_LENGTH - 1);
		__task_info_item_for_ioscan.task_periodic_param.policy = orb_dlink::TASK_SCHED_POLICY_T::FIFO;
		__task_info_item_for_ioscan.task_periodic_param.priority = param.io_scan_task_configuration.task_posix_priority;
		__task_info_item_for_ioscan.task_periodic_param.period_time_sec = param.io_scan_task_configuration.task_period_in_ms / 1000;
		__task_info_item_for_ioscan.task_periodic_param.period_time_nsec = (param.io_scan_task_configuration.task_period_in_ms % 1000) * 1000000;
		__dl_task_info_ptr->add_task_info(__task_info_item_for_ioscan);

		__task_info_item_for_devctrl = {0};
		__task_info_item_for_devctrl.index = __dl_task_info_ptr->quantity_of_tasks();
		__task_info_item_for_devctrl.type = orb_dlink::TASK_TYPE_T::PERIODIC;
		strncpy(__task_info_item_for_devctrl.name, DEVICE_CONTROL_NAME, TASK_NAME_LENGTH - 1);
		__task_info_item_for_devctrl.task_periodic_param.policy = orb_dlink::TASK_SCHED_POLICY_T::FIFO;
		__task_info_item_for_devctrl.task_periodic_param.priority = param.dev_control_task_configuration.task_posix_priority;
		__task_info_item_for_devctrl.task_periodic_param.period_time_sec = param.dev_control_task_configuration.task_period_in_ms / 1000;
		__task_info_item_for_devctrl.task_periodic_param.period_time_nsec = (param.dev_control_task_configuration.task_period_in_ms % 1000) * 1000000;
		__dl_task_info_ptr->add_task_info(__task_info_item_for_devctrl);


		taskInfoItem = {0};
		taskInfoItem.index = __dl_task_info_ptr->quantity_of_tasks();
		taskInfoItem.type = orb_dlink::TASK_TYPE_T::COMMON_SERVICE;
		strncpy(taskInfoItem.name, __logger->name().c_str(), sizeof(taskInfoItem.name) - 1);
		taskInfoItem.task_common_service_param.priority = param.logger_configuration.async_task_posix_priority;
		taskInfoItem.task_common_service_param.policy =  orb_dlink::TASK_SCHED_POLICY_T::OTHER;
		__dl_task_info_ptr->add_task_info(taskInfoItem);

		__dl_sys_control_ptr = std::make_shared<orb_dlink::sys_control>();
		__sys_control_helper.bind_to_dLink_system_control_object(__dl_sys_control_ptr);

		__dl_task_control_ptr = std::make_shared<orb_dlink::task_control>();

		__dl_user_io_ptr = std::make_shared<orb_dlink::user_io>(param.dlink_server_configuration.user_io_size_in_byte);

		__device_helpers = std::make_shared<device_helper_vector>();
		__device_helpers->reserve(param.local_modules.size() + param.remote_modules.size());

		__local_process_in_vector.reserve(param.local_modules.size() + param.remote_modules.size());
		__local_process_out_vector.reserve(param.local_modules.size() + param.remote_modules.size());

		for(auto& local: param.local_modules)
		{
			std::shared_ptr<orb_devices::r_base_device> dev{nullptr};
			std::shared_ptr<device_io_helper> helper{nullptr};
			switch(local->r_id)
			{
#ifdef MXRL
			case R_MODEL_T::RX10:
				dev = orb_devices::r_xy_device::RX10(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RX40C7:
				dev = orb_devices::r_xy_device::RX40C7(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RX41C4:
				dev = orb_devices::r_xy_device::RX41C4(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RX42C4:
				dev = orb_devices::r_xy_device::RX42C4(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RX40PC6H:
				dev = orb_devices::r_xy_device::RX40PC6H(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RX40NC6H:
				dev = orb_devices::r_xy_device::RX40NC6H(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RX41C6HS:
				dev = orb_devices::r_xy_device::RX41C6HS(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RX61C6HS:
				dev = orb_devices::r_xy_device::RX61C6HS(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RY10R2:
				dev = orb_devices::r_xy_device::RY10R2(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RY40NT5P:
				dev = orb_devices::r_xy_device::RY40NT5P(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RY41NT2P:
				dev = orb_devices::r_xy_device::RY41NT2P(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RY41NT2H:
				dev = orb_devices::r_xy_device::RY41NT2H(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RY42NT2P:
				dev = orb_devices::r_xy_device::RY42NT2P(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RY40PT5P:
				dev = orb_devices::r_xy_device::RY40PT5P(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RY41PT1P:
				dev = orb_devices::r_xy_device::RY41PT1P(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RY41PT2H:
				dev = orb_devices::r_xy_device::RY41PT2H(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RY42PT1P:
				dev = orb_devices::r_xy_device::RY42PT1P(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RH42C4NT2P:
				dev = orb_devices::r_xy_device::RH42C4NT2P(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RX40NC6S_TS_S:
				dev = orb_devices::r_xy_device::RX40NC6S_TS_S(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_XY_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_xy_device_helper>(std::static_pointer_cast<orb_devices::r_xy_device>(dev), (R_XY_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::R60AD4:
				dev = orb_devices::r_ad_device::R60AD4(local->r_addr, mask);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_AD_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = nullptr;
				helper = std::make_shared<r_ad_device_helper>(std::static_pointer_cast<orb_devices::r_ad_device>(dev), (R_AD_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::R60ADV8:
				dev = orb_devices::r_ad_device::R60ADV8(local->r_addr, mask);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_AD_DEVICE_PROCESS_IN_DATA)]{};
				memset(localprocessin, 0, sizeof(R_AD_DEVICE_PROCESS_IN_DATA));
				localprocessout = nullptr;
				helper = std::make_shared<r_ad_device_helper>(std::static_pointer_cast<orb_devices::r_ad_device>(dev), (R_AD_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::R60ADI8:
				dev = orb_devices::r_ad_device::R60ADI8(local->r_addr, mask);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_AD_DEVICE_PROCESS_IN_DATA)]{};
				memset(localprocessin, 0, sizeof(R_AD_DEVICE_PROCESS_IN_DATA));
				localprocessout = nullptr;
				helper = std::make_shared<r_ad_device_helper>(std::static_pointer_cast<orb_devices::r_ad_device>(dev), (R_AD_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::R60DA4:
				dev = orb_devices::r_da_device::R60DA4(local->r_addr, mask);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_DA_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_DA_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_da_device_helper>(std::static_pointer_cast<orb_devices::r_da_device>(dev), (R_DA_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::R60DAV8:
				dev = orb_devices::r_da_device::R60DAV8(local->r_addr, mask);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_DA_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_DA_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_da_device_helper>(std::static_pointer_cast<orb_devices::r_da_device>(dev), (R_DA_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::R60DAI8:
				dev = orb_devices::r_da_device::R60DAI8(local->r_addr, mask);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_DA_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_DA_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_da_device_helper>(std::static_pointer_cast<orb_devices::r_da_device>(dev), (R_DA_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::R60TD8_G:
				dev = orb_devices::r_ti_device::R60TD8_G(local->r_addr, mask);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_TI_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = nullptr;
				helper = std::make_shared<r_ti_device_helper>(std::static_pointer_cast<orb_devices::r_ti_device>(dev), (R_TI_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::R60RD8_G:
				dev = orb_devices::r_ti_device::R60RD8_G(local->r_addr, mask);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_TI_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = nullptr;
				helper = std::make_shared<r_ti_device_helper>(std::static_pointer_cast<orb_devices::r_ti_device>(dev), (R_TI_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::R60TCTRT2TT2:
				dev = orb_devices::r_tc_device::R60TCTRT2TT2(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_TC_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_TC_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_tc_device_helper>(std::static_pointer_cast<orb_devices::r_tc_device>(dev), (R_TC_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::R60TCRT4:
				dev = orb_devices::r_tc_device::R60TCRT4(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_TC_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_TC_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<r_tc_device_helper>(std::static_pointer_cast<orb_devices::r_tc_device>(dev), (R_TC_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::RJ71EC92:
				if(local->subs.size() == 0)
					dev = orb_devices::r_ec92_device::RJ71EC92(local->r_addr, 60000);
				else
				{
					std::vector<orb_devices::R_EC92_SLAVE_INDEX_INFO_T> ids;
					for(auto iter = local->subs.begin(); iter != local->subs.end(); ++iter)
					{
						orb_devices::R_EC92_SLAVE_INDEX_INFO_T info{};
						info.slave_address = (*iter)["PHYS_ADDR"];
						info.tx_index.slave_data_offset_in_word =  (*iter)["TX_WORD_OFFSET"];
						info.tx_index.slave_data_size_in_word =  (*iter)["TX_BIT_LENGTH"] / 16 +  ((*iter)["TX_BIT_LENGTH"] % 16 == 0 ? 0 : 1);
						info.rx_index.slave_data_offset_in_word =  (*iter)["RX_WORD_OFFSET"];
						info.rx_index.slave_data_size_in_word =  (*iter)["RX_BIT_LENGTH"] / 16 +  ((*iter)["RX_BIT_LENGTH"] % 16 == 0 ? 0 : 1);
						ids.push_back(info);
					}
					dev = orb_devices::r_ec92_device::RJ71EC92(local->r_addr, ids);
				}
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_EC92_DEVICE_PROCESS_IN_DATA_T)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(R_EC92_DEVICE_PROCESS_OUT_DATA_T)]{};
				helper = std::make_shared<r_ec92_device_helper>(std::static_pointer_cast<orb_devices::r_ec92_device>(dev), (R_EC92_DEVICE_PROCESS_IN_DATA_T*)localprocessin);
				break;
#endif
			case R_MODEL_T::SHM_GENERIC_PDO_1K_1K:
				dev = orb_devices::r_shm_device::SHM_PDO_1K_1K(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(SHM_GENERIC_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(SHM_GENERIC_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<shm_generic_device_helper>(std::static_pointer_cast<orb_devices::r_shm_device>(dev), (SHM_GENERIC_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::SHM_GENERIC_PDO_2K_2K:
				dev = orb_devices::r_shm_device::SHM_PDO_2K_2K(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(SHM_GENERIC_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(SHM_GENERIC_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<shm_generic_device_helper>(std::static_pointer_cast<orb_devices::r_shm_device>(dev), (SHM_GENERIC_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::SHM_GENERIC_PDO_4K_4K:
				dev = orb_devices::r_shm_device::SHM_PDO_4K_4K(local->r_addr);
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(SHM_GENERIC_DEVICE_PROCESS_IN_DATA)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(SHM_GENERIC_DEVICE_PROCESS_OUT_DATA)]{};
				helper = std::make_shared<shm_generic_device_helper>(std::static_pointer_cast<orb_devices::r_shm_device>(dev), (SHM_GENERIC_DEVICE_PROCESS_IN_DATA*)localprocessin);
				break;
			case R_MODEL_T::SHM_ECAT_IO_MASTER:
				if(local->subs.size() == 0)
				{
					temp = fmt::format("local device: 0x{:04x}@0x{:04x} - The ENI file must be provided.", (uint16_t)local->r_id, local->r_addr);
					throw orbment_ex(error_classification_t::orbment, IOCTRL_UNKNOWN_LOCAL_MODEL, temp);
				}
				else
				{
					std::vector<orb_devices::R_EC92_SLAVE_INDEX_INFO_T> ids;
					for(auto iter = local->subs.begin(); iter != local->subs.end(); ++iter)
					{
						orb_devices::R_EC92_SLAVE_INDEX_INFO_T info{};
						info.slave_address = (*iter)["PHYS_ADDR"];
						info.tx_index.slave_data_offset_in_word =  (*iter)["TX_WORD_OFFSET"];
						info.tx_index.slave_data_size_in_word =  (*iter)["TX_BIT_LENGTH"] / 16 +  ((*iter)["TX_BIT_LENGTH"] % 16 == 0 ? 0 : 1);
						info.rx_index.slave_data_offset_in_word =  (*iter)["RX_WORD_OFFSET"];
						info.rx_index.slave_data_size_in_word =  (*iter)["RX_BIT_LENGTH"] / 16 +  ((*iter)["RX_BIT_LENGTH"] % 16 == 0 ? 0 : 1);
						ids.push_back(info);
					}
					dev = orb_devices::r_shm_ecat_device::SHM_ECAT_IO_MASTER(local->r_addr, ids);
				}
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(orb_devices::SHM_ECAT_DEVICE_PDO_IN_MAPPING_T)]{};
				localprocessout = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(orb_devices::SHM_ECAT_DEVICE_PDO_OUT_MAPPING_T)]{};
				helper = std::make_shared<shm_ecat_io_master_device_helper>(std::static_pointer_cast<orb_devices::r_shm_ecat_device>(dev), (orb_devices::SHM_ECAT_DEVICE_PDO_IN_MAPPING_T*)localprocessin);
				break;
			default:
				temp = fmt::format("local device: 0x{:04x}@0x{:04x}", (uint16_t)local->r_id, local->r_addr);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_UNKNOWN_LOCAL_MODEL, temp);
			}

			dev->set_device_switch(local->r_sw);
			helper->bind_to_dlink_memory_object(__dl_device_io_ptr, __dl_task_info_ptr);
			__locals_ptr->push_back(dev);
			__device_helpers->push_back(helper);
			__local_process_in_vector.push_back(localprocessin);
			localprocessin = nullptr;
			__local_process_out_vector.push_back(localprocessout);
			localprocessout = nullptr;

			temp = fmt::format("Build local device: 0x{:04x}@0x{:04x}[{:08x}]", (uint16_t)local->r_id, local->r_addr, local->r_sw);
			__logger->async_regist_event(error_classification_t::orbment, 0, "io_control constructor", temp, false);
		}

		for(auto& remote: param.remote_modules)
		{
			std::shared_ptr<orb_peripheral::ip_base_device> dev{nullptr};
			std::shared_ptr<device_io_helper> helper{nullptr};
			switch(remote->ip_id)
			{
			case IP_MODEL_T::CIP_ASSEMBLY_IO:
				dev = cip_assembly_io::CIP_MESSAGE_IO(remote->ip_addr, remote->ip_port, remote->ip_priority, remote->ip_timer_idx, remote->ip_timeout, remote->ip_interval,
						(uint16_t)(remote->input_data_size_in_word)*2, (uint16_t)(remote->output_data_size_in_word*2));
				localprocessin = new(std::align_val_t{__io_image_align}) uint8_t[sizeof(CIP_ASSEMBLY_IO_H_DIAG_AREA_T) + remote->input_data_size_in_word*2]{};
				localprocessout = nullptr;
				helper = std::make_shared<cip_assembly_io_helper>(std::static_pointer_cast<orb_peripheral::cip_assembly_io>(dev), (uint8_t*)localprocessin, sizeof(CIP_ASSEMBLY_IO_H_DIAG_AREA_T) + remote->input_data_size_in_word*2);
				break;
			default:
				temp = fmt::format("remote device: 0x{:04x}@{}:{}",  (uint16_t)remote->ip_id, remote->ip_addr, remote->ip_port);
				throw orbment_ex(error_classification_t::orbment, IOCTRL_UNKNOWN_REMOTE_MODEL, temp);
			}

			dev->set_device_switch(remote->ip_sw);
			helper->bind_to_dlink_memory_object(__dl_device_io_ptr, __dl_task_info_ptr);
			__remotes_ptr->push_back(dev);
			__device_helpers->push_back(helper);
			__local_process_in_vector.push_back(localprocessin);
			localprocessin = nullptr;
			__local_process_out_vector.push_back(localprocessout);
			localprocessout = nullptr;

			temp = fmt::format("Build remote device: 0x{:04x}@{}:{}[{:08x}] (timer_idx={}, interval={}, timeout={}, priority={}, in=[{},{}]), out=[{},{}]",
					(uint16_t)remote->ip_id, remote->ip_addr, remote->ip_port, remote->ip_sw,
					remote->ip_timer_idx, remote->ip_interval, remote->ip_timeout, remote->ip_priority,
					remote->input_data_offset_in_word, remote->input_data_offset_in_word + remote->input_data_size_in_word - 1,
					remote->output_data_offset_in_word, remote->output_data_offset_in_word + remote->output_data_size_in_word - 1);
			__logger->async_regist_event(error_classification_t::orbment, 0, "io_control constructor", temp, false);
		}

		__dev_d_ptr = std::make_shared<orb_slmp::d_registers>("D", __slmp_server_configuration.dev_d_size_in_word);
		__dev_w_ptr = std::make_shared<orb_slmp::d_registers>("W", __slmp_server_configuration.dev_w_size_in_word);
		__dev_registers[__dev_d_ptr->name()] = __dev_d_ptr;
		__dev_registers[__dev_w_ptr->name()] = __dev_w_ptr;

		__pdo_manager_ptr = std::make_shared<pdo_manager>(variable_catalogue, io_list, param.function_mask(),
				param.rlink_server_configuration.reserved_memory_in_word, param.rlink_server_configuration.server_port, param.rlink_server_configuration.task_posix_priority, param.rlink_server_configuration.task_posix_priority,
				param.rlink_server_configuration.recv_timeout_in_ms, param.rlink_server_configuration.send_timeout_in_ms,
				__dl_task_info_ptr, __dev_d_ptr, __logger);


		temp = fmt::format("The pdo_manager activated features: {}",  __pdo_manager_ptr->features().to_string());
		__logger->async_regist_event(error_classification_t::orbment, 0, "io_control constructor", temp, false);

		__pdo_manager_ptr->bind_to_device_io_helper(*__locals_ptr, *__remotes_ptr, *__device_helpers);

		if(__pdo_manager_ptr->features().task_user_parameters_hash && param.hash_available())
			__pdo_manager_ptr->write_reserved_pdo(RESERVED_PDO_KEY_T::DIAG_TASK_USER_PARAMETERS_MD5_HASH, &param.file_hash, sizeof(MD5_HASH));
		if(__pdo_manager_ptr->features().version_info_valid)
		{
			uint32_t data = ORBMENT_MAIN_VERSION;
			__pdo_manager_ptr->write_reserved_pdo(RESERVED_PDO_KEY_T::DIAG_ORBMENT_VERSION_INFO, &data, sizeof(uint32_t));
			data = ORBMENT_SUB_VERSION;
			__pdo_manager_ptr->write_reserved_pdo(RESERVED_PDO_KEY_T::DIAG_ORBMENT_REVISION_INFO, &data, sizeof(uint32_t));
			data = ORBMENT_BUILD_DATE;
			__pdo_manager_ptr->write_reserved_pdo(RESERVED_PDO_KEY_T::DIAG_ORBMENT_BUILD_INFO, &data, sizeof(uint32_t));
		}

		if(__pdo_manager_ptr->features().sys_performance_valid)
		{
			uint32_t data = __io_scan_task_configuration.task_period_in_ms * 1000;
			__pdo_manager_ptr->write_reserved_pdo(RESERVED_PDO_KEY_T::DIAG_CONTROLLER_SMP_SCAN_PERIOD, &data, sizeof(uint32_t));
			__pdo_manager_ptr->write_reserved_pdo(RESERVED_PDO_KEY_T::DIAG_CONTROLLER_MAX_SCAN_PERIOD, &data, sizeof(uint32_t));
			__pdo_manager_ptr->write_reserved_pdo(RESERVED_PDO_KEY_T::DIAG_CONTROLLER_MIN_SCAN_PERIOD, &data, sizeof(uint32_t));
		}

		if(__pdo_manager_ptr->features().recipe_engine_ready)
		{
			taskInfoItem = {0};
			taskInfoItem.index = __dl_task_info_ptr->quantity_of_tasks();
			taskInfoItem.type = orb_dlink::TASK_TYPE_T::COMMON_SERVICE;
			strncpy(taskInfoItem.name, ILINK_SERVICE_NAME, TASK_NAME_LENGTH - 1);
			taskInfoItem.task_common_service_param.priority= param.ilink_server_configuration.task_posix_priority;
			taskInfoItem.task_common_service_param.policy = orb_dlink::TASK_SCHED_POLICY_T::FIFO;
			__dl_task_info_ptr->add_task_info(taskInfoItem);
			//initialize ilink server here
			__rcp_engine = std::make_shared<orb_ilink::engine>(this, static_c_async_regist_event, __pdo_manager_ptr.get(),
					pdo_manager::static_c_user_area_unsafe_memory_ptr, pdo_manager::static_c_unsafe_intlk_states, param.ilink_server_configuration.step_capacity);
			__il_remote_server = std::make_unique<orb_ilink::protocol_server>(__rcp_engine, this, static_c_async_regist_event, nullptr);
		}

		__slmp_server = std::make_unique<orb_slmp::server>(__dev_d_ptr, __dev_w_ptr, __slmp_server_configuration.recv_buffer_size, __slmp_server_configuration.send_buffer_size, 4);

		temp = fmt::format("slmp_lite_server(data_register_size={}, link_register_size={}, recv_buffer_size={}, send_buffer_size={}, concurrent=4) has been built.",
				__dev_d_ptr->size(), __dev_w_ptr->size(), __slmp_server_configuration.recv_buffer_size, __slmp_server_configuration.send_buffer_size);
		__logger->async_regist_event(error_classification_t::orbment, 0, "io_control constructor", temp, false);

		__dl_remote_server = std::make_unique<orb_dlink::remote_server>(__dl_sys_info_ptr, __dl_task_info_ptr, __dl_device_io_ptr,
				__dl_user_io_ptr, __dl_sys_control_ptr, __dl_task_control_ptr);

		__logger->async_regist_event(error_classification_t::orbment, 0, "io_control constructor", "dlink_server has been built.", false);

		__logger->flush(nullptr);

		pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__default_cpuset);

	}
	catch(...)
	{
		if(localprocessin)
			delete[] localprocessin;
		if(localprocessout)
			delete[] localprocessout;

		__clean();
		__logger->flush(nullptr);

		pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__default_cpuset);

		throw;
	}
}

io_control::~io_control()
{
	pthread_mutex_lock(&__io_control_op_mutex);
	if(__io_control_running)
		stop();
	pthread_mutex_unlock(&__io_control_op_mutex);

	for(auto &a :_async_procedures)
	{
		_async_procedures[a.first] = nullptr;
		__logger->async_regist_event(error_classification_t::orbment, 0, "io_control destructor",
				fmt::format("Stop and remove asynchronous procedure: {}.", a.first), false);
	}
	_async_procedures.clear();

	for(auto &d :_daemon_procedures)
	{
		_daemon_procedures[d.first] = nullptr;
		__logger->async_regist_event(error_classification_t::orbment, 0, "io_control destructor",
				fmt::format("Stop and remove daemon procedure: {}.", d.first), false);
	}
	_daemon_procedures.clear();

	__clean();

	__logger->sync_regist_event(error_classification_t::orbment, 0, "io_control destructor", "End of io_control destructor.", false);
}

void io_control::__clean() noexcept
{
	for(auto data : __local_process_in_vector){
		if(data)
			delete[] data;
	}
	for(auto data : __local_process_out_vector){
		if(data)
			delete[] data;
	}
//	pthread_mutex_destroy(&__device_io_scan_task_mutex);
//	pthread_mutex_destroy(&__device_control_task_mutex);
	pthread_mutex_destroy(&__io_control_op_mutex);
}

void io_control::__driver_initialize()
{
	orb_utility::driver_initialize();
	__driver_ready = true;
}

void io_control::__driver_cleanup() noexcept
{
	if(__driver_ready)
	{
		orb_utility::driver_cleanup();
		__driver_ready = false;
	}
}

void io_control::start()
{
	pthread_mutex_lock(&__io_control_op_mutex);
	bool ioScanRunning = false, devControlRunning = false;

	if(__io_control_running)
	{
		pthread_mutex_unlock(&__io_control_op_mutex);
		throw orbment_ex(error_classification_t::orbment, IOCTRL_IO_CONTROL_IS_RUNNING);
	}
	pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__others_cpuset);
	try
	{
		__scan_mode = IO_SCAN_MODE_T::LOCAL;
		__sys_status_helper.write_system_status_code((uint32_t)IO_SCAN_MODE_T::LOCAL);

		__dl_remote_server->start_server(__dlink_server_configuration.server_port, __dlink_server_configuration.recv_timeout_in_ms, __dlink_server_configuration.send_timeout_in_ms,
				4, __dlink_server_configuration.task_posix_priority, __dlink_server_configuration.task_posix_priority);
		auto temp = fmt::format("dlink_server(port={}, recv_timeout={}, send_timetout={}, priority={}) has been started.",
				__dlink_server_configuration.server_port, __dlink_server_configuration.recv_timeout_in_ms, __dlink_server_configuration.send_timeout_in_ms, __dlink_server_configuration.task_posix_priority);
		__logger->async_regist_event(error_classification_t::orbment, 0, "io_control start", temp, false);

		__slmp_server->start_server(__slmp_server_configuration.server_port, __slmp_server_configuration.recv_timeout_in_ms, __slmp_server_configuration.send_timeout_in_ms,
				4, __slmp_server_configuration.task_posix_priority, __slmp_server_configuration.task_posix_priority);
		temp = fmt::format("slmp_lite_server(port={}, recv_timeout={}, send_timetout={}, priority={}) has been started.",
				__slmp_server_configuration.server_port, __slmp_server_configuration.recv_timeout_in_ms, __slmp_server_configuration.send_timeout_in_ms, __slmp_server_configuration.task_posix_priority);
		__logger->async_regist_event(error_classification_t::orbment, 0, "io_control start", temp, false);

		if(__il_remote_server != nullptr)
		{
			__il_remote_server->start_server(__ilink_server_configuration.server_port, __ilink_server_configuration.recv_timeout_in_ms, __ilink_server_configuration.send_timeout_in_ms,
					4, __ilink_server_configuration.task_posix_priority, __ilink_server_configuration.task_posix_priority);
			temp = fmt::format("ilink_server(port={}, recv_timeout={}, send_timetout={}, priority={}) has been started.",
					__ilink_server_configuration.server_port, __ilink_server_configuration.recv_timeout_in_ms, __ilink_server_configuration.send_timeout_in_ms, __ilink_server_configuration.task_posix_priority);
			__logger->async_regist_event(error_classification_t::orbment, 0, "io_control start", temp, false);
		}

		if(__io_scan_task_configuration.task_clock_source == CLOCK_SOURCE_T::LINUX_FD_BASED_CLOCK)
			__start_periodic_task2(__io_scan_routine, this, DEVICE_IO_SCAN_NAME_S, __tfd_for_io_scan, __io_scan_task_handle,
					__io_scan_task_configuration.task_period_in_ms, __io_scan_task_configuration.task_posix_priority);
		else
			__start_periodic_task1(__io_scan_routine, this, DEVICE_IO_SCAN_NAME_S, __timer_for_io_scan, __io_scan_task_handle,
					__io_scan_task_configuration.task_period_in_ms, __io_scan_task_configuration.task_posix_priority, __io_scan_task_timer_idx);
		temp = fmt::format("{}(period={}, priority={}, clock={}) has been started.",
				DEVICE_IO_SCAN_NAME, __io_scan_task_configuration.task_period_in_ms, __io_scan_task_configuration.task_posix_priority, (uint16_t)__io_scan_task_configuration.task_clock_source);
		__logger->async_regist_event(error_classification_t::orbment, 0, "io_control start", temp, false);
		ioScanRunning = true;

		__start_periodic_task1(__device_control_routine, this, DEVICE_CONTROL_NAME_S, __timer_for_device_control, __device_control_task_handle,
				__dev_control_task_configuration.task_period_in_ms, __dev_control_task_configuration.task_posix_priority, __device_control_task_timer_idx);
		temp = fmt::format("{}(period={}, priority={}) has been started.",
				DEVICE_CONTROL_NAME, __dev_control_task_configuration.task_period_in_ms, __dev_control_task_configuration.task_posix_priority);
		__logger->async_regist_event(error_classification_t::orbment, 0, "io_control start", temp, false);
		devControlRunning = true;

		__logger->flush(nullptr);

		__io_control_running = true;

		pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__default_cpuset);
		pthread_mutex_unlock(&__io_control_op_mutex);
	}
	catch(...)
	{
		if(ioScanRunning)
		{
			if(__io_scan_task_configuration.task_clock_source == CLOCK_SOURCE_T::LINUX_FD_BASED_CLOCK)
				__stop_periodic_task2(__io_scan_task_handle, __tfd_for_io_scan, __io_scan_stop_flag);
			else
				__stop_periodic_task1(__io_scan_task_handle, __timer_for_io_scan, __io_scan_stop_flag);
			__logger->async_regist_event(error_classification_t::orbment, 0, "io_control start", std::string(DEVICE_IO_SCAN_NAME).append(" is stopped."), false);
		}
		if(devControlRunning)
		{
			__stop_periodic_task1(__device_control_task_handle, __timer_for_device_control, __device_control_stop_flag);
			__logger->async_regist_event(error_classification_t::orbment, 0, "io_control start", std::string(DEVICE_CONTROL_NAME).append(" is stopped."), false);
		}

		if(__il_remote_server != nullptr && __il_remote_server->status() == orb_ilink::SERVER_STATUS_T::RUNNING)
		{
			__il_remote_server->stop_server();
			__logger->async_regist_event(error_classification_t::orbment, 0, "io_control start", "ilink_server is stopped.", false);
		}
		if(__slmp_server->status() == orb_slmp::SERVER_STATUS_T::RUNNING)
		{
			__slmp_server->stop_server();
			__logger->async_regist_event(error_classification_t::orbment, 0, "io_control start", "slmp_lite_server is stopped.", false);
		}

		if(__dl_remote_server->is_running())
		{
			__dl_remote_server->stop_server();
			__logger->async_regist_event(error_classification_t::orbment, 0, "io_control start", "dlink_server is stopped.", false);
		}

		__logger->flush(nullptr);

		pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__default_cpuset);
		pthread_mutex_unlock(&__io_control_op_mutex);
		throw;
	}
}

void io_control::stop()
{
	pthread_mutex_lock(&__io_control_op_mutex);

	if(!__io_control_running)
	{
		pthread_mutex_unlock(&__io_control_op_mutex);
		throw orbment_ex(error_classification_t::orbment, IOCTRL_IO_CONTROL_HAS_STOPPED);
	}

	if(__io_scan_task_configuration.task_clock_source == CLOCK_SOURCE_T::LINUX_FD_BASED_CLOCK)
		__stop_periodic_task2(__io_scan_task_handle, __tfd_for_io_scan, __io_scan_stop_flag);
	else
		__stop_periodic_task1(__io_scan_task_handle, __timer_for_io_scan, __io_scan_stop_flag);
	__logger->async_regist_event(error_classification_t::orbment, 0, "io_control stop", std::string(DEVICE_IO_SCAN_NAME).append(" is stopped."), false);

	__stop_periodic_task1(__device_control_task_handle, __timer_for_device_control, __device_control_stop_flag);
	__logger->async_regist_event(error_classification_t::orbment, 0, "io_control stop", std::string(DEVICE_CONTROL_NAME).append(" is stopped."), false);

	if(__il_remote_server != nullptr)
	{
		__il_remote_server->stop_server();
		__logger->async_regist_event(error_classification_t::orbment, 0, "io_control stop", "ilink_server is stopped.", false);
	}
	__slmp_server->stop_server();
	__logger->async_regist_event(error_classification_t::orbment, 0, "io_control stop", "slmp_lite_server is stopped.", false);

	__dl_remote_server->stop_server();
	__logger->async_regist_event(error_classification_t::orbment, 0, "io_control stop", "dlink_server is stopped.", false);

	__logger->flush(nullptr);

	__io_control_running = false;
	pthread_mutex_unlock(&__io_control_op_mutex);
}

uint16_t io_control::w_batch_read_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept
{
	return __dev_w_ptr->batch_read_in_word(offset, size, buffer_ptr, buffer_size);
}

uint16_t io_control::w_batch_write_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept
{
	return __dev_w_ptr->batch_write_in_word(offset, size, buffer_ptr, buffer_size);
}

uint16_t io_control::w_block_read(orb_slmp::memory_block_t *blks, size_t num_of_blks) noexcept
{
	return __dev_w_ptr->block_read(blks, num_of_blks);
}

uint16_t io_control::w_block_write(orb_slmp::memory_block_t *blks, size_t num_of_blks) noexcept
{
	return __dev_w_ptr->block_write(blks, num_of_blks);
}

uint16_t io_control::d_batch_read_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept
{
	return __dev_d_ptr->batch_read_in_word(offset, size, buffer_ptr, buffer_size);
}

uint16_t io_control::d_batch_write_in_word(size_t offset, size_t size, uint16_t* buffer_ptr, uint16_t buffer_size) noexcept
{
	return __dev_d_ptr->batch_write_in_word(offset, size, buffer_ptr, buffer_size);
}

uint16_t io_control::d_block_read(orb_slmp::memory_block_t *blks, size_t num_of_blks) noexcept
{
	return __dev_d_ptr->block_read(blks, num_of_blks);
}

uint16_t io_control::d_block_write(orb_slmp::memory_block_t *blks, size_t num_of_blks) noexcept
{
	return __dev_d_ptr->block_write(blks, num_of_blks);
}

void io_control::register_async_procedure(	const std::string& name, ASYNC_INIT proc_init, ASYNC_PROCEDURE proc_body, ASYNC_CLEAN proc_clean,
											const async_proc_io_registry &in, const async_proc_io_registry &out,
											uint32_t expected_sync_cycles, int32_t priority)
{
	auto info = fmt::format("name={}, expected_sync_cycles={}, priority={}, ...", name, expected_sync_cycles, priority);

	pthread_mutex_lock(&__io_control_op_mutex);
	pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__others_cpuset);
	try
	{
		if(__io_control_running)
		{
			throw orbment_ex(error_classification_t::orbment, IOCTRL_IO_CONTROL_IS_RUNNING);
		}
		if(priority >= __io_scan_task_configuration.task_posix_priority)
		{
			auto temp = fmt::format("register_async_procedure(name={}, priority={}, ...) The priority of async_procedure cannot be higher than or equal to that of synchronous IO scanning({}).",
					name, priority, __io_scan_task_configuration.task_posix_priority);
			throw orbment_ex(error_classification_t::orbment, IOCTRL_ASYNC_PROC_INVALID_PRIORITY, temp);
		}
		if(_async_procedures.find(name) != _async_procedures.end())
		{
			auto temp = fmt::format("register_async_procedure(name={}, ...)", name);
			throw orbment_ex(error_classification_t::orbment, IOCTRL_ASYNC_PROC_NAME_CONFLICT, temp);
		}
		std::unique_ptr<async_procedure> async = std::make_unique<async_procedure>(__pdo_manager_ptr, name, proc_init, proc_body, proc_clean, in, out, __io_scan_task_configuration.task_period_in_ms, expected_sync_cycles, priority, __dl_task_info_ptr);
		_async_procedures[name] = std::move(async);

		__logger->sync_regist_event(error_classification_t::orbment, 0, "io_control register_async_procedure", info, false);

		pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__default_cpuset);
		pthread_mutex_unlock(&__io_control_op_mutex);
	}
	catch(...)
	{
		pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__default_cpuset);
		pthread_mutex_unlock(&__io_control_op_mutex);
		throw;
	}
}

void io_control::register_daemon_procedure(	const std::string& name, DAEMON_INIT proc_init, DAEMON_PROCEDURE proc_body, DAEMON_CLEAN proc_clean,
								const async_proc_io_registry &in, const async_proc_io_registry &out,
								uint32_t expected_execution_ms, int32_t priority)
{
	auto info = fmt::format("name={}, expected_execution_ms={}, priority={}, ...", name, expected_execution_ms, priority);

	pthread_mutex_lock(&__io_control_op_mutex);
	pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__others_cpuset);
	try
	{
		if(__io_control_running)
		{
			throw orbment_ex(error_classification_t::orbment, IOCTRL_IO_CONTROL_IS_RUNNING);
		}
		if(priority >= __io_scan_task_configuration.task_posix_priority)
		{
			auto temp = fmt::format("register_daemon_procedure(name={}, priority={}, ...) The priority of daemon_procedure cannot be higher than or equal to that of synchronous IO scanning({}).",
					name, priority, __io_scan_task_configuration.task_posix_priority);
			throw orbment_ex(error_classification_t::orbment, IOCTRL_DAEMON_PROC_INVALID_PRIORITY, temp);
		}
		if(_daemon_procedures.find(name) != _daemon_procedures.end())
		{
			auto temp = fmt::format("register_daemon_procedure(name={}, ...)", name);
			throw orbment_ex(error_classification_t::orbment, IOCTRL_DAEMON_PROC_NAME_CONFLICT, temp);
		}
		std::unique_ptr<daemon_procedure> demon = std::make_unique<daemon_procedure>(__pdo_manager_ptr, name, proc_init, proc_body, proc_clean, in, out, expected_execution_ms, priority, __dl_task_info_ptr);
		_daemon_procedures[name] = std::move(demon);

		__logger->sync_regist_event(error_classification_t::orbment, 0, "io_control register_daemon_procedure", info, false);

		pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__default_cpuset);
		pthread_mutex_unlock(&__io_control_op_mutex);
	}
	catch(...)
	{
		pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &__default_cpuset);
		pthread_mutex_unlock(&__io_control_op_mutex);
		throw;
	}
}

void io_control::static_c_async_regist_event(void* handle, error_classification_t cls, int32_t code, const std::string_view source, const std::string_view msg) noexcept
{
	((io_control*)handle)->__logger->async_regist_event(cls, code, source, msg, false);
}

void io_control::__start_periodic_task1(void *(*__start_routine) (void *), void* param, const char* name, timer_t &timerid, pthread_t &handle, uint32_t period, int32_t priority, int32_t sig_idx)
{
	sigevent sev{};
	itimerspec its{};
	sev.sigev_notify = SIGEV_SIGNAL;
	sev.sigev_signo  = SIGRTMIN+sig_idx;
	pthread_attr_t tattr;

	try
	{
		sigset_t sync_set;
		sigemptyset(&sync_set);
		sigaddset(&sync_set, SIGRTMIN+sig_idx);
//		pthread_sigmask(SIG_BLOCK, &sync_set, &old);

		auto ret = timer_create(CLOCK_MONOTONIC, &sev, &timerid);
		if(ret != 0)
		{
			auto temp = fmt::format("Fail to create signal timer for [{}].", name);
			throw posix_api_ex(errno, temp);
		}

		its.it_value.tv_sec     = period / 1000;
		its.it_value.tv_nsec    = period % 1000 * 1000 * 1000;
		its.it_interval.tv_sec  = period / 1000;
		its.it_interval.tv_nsec = period % 1000 * 1000 * 1000;

		ret = timer_settime(timerid, 0, &its, nullptr);
		if(ret != 0)
		{
			auto temp = fmt::format("Fail to set the signal timer of [{}].", name);
			throw posix_api_ex(errno, temp);
		}

		pthread_attr_init(&tattr);
		pthread_attr_setinheritsched(&tattr, PTHREAD_EXPLICIT_SCHED);
		pthread_attr_setschedpolicy(&tattr, SCHED_FIFO);
		sched_param schedparam;
		schedparam.sched_priority = priority;
		pthread_attr_setschedparam(&tattr, &schedparam);

		ret = orb_utility::__pthread_create__(&handle, &tattr, __start_routine, param);
		pthread_attr_destroy(&tattr);
		if(ret == 0)
			pthread_setname_np(handle, name);
		else
		{
			auto temp = fmt::format("Fail to create periodic task: {}.", name);
			throw posix_api_ex(ret, temp);
		}

	}
	catch(...)
	{
		if(timerid != nullptr)
			timer_delete(timerid);
		timerid = {};
		throw;
	}
}

void io_control::__start_periodic_task2(void *(*__start_routine) (void *), void* param, const char* name, int &timerfd, pthread_t &handle, uint32_t period, int32_t priority)
{
	itimerspec its{};
	pthread_attr_t tattr;

	try
	{
		timerfd = timerfd_create(CLOCK_MONOTONIC, 0);
		if(timerfd == -1)
		{
			auto temp = fmt::format("Fail to create file descriptor timer for [{}].", name);
			throw orbment_ex(error_classification_t::linuxrt, errno, temp);
		}

		its.it_value.tv_sec     = period / 1000;
		its.it_value.tv_nsec    = period % 1000 * 1000 * 1000;
		its.it_interval.tv_sec  = period / 1000;
		its.it_interval.tv_nsec = period % 1000 * 1000 * 1000;

		auto ret = timerfd_settime(timerfd, 0, &its, nullptr);
		if(ret != 0)
		{
			auto temp = fmt::format("Fail to set file descriptor timer of [{}].", name);
			throw orbment_ex(error_classification_t::linuxrt, errno, temp);
		}

		pthread_attr_init(&tattr);
		pthread_attr_setinheritsched(&tattr, PTHREAD_EXPLICIT_SCHED);
		pthread_attr_setschedpolicy(&tattr, SCHED_FIFO);
		sched_param schedparam;
		schedparam.sched_priority = priority;
		pthread_attr_setschedparam(&tattr, &schedparam);

		ret = orb_utility::__pthread_create__(&handle, &tattr, __start_routine, param);
		pthread_attr_destroy(&tattr);
		if(ret == 0)
			pthread_setname_np(handle, name);
		else
		{
			auto temp = fmt::format("Fail to create periodic task: {}.", name);
			throw posix_api_ex(ret, temp);
		}

	}
	catch(...)
	{
		if(timerfd != -1)
			close(timerfd);
		timerfd = -1;
		throw;
	}
}

void io_control::__stop_periodic_task1(pthread_t &handle, timer_t &timerid, std::atomic<bool> &flag)
{
	flag.store(true, std::memory_order_relaxed);
	pthread_join(handle, 0);
	flag.store(false, std::memory_order_relaxed);

	timer_delete(timerid);

	handle = 0;
	timerid = {};
}

void io_control::__stop_periodic_task2(pthread_t &handle, int &timerfd, std::atomic<bool> &flag)
{
	flag.store(true, std::memory_order_relaxed);
	pthread_join(handle, 0);
	flag.store(false, std::memory_order_relaxed);

	close(timerfd);

	handle = 0;
	timerfd = {-1};
}

void io_control::_do_io_safe_state(void *param) noexcept
{
	for(auto& helper : *__device_helpers)
	{
		helper->safe_state(param);
	}
}

void io_control::_do_io_scan(const timespec &time)
{
	bool newRequestArrived;
	SYS_CONTROL_REQUEST_T hostRequest;
	SYS_CONTROL_RESPONSE_T deviceResponse;

	__sys_control_helper.read_remote_request(&newRequestArrived, &hostRequest);
	if(newRequestArrived)
	{
		switch(hostRequest.head.command)
		{
		case SYS_CONTROL_COMMAND_T::SWITCH_IO_MODE:
			deviceResponse.head.result = ORBMENT_OK;
			if(hostRequest.swicth_io_mode.mode == IO_SCAN_MODE_T::LOCAL && __scan_mode == IO_SCAN_MODE_T::REMOTE)
			{
				__scan_mode = IO_SCAN_MODE_T::LOCAL;
				__sys_status_helper.write_system_status_code((uint32_t)IO_SCAN_MODE_T::LOCAL);
				for(auto iter = __device_helpers->begin(); iter !=  __device_helpers->end(); ++ iter)
					(*iter)->process_out_data_migration(0, false, __local_process_out_vector[iter-__device_helpers->begin()]);
				__logger->async_regist_event(error_classification_t::orbment, ORBMENT_OK, "io_scan_routine-loop", "User requests to switch mode to LOCAL.", false);
			}
			else if(hostRequest.swicth_io_mode.mode == IO_SCAN_MODE_T::REMOTE && __scan_mode == IO_SCAN_MODE_T::LOCAL)
			{
				__scan_mode = IO_SCAN_MODE_T::REMOTE;
				__sys_status_helper.write_system_status_code(IO_SCAN_MODE_T::REMOTE);
				for(auto iter = __device_helpers->begin(); iter !=  __device_helpers->end(); ++ iter)
					(*iter)->process_out_data_migration(0, true, __local_process_out_vector[iter-__device_helpers->begin()]);
				__logger->async_regist_event(error_classification_t::orbment, ORBMENT_OK, "io_scan_routine-loop", "User requests to switch mode to REMOTE.", false);
			}
			else
				deviceResponse.head.result = orbment_ex::make_integrated_errorno(error_classification_t::orbment, IOCTRL_INVALID_SYS_CTRL_PARAM);
			break;
		default:
			deviceResponse.head.result = orbment_ex::make_integrated_errorno(error_classification_t::orbment, IOCTRL_UNKNOWN_SYS_CTRL_CMD);
			break;
		}
		__sys_control_helper.write_device_response(deviceResponse);
	}

	if(__scan_mode == IO_SCAN_MODE_T::REMOTE)//??
	{
		for(auto iter = __device_helpers->begin(); iter !=  __device_helpers->end(); ++ iter)
			(*iter)->exchange_process_data(time, nullptr, true, true, true, nullptr);
	}
	else if(__scan_mode == IO_SCAN_MODE_T::LOCAL)
	{
		for(auto iter = __device_helpers->begin(); iter !=  __device_helpers->end(); ++ iter)
			(*iter)->exchange_process_data(time, nullptr, true, true, true, __local_process_out_vector[iter-__device_helpers->begin()]);
	}
}

void io_control::_do_device_control(void *param)
{
	for(auto iter = __device_helpers->begin(); iter !=  __device_helpers->end(); ++ iter)
		(*iter)->exchange_control_data(nullptr);
}

void io_control::_do_process_control(uint32_t us, uint32_t ms, uint32_t cycles, uint32_t period_smp, uint32_t period_max,uint32_t period_min, uint32_t duty_smp, uint32_t duty_max,uint32_t duty_min)
{
	if(cycles % __rlink_server_configuration.acquisition_rate == 0)
		__pdo_manager_ptr->push_rx_pdo(us);

	__pdo_manager_ptr->import_rx_pdo(us, ms, period_smp, period_max, period_min, duty_smp, duty_max, duty_min, __rcp_engine);
	if(_user_io_process_routine != nullptr)
	{
		_user_io_process_routine(us, ms, cycles, period_smp, period_max, period_min);
	}
	for(auto &p: _async_procedures)
	{
		p.second->operate(us, ms, cycles, period_smp, period_max, period_min);
	}
	for(auto &p: _daemon_procedures)
	{
		p.second->operate();
	}
	__pdo_manager_ptr->export_tx_pdo(us, ms, period_smp, period_max, period_min, duty_smp, duty_max, duty_min, __rcp_engine);
	__pdo_manager_ptr->apply_intlks();

	if(cycles % __rlink_server_configuration.acquisition_rate == 0)
		__pdo_manager_ptr->push_tx_pdo(us);
}

void* io_control::__io_scan_routine(void *param)
{
	io_control *pHost = (io_control*)param;
	pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &pHost->__io_scan_cpuset);

	try
	{
		pHost->__driver_initialize();
		auto pdo_assistant_ptr = std::make_shared<pdo_assistant>(pHost->__pdo_manager_ptr, pthread_self());
		if(pHost->_local_dev_init_routine != nullptr)
			pHost->_local_dev_init_routine(pHost->__locals_ptr, pHost->__dl_sys_info_ptr, pHost->__dl_task_info_ptr, pHost->__dl_user_io_ptr, pdo_assistant_ptr, pHost->__dev_registers, pHost->__logger);
		if(pHost->_remote_dev_init_routine != nullptr)
			pHost->_remote_dev_init_routine(pHost->__remotes_ptr, pHost->__dl_sys_info_ptr, pHost->__dl_task_info_ptr, pHost->__dl_user_io_ptr, pdo_assistant_ptr, pHost->__dev_registers, pHost->__logger);
		pHost->__pdo_manager_ptr->export_rx_pdo(0);
		pHost->__logger->sync_regist_event(error_classification_t::orbment, ORBMENT_OK, "io_scan_routine", "User init-code has been successfully executed.", false);
	}
	catch(mxrl_api_ex &e)
	{
		pHost->__task_info_item_for_ioscan.error_code = e.integrated_errorno();
		pHost->__logger->sync_regist_event(e.classification(), e.errorno(), "io_scan_routine-init", e.what(), true);
	}
	catch(orbment_ex &e)
	{
		pHost->__task_info_item_for_ioscan.error_code = e.integrated_errorno();
		pHost->_do_io_safe_state(nullptr);
		pHost->__logger->sync_regist_event(e.classification(), e.errorno(), "io_scan_routine-init", e.what(), true);
	}
	catch(std::exception &e)
	{
		pHost->__task_info_item_for_ioscan.error_code = orbment_ex::make_integrated_errorno(error_classification_t::crt, ORBMENT_UNKNOWN_ERROR);
		pHost->_do_io_safe_state(nullptr);
		pHost->__logger->sync_regist_event(error_classification_t::crt, ORBMENT_UNKNOWN_ERROR, "io_scan_routine-init", e.what(), true);
	}
	catch(...)
	{
		pHost->__task_info_item_for_ioscan.error_code = orbment_ex::make_integrated_errorno(error_classification_t::others, ORBMENT_UNKNOWN_ERROR);;
		pHost->_do_io_safe_state(nullptr);
		pHost->__logger->sync_regist_event(error_classification_t::others, ORBMENT_UNKNOWN_ERROR, "io_scan_routine-init", "An unknown exception has occurred.", true);
	}
	pHost->__dl_task_info_ptr->device_write(orb_dlink::MAKE_TASK_INFO_ADDR(pHost->__task_info_item_for_ioscan.index),
			sizeof(orb_dlink::SEGMENT_TASK_INFO_ITEM_T), (uint8_t*)&(pHost->__task_info_item_for_ioscan));

	timespec scanTime{}, lastScanTime{}, loopTime{}, runTime{}, doneTime{}, dutyTime{};
	uint32_t us{}, ms{};
	uint32_t lsmpus{pHost->__io_scan_task_configuration.task_period_in_ms * 1000}, lmaxus{pHost->__io_scan_task_configuration.task_period_in_ms * 1000}, lminus{pHost->__io_scan_task_configuration.task_period_in_ms * 1000};
	uint32_t dsmpus{pHost->__io_scan_task_configuration.task_period_in_ms * 1000}, dmaxus{pHost->__io_scan_task_configuration.task_period_in_ms * 1000}, dminus{pHost->__io_scan_task_configuration.task_period_in_ms * 1000};
	timespec primaryTaskBootTime{};
	timespec minDeltaLoop{std::numeric_limits<decltype(timespec::tv_sec)>::max(), std::numeric_limits<decltype(timespec::tv_nsec)>::max()};
	timespec maxDeltaLoop{std::numeric_limits<decltype(timespec::tv_sec)>::min(), std::numeric_limits<decltype(timespec::tv_nsec)>::min()};
	timespec minDeltaDuty{std::numeric_limits<decltype(timespec::tv_sec)>::max(), std::numeric_limits<decltype(timespec::tv_nsec)>::max()};
	timespec maxDeltaDuty{std::numeric_limits<decltype(timespec::tv_sec)>::min(), std::numeric_limits<decltype(timespec::tv_nsec)>::min()};
	bool lastScanTimeValid = false;
	uint32_t scanCounter = 0;

	sigset_t sync_set;
	sigemptyset(&sync_set);
	sigaddset(&sync_set, SIGRTMIN + pHost->__io_scan_task_timer_idx);

	siginfo_t si;
	uint64_t expirations;
	if(pHost->__io_scan_task_configuration.task_clock_source == CLOCK_SOURCE_T::LINUX_FD_BASED_CLOCK)
		read(pHost->__tfd_for_io_scan, &expirations, sizeof(expirations));
	else
		sigwaitinfo(&sync_set, &si);
	while(true)
	{
		if(pHost->__io_scan_task_configuration.task_clock_source == CLOCK_SOURCE_T::LINUX_FD_BASED_CLOCK)
			read(pHost->__tfd_for_io_scan, &expirations, sizeof(expirations));
		else
			sigwaitinfo(&sync_set, &si);
		if(pHost->__io_scan_stop_flag.load(std::memory_order_relaxed))
		{
			pHost->__driver_cleanup();
			break;
		}
		if(pHost->__task_info_item_for_ioscan.error_code == ORBMENT_OK)
		{
			try
			{
				clock_gettime(CLOCK_MONOTONIC, &scanTime);
				if(!lastScanTimeValid)
				{
					primaryTaskBootTime = scanTime;
					lastScanTimeValid = true;
				}
				else
				{
					orb_utility::timespec_diff(&lastScanTime, &scanTime, &loopTime);
					pHost->__task_info_item_for_ioscan.task_periodic_param.monitoring_time_sec = loopTime.tv_sec;
					pHost->__task_info_item_for_ioscan.task_periodic_param.monitoring_time_nsec = loopTime.tv_nsec;

					if(orb_utility::timespec_compare(&loopTime, &maxDeltaLoop) > 0)
					{
						pHost->__task_info_item_for_ioscan.task_periodic_param.max_monitoring_time_sec = loopTime.tv_sec;
						pHost->__task_info_item_for_ioscan.task_periodic_param.max_monitoring_time_nsec = loopTime.tv_nsec;
						maxDeltaLoop = loopTime;
						lmaxus = orb_utility::timespec_to_us(&loopTime);
					}
					if(orb_utility::timespec_compare(&loopTime, &minDeltaLoop) < 0)
					{
						pHost->__task_info_item_for_ioscan.task_periodic_param.min_monitoring_time_sec = loopTime.tv_sec;
						pHost->__task_info_item_for_ioscan.task_periodic_param.min_monitoring_time_nsec = loopTime.tv_nsec;
						minDeltaLoop = loopTime;
						lminus = orb_utility::timespec_to_us(&loopTime);
					}
					lsmpus = orb_utility::timespec_to_us(&loopTime);

					if(orb_utility::timespec_compare(&dutyTime, &maxDeltaDuty) > 0)
					{
						maxDeltaDuty = dutyTime;
						dmaxus = orb_utility::timespec_to_us(&dutyTime);
					}
					if(orb_utility::timespec_compare(&dutyTime, &minDeltaDuty) < 0)
					{
						minDeltaDuty = dutyTime;
						dminus = orb_utility::timespec_to_us(&dutyTime);
					}
					dsmpus = orb_utility::timespec_to_us(&dutyTime);
				}
				lastScanTime = scanTime;

				pHost->_do_io_scan(scanTime);

				orb_utility::timespec_diff(&primaryTaskBootTime, &lastScanTime, &runTime);

				us = orb_utility::timespec_to_us(&runTime);
				ms = orb_utility::timespec_to_ms(&runTime);
				if(pHost->_user_io_pre_process_routine != nullptr)
					pHost->_user_io_pre_process_routine(us, ms, scanCounter, lsmpus, lmaxus, lminus);

				pHost->_do_process_control(us, ms, scanCounter, lsmpus, lmaxus, lminus, dsmpus, dmaxus, dminus);
				scanCounter++;

				clock_gettime(CLOCK_MONOTONIC, &doneTime);
				orb_utility::timespec_diff(&scanTime, &doneTime, &dutyTime);
			}
			catch(orbment_ex &e)
			{
				pHost->__task_info_item_for_ioscan.error_code = e.integrated_errorno();
				pHost->_do_io_safe_state(nullptr);
				pHost->__logger->sync_regist_event(e.classification(), e.errorno(), "io_scan_routine-loop", e.what(), true);
			}
			catch(std::exception &e)
			{
				pHost->__task_info_item_for_ioscan.error_code = orbment_ex::make_integrated_errorno(error_classification_t::crt, ORBMENT_UNKNOWN_ERROR);;
				pHost->_do_io_safe_state(nullptr);
				pHost->__logger->sync_regist_event(error_classification_t::crt, ORBMENT_UNKNOWN_ERROR, "io_scan_routine-loop", e.what(), true);
			}
			catch(...)
			{
				pHost->__task_info_item_for_ioscan.error_code = orbment_ex::make_integrated_errorno(error_classification_t::others, ORBMENT_UNKNOWN_ERROR);;
				pHost->_do_io_safe_state(nullptr);
				pHost->__logger->sync_regist_event(error_classification_t::others, ORBMENT_UNKNOWN_ERROR, "io_scan_routine-loop", "An unknown exception has occurred.", true);
			}
			pHost->__dl_task_info_ptr->device_write(orb_dlink::MAKE_TASK_INFO_ADDR(pHost->__task_info_item_for_ioscan.index),
					 sizeof(orb_dlink::SEGMENT_TASK_INFO_ITEM), (uint8_t*)&(pHost->__task_info_item_for_ioscan));
		}
	}

	return 0;
}
void* io_control::__device_control_routine(void *param)
{
	io_control *pHost = (io_control*)param;
	pHost->__task_info_item_for_devctrl.error_code = ORBMENT_OK;
	pHost->__dl_task_info_ptr->device_write(orb_dlink::MAKE_TASK_INFO_ADDR(pHost->__task_info_item_for_devctrl.index),
						sizeof(orb_dlink::SEGMENT_TASK_INFO_ITEM), (uint8_t*)&(pHost->__task_info_item_for_devctrl));

	sigset_t sync_set;
	sigemptyset(&sync_set);
	sigaddset(&sync_set, SIGRTMIN + pHost->__device_control_task_timer_idx);

	try
	{
		pHost->__driver_initialize();
	}
	catch(mxrl_api_ex &e)
	{
		pHost->__task_info_item_for_devctrl.error_code = e.integrated_errorno();
		pHost->__logger->sync_regist_event(e.classification(), e.errorno(), "deviec_control_routine-init", e.what(), true);
	}

	siginfo_t si;
	while(true)
	{
		sigwaitinfo(&sync_set, &si);
		if(pHost->__device_control_stop_flag.load(std::memory_order_relaxed))
		{
			pHost->__driver_cleanup();
			break;
		}
		if(pHost->__task_info_item_for_devctrl.error_code == ORBMENT_OK)
		{
			try
			{
				pHost->_do_device_control(nullptr);
			}
			catch(orbment_ex &e)
			{
				pHost->__task_info_item_for_devctrl.error_code = e.integrated_errorno();
				pHost->_do_io_safe_state(nullptr);
				pHost->__logger->sync_regist_event(e.classification(), e.errorno(), "deviec_control_routine-loop", e.what(), true);
			}
			catch(std::exception &e)
			{
				pHost->__task_info_item_for_ioscan.error_code = orbment_ex::make_integrated_errorno(error_classification_t::crt, ORBMENT_UNKNOWN_ERROR);;
				pHost->_do_io_safe_state(nullptr);
				pHost->__logger->sync_regist_event(error_classification_t::crt, ORBMENT_UNKNOWN_ERROR, "deviec_control_routine-loop", e.what(), true);
			}
			catch(...)
			{
				pHost->__task_info_item_for_devctrl.error_code = orbment_ex::make_integrated_errorno(error_classification_t::others, ORBMENT_UNKNOWN_ERROR);;
				pHost->_do_io_safe_state(nullptr);
				pHost->__logger->sync_regist_event(error_classification_t::others, ORBMENT_UNKNOWN_ERROR, "deviec_control_routine-loop", "An unknown exception has occurred.", true);
			}

			pHost->__dl_task_info_ptr->device_write(orb_dlink::MAKE_TASK_INFO_ADDR(pHost->__task_info_item_for_devctrl.index),
									sizeof(orb_dlink::SEGMENT_TASK_INFO_ITEM), (uint8_t*)&(pHost->__task_info_item_for_devctrl));
		}
	}
	return 0;
}
}
