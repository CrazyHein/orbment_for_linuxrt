/*
 * memory_def.hpp
 *
 *  Created on: 2026年3月23日
 *      Author: r2h
 */

#ifndef SLMP_MEMORY_MEMORY_DEF_HPP_
#define SLMP_MEMORY_MEMORY_DEF_HPP_

#include "../../common/error_code.hpp"
#include "../../common/exception.hpp"

using namespace orb_common;

namespace orb_slmp
{
typedef struct memory_block
{
	size_t offset = 0;
	size_t word_size = 0;
	uint16_t* data_ptr = nullptr;
}memory_block_t;



}



#endif /* SLMP_MEMORY_MEMORY_DEF_HPP_ */
