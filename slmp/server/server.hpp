/*
 * server.hpp
 *
 *  Created on: 2026年3月20日
 *      Author: r2h
 */

#ifndef SLMP_SERVER_SERVER_HPP_
#define SLMP_SERVER_SERVER_HPP_

#include <vector>
#include <map>
#include <semaphore.h>
#include <atomic>
#include <memory>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"

#include "../memory/d_registers.hpp"
#include "../message/msg.hpp"

using namespace orb_common;

namespace orb_slmp
{
typedef enum class SERVER_STATUS
{
	STOPPED 						= 0x0000,
	RUNNING							= 0x0001
}SERVER_STATUS_T;

class server
{
public:
	server(const std::shared_ptr<d_registers> &d, const std::shared_ptr<d_registers> &w, size_t rbuffer_size = 4096, size_t sbuffer_size = 4096, size_t concurrent = 4);
	virtual ~server();

	void start_server(uint16_t port, int32_t rtimeout, int32_t stimeout, int32_t listen_backlog, int32_t listen_priority, int32_t worker_priority);
	void stop_server();

	SERVER_STATUS_T status();

private:
	const size_t __rbuffer_size, __sbuffer_size;
	const size_t __concurrent;

	std::shared_ptr<d_registers> __d{nullptr};
	std::shared_ptr<d_registers> __w{nullptr};
	pthread_mutex_t __server_op_mutex{};


	SERVER_STATUS_T __status{SERVER_STATUS_T::STOPPED};
	uint16_t __port{};
	int32_t __rtimeout{}, __stimeout{}, __backlog{};
	timespec __rtimeout_s{}, __stimeout_s{};
	int32_t __listen_priority{}, __worker_priority{};

	pthread_t __listen_thread_handle{0};
	std::map<pthread_t, message*> __workers_storage;
	std::vector<pthread_t> __obsolete_workers;
	pthread_mutex_t __obsolete_workers_op_mutex{};
	message* __temporary_message{nullptr};
	pthread_t __temporary_worker_handle{0};
	bool __temporary_worker_running = false;
	int32_t __temporary_socket_handle = INVALID_SOCKET_VALUE;
	int32_t __listen_socket{INVALID_SOCKET_VALUE};
	sem_t __worker_sem{};
	std::atomic<bool> __stop_flag{false};

	static void* __listen_routine(void *param);
	static void* __worker_routine(void *param);
	void __dispatch_host_request(int32_t rtimeout, int32_t stimeout);

	void __clean() noexcept;

	inline static const char* __listen_routine_name = "slmp_listen";
	inline static const char* __worker_routine_name = "slmp_work";
};


}







#endif /* SLMP_SERVER_SERVER_HPP_ */
