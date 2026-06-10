#ifndef HEADER_MXRL_CN_H
#define HEADER_MXRL_CN_H
/*
 *
 * mxrl_cn.h
 *
 * Copyright (C) 2026 Mitsubishi Electric Corporation.
 *
 * Responsibility scope:
 *   CN extession APIs maintained by China team.
 *
 */
#include <stdint.h>

#ifdef __cplusplus
extern "C"{
#endif

int32_t MXRL_CN_GetSerialNo(uint8_t *DataBuf,uint32_t BufSize);
int32_t MXRL_CN_GetUnitInfo(uint16_t *UnitInfo1,uint16_t *UnitInfo2,uint16_t *UnitInfo3);
int32_t MXRL_CN_SetLEDStatus(uint32_t Led,uint32_t LedInfo);

#ifdef __cplusplus
}
#endif

#define MXR_USER_LED_OFF 					(0)
#define MXR_USER_LED_ON 					(1)
#define MXR_USER_LED_SLOW_BLINK 			(2)
#define MXR_USER_LED_FAST_BLINK 			(3)

#endif/*HEADER_MXRL_CN_H*/
