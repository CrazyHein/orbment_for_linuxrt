/*
 * r_ti_device.cpp
 *
 *  Created on: 2026年2月4日
 *      Author: r2h
 */
#include <string.h>
#include <time.h>

#include <tools/tools.hpp>
#include <spdlog/fmt/fmt.h>

#include "mxrl.h"


#include "r_ti_device.hpp"

namespace orb_devices
{

const int16_t r_ti_device::R_TI_THERMOCOUPLE_INPUT_SETTING_RANGE[8][2] = {{-2700,13700},{-2700,10000},{-2100,12000},{-2700,4000},{0,18200},{-500,17600},{-500,17600},{-2700,13000}};
const int16_t r_ti_device::R_TI_RTD_INPUT_SETTING_RANGE[10][2] = {{-2000,8500},{-200,1200},{0,2000},{-1800,6000},{-200,1200},{0,2000},{0,0},{0,0},{-600,2500},{-2000,6500}};

const uint32_t r_ti_device::R_TI_BUFM_CH_MEASURED_VALUE[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFM_CH0_MEASURED_VALUE + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFM_CH0_MEASURED_VALUE + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFM_CH0_MEASURED_VALUE + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFM_CH0_MEASURED_VALUE + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFM_CH0_MEASURED_VALUE + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFM_CH0_MEASURED_VALUE + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFM_CH0_MEASURED_VALUE + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFM_CH0_MEASURED_VALUE + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD};//(400)

const uint32_t r_ti_device::R_TI_BUFM_CH_SCALING_VALUE[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFM_CH0_SCALING_VALUE + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFM_CH0_SCALING_VALUE + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFM_CH0_SCALING_VALUE + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFM_CH0_SCALING_VALUE + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFM_CH0_SCALING_VALUE + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFM_CH0_SCALING_VALUE + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFM_CH0_SCALING_VALUE + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFM_CH0_SCALING_VALUE + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//(402)

const uint32_t r_ti_device::R_TI_BUFS_CH_CONV_ENABLE[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_CONV_ENABLE + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONV_ENABLE + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_CONV_ENABLE + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONV_ENABLE + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_CONV_ENABLE + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONV_ENABLE + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_CONV_ENABLE + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONV_ENABLE + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((500)

const uint32_t r_ti_device::R_TI_BUFS_CH_AVERAGE_METHOD_SPEC[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_AVERAGE_METHOD_SPEC + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_AVERAGE_METHOD_SPEC + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_AVERAGE_METHOD_SPEC + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_AVERAGE_METHOD_SPEC + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_AVERAGE_METHOD_SPEC + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_AVERAGE_METHOD_SPEC + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_AVERAGE_METHOD_SPEC + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_AVERAGE_METHOD_SPEC + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((501)

const uint32_t r_ti_device::r_ti_device::R_TI_BUFS_CH_AVERAGE_METHOD_DATA[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_AVERAGE_METHOD_DATA + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_AVERAGE_METHOD_DATA + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_AVERAGE_METHOD_DATA + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_AVERAGE_METHOD_DATA + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_AVERAGE_METHOD_DATA + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_AVERAGE_METHOD_DATA + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_AVERAGE_METHOD_DATA + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_AVERAGE_METHOD_DATA + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((502)

const uint32_t r_ti_device::R_TI_BUFS_CH_PV_ALARM_FUNCTION[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_PV_ALARM_FUNCTION + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_FUNCTION + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_FUNCTION + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_FUNCTION + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_FUNCTION + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_FUNCTION + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_FUNCTION + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_FUNCTION + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((512)

const uint32_t r_ti_device::R_TI_BUFS_CH_RATE_ALARM_FUNCTION[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_RATE_ALARM_FUNCTION + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_FUNCTION + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_FUNCTION + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_FUNCTION + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_FUNCTION + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_FUNCTION + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_FUNCTION + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_FUNCTION + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((513)

const uint32_t r_ti_device::R_TI_BUFS_CH_PV_ALARM_UPPER_UPPER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_PV_ALARM_UPPER_UPPER_LIMIT + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_UPPER_UPPER_LIMIT + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_UPPER_UPPER_LIMIT + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_UPPER_UPPER_LIMIT + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_UPPER_UPPER_LIMIT + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_UPPER_UPPER_LIMIT + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_UPPER_UPPER_LIMIT + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_UPPER_UPPER_LIMIT + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((514)

const uint32_t r_ti_device::R_TI_BUFS_CH_PV_ALARM_UPPER_LOWER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_PV_ALARM_UPPER_LOWER_LIMIT + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_UPPER_LOWER_LIMIT + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_UPPER_LOWER_LIMIT + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_UPPER_LOWER_LIMIT + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_UPPER_LOWER_LIMIT + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_UPPER_LOWER_LIMIT + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_UPPER_LOWER_LIMIT + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_UPPER_LOWER_LIMIT + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((516)

const uint32_t r_ti_device::R_TI_BUFS_CH_PV_ALARM_LOWER_UPPER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_PV_ALARM_LOWER_UPPER_LIMIT + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_LOWER_UPPER_LIMIT + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_LOWER_UPPER_LIMIT + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_LOWER_UPPER_LIMIT + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_LOWER_UPPER_LIMIT + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_LOWER_UPPER_LIMIT + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_LOWER_UPPER_LIMIT + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_LOWER_UPPER_LIMIT + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((518)

const uint32_t r_ti_device::R_TI_BUFS_CH_PV_ALARM_LOWER_LOWER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_PV_ALARM_LOWER_LOWER_LIMIT + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_LOWER_LOWER_LIMIT + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_LOWER_LOWER_LIMIT + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_LOWER_LOWER_LIMIT + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_LOWER_LOWER_LIMIT + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_LOWER_LOWER_LIMIT + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_PV_ALARM_LOWER_LOWER_LIMIT + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_PV_ALARM_LOWER_LOWER_LIMIT + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((520)

const uint32_t r_ti_device::R_TI_BUFS_CH_RATE_ALARM_DETECTION_CYCLE[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_RATE_ALARM_DETECTION_CYCLE + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_DETECTION_CYCLE + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_DETECTION_CYCLE + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_DETECTION_CYCLE + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_DETECTION_CYCLE + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_DETECTION_CYCLE + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_DETECTION_CYCLE + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_DETECTION_CYCLE + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((522)

const uint32_t r_ti_device::R_TI_BUFS_CH_RATE_ALARM_UPPER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_RATE_ALARM_UPPER_LIMIT + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_UPPER_LIMIT + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_UPPER_LIMIT + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_UPPER_LIMIT + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_UPPER_LIMIT + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_UPPER_LIMIT + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_UPPER_LIMIT + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_UPPER_LIMIT + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((524)

const uint32_t r_ti_device::R_TI_BUFS_CH_RATE_ALARM_LOWER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_RATE_ALARM_LOWER_LIMIT + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_LOWER_LIMIT + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_LOWER_LIMIT + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_LOWER_LIMIT + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_LOWER_LIMIT + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_LOWER_LIMIT + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RATE_ALARM_LOWER_LIMIT + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RATE_ALARM_LOWER_LIMIT + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((526)

const uint32_t r_ti_device::R_TI_BUFS_CH_DISCONNECTION_DETECTION[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_DISCONNECTION_DETECTION + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_DISCONNECTION_DETECTION + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_DISCONNECTION_DETECTION + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_DISCONNECTION_DETECTION + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_DISCONNECTION_DETECTION + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_DISCONNECTION_DETECTION + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_DISCONNECTION_DETECTION + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_DISCONNECTION_DETECTION + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((530)

const uint32_t r_ti_device::R_TI_BUFS_CH_CONVERSION_AT_DISCONNECTION[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_CONVERSION_AT_DISCONNECTION + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONVERSION_AT_DISCONNECTION + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_CONVERSION_AT_DISCONNECTION + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONVERSION_AT_DISCONNECTION + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_CONVERSION_AT_DISCONNECTION + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONVERSION_AT_DISCONNECTION + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_CONVERSION_AT_DISCONNECTION + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONVERSION_AT_DISCONNECTION + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((531)

const uint32_t r_ti_device::R_TI_BUFS_CH_CONVERSION_VALUE_AT_DISCONNECTION[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_CONVERSION_VALUE_AT_DISCONNECTION + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONVERSION_VALUE_AT_DISCONNECTION + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_CONVERSION_VALUE_AT_DISCONNECTION + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONVERSION_VALUE_AT_DISCONNECTION + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_CONVERSION_VALUE_AT_DISCONNECTION + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONVERSION_VALUE_AT_DISCONNECTION + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_CONVERSION_VALUE_AT_DISCONNECTION + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_CONVERSION_VALUE_AT_DISCONNECTION + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((532)

const uint32_t r_ti_device::R_TI_BUFS_CH_SCALE_ENABLE[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_SCALE_ENABLE + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_ENABLE + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_ENABLE + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_ENABLE + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_ENABLE + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_ENABLE + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_ENABLE + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_ENABLE + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((546)

const uint32_t r_ti_device::R_TI_BUFS_CH_SCALE_RANGE_UPPER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_SCALE_RANGE_UPPER_LIMIT + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_RANGE_UPPER_LIMIT + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_RANGE_UPPER_LIMIT + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_RANGE_UPPER_LIMIT + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_RANGE_UPPER_LIMIT + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_RANGE_UPPER_LIMIT + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_RANGE_UPPER_LIMIT + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_RANGE_UPPER_LIMIT + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((548)

const uint32_t r_ti_device::R_TI_BUFS_CH_SCALE_RANGE_LOWER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_SCALE_RANGE_LOWER_LIMIT + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_RANGE_LOWER_LIMIT + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_RANGE_LOWER_LIMIT + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_RANGE_LOWER_LIMIT + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_RANGE_LOWER_LIMIT + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_RANGE_LOWER_LIMIT + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_RANGE_LOWER_LIMIT + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_RANGE_LOWER_LIMIT + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((550)

const uint32_t r_ti_device::R_TI_BUFS_CH_SCALE_WIDTH_UPPER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_SCALE_WIDTH_UPPER_LIMIT + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_WIDTH_UPPER_LIMIT + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_WIDTH_UPPER_LIMIT + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_WIDTH_UPPER_LIMIT + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_WIDTH_UPPER_LIMIT + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_WIDTH_UPPER_LIMIT + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_WIDTH_UPPER_LIMIT + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_WIDTH_UPPER_LIMIT + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((552)

const uint32_t r_ti_device::R_TI_BUFS_CH_SCALE_WIDTH_LOWER_LIMIT[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_SCALE_WIDTH_LOWER_LIMIT + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_WIDTH_LOWER_LIMIT + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_WIDTH_LOWER_LIMIT + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_WIDTH_LOWER_LIMIT + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_WIDTH_LOWER_LIMIT + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_WIDTH_LOWER_LIMIT + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_SCALE_WIDTH_LOWER_LIMIT + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_SCALE_WIDTH_LOWER_LIMIT + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((554)

const uint32_t r_ti_device::R_TI_BUFS_CH_RANGE_SETTING[R_TI_DEV_MAX_NUM_OF_CHANNEL] = {
		R_TI_BUFS_CH0_RANGE_SETTING + 0 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RANGE_SETTING + 1 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RANGE_SETTING + 2 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RANGE_SETTING + 3 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RANGE_SETTING + 4 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RANGE_SETTING + 5 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,
		R_TI_BUFS_CH0_RANGE_SETTING + 6 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD, R_TI_BUFS_CH0_RANGE_SETTING + 7 * R_TI_CHANNEL_BUFFER_SIZE_IN_WORD,};//((598)


std::shared_ptr<r_ti_device> r_ti_device::R60TD8_G(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask)
{
	return std::make_shared<r_ti_device>(base, R_TI_DEV_BIT_SIZE, R_MODEL_T::R60TD8_G, R_TI_DEV_TYPE_T::THERMOCOUPLE_IN, 8, mask, 30);
}
std::shared_ptr<r_ti_device> r_ti_device::R60RD8_G(uint32_t base, R_A_DEV_CHANNEL_MASK_T mask)
{
	return std::make_shared<r_ti_device>(base, R_TI_DEV_BIT_SIZE, R_MODEL_T::R60RD8_G, R_TI_DEV_TYPE_T::RTD_IN, 8, mask, 10);
}

r_ti_device::r_ti_device(uint32_t base, uint32_t size, R_MODEL_T id, R_TI_DEV_TYPE_T type, int32_t num_of_channels, R_A_DEV_CHANNEL_MASK_T mask, int32_t speed):
		r_buf_device(base, size, id), __device_type(type), __num_of_channels(num_of_channels),
		__channel_enable_mask(mask), __channel_conversion_speed(speed)
{
	if(num_of_channels > R_TI_DEV_MAX_NUM_OF_CHANNEL || num_of_channels <= 0)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} num_of_channels={} is out of range.", (uint16_t)id, base, num_of_channels);
		throw orbment_ex(error_classification_t::orbment, TI_NUM_OF_CHANNELS, temp);
	}

	__num_of_enabled_channels = 0;
	int32_t i = 0;
	while(i < num_of_channels)
	{
		__reset_channel_startup_parameters(i);
		if(((mask.mask_value) & (1<<i)) != 0)
			__num_of_enabled_channels++;
		i++;
	}

	__ad_conv_cycle = __num_of_enabled_channels * __channel_conversion_speed;

	startup_device();
}

r_ti_device::~r_ti_device(){}

void r_ti_device::startup_device(R_TI_CH_FUNCTION_SWITCH_T disconnectionDetectionAutoClr, R_TI_DEV_COLD_JUNCTION_T coldJunctionCompensation)
{
	//Sync Parameter
	int32_t i = 0;
	uint16_t channelEnabled = (uint16_t)R_TI_CH_FUNCTION_SWITCH_T::ENABLE, channelDisabled = (uint16_t)R_TI_CH_FUNCTION_SWITCH_T::DISABLE;
	_device_write_lock(nullptr);
	try
	{
		write_buffer(R_TI_BUFS_DISCONNECTION_DETECTION_AUTO_CLR, 1, (uint16_t*)&disconnectionDetectionAutoClr);
		if(__device_type == R_TI_DEV_TYPE_T::THERMOCOUPLE_IN)
			write_buffer(R_TI_BUFS_COLD_JUNCTION_COMPENSATION, 1, (uint16_t*)&coldJunctionCompensation);

		while(i < __num_of_channels)
		{
			if(((__channel_enable_mask.mask_value) & (1<<i)) != 0)
			{
				write_buffer(R_TI_BUFS_CH_CONV_ENABLE[i], 1, &channelEnabled);

				//range
				write_buffer(R_TI_BUFS_CH_RANGE_SETTING[i], 1, (uint16_t*)&(__channel_parameters[i].range));
				//average method
				write_buffer(R_TI_BUFS_CH_AVERAGE_METHOD_SPEC[i], 1, (uint16_t*)&(__channel_parameters[i].conv_method_setting.method));
				if(__channel_parameters[i].conv_method_setting.method != R_TI_CH_AVERAGE_METHOD_T::SAMPLING_PROCESSING)
					write_buffer(R_TI_BUFS_CH_AVERAGE_METHOD_DATA[i], 1, &(__channel_parameters[i].conv_method_setting.data.average_constant));

				//scale
				write_buffer(R_TI_BUFS_CH_SCALE_ENABLE[i], 1, (uint16_t*)&(__channel_parameters[i].scale_setting.scale_enable));
				if(__channel_parameters[i].scale_setting.scale_enable == R_TI_CH_FUNCTION_SWITCH_T::ENABLE)
				{
					write_buffer(R_TI_BUFS_CH_SCALE_RANGE_UPPER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].scale_setting.scale_range_upper_scale));
					write_buffer(R_TI_BUFS_CH_SCALE_RANGE_LOWER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].scale_setting.scale_range_lower_scale));
					write_buffer(R_TI_BUFS_CH_SCALE_WIDTH_UPPER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].scale_setting.scale_width_upper_scale));
					write_buffer(R_TI_BUFS_CH_SCALE_WIDTH_LOWER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].scale_setting.scale_width_lower_scale));
				}

				//alarm
				write_buffer(R_TI_BUFS_CH_PV_ALARM_FUNCTION[i], 1, (uint16_t*)&(__channel_parameters[i].alarm_setting.process_alarm_setting.alarm_enable));
				if(__channel_parameters[i].alarm_setting.process_alarm_setting.alarm_enable == R_TI_CH_FUNCTION_SWITCH_T::ENABLE)
				{
					write_buffer(R_TI_BUFS_CH_PV_ALARM_UPPER_UPPER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].alarm_setting.process_alarm_setting.alarm_upper_upper_limit));
					write_buffer(R_TI_BUFS_CH_PV_ALARM_UPPER_LOWER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].alarm_setting.process_alarm_setting.alarm_upper_lower_limit));
					write_buffer(R_TI_BUFS_CH_PV_ALARM_LOWER_UPPER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].alarm_setting.process_alarm_setting.alarm_lower_upper_limit));
					write_buffer(R_TI_BUFS_CH_PV_ALARM_LOWER_LOWER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].alarm_setting.process_alarm_setting.alarm_lower_lower_limit));
				}
				write_buffer(R_TI_BUFS_CH_RATE_ALARM_FUNCTION[i], 1, (uint16_t*)&(__channel_parameters[i].alarm_setting.rate_alarm_setting.alarm_enable));
				if(__channel_parameters[i].alarm_setting.rate_alarm_setting.alarm_enable == R_TI_CH_FUNCTION_SWITCH_T::ENABLE)
				{
					write_buffer(R_TI_BUFS_CH_RATE_ALARM_DETECTION_CYCLE[i], 1, (uint16_t*)&(__channel_parameters[i].alarm_setting.rate_alarm_setting.alarm_detection_cycle_in_times));
					write_buffer(R_TI_BUFS_CH_RATE_ALARM_UPPER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].alarm_setting.rate_alarm_setting.alarm_upper_limit));
					write_buffer(R_TI_BUFS_CH_RATE_ALARM_LOWER_LIMIT[i], 1, (uint16_t*)&(__channel_parameters[i].alarm_setting.rate_alarm_setting.alarm_lower_limit));
				}

				//disconnection detection
				write_buffer(R_TI_BUFS_CH_DISCONNECTION_DETECTION[i], 1, (uint16_t*)&(__channel_parameters[i].disconnection_detection_setting.detection_enable));
				if(__channel_parameters[i].disconnection_detection_setting.detection_enable == R_TI_CH_FUNCTION_SWITCH_T::ENABLE)
				{
					write_buffer(R_TI_BUFS_CH_CONVERSION_AT_DISCONNECTION[i], 1, (uint16_t*)&(__channel_parameters[i].disconnection_detection_setting.conversion_setting));
					if(__channel_parameters[i].disconnection_detection_setting.conversion_setting == R_TI_CH_CONVERSION_AT_DISCONNECTION_T::ANY_VALUE)
						write_buffer(R_TI_BUFS_CH_CONVERSION_VALUE_AT_DISCONNECTION[i], 1, (uint16_t*)&(__channel_parameters[i].disconnection_detection_setting.conversion_value));
				}

			}
			else
				write_buffer(R_TI_BUFS_CH_CONV_ENABLE[i], 1, &channelDisabled);

			i++;
		}


		//startup
		bool flag = false;
		write_y(R_TI_Y_OP_CONDITION_SET_REQ,0);
		do
			flag = read_x(R_TI_X_OP_CONDITION_SET_OK);
		while(flag == false);

		write_y(R_TI_Y_OP_CONDITION_SET_REQ,1);
		do
			flag = read_x(R_TI_X_OP_CONDITION_SET_OK);
		while(flag == true);

		write_y(R_TI_Y_OP_CONDITION_SET_REQ,0);
		do
			flag = read_x(R_TI_X_OP_CONDITION_SET_OK);
		while(flag == false);
//		uint16_t err = 0;
		do
			flag = read_x(R_TI_X_CONV_COMPLETED);
//			MXRL_FromBuf(0x00e, 0, 1, &err, 1);
		while(flag == false);

		memcpy(__channel_parameters_in_use, __channel_parameters, sizeof(__channel_parameters));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}
uint16_t r_ti_device::read_ti_conversion_completed_flag()
{
	uint16_t flag = 0;
	read_buffer(R_TI_BUFM_CONV_COMPLETED_FLAG, 1, &flag);
	return flag;
}

void r_ti_device::set_channel_startup_parameters(int32_t channel_index, const R_TI_CH_STARTUP_PARAM_T &param)
{
	_device_write_lock(nullptr);
	try
	{
		__check_channel_index(channel_index);
		__check_channel_alarm_parameter(channel_index, param.range, param.alarm_setting);
		__check_channel_conv_method_parameter(channel_index, param.conv_method_setting);
		__check_channel_scale_parameter(channel_index, param.scale_setting);
		__check_channel_disconnection_detection_parameter(channel_index, param.disconnection_detection_setting);
		memcpy(__channel_parameters + channel_index, &param, sizeof(R_TI_CH_STARTUP_PARAM_T));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_ti_device::get_channel_startup_parameters(int32_t channel_index, R_TI_CH_STARTUP_PARAM_T* param)
{
	__check_channel_index(channel_index);
	_device_write_lock(nullptr);
	memcpy(param, __channel_parameters_in_use + channel_index, sizeof(R_TI_CH_STARTUP_PARAM_T));
	_device_unlock();
}

void r_ti_device::set_channel_signal_range(int32_t channel_index, R_TI_CH_SIGNAL_RANGE_T range)
{
	_device_write_lock(nullptr);
	try
	{
		__check_channel_index(channel_index);
		__check_channel_alarm_parameter(channel_index, range, __channel_parameters[channel_index].alarm_setting);
		memcpy(&(__channel_parameters[channel_index].range), &range, sizeof(R_TI_CH_SIGNAL_RANGE_T));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_ti_device::set_channel_conv_method(int32_t channel_index, const R_TI_CH_CONV_METHOD_SETTING_T &setting)
{
	_device_write_lock(nullptr);
	try
	{
		__check_channel_index(channel_index);
		__check_channel_conv_method_parameter(channel_index, setting);
		memcpy(&(__channel_parameters[channel_index].conv_method_setting), &setting, sizeof(R_TI_CH_CONV_METHOD_SETTING_T));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_ti_device::set_channel_scale(int32_t channel_index, const R_TI_CH_SCALE_SETTING_T &setting)
{
	_device_write_lock(nullptr);
	try
	{
		__check_channel_index(channel_index);
		__check_channel_scale_parameter(channel_index, setting);
		memcpy(&(__channel_parameters[channel_index].scale_setting), &setting, sizeof(R_TI_CH_SCALE_SETTING_T));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_ti_device::set_channel_alarm(int32_t channel_index, const R_TI_CH_ALARM_SETTING_T &setting)
{
	_device_write_lock(nullptr);
	try
	{
		__check_channel_index(channel_index);
		__check_channel_alarm_parameter(channel_index, __channel_parameters[channel_index].range, setting);
		memcpy(&(__channel_parameters[channel_index].alarm_setting), &setting, sizeof(R_TI_CH_ALARM_SETTING_T));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_ti_device::set_channel_disconnection_detection(int32_t channel_index, const R_TI_CH_DISCONNECTION_DETECTION_SETTING_T &setting)
{
	_device_write_lock(nullptr);
	try
	{
		__check_channel_index(channel_index);
		__check_channel_disconnection_detection_parameter(channel_index, setting);
		memcpy(&(__channel_parameters[channel_index].disconnection_detection_setting), &setting, sizeof(R_TI_CH_DISCONNECTION_DETECTION_SETTING_T));
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_ti_device::clear_device_error(uint32_t timeout)
{
	bool flag0 = true, flag1 = true;
	timespec counter0, counter1, delta;
	uint32_t t = 0;
	_device_write_lock(nullptr);
	try
	{
		flag0 = read_x(R_TI_X_DISCONNECTION_DETECTION);
		flag1 = read_x(R_TI_X_ERROR_FLAG);
		if(flag0 == true || flag1 == true)
		{
			write_y(R_TI_Y_ERROR_CLR_REQ, true);
			clock_gettime(CLOCK_MONOTONIC, &counter0);
			do
			{
				if(flag0 == 1)
					flag0 = read_x(R_TI_X_DISCONNECTION_DETECTION);
				if(flag1 == 1)
					flag1 = read_x(R_TI_X_ERROR_FLAG);
				clock_gettime(CLOCK_MONOTONIC, &counter1);
				orb_utility::timespec_diff(&counter0, &counter1, &delta);
				t = orb_utility::timespec_to_ms(&delta);
			}while((flag0 == 1 || flag1 == 1) && t <= timeout);
			write_y(R_TI_Y_ERROR_CLR_REQ, false);
		}
		if(flag0 == true && flag1 == true)
		{
			auto temp = fmt::format("clear_device_error M0x{:04x}@0x{:08x}", (uint16_t)_model_identifier, _base);
			throw orbment_ex(error_classification_t::orbment, TI_OPERATION_TIMEOUT, temp);
		}
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_ti_device::read_channel_measured_temperature_value(R_A_DEV_CHANNEL_MASK_T mask, int16_t* values)
{
	int32_t i = 0;
	while(i < __num_of_channels)
	{
		if(((mask.mask_value) & (1<<i)) != 0)
			read_buffer(R_TI_BUFM_CH_MEASURED_VALUE[i], 1, (uint16_t*)(values+i));
		i++;
	}
}

int16_t r_ti_device::read_channel_measured_temperature_value(int32_t channel_index)
{
	int16_t v = 0;
	__check_channel_index(channel_index);
	read_buffer(R_TI_BUFM_CH_MEASURED_VALUE[channel_index], 1, (uint16_t*)&v);
	return v;
}

void r_ti_device::read_channel_scaling_value(R_A_DEV_CHANNEL_MASK_T mask, int16_t* values)
{
	int32_t i = 0;
	while(i < __num_of_channels)
	{
		if(((mask.mask_value) & (1<<i)) != 0)
			read_buffer(R_TI_BUFM_CH_SCALING_VALUE[i], 1, (uint16_t*)(values+i));
		i++;
	}
}

int16_t r_ti_device::read_channel_scaling_value(int32_t channel_index)
{
	int16_t v = 0;
	__check_channel_index(channel_index);
	read_buffer(R_TI_BUFM_CH_SCALING_VALUE[channel_index], 1, (uint16_t*)&v);
	return v;
}

int32_t r_ti_device::read_device_alarm_history(R_TI_DEV_ALARM_HISTORY_DETAIL_T* alarm_histroy,uint16_t &lastest_alarm_idx, int32_t buffer_size_in_slot)
{
	read_buffer(R_TI_BUFM_LATEST_ALARM_ADDRESS_OF_HISTORY, 1, &lastest_alarm_idx);

	int i = 0;
	while(i < R_TI_ALARM_HISTORY_SLOTS_CNT && i < buffer_size_in_slot)
	{
		read_buffer(R_TI_BUFM_ALARM_HISTORY_HEAD + R_TI_ALARM_HISTORY_SLOT_SIZE_IN_WORD * i,
				sizeof(R_TI_DEV_ALARM_HISTORY_DETAIL_T)/2, (uint16_t*)(alarm_histroy + i));
		i++;
	}
	return i;
}

void r_ti_device::read_device_alarm_info(uint16_t &process_upper_limit_alarm, uint16_t &process_lower_limit_alarm, uint16_t &rate_upper_limit_alarm,
		uint16_t &rate_lower_limit_alarm, uint16_t &disconnection_detection_flag, uint16_t &latest_alarm_code)
{
	read_buffer(R_TI_BUFM_LATEST_ALARM_CODE, 1, &latest_alarm_code);
	read_buffer(R_TI_BUFM_PV_UPPER_LIMIT_ALARM, 1, &process_upper_limit_alarm);
	read_buffer(R_TI_BUFM_PV_LOWER_LIMIT_ALARM, 1, &process_lower_limit_alarm);
	read_buffer(R_TI_BUFM_RATE_UPPER_LIMIT_ALARM, 1, &rate_upper_limit_alarm);
	read_buffer(R_TI_BUFM_RATE_LOWER_LIMIT_ALARM, 1, &rate_lower_limit_alarm);
	read_buffer(R_TI_BUFM_DISCONNECTION_DETECTION_FLAG, 1, &disconnection_detection_flag);
}

void r_ti_device::read_device_alarm_info(uint16_t *process_upper_limit_alarm, uint16_t *process_lower_limit_alarm, uint16_t *rate_upper_limit_alarm,
		uint16_t *rate_lower_limit_alarm, uint16_t *disconnection_detection_flag, uint16_t *latest_alarm_code)
{
	if(latest_alarm_code)
		read_buffer(R_TI_BUFM_LATEST_ALARM_CODE, 1, latest_alarm_code);
	if(process_upper_limit_alarm)
		read_buffer(R_TI_BUFM_PV_UPPER_LIMIT_ALARM, 1, process_upper_limit_alarm);
	if(process_lower_limit_alarm)
		read_buffer(R_TI_BUFM_PV_LOWER_LIMIT_ALARM, 1, process_lower_limit_alarm);
	if(rate_upper_limit_alarm)
		read_buffer(R_TI_BUFM_RATE_UPPER_LIMIT_ALARM, 1, rate_upper_limit_alarm);
	if(rate_lower_limit_alarm)
		read_buffer(R_TI_BUFM_RATE_LOWER_LIMIT_ALARM, 1, rate_lower_limit_alarm);
	if(disconnection_detection_flag)
		read_buffer(R_TI_BUFM_DISCONNECTION_DETECTION_FLAG, 1, disconnection_detection_flag);
}

int32_t r_ti_device::read_device_error_history(R_TI_DEV_ERROR_HISTORY_DETAIL_T* error_history, uint16_t &lastest_error_idx, int32_t buffer_size_in_slot)
{
	read_buffer(R_TI_BUFM_LATEST_ERROR_ADDRESS_OF_HISTORY, 1, &lastest_error_idx);
	int32_t i = 0;
	while(i < R_TI_ERROR_HISTORY_SLOTS_CNT && i < buffer_size_in_slot)
	{
		read_buffer(R_TI_BUFM_ERROR_HISTORY_HEAD + R_TI_ERROR_HISTORY_SLOT_SIZE_IN_WORD * i,
				sizeof(R_TI_DEV_ERROR_HISTORY_DETAIL_T)/2, (uint16_t*)(error_history + i));
		i++;
	}
	return i;
}

uint16_t r_ti_device::read_device_error_info()
{
	uint16_t code = 0;
	read_buffer(R_TI_BUFM_LATEST_ERROR_CODE, 1, &code);
	return code;
}


bool r_ti_device::ready_flag()
{
	return read_x(R_TI_X_READY_FLAG);
}

uint32_t r_ti_device::get_device_switch()
{
	uint32_t sw = 0;
	_device_read_lock(nullptr);
	try
	{
		for(int i = 0; i < __num_of_channels; ++i)
		{
			uint8_t r = static_cast<uint8_t>((__channel_parameters_in_use + i)->range);
			sw += (r << 4*i);
		}
		if(__device_type == R_TI_DEV_TYPE_T::THERMOCOUPLE_IN)
		{
			uint16_t coldJunctionCompensation;
			read_buffer(R_TI_BUFS_COLD_JUNCTION_COMPENSATION, 1, &coldJunctionCompensation);
			if(coldJunctionCompensation == (uint16_t)(R_TI_DEV_COLD_JUNCTION_T::WITHOUT))
				sw |= 0x80000000;
		}
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
	return sw;
}

void r_ti_device::set_device_switch(uint32_t sw)
{
	_device_write_lock(nullptr);
	try
	{
		if(__device_type == R_TI_DEV_TYPE_T::THERMOCOUPLE_IN)
			for(int i = 0; i < __num_of_channels; ++i)
				__check_channel_range_parameter(i, (R_TI_CH_SIGNAL_RANGE_T)((sw >> 4*i) & 0x7));
		else
			for(int i = 0; i < __num_of_channels; ++i)
				__check_channel_range_parameter(i, (R_TI_CH_SIGNAL_RANGE_T)((sw >> 4*i) & 0xF));

		if(__device_type == R_TI_DEV_TYPE_T::THERMOCOUPLE_IN)
			for(int i = 0; i < __num_of_channels; ++i)
				set_channel_signal_range(i, (R_TI_CH_SIGNAL_RANGE_T)((sw >> 4*i) & 0x7));
		else
			for(int i = 0; i < __num_of_channels; ++i)
				set_channel_signal_range(i, (R_TI_CH_SIGNAL_RANGE_T)((sw >> 4*i) & 0xF));

		if(__device_type == R_TI_DEV_TYPE_T::THERMOCOUPLE_IN)
			startup_device(R_TI_CH_FUNCTION_SWITCH_T::DISABLE, (sw & 0x80000000) == 0 ? R_TI_DEV_COLD_JUNCTION_T::WITH : R_TI_DEV_COLD_JUNCTION_T::WITHOUT);
		else
			startup_device(R_TI_CH_FUNCTION_SWITCH_T::DISABLE, R_TI_DEV_COLD_JUNCTION_T::WITHOUT);
	}
	catch(...)
	{
		_device_unlock();
		throw;
	}
	_device_unlock();
}

void r_ti_device::__reset_channel_startup_parameters(int32_t channel_index) noexcept
{
	memset(__channel_parameters + channel_index, 0, sizeof(R_TI_CH_STARTUP_PARAM_T));
	switch(__device_type)
	{
	case R_TI_DEV_TYPE_T::THERMOCOUPLE_IN:
		__channel_parameters[channel_index].range = R_TI_CH_SIGNAL_RANGE_T::THERMOCOUPLE_K;
		break;
	case R_TI_DEV_TYPE_T::RTD_IN:
		__channel_parameters[channel_index].range = R_TI_CH_SIGNAL_RANGE_T::RTD_PT100_N20_P120;
		break;
	default:
		__channel_parameters[channel_index].range = R_TI_CH_SIGNAL_RANGE_T::RTD_PT100_N20_P120;
	}

	__channel_parameters[channel_index].conv_method_setting.method = R_TI_CH_AVERAGE_METHOD_T::SAMPLING_PROCESSING;
	__channel_parameters[channel_index].scale_setting.scale_enable = R_TI_CH_FUNCTION_SWITCH_T::DISABLE;
	__channel_parameters[channel_index].alarm_setting.process_alarm_setting.alarm_enable = R_TI_CH_FUNCTION_SWITCH_T::DISABLE;
	__channel_parameters[channel_index].alarm_setting.rate_alarm_setting.alarm_enable = R_TI_CH_FUNCTION_SWITCH_T::DISABLE;
	__channel_parameters[channel_index].disconnection_detection_setting.detection_enable = R_TI_CH_FUNCTION_SWITCH_T::ENABLE;
	__channel_parameters[channel_index].disconnection_detection_setting.conversion_setting = R_TI_CH_CONVERSION_AT_DISCONNECTION_T::UPSCALE;
	__channel_parameters[channel_index].disconnection_detection_setting.conversion_value = 0;

	__channel_parameters_in_use[channel_index] = __channel_parameters[channel_index];
}

void r_ti_device::__check_channel_index(int32_t channel_index) const
{
	if(channel_index >= __num_of_channels || channel_index < 0)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x} channel_index={} is out of range.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TI_INVALID_CHANNEL_INDEX, temp);
	}
}
void r_ti_device::__check_channel_range_parameter(int32_t channel_index, R_TI_CH_SIGNAL_RANGE_T range) const
{
	bool ret = false;
	if(__device_type == R_TI_DEV_TYPE_T::THERMOCOUPLE_IN)
	{
		switch(range)
		{
		case R_TI_CH_SIGNAL_RANGE_T::THERMOCOUPLE_K:
		case R_TI_CH_SIGNAL_RANGE_T::THERMOCOUPLE_E:
		case R_TI_CH_SIGNAL_RANGE_T::THERMOCOUPLE_J:
		case R_TI_CH_SIGNAL_RANGE_T::THERMOCOUPLE_T:
		case R_TI_CH_SIGNAL_RANGE_T::THERMOCOUPLE_B:
		case R_TI_CH_SIGNAL_RANGE_T::THERMOCOUPLE_R:
		case R_TI_CH_SIGNAL_RANGE_T::THERMOCOUPLE_S:
		case R_TI_CH_SIGNAL_RANGE_T::THERMOCOUPLE_N:
			break;
		default:
			ret = true;
		}
	}
	else if(__device_type == R_TI_DEV_TYPE_T::RTD_IN)
	{
		switch(range)
		{
		case R_TI_CH_SIGNAL_RANGE_T::RTD_PT100_N200_P850:
		case R_TI_CH_SIGNAL_RANGE_T::RTD_PT100_N20_P120:
		case R_TI_CH_SIGNAL_RANGE_T::RTD_JPT100_N180_P600:
		case R_TI_CH_SIGNAL_RANGE_T::RTD_JPT100_N20_P120:
		case R_TI_CH_SIGNAL_RANGE_T::RTD_PT100_0_P200:
		case R_TI_CH_SIGNAL_RANGE_T::RTD_JPT100_0_P200:
		case R_TI_CH_SIGNAL_RANGE_T::RTD_NI100_N60_P250:
		case R_TI_CH_SIGNAL_RANGE_T::RTD_PT50_N200_P650:
			break;
		default:
			ret = true;
		}
	}else
		ret = true;

	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} signal_range={} is invalid.", (uint16_t)_model_identifier, _base, channel_index, (uint32_t)range);
		throw orbment_ex(error_classification_t::orbment, TI_RANGE_VALUE_ERROR, temp);
	}
}

void r_ti_device::__check_channel_conv_method_parameter(int32_t channel_index, const R_TI_CH_CONV_METHOD_SETTING_T &setting) const
{
	bool ret = false;
	switch(setting.method)
	{
	case R_TI_CH_AVERAGE_METHOD_T::SAMPLING_PROCESSING:
		break;
	case R_TI_CH_AVERAGE_METHOD_T::TIME_AVERAGING_PROCESSING:
		if(setting.data.time_average > R_TI_TIME_AVERAGE_DATA_MAX)
			ret = true;
		else if(setting.data.time_average < 4 * __ad_conv_cycle)
			ret = true;
		break;
	case R_TI_CH_AVERAGE_METHOD_T::COUNT_AVERAGING_PROCESSING:
		if(setting.data.count_average < R_TI_COUNT_AVERAGE_DATA_MIN ||
				setting.data.count_average > R_TI_COUNT_AVERAGE_DATA_MAX)
			ret = true;
		break;
	case R_TI_CH_AVERAGE_METHOD_T::MOVING_AVERAGING_PROCESSING:
		if(setting.data.moving_average < R_TI_MOVING_AVERAGE_DATA_MIN ||
				setting.data.moving_average > R_TI_MOVING_AVERAGE_DATA_MAX)
			ret = true;
		break;
	case R_TI_CH_AVERAGE_METHOD_T::PRIMARY_DELAY_FLITER:
		if(setting.data.primary_delay_fliter < R_TI_FILTER_AVERAGE_DATA_MIN ||
				setting.data.primary_delay_fliter > R_TI_FILTER_AVERAGE_DATA_MAX)
			ret = true;
		break;
	default:
		ret = true;
	}

	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} conv_method_setting is invalid.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TI_CONV_METHOD_SETTING_ERROR, temp);
	}
}

void r_ti_device::__check_channel_scale_parameter(int32_t channel_index, const R_TI_CH_SCALE_SETTING_T &setting) const
{
	bool ret = false;
	if(setting.scale_enable == R_TI_CH_FUNCTION_SWITCH_T::ENABLE)
	{
		if(setting.scale_range_lower_scale == setting.scale_range_upper_scale ||
				setting.scale_width_lower_scale == setting.scale_width_upper_scale)
			ret = true;
	}
	else if(setting.scale_enable != R_TI_CH_FUNCTION_SWITCH_T::DISABLE)
		ret = true;

	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} scale_setting is invalid.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TI_SCALE_SETTING_ERROR, temp);
	}
}

void r_ti_device::__check_channel_alarm_parameter(int32_t channel_index, R_TI_CH_SIGNAL_RANGE_T range, const R_TI_CH_ALARM_SETTING_T &setting) const
{
	bool ret = false;

	__check_channel_range_parameter(channel_index, range);
	uint16_t idx = (uint16_t)range;

	if(setting.process_alarm_setting.alarm_enable == R_TI_CH_FUNCTION_SWITCH_T::ENABLE)
	{
		bool b = setting.process_alarm_setting.alarm_upper_upper_limit >= setting.process_alarm_setting.alarm_upper_lower_limit &&
				setting.process_alarm_setting.alarm_upper_lower_limit >= setting.process_alarm_setting.alarm_lower_upper_limit &&
				setting.process_alarm_setting.alarm_lower_upper_limit >= setting.process_alarm_setting.alarm_lower_lower_limit;
		if(!b)
			ret = true;

		if(__device_type == R_TI_DEV_TYPE_T::THERMOCOUPLE_IN)
		{
			b = 	setting.process_alarm_setting.alarm_upper_upper_limit >= R_TI_THERMOCOUPLE_INPUT_SETTING_RANGE[idx][0] &&
					setting.process_alarm_setting.alarm_upper_upper_limit <= R_TI_THERMOCOUPLE_INPUT_SETTING_RANGE[idx][1] &&
					setting.process_alarm_setting.alarm_upper_lower_limit >= R_TI_THERMOCOUPLE_INPUT_SETTING_RANGE[idx][0] &&
					setting.process_alarm_setting.alarm_upper_lower_limit <= R_TI_THERMOCOUPLE_INPUT_SETTING_RANGE[idx][1] &&
					setting.process_alarm_setting.alarm_lower_upper_limit >= R_TI_THERMOCOUPLE_INPUT_SETTING_RANGE[idx][0] &&
					setting.process_alarm_setting.alarm_lower_upper_limit <= R_TI_THERMOCOUPLE_INPUT_SETTING_RANGE[idx][1] &&
					setting.process_alarm_setting.alarm_lower_lower_limit >= R_TI_THERMOCOUPLE_INPUT_SETTING_RANGE[idx][0] &&
					setting.process_alarm_setting.alarm_lower_lower_limit <= R_TI_THERMOCOUPLE_INPUT_SETTING_RANGE[idx][1];
		}
		else if(__device_type == R_TI_DEV_TYPE_T::RTD_IN)
		{
			b = 	setting.process_alarm_setting.alarm_upper_upper_limit >= R_TI_RTD_INPUT_SETTING_RANGE[idx][0] &&
					setting.process_alarm_setting.alarm_upper_upper_limit <= R_TI_RTD_INPUT_SETTING_RANGE[idx][1] &&
					setting.process_alarm_setting.alarm_upper_lower_limit >= R_TI_RTD_INPUT_SETTING_RANGE[idx][0] &&
					setting.process_alarm_setting.alarm_upper_lower_limit <= R_TI_RTD_INPUT_SETTING_RANGE[idx][1] &&
					setting.process_alarm_setting.alarm_lower_upper_limit >= R_TI_RTD_INPUT_SETTING_RANGE[idx][0] &&
					setting.process_alarm_setting.alarm_lower_upper_limit <= R_TI_RTD_INPUT_SETTING_RANGE[idx][1] &&
					setting.process_alarm_setting.alarm_lower_lower_limit >= R_TI_RTD_INPUT_SETTING_RANGE[idx][0] &&
					setting.process_alarm_setting.alarm_lower_lower_limit <= R_TI_RTD_INPUT_SETTING_RANGE[idx][1];
		}
		else
			b = false;

		if(!b)
			ret = true;
	}
	else if(setting.process_alarm_setting.alarm_enable != R_TI_CH_FUNCTION_SWITCH_T::DISABLE)
		ret = true;

	if(ret == false)
	{
		if(setting.rate_alarm_setting.alarm_enable == R_TI_CH_FUNCTION_SWITCH_T::ENABLE)
		{
			bool b = setting.rate_alarm_setting.alarm_detection_cycle_in_times >= R_TI_RATE_ALARM_DETECTION_CYCLE_MIN &&
					setting.rate_alarm_setting.alarm_detection_cycle_in_times <= R_TI_RATE_ALARM_DETECTION_CYCLE_MAX &&
					setting.rate_alarm_setting.alarm_upper_limit > setting.rate_alarm_setting.alarm_lower_limit;
			if(!b)
				ret = true;
		}
		else if(setting.rate_alarm_setting.alarm_enable != R_TI_CH_FUNCTION_SWITCH_T::DISABLE)
			ret = true;
	}

	if(ret == true)
	{
		auto temp = fmt::format("M0x{:04x}@0x{:08x}CH{:02d} alarm_setting is invalid.", (uint16_t)_model_identifier, _base, channel_index);
		throw orbment_ex(error_classification_t::orbment, TI_ALARM_SETTING_ERROR, temp);
	}
}

void r_ti_device::__check_channel_disconnection_detection_parameter(int32_t channel_index, const R_TI_CH_DISCONNECTION_DETECTION_SETTING_T &setting) const
{

}

}
