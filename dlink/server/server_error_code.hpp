/*
 * server_error_code.hpp
 *
 *  Created on: 2026年2月9日
 *      Author: r2h
 */

#ifndef DLINK_SERVER_SERVER_ERROR_CODE_HPP_
#define DLINK_SERVER_SERVER_ERROR_CODE_HPP_

namespace orb_dlink_server_error
{

const uint16_t INVALID_MEMORY_SEGMENT 		 = ((uint16_t)(0x0001));
const uint16_t UNSUPPORTED_FUNCTION 		 = ((uint16_t)(0x0002));
const uint16_t ACCESS_DENIED				 = ((uint16_t)(0x0003));
const uint16_t OUT_OF_SERVER_INTERNAL_BUFFER = ((uint16_t)(0x0004));

}


#endif /* DLINK_SERVER_SERVER_ERROR_CODE_HPP_ */
