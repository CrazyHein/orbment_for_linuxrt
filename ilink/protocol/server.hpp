/*
 * server.hpp
 *
 *  Created on: 2026年3月6日
 *      Author: r2h
 */

#ifndef ILINK_PROTOCOL_SERVER_HPP_
#define ILINK_PROTOCOL_SERVER_HPP_

#include <semaphore.h>
#include <atomic>

#include "data_packager.hpp"
#include "protocol_common.hpp"
#include "../engine/engine.hpp"

namespace orb_ilink
{
typedef void (*ilink_logger)(void* handle, error_classification_t cls, int32_t code, std::string_view source, std::string_view msg);

typedef enum class SERVER_STATUS
{
	STOPPED 						= 0x0000,
	RUNNING							= 0x0001
}SERVER_STATUS_T;

class protocol_server : public data_packager
{
public:
	protocol_server(const std::shared_ptr<engine> &e, void* controller, ilink_logger logger, pthread_mutex_t *ext_lock);
	virtual ~protocol_server();

	void start_server(uint16_t port, int32_t rtimeout, int32_t stimeout, int32_t listen_backlog, int32_t listen_priority, int32_t worker_priority);
	void stop_server();

	SERVER_STATUS_T status();

	static constexpr int32_t server_buffer_size = (ILINK_MAX_PACKAGE_SIZE - sizeof(DATA_PACKAGE_HEAD_T))*ILINK_MAX_PACKAGE_QUANTITY;
	static constexpr int32_t download_size = server_buffer_size - sizeof(PROTOCOL_RECIPE_DOWNLOAD_RSQ_FRAME_T);
	static constexpr int32_t echo_size = server_buffer_size - sizeof(PROTOCOL_RECIPE_ECHO_RSP_FRAME_T);

private:
	static const char* __listen_routine_name;
	static const char* __worker_routine_name;

	std::shared_ptr<engine> __engine_ptr;
	void* __controller_ptr;
	ilink_logger __logger;
	uint8_t* __server_buffer_ptr{nullptr};
	pthread_mutex_t __server_op_mutex{};

	SERVER_STATUS_T __status{SERVER_STATUS_T::STOPPED};
	uint16_t __port{};
	int32_t __rtimeout{}, __stimeout{}, __backlog{};
	timespec __rtimeout_s{}, __stimeout_s{};
	int32_t __listen_priority{}, __worker_priority{};

	pthread_t __listen_thread_handle{0};
	pthread_t __worker_thread_handle{0};
	bool __worker_thread_running = false;
	int32_t __listen_socket{INVALID_SOCKET_VALUE};
	sem_t __worker_sem{};
	std::atomic<bool> __stop_flag{false};

	static void* __listen_routine(void *param);
	static void* __worker_routine(void *param);
	void __dispatch_host_request(const timespec &rtimeout, const timespec &stimeout);
	void __target_log(error_classification_t cls, int32_t code, std::string_view source, std::string_view msg) noexcept;

	void __clean() noexcept;
};
}







#endif /* ILINK_PROTOCOL_SERVER_HPP_ */
