/*
 * user_parameters.hpp
 *
 *  Created on: 2026年2月12日
 *      Author: r2h
 */

#ifndef MAIN_USER_PARAMETERS_HPP_
#define MAIN_USER_PARAMETERS_HPP_

#include <memory>

#include <pugixml/pugixml.hpp>
#include <encryption/md5/md5.h>


#include "user_parameters_def.hpp"

using namespace pugi;

namespace orb_parameters
{
class startup_parameters
{
public:
	startup_parameters(const char* eth0, const char* eth1, const char* file_path = "./r2h_task_user_parameters.xml", const char* lic_path = "./lic.bin");
	startup_parameters(const startup_parameters&) = delete;
	startup_parameters(const startup_parameters&&) = delete;
	startup_parameters& operator =(const startup_parameters&) = delete;
	startup_parameters& operator =(const startup_parameters&&) = delete;
	~startup_parameters() = default;

	CPU_CFG_T cpu_configuration{};
	EVENT_LOGGER_T default_logger{EVENT_LOGGER_T::SPD_LOG};
	EVENT_LOGGER_CFG_T logger_configuration{};
	DEVICE_IO_SCAN_CFG_T io_scan_task_configuration{};
	DEVICE_CONTROL_CFG_T dev_control_task_configuration{};
	DLINK_SERVER_CFG_T dlink_server_configuration{};
	RLINK_SERVER_CFG_T rlink_server_configuration{};
	ILINK_SERVER_CFG_T ilink_server_configuration{};
	SLMP_SERVER_CFG_T slmp_server_configuration{};
	std::vector<std::shared_ptr<LOCAL_MODULE_CFG_T>> local_modules;
	std::vector<std::shared_ptr<REMOTE_MODULE_CFG_T>> remote_modules{};

	const MD5_HASH& file_hash;
	bool hash_available() const noexcept;

	bool lic_passed() const noexcept;
	ORBMENT_FUNCTION_MASK_T function_mask() const noexcept;

	int32_t io_scan_task_timer_idx() const noexcept;
	int32_t dev_control_task_timer_idx() const noexcept;
private:
	xml_document __user_parameters_doc;

	Md5Context __file_md5_context;
	bool __hash_available{false};
	MD5_HASH __file_hash{};

	LICENCE_ARRAY_T __licence_array{};
	uint8_t __decrypted_array[RSA_MAX_MODULUS_LEN];
	uint32_t __decrypted_array_length{};
	bool __lic_passed{false};
	AUTHORIZATION_CODE_T __authorization_code{};
	static const char* __AMEC;
	static const uint32_t __ALEN;
	static const uint8_t __RSA_MODULUS_ARRAY[];
	static const uint8_t __RSA_EXPONENT_ARRAY[];

	void __init_file_hash(const char* file_path);
	void __init_authorization_code(const char* eth0, const char* eth1, const char* file_path);
	void __init_ecat_slaves(const char* file_path, std::vector<std::map<std::string, int32_t>> &subs);
};

inline bool startup_parameters::hash_available() const noexcept{
	return __hash_available;
}
inline bool startup_parameters::lic_passed() const noexcept{
//#ifdef EVALUATION
//	return true;
//#else
	return __lic_passed;
//#endif
}
inline ORBMENT_FUNCTION_MASK_T startup_parameters::function_mask() const noexcept{
//#ifdef EVALUATION
//	ORBMENT_FUNCTION_MASK_T func{};
//	func.rt_daq = 1;
//	func.rt_rcp = 1;
//	return func;
//#else
	return __authorization_code.function_mask;
//#endif
}
inline int32_t startup_parameters::io_scan_task_timer_idx() const noexcept{
	return IO_SCAN_TASK_TIMER;
}
inline int32_t startup_parameters::dev_control_task_timer_idx() const noexcept{
	return DEV_CTRL_TASK_TIMER;
}
}


#endif /* MAIN_USER_PARAMETERS_HPP_ */
