/*
 * pdo_assistant.hpp
 *
 *  Created on: 2026年4月30日
 *      Author: r2h
 */

#ifndef MAIN_PDO_MANAGER_PDO_ASSISTANT_HPP_
#define MAIN_PDO_MANAGER_PDO_ASSISTANT_HPP_



#include "pdo_manager.hpp"

namespace orb_main
{
class pdo_assistant
{
public:
	pdo_assistant(const std::shared_ptr<pdo_manager> &mgr, pthread_t owner);
	~pdo_assistant();

	int32_t num_of_pdos(PDO_AREA_T area) const noexcept{
		return __pdo_manager_ptr->num_of_pdos(area);
	}

	void file_md5_hash(MD5_HASH *variable_catalogue, MD5_HASH *io_list) const noexcept{
		__pdo_manager_ptr->file_md5_hash(variable_catalogue, io_list);
	}

	PDO_MANAGER_FEATURES_T features() const noexcept{
		return __pdo_manager_ptr->features();
	}

	void write_reserved_pdo(RESERVED_PDO_KEY_T key, const void* data, uint32_t size);
	uint32_t read_reserved_pdo(RESERVED_PDO_KEY_T key, void* data, uint32_t size);
	void write_pdo(PDO_AREA_T area, uint32_t offset, uint32_t size, uint8_t* data);
	void read_pdo(PDO_AREA_T area, uint32_t offset, uint32_t size, uint8_t* data);

	void search_pdo(PDO_AREA_T area, uint32_t object_idx, PDO_INDEX_T &pdo_idx){
		__pdo_manager_ptr->search_pdo(area, object_idx, pdo_idx);
	}

	uint32_t search_pdo(PDO_AREA_T area, const char* name, uint32_t *object_ids, uint32_t size) noexcept{
		return __pdo_manager_ptr->search_pdo(area, name, object_ids, size);
	}

	uint8_t* unsafe_memory_ptr(PDO_AREA_T area, uint32_t object_idx, PDO_INDEX_T &pdo_idx){
		return __pdo_manager_ptr->unsafe_memory_ptr(area, object_idx, pdo_idx);
	}

	uint8_t* unsafe_memory_ptr(PDO_AREA_T area, const char* name, PDO_INDEX_T &pdo_idx){
		return __pdo_manager_ptr->unsafe_memory_ptr(area, name, pdo_idx);
	}

	uint32_t area_actual_size_in_word(PDO_AREA_T area) const noexcept{
		return __pdo_manager_ptr->area_actual_size_in_word(area);
	}

	uint32_t area_refresh_size_in_word(PDO_AREA_T area) const noexcept{
		return __pdo_manager_ptr->area_refresh_size_in_word(area);
	}

	void register_watchdog_outputs(const watchdog_output_registry&);
	void set_watchdog_reload_value(uint32_t ms);
	uint32_t get_watchdog_reload_value() const;
private:
	const std::shared_ptr<pdo_manager> 						__pdo_manager_ptr{};
	const pthread_t											__owner{};


};
}
#endif /* MAIN_PDO_MANAGER_PDO_ASSISTANT_HPP_ */
