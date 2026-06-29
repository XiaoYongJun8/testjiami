/*******************************************************************************
|  File Name:  app_ota.h
|  Description:  Head file of the application Over-The-Air
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|          All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| CM            ChenMin                MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   -----------------------------------------
| 2026-01-16    01.00.00     CM        Creation
|
|******************************************************************************/

#ifndef _APP_OTA_H_
#define _APP_OTA_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eAppOtaIdle = 0,
    eAppOtaHandShake,
    eAppOtaJumpBoot,
    eAppOtaGetSeed,
    eAppOtaCompareKey,
    eAppOtaGetStartAddr,
    eAppOtaCompareSize,
    eAppOtaEarseFlash,
    eAppOtaWriteData,
    eAppOtaCheckSum,
    eAppOtaRest,
    eAppOtaMax
} eAppOtaStep_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void AppOta_Init( void );
bool AppOta_HandShake( void );
bool AppOta_IsInBoot( void );
uint32_t AppOta_GetSeed( void );
bool AppOta_CompareKey( uint32_t ulTargetKey );
bool AppOta_CheckStartAddr( uint32_t ulStartAddr );
bool AppOta_CheckDataSize( uint32_t ulDataSize );
int32_t AppOta_EarseFlash( void );
bool AppOta_WriteData( uint16_t usBlock, uint8_t* pucData,uint8_t ucLen );
bool AppOta_CheckSumData( uint32_t ulCheckSum );
bool AppOta_Rest( void );
void AppOta_100MSFunction( void );
bool AppOta_IsRuning( void );

#ifdef __cplusplus
}
#endif

#endif /* _APP_OTA_H_ */
