/*
 * device_helpers.hpp
 *
 *  Created on: 2026年6月15日
 *      Author: r2h
 */

#ifndef MAIN_DEVICE_HELPER_DEVICE_HELPERS_HPP_
#define MAIN_DEVICE_HELPER_DEVICE_HELPERS_HPP_

#ifdef MXRL

#include "./discrete/r_xy_device_helper.hpp"
#include "./analog/ad/r_ad_device_helper.hpp"
#include "./analog/da/r_da_device_helper.hpp"
#include "./analog/ti/r_ti_device_helper.hpp"
#include "./analog/tc/r_tc_device_helper.hpp"
#include "./net/ecat/r_ec92_device_helper.hpp"
#endif

#include "./shm/ecat/shm_ecat_io_master_device_helper.hpp"
#include "./shm/generic/shm_generic_device_helper.hpp"
#include "./net/cip/cip_assembly_io_helper.hpp"







#endif /* MAIN_DEVICE_HELPER_DEVICE_HELPERS_HPP_ */
