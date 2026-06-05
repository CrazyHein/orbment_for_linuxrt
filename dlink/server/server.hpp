/*
 * server.hpp
 *
 *  Created on: 2026年2月9日
 *      Author: r2h
 */

#ifndef DLINK_SERVER_SERVER_HPP_
#define DLINK_SERVER_SERVER_HPP_

#include <pthread.h>
#include <semaphore.h>
#include <memory>
#include <atomic>
#include <tuple>

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"
#include "../../common/r_models.hpp"

#include "../protocol/protocol.hpp"
#include "../memory/segment.hpp"
#include "../memory/control_io.hpp"
#include "../memory/device_io.hpp"
#include "../memory/sys_info.hpp"
#include "../memory/task_info.hpp"
#include "../memory/user_io.hpp"

#include "server_error_code.hpp"

using namespace orb_common;

namespace orb_dlink
{
class remote_server: private protocol
{
public:
	remote_server(const std::shared_ptr<sys_info> &sys_info, const std::shared_ptr<task_info> &task_info,
			const std::shared_ptr<device_io> &device_io, const std::shared_ptr<user_io> &user_io,
			const std::shared_ptr<sys_control> &sys_control, const std::shared_ptr<task_control> &task_control);
	virtual ~remote_server();
	void start_server(uint16_t port, int32_t rtimeout, int32_t stimeout, int32_t listen_backlog, int32_t listen_priority, int32_t worker_priority);
	void stop_server();
	inline bool is_running() const noexcept{
		return __server_started == true;
	}
private:
	virtual std::tuple<uint16_t, uint8_t*> query_remote_data_ptr(PROTOCOL_FUNC_CODE_T func, MEMORY_SEGMENT_T segment, int32_t start, int32_t length) noexcept override;
	virtual int32_t sync_remote_data(PROTOCOL_FUNC_CODE_T func, MEMORY_SEGMENT_T segment, int32_t start, int32_t length, uint8_t *data_ptr) noexcept override;

private:
	uint8_t* __server_internal_buffer_ptr;
	int32_t __server_internal_buffer_size;


	static const char* __listen_routine_name;
	static const char* __worker_routine_name;

	std::shared_ptr<segment> __segments[6];

	bool __server_started{false};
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
};


}



#endif /* DLINK_SERVER_SERVER_HPP_ */
