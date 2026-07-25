/*
 * driver.hpp
 *
 *  Created on: 2026年6月10日
 *      Author: r2h
 */

#ifndef UTILITY_DRIVER_DRIVER_HPP_
#define UTILITY_DRIVER_DRIVER_HPP_

#include <unistd.h>
#include <string.h>

#include <sys/sysinfo.h>

#ifdef MXRL

#include <mxrl.h>
#include <mxrl_cn.h>

#include "../../rdevices/xy/r_xy_device.hpp"
#include "../../rdevices/analog/ad/r_ad_device.hpp"
#include "../../rdevices/analog/da/r_da_device.hpp"
#include "../../rdevices/analog/ti/r_ti_device.hpp"
#include "../../rdevices/analog/tc/r_tc_device.hpp"
#include "../../rdevices/net/ecat_io_master/r_ec92_device.hpp"

#endif

#include "../../rdevices/shm/r_shm_device.hpp"
#include "../../rdevices/shm/ecat/r_shm_ecat_device.hpp"
#include "../../peripheral/ip_device/cip/cip_assembly_io.hpp"
#include "../../peripheral/serial_port_protocol/modbus_rtu/modbus_rtu_master.hpp"
#include "../../peripheral/serial_port_protocol/mc/amec_jy_mc.hpp"
#include "../../peripheral/serial_port_protocol/comet/capacitor.hpp"
#include "../../peripheral/ip_protocol/modbus_tcp/modbus_tcp_master.hpp"

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"

using namespace orb_common;

namespace orb_utility
{

typedef enum class USER_LED_STATUS : uint16_t
{
#ifdef MXRL
	OFF = MXR_USER_LED_OFF,
	ON = MXR_USER_LED_ON,
	SLOW_BLINK = MXR_USER_LED_SLOW_BLINK,
	FAST_BLINK = MXR_USER_LED_FAST_BLINK
#else
	OFF = 1,
	ON = 2,
	SLOW_BLINK = 3,
	FAST_BLINK = 4
#endif
}USER_LED_STATUS_T;



inline void driver_initialize(){
#ifdef MXRL
	auto ret = MXRL_LibInit();
	if(ret != 0)
		throw mxrl_api_ex(ret, "MXRL_LibInit returns an error code.");
#endif
}

inline void driver_initialize_with_retry(int32_t retry, uint32_t slp){
#ifdef MXRL
	int32_t ret = 0;
	int32_t i = 0;
	while(true)
	{
		ret = MXRL_LibInit();
		if(ret == 0)
			break;
		else
		{
			if(i++ == retry)
				break;
			else
				sleep(slp);
		}
	}
	if(ret != 0)
		throw mxrl_api_ex(ret, "MXRL_LibInit returns an error code.");
#endif
}

inline void driver_cleanup() noexcept{
#ifdef MXRL
	MXRL_LibCleanup();
#endif
}

inline void set_user_led_status(USER_LED_STATUS_T status){
#ifdef MXRL
	auto ret = MXRL_CN_SetLEDStatus(0, (uint16_t)status);
	if(ret != 0)
		throw mxrl_api_ex(ret, "MXRL_CN_SetLEDStatus returns an error code.");
#endif
}

inline void get_serial_no(char* buf, size_t buf_size){
	memset(buf, '0', buf_size);
#ifdef MXRL
	auto ret = MXRL_CN_GetSerialNo((uint8_t*)buf, buf_size);
	if(ret != 0)
		throw mxrl_api_ex(ret, "MXRL_CN_GetSerialNo returns an error code.");
#elif defined(MIC)
	memset(buf, '0', buf_size);
	std::unique_ptr<FILE, decltype(&pclose)> dmidecode_pipe(popen("sudo dmidecode -s system-serial-number 2>/dev/null", "r"), pclose);
	if(dmidecode_pipe == nullptr)
		throw posix_api_ex(errno, "Can not open pipe stream pointing to dmidecode.");
	fgets(buf, buf_size, dmidecode_pipe.get());
	for(size_t i = 0; i < buf_size; ++i)
	{
		if(buf[i] == '\0' || buf[i] == '\n')
			buf[i] = '0';
	}
#endif
}

inline void io_scan_cpu_set(cpu_set_t &set)
{
	CPU_ZERO(&set);
	CPU_SET(0, &set);
}

inline void others_cpu_set(cpu_set_t &set)
{
	CPU_ZERO(&set);
	if(get_nprocs() > 1)
	{
		for (auto i = 1; i < get_nprocs(); i++)
			CPU_SET(i, &set);
	}
	else
		CPU_SET(0, &set);
}

inline void default_cpu_set(cpu_set_t &set)
{
	CPU_ZERO(&set);
	for (auto i = 0; i < get_nprocs(); i++)
		CPU_SET(i, &set);
}


}





#endif /* UTILITY_DRIVER_DRIVER_HPP_ */
