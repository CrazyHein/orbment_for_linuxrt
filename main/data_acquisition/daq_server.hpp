/*
 * daq_server.hpp
 *
 *  Created on: 2026年2月13日
 *      Author: r2h
 */

#ifndef MAIN_DATA_ACQUISITION_DAQ_SERVER_HPP_
#define MAIN_DATA_ACQUISITION_DAQ_SERVER_HPP_

#include <pthread.h>
#include <semaphore.h>
#include <memory>
#include <atomic>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include <socket/socket.hpp>

#include "data_queue.hpp"
#include "daq_protocol.hpp"

#include "../../dlink/memory/task_info.hpp"
#include "../logger/abstract_logger.hpp"

using namespace orb_common;

namespace orb_main
{
typedef enum class DAQ_SERVER_STATUS
{
	STOPPED 						= 0x0000,
	RUNNING							= 0x0001
}DAQ_SERVER_STATUS_T;


class daq_server
{
public:
	daq_server(const char* ip, uint16_t port, const std::shared_ptr<daq_data_queue> &data_queue,
			MD5_HASH &var_md5, MD5_HASH &io_md5,
			int32_t listen_priority, int32_t worker_priority, int32_t rtimeout, int32_t wtimeout,
			const std::shared_ptr<orb_dlink::task_info> &task_info_segment, const orb_dlink::SEGMENT_TASK_INFO_ITEM_T &daq_task_info_item,
			const std::shared_ptr<abstract_logger> &logger_ptr);
	virtual ~daq_server();

	void start();
	void stop();
	DAQ_SERVER_STATUS_T status();

private:
	daq_protocol __protocol;
	orb_utility::IPv4_STRING __binding_ip;
	uint16_t __binding_port;

	DAQ_SERVER_STATUS_T __status{DAQ_SERVER_STATUS_T::STOPPED};

	int32_t __listen_priority, __worker_priority;
	int32_t __listen_socket{INVALID_SOCKET_VALUE}, __worker_socket{INVALID_SOCKET_VALUE};
	pthread_t __listen_thread_handle{0};
	pthread_t __worker_thread_handle{0};
	bool __worker_thread_running = false;
	pthread_mutex_t __server_op_mutex{0};
	sem_t __workers_sem_guard{};
	std::atomic<bool> __stop_flag{false};

	std::shared_ptr<orb_dlink::task_info> __task_info_segment{nullptr};
	orb_dlink::SEGMENT_TASK_INFO_ITEM_T __daq_task_info_item;

	std::shared_ptr<abstract_logger> __logger;

	static void* __listen_routine(void *param);
	static void* __worker_routine(void *param);

	inline static const char* __listen_routine_name = "rlink_listen";//"rlink_server listening task";
	inline static const char* __worker_routine_name = "rlink_work";//"rlink_server working task";

	void __clean() noexcept;
};
}

#endif /* MAIN_DATA_ACQUISITION_DAQ_SERVER_HPP_ */
