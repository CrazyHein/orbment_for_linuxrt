#ifndef HEADER_MXRL_H
#define HEADER_MXRL_H
/*
 *
 * mxrl.h
 *
 * Copyright (C) 2025 Mitsubishi Electric Corporation.
 *
 *
 */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int32_t MXRL_FromBuf(uint32_t IoNo, uint32_t Offset, uint32_t Size,
		     uint16_t *DataBuf, uint32_t BufSize);
int32_t MXRL_LibCleanup(void);
int32_t MXRL_LibInit(void);
int32_t MXRL_ReadDevice(uint32_t DevType, uint32_t DevNo, uint32_t Size,
			uint16_t *DataBuf, uint32_t BufSize);
int32_t MXRL_ReadDeviceWithLock(uint32_t DevType, uint32_t DevNo, uint32_t Size,
				uint16_t *DataBuf, uint32_t BufSize);
int32_t MXRL_ResetDevice(uint32_t DevType, uint32_t DevNo);
int32_t MXRL_ResetDeviceWithLock(uint32_t DevType, uint32_t DevNo);
int32_t MXRL_SetDevice(uint32_t DevType, uint32_t DevNo);
int32_t MXRL_SetDeviceWithLock(uint32_t DevType, uint32_t DevNo);
int32_t MXRL_ToBuf(uint32_t IoNo, uint32_t Offset, uint32_t Size,
		   uint16_t *DataBuf);
int32_t MXRL_WriteDevice(uint32_t DevType, uint32_t DevNo, uint32_t Size,
			 uint16_t *DataBuf);
int32_t MXRL_WriteDeviceWithLock(uint32_t DevType, uint32_t DevNo,
				 uint32_t Size, uint16_t *DataBuf,
				 uint32_t BufSize);

#ifdef __cplusplus
}
#endif

#define DevX (1)
#define DevY (2)
#define DevM (4)
#define DevSM (5)
#define DevD (13)
#define DevSD (14)
#define DevZR (220)
#define DevB (23)
#define DevW (24)
#define DevSB (25)
#define DevSW (28)

#endif /* HEADER_MXRL_H */
