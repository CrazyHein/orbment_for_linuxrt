/*
 * user_parameters.cpp
 *
 *  Created on: 2026年2月19日
 *      Author: r2h
 */
#include <set>

#include <driver/driver.hpp>

#include <socket/socket.hpp>
#include <encryption/rsa2048/keys.h>
#include "user_parameters.hpp"

namespace orb_parameters
{
const char* startup_parameters::__AMEC = "AMEC Next Generation Control System";
const uint32_t startup_parameters::__ALEN = sizeof("AMEC Next Generation Control System");
const uint8_t startup_parameters::__RSA_EXPONENT_ARRAY[] = { 64, 77, 68 };
const uint8_t startup_parameters::__RSA_MODULUS_ARRAY[] = { 226,193, 40, 20, 10,116, 22,208,  7, 71, 77,190, 65,122,215, 57,
															217,118,199,195,237,124, 35, 24,108,246,  7,228,108,132,  4, 87,
															197,224, 64, 17,132, 70,111,105,232, 55,144, 59, 55, 38,239, 23,
															 73,216,100, 18,124,246, 15, 50,187, 58,133, 47,50, 250, 33, 66,
															  4, 29,117,135,185,198, 11,192,186,162,250, 86,204,247,  3, 24,
															 12,100, 64,160,250,123,201,224,204,183,218,126,251,154, 51,226,
															215,188, 83, 33,227, 46,244, 80,152,190,214, 43,  4, 82,120, 69,
															 49, 65,104,134,98, 167,226, 74,195, 46, 60, 33, 66, 57, 32,161,
															 51, 90, 55, 13,239,216, 12,120,211,194,185,140, 50, 66,141, 27,
															193,145,211,  6,  3, 85,237,127,235, 80, 14,151,  5,101,  2, 17,
															255,203, 44,  1, 22, 74, 93, 70, 32,175, 80,249, 76,148, 51, 24,
															250,191, 34,222,240,232,122,200,207,121,250, 31,211, 17,197,146,
															107,181,215,149, 38,183, 60,183,244,253,214, 45, 70,198, 21,249,
															130, 52,178, 68, 28,132,142, 33,  2, 50,140, 95,217,  4, 95, 51,
															 63,185, 63,143, 19, 49, 17,217,156,178, 11,  0,138, 61,148, 18,
															 52,212,149,114,116,  6,122, 31, 15,204,203, 69,  9,246,127,166 };

startup_parameters::startup_parameters(const char* eth0, const char* eth1, const char* file_path, const char* lic_path): file_hash{__file_hash}
{
	auto ret = __user_parameters_doc.load_file(file_path);
	if(ret.status != status_ok )
		throw pugixml_ex(ret.description());

	xpath_node configurationpath, node1, node2, node3, node4;
	xml_node parameters = __user_parameters_doc.document_element();
	for (xml_node parameter = parameters.first_child(); parameter; parameter = parameter.next_sibling())
	{
		if(strcmp(parameter.name(), "HostCPU") == 0)
		{
			xpath_node configurationpath = parameter.select_node("Address");
			cpu_configuration.set_addr(configurationpath.node().text().as_uint(cpu_configuration.addr));
		}
		else if(strcmp(parameter.name(), "ExtensionModules") == 0)
		{
			for(xml_node module = parameter.first_child(); module; module = module.next_sibling())
			{
				auto cfg = std::make_shared<LOCAL_MODULE_CFG_T>();
				node1 = module.select_node("ID");
				node2 = module.select_node("Switch");
				node3 = module.select_node("Address");
				node4 = module.select_node("BitSize");
				cfg->set_id(node1.node().text().as_uint((uint32_t)cfg->r_id),
						node2.node().text().as_uint(cfg->r_sw),
						node3.node().text().as_uint(cfg->r_addr),
						node4.node().text().as_uint(cfg->r_bits));
				node1 = module.select_node("ExtraInputDataOffset");
				node2 = module.select_node("ExtraInputDataSize");
				node3 = module.select_node("ExtraOutputDataOffset");
				node4 = module.select_node("ExtraOutputDataSize");
				cfg->set_refresh_range(node1.node().text().as_int(cfg->extra_input_data_offset_in_word),
						node2.node().text().as_int(cfg->extra_input_data_size_in_word),
						node3.node().text().as_int(cfg->extra_output_data_offset_in_word),
						node4.node().text().as_int(cfg->extra_output_data_size_in_word));

				configurationpath = module.select_node("ENI");
				if(configurationpath.node())
					__init_ecat_slaves(configurationpath.node().text().as_string(), cfg->subs);

				local_modules.push_back(cfg);
			}
		}
		else if(strcmp(parameter.name(), "EthernetModules") == 0)
		{
			std::set<int32_t> timerIds;
			for(xml_node module = parameter.first_child(); module; module = module.next_sibling())
			{
				auto cfg = std::make_shared<REMOTE_MODULE_CFG_T>();
				node1 = module.select_node("ID");
				node2 = module.select_node("Switch");
				node3 = module.select_node("IP");
				node4 = module.select_node("Port");
				cfg->set_id(node1.node().text().as_uint((uint32_t)cfg->ip_id),
						node2.node().text().as_uint(cfg->ip_sw),
						node3.node().text().as_string(cfg->ip_addr),
						node4.node().text().as_uint(cfg->ip_port));
				node1 = module.select_node("Timeout");
				node2 = module.select_node("Interval");
				node3 = module.select_node("Timer");
				cfg->set_timer(node1.node().text().as_int(cfg->ip_timeout),
						node2.node().text().as_int(cfg->ip_interval),
						node3.node().text().as_int(cfg->ip_timer_idx));
				if(timerIds.find(cfg->ip_timer_idx) != timerIds.end())
					throw orbment_ex(error_classification_t::orbment, PARAM_DUPLICATED_REMOTE_TIMER_IDX, node3.node().text().as_string());
				timerIds.insert(cfg->ip_timer_idx);
				node1 = module.select_node("Priority");
				cfg->set_priority(node1.node().text().as_int());
				node1 = module.select_node("InputDataOffset");
				node2 = module.select_node("InputDataSize");
				node3 = module.select_node("OutputDataOffset");
				node4 = module.select_node("OutputDataSize");
				cfg->set_refresh_range(node1.node().text().as_int(cfg->input_data_offset_in_word),
						node2.node().text().as_int(cfg->input_data_size_in_word),
						node3.node().text().as_int(cfg->output_data_offset_in_word),
						node4.node().text().as_int(cfg->output_data_size_in_word));


				remote_modules.push_back(cfg);
			}
		}
		else if(strcmp(parameter.name(), "RuntimeConfiguration") == 0)
		{
			configurationpath = parameter.select_node("EventLogger");
			if(strcmp(configurationpath.node().first_child().value(), "CCPU_BUILT_IN_LOGGER") == 0)
				default_logger = EVENT_LOGGER_T::CCPU_LOGGER;
			else if(strcmp(configurationpath.node().first_child().value(), "SPD_ROTATING_LOGGER") == 0)
				default_logger = EVENT_LOGGER_T::SPD_LOG;

			configurationpath = parameter.select_node("EventLoggerConfiguration/Priority");
			logger_configuration.set_priority(configurationpath.node().text().as_int(logger_configuration.async_task_posix_priority));
			configurationpath = parameter.select_node("EventLoggerConfiguration/StackBytes");
			logger_configuration.set_stack(configurationpath.node().text().as_uint(logger_configuration.async_task_stack_size_in_byte));
			configurationpath = parameter.select_node("EventLoggerConfiguration/QueueDepth");
			logger_configuration.set_queue_depth(configurationpath.node().text().as_uint(logger_configuration.async_message_queue_depth));

			configurationpath = parameter.select_node("DeviceIOScanTask/Priority");
			io_scan_task_configuration.set_priority(configurationpath.node().text().as_int(io_scan_task_configuration.task_posix_priority));
			configurationpath = parameter.select_node("DeviceIOScanTask/Clock");
			io_scan_task_configuration.set_clock_source(configurationpath.node().text().as_string(io_scan_task_configuration.get_clock_source_name()));
			configurationpath = parameter.select_node("DeviceIOScanTask/Period");
			io_scan_task_configuration.set_period(configurationpath.node().text().as_uint(io_scan_task_configuration.task_period_in_ms));
			configurationpath = parameter.select_node("DeviceIOScanTask/StackBytes");
			io_scan_task_configuration.set_stack(configurationpath.node().text().as_uint(io_scan_task_configuration.task_stack_size_in_byte));

			configurationpath = parameter.select_node("DeviceControlTask/Priority");
			dev_control_task_configuration.set_priority(configurationpath.node().text().as_int(dev_control_task_configuration.task_posix_priority));
			configurationpath = parameter.select_node("DeviceControlTask/Period");
			dev_control_task_configuration.set_period(configurationpath.node().text().as_uint(dev_control_task_configuration.task_period_in_ms));
			configurationpath = parameter.select_node("DeviceControlTask/StackBytes");
			dev_control_task_configuration.set_stack(configurationpath.node().text().as_uint(dev_control_task_configuration.task_stack_size_in_byte));

			configurationpath = parameter.select_node("DLinkService/Priority");
			dlink_server_configuration.set_priority(configurationpath.node().text().as_int(dlink_server_configuration.task_posix_priority));
			configurationpath = parameter.select_node("DLinkService/Port");
			dlink_server_configuration.set_port(configurationpath.node().text().as_uint(dlink_server_configuration.server_port));
			node1 = parameter.select_node("DLinkService/Recv");
			node2 = parameter.select_node("DLinkService/Send");
			dlink_server_configuration.set_timeout(node1.node().text().as_int(dlink_server_configuration.recv_timeout_in_ms), node2.node().text().as_int(dlink_server_configuration.send_timeout_in_ms));
			configurationpath = parameter.select_node("DLinkService/ReservedBytes");
			dlink_server_configuration.set_user_space(configurationpath.node().text().as_uint(dlink_server_configuration.user_io_size_in_byte));

			configurationpath = parameter.select_node("ILinkService/Priority");
			ilink_server_configuration.set_priority(configurationpath.node().text().as_int(ilink_server_configuration.task_posix_priority));
			configurationpath = parameter.select_node("ILinkService/Port");
			ilink_server_configuration.set_port(configurationpath.node().text().as_uint(ilink_server_configuration.server_port));
			node1 = parameter.select_node("ILinkService/Recv");
			node2 = parameter.select_node("ILinkService/Send");
			ilink_server_configuration.set_timeout(node1.node().text().as_int(ilink_server_configuration.recv_timeout_in_ms), node2.node().text().as_int(ilink_server_configuration.send_timeout_in_ms));
			configurationpath = parameter.select_node("ILinkService/StepCapacity");
			ilink_server_configuration.set_capacity(configurationpath.node().text().as_uint(ilink_server_configuration.step_capacity));

			configurationpath = parameter.select_node("RLinkService/Priority");
			rlink_server_configuration.set_priority(configurationpath.node().text().as_int(rlink_server_configuration.task_posix_priority));
			configurationpath = parameter.select_node("RLinkService/Port");
			rlink_server_configuration.set_port(configurationpath.node().text().as_uint(rlink_server_configuration.server_port));
			node1 = parameter.select_node("RLinkService/Recv");
			node2 = parameter.select_node("RLinkService/Send");
			rlink_server_configuration.set_timeout(node1.node().text().as_int(rlink_server_configuration.recv_timeout_in_ms), node2.node().text().as_int(rlink_server_configuration.send_timeout_in_ms));
			configurationpath = parameter.select_node("RLinkService/ReservedWords");
			rlink_server_configuration.set_reserved(configurationpath.node().text().as_uint(rlink_server_configuration.reserved_memory_in_word));
			configurationpath = parameter.select_node("RLinkService/AcquisitionRate");
			rlink_server_configuration.set_daq_rate(configurationpath.node().text().as_uint(rlink_server_configuration.acquisition_rate));

			configurationpath = parameter.select_node("SLMPService/Priority");
			slmp_server_configuration.set_priority(configurationpath.node().text().as_int(slmp_server_configuration.task_posix_priority));
			configurationpath = parameter.select_node("SLMPService/Port");
			slmp_server_configuration.set_port(configurationpath.node().text().as_uint(slmp_server_configuration.server_port));
			node1 = parameter.select_node("SLMPService/Recv");
			node2 = parameter.select_node("SLMPService/Send");
			slmp_server_configuration.set_timeout(node1.node().text().as_int(slmp_server_configuration.recv_timeout_in_ms), node2.node().text().as_int(slmp_server_configuration.send_timeout_in_ms));
			configurationpath = parameter.select_node("SLMPService/Buffer");
			slmp_server_configuration.set_buffer(configurationpath.node().text().as_uint(slmp_server_configuration.recv_buffer_size), configurationpath.node().text().as_uint(slmp_server_configuration.send_buffer_size));
			slmp_server_configuration.set_device(parameter.select_node("SLMPService/DevD/Size").node().text().as_uint(slmp_server_configuration.dev_d_size_in_word),
												 parameter.select_node("SLMPService/DevW/Size").node().text().as_uint(slmp_server_configuration.dev_w_size_in_word));
		}
	}
	__user_parameters_doc.reset();
	__init_file_hash(file_path);
	__init_authorization_code(eth0, eth1, lic_path);
}

void startup_parameters::__init_file_hash(const char* file_path)
{
	uint8_t* buffer = new uint8_t[128];
	size_t readSize = 0;
	FILE* fd = fopen(file_path, "rb");
	if(fd != 0)
	{
		Md5Initialise(&__file_md5_context);
		do
		{
			readSize = fread(buffer, 1, sizeof(buffer), fd);
			Md5Update(&__file_md5_context, buffer, readSize);
		}while(readSize != 0);
		fclose(fd);

		Md5Finalise(&__file_md5_context, &__file_hash);
		__hash_available = true;
	}
	else
	{
		memset(&__file_hash, 0, sizeof(__file_hash));
		__hash_available = false;
	}
	delete[] buffer;
}

void startup_parameters::__init_authorization_code(const char* eth0, const char* eth1, const char* lic_path)
{
	char devSerialNo[SERIAL_NO_LENGTH] = {0};
	orb_utility::get_serial_no(devSerialNo, SERIAL_NO_LENGTH);
//	uint8_t devPHY[12] = {0};
	orb_utility::PHY_ADDR phy0;
	orb_utility::PHY_ADDR phy1;
	orb_utility::get_phyical_address(eth0, phy0);
	orb_utility::get_phyical_address(eth1, phy1);
//	CCPU_GetSerialNo(devSerialNo, 16);
//	CCPU_GetIDInfo(devPHY, 12);

	FILE* fd = nullptr;
	fd = fopen(lic_path, "rb");
	if(fd == nullptr)
		return;

	size_t readSize = fread(&__licence_array, 1, sizeof(__licence_array), fd);
	fclose(fd);
	if(readSize != sizeof(__licence_array) || __licence_array.encrypted_length != RSA_MAX_MODULUS_LEN)
		return;

	rsa_pk_t pk = {0};
	pk.bits = KEY_M_BITS;
	uint8_t modulusArray[] = {  226,193, 40, 20, 10,116, 22,208,  7, 71, 77,190, 65,122,215, 57,
	                    		217,118,199,195,237,124, 35, 24,108,246,  7,228,108,132,  4, 87,
	                    		197,224, 64, 17,132, 70,111,105,232, 55,144, 59, 55, 38,239, 23,
	                    		 73,216,100, 18,124,246, 15, 50,187, 58,133, 47,50, 250, 33, 66,
	                    		  4, 29,117,135,185,198, 11,192,186,162,250, 86,204,247,  3, 24,
	                    		 12,100, 64,160,250,123,201,224,204,183,218,126,251,154, 51,226,
	                    		215,188, 83, 33,227, 46,244, 80,152,190,214, 43,  4, 82,120, 69,
	                    		 49, 65,104,134,98, 167,226, 74,195, 46, 60, 33, 66, 57, 32,161,
	                    		 51, 90, 55, 13,239,216, 12,120,211,194,185,140, 50, 66,141, 27,
	                    		193,145,211,  6,  3, 85,237,127,235, 80, 14,151,  5,101,  2, 17,
	                    		255,203, 44,  1, 22, 74, 93, 70, 32,175, 80,249, 76,148, 51, 24,
	                    		250,191, 34,222,240,232,122,200,207,121,250, 31,211, 17,197,146,
	                    		107,181,215,149, 38,183, 60,183,244,253,214, 45, 70,198, 21,249,
	                    		130, 52,178, 68, 28,132,142, 33,  2, 50,140, 95,217,  4, 95, 51,
	                    		 63,185, 63,143, 19, 49, 17,217,156,178, 11,  0,138, 61,148, 18,
	                    		 52,212,149,114,116,  6,122, 31, 15,204,203, 69,  9,246,127,166 };
	uint8_t exponentArray[] = { 64, 77, 68 };
    for(size_t i = 0; i < sizeof(modulusArray); ++i){
    	modulusArray[i] ^= __AMEC[i % (__ALEN - 1)];
    }
    for(size_t i = 0; i < sizeof(exponentArray); ++i){
    	exponentArray[i] ^= __AMEC[i % (__ALEN - 1)];
    }
	memcpy(&pk.modulus[RSA_MAX_MODULUS_LEN - sizeof(modulusArray)], modulusArray, sizeof(modulusArray));
	memcpy(&pk.exponent[RSA_MAX_MODULUS_LEN - sizeof(exponentArray)], exponentArray, sizeof(exponentArray));

	if(rsa_public_decrypt(__decrypted_array, &__decrypted_array_length, __licence_array.encrypted_array, __licence_array.encrypted_length, &pk) != 0
			|| __decrypted_array_length != 19 + sizeof(AUTHORIZATION_CODE_T))
		return;

	memcpy(&__authorization_code, &__decrypted_array[19], sizeof(AUTHORIZATION_CODE_T));

	if(strncmp(devSerialNo, __authorization_code.serial_no, sizeof(__authorization_code.serial_no)) == 0 &&
			strncmp((char*)phy0, (char*)__authorization_code.phy_ch1, sizeof(__authorization_code.phy_ch1)) == 0&&
			strncmp((char*)phy1, (char*)__authorization_code.phy_ch2, sizeof(__authorization_code.phy_ch1)) == 0)
		__lic_passed = true;
	else
	{
		__authorization_code.clear();
		__lic_passed = false;
	}
}

void startup_parameters::__init_ecat_slaves(const char* file_path, std::vector<std::map<std::string, int32_t>> &subs)
{
	xml_document eni;
	bool identityAsPhysAddr = false;
	int32_t sendWords = 0, recvWords = 0;
	int32_t bitLength = 0;
	auto ret = eni.load_file(file_path);
	if(ret.status != status_ok )
		throw pugixml_ex(ret.description());

	xpath_node_set slaves = eni.select_nodes("/EtherCATConfig/Config/Slave");//SMART_ECAT ENI Files
	if(slaves.size() == 0)
	{
		slaves = eni.select_nodes("/EncryptedEtherCATConfig/Config/Slave");//EC92 ENI Files
//		identityAsPhysAddr = false;
	}

	for(auto slave = slaves.begin(); slave != slaves.end(); ++slave)
	{
		std::map<std::string, int32_t> sub{};
		xpath_node path = slave->node().select_node("Info/Identification");
		if(path.node() && identityAsPhysAddr)
			sub["PHYS_ADDR"] = path.node().attribute("Value").as_int();
		else
		{
			path = slave->node().select_node("Info/PhysAddr");
			sub["PHYS_ADDR"] = path.node().text().as_int();
		}
		xpath_node_set paths;
		paths = slave->node().select_nodes("ProcessData/Send/BitLength");
		bitLength = 0;
		for (xpath_node_set::const_iterator path = paths.begin(); path != paths.end(); ++path)
			bitLength += path->node().text().as_int();
		sub["RX_BIT_LENGTH"] = bitLength;
		sub["RX_WORD_OFFSET"] = sendWords;
		sendWords += bitLength / 16 + (bitLength % 16 == 0? 0 : 1);

		paths = slave->node().select_nodes("ProcessData/Recv/BitLength");
		bitLength = 0;
		for (xpath_node_set::const_iterator path = paths.begin(); path != paths.end(); ++path)
			bitLength += strtol(path->node().first_child().value(), 0, 0);
		sub["TX_BIT_LENGTH"]= bitLength;
		sub["TX_WORD_OFFSET"] = recvWords;
		recvWords += bitLength / 16 + (bitLength % 16 == 0? 0 : 1);

		subs.emplace_back(std::move(sub));
	}
}
}
