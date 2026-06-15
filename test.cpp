/*
 * test.cpp
 *
 *  Created on: 2026年1月29日
 *      Author: r2h
 */
#if defined(ORB_DEBUG) && defined(MXRL)


#include <unistd.h>

#include "orbment.hpp"
#include <driver/driver.hpp>

using namespace orbment;

std::shared_ptr<orb_devices::r_ec92_device> ec92_ptr{nullptr};

//orb_devices::R_EC92_SDO_OBJECT_T sdo{45, 0x2001, 0x04};
orb_devices::R_EC92_SDO_OBJECT_T sdo{1001, 0x1000, 0x00};

void mxrl_init(const orb_main::async_proc_parameters &in, const orb_main::async_proc_parameters &out)
{
	auto ret = MXRL_LibInit();
	if(ret != 0)
		throw mxrl_api_ex(ret, "MXRL_LibInit returns an error code.");
}

void mxrl_clean() noexcept
{
	MXRL_LibCleanup();
}


void read_light_intensity(uint32_t us, uint32_t ms, uint32_t cycles, uint32_t num_of_invokes, uint32_t period_smp, uint32_t period_max,uint32_t period_min,
								const orb_main::async_proc_parameters &in, const orb_main::async_proc_parameters &out) noexcept
{
	try
	{
		auto ret = ec92_ptr->sdo_upload(500, &sdo);
		if(ret == 0 && sdo.data_size_in_byte == 4)
			memcpy(std::get<2>(out[0]).get(), sdo.data, 4);
		else
			memset(std::get<2>(out[0]).get(), 0, 4);
	}
	catch(...)
	{
		memset(std::get<2>(out[0]).get(), 0, 4);
	}
//	sleep(1);
//	if(out.size() > 0 && std::get<0>(out[0]).variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::UINT)
//	{
//		memcpy(std::get<2>(out[0]).get(), &num_of_invokes, 4);
//	}
}

void daemon_procedure_demo(const orb_main::async_proc_parameters &in, const orb_main::async_proc_parameters &out) noexcept
{
	static uint32_t c = 0;
	if(out.size() > 0 && std::get<0>(out[0]).variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::UINT)
	{
		memcpy(std::get<2>(out[0]).get(), &c, 4);
		c++;
	}
}

void init(	const std::shared_ptr<orb_main::local_device_vector> &locals_ptr,
			const std::shared_ptr<orb_dlink::sys_info> &sys_info_ptr, const std::shared_ptr<orb_dlink::task_info> &task_info_ptr, const std::shared_ptr<orb_dlink::user_io> &user_io_ptr,
			const std::shared_ptr<orb_main::pdo_assistant> &pdo_ptr, const orb_main::built_in_block_registers &registers,
			const std::shared_ptr<orb_main::abstract_logger> &logger_ptr)
{
	for(auto &m : *locals_ptr)
	{
		if(m->device_model_identifier() == orb_common::R_MODEL_T::RJ71EC92)
		{
			ec92_ptr = std::static_pointer_cast<orb_devices::r_ec92_device>(m);
			break;
		}
	}
	if(ec92_ptr == nullptr)
		throw user_ex(1, "Cannot find the EtherCAT main module.");
}

int main(int argc, char *argv[])
{
	try
	{
		std::vector<orb_main::async_proc_configuration_t> async_procedure_configurations;
		orb_main::async_proc_io_registry in;
//		orb_main::async_proc_io_registry out{
//			{
//				orb_main::PDO_AREA_T::TX_BLOCK,
//				orb_main::DEVICE_SIDE_DATA_TYPE_T::FLOAT,
//				"light_intensity"
//			}
//		};
		orb_main::async_proc_io_registry out{
			{
				orb_main::PDO_AREA_T::TX_BLOCK,
				orb_main::DEVICE_SIDE_DATA_TYPE_T::UINT,
				"Wago Device Type"
			}
		};
		orb_main::async_proc_configuration_t cfg{
			"light_intensity_reading",
			mxrl_init, read_light_intensity, mxrl_clean,
			std::move(in), std::move(out),
			0, 1000, 20
		};
		async_procedure_configurations.push_back(cfg);

		std::vector<orb_main::daemon_proc_configuration_t> daemon_procedure_configurations;
		orb_main::async_proc_io_registry in2;
		orb_main::async_proc_io_registry out2{
			{
				orb_main::PDO_AREA_T::TX_BLOCK,
				orb_main::DEVICE_SIDE_DATA_TYPE_T::UINT,
				"Asynchronous updated value"
			},
		};
		orb_main::daemon_proc_configuration_t cfg2 {"daemon",
					nullptr,
					daemon_procedure_demo,
					nullptr,
					std::move(in2), std::move(out2), 2000, 20};
		daemon_procedure_configurations.push_back(cfg2);


		auto ctrl = start_orbment_routine(init, nullptr, nullptr, nullptr, &async_procedure_configurations, &daemon_procedure_configurations);
//		auto ctrl = start_orbment_routine(init, nullptr, nullptr, nullptr, nullptr);
		sleep(3600);
	}
	catch(orb_common::orbment_ex &e)
	{
		return e.integrated_errorno();
	}
	catch(std::exception &e)
	{
		return -1;
	}
	catch(...)
	{
		return -2;
	}
	return 0;
}

#elif defined(ORB_DEBUG)
int main(int argc, char *argv[])
{

}

#endif
