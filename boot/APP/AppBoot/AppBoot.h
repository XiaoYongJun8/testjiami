/*******************************************************************************
|  File Name:  platform_config.h
|  Description:  Implementation of the Lib Config Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD
|     All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun              MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/

#if!defined (__APPBOOT_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define __APPBOOT_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include "STD_Lib.h"
/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */


								 
								 

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum{
	APP_OTA_IDLE = 0,
	APP_OTA_HAND_SHAKE,
	APP_OTA_APP_JUMP_BOOT,
	APP_OTA_GET_SEED,
	APP_OTA_CMP_KEY,
	APP_OTA_CMP_APP_START_ADDR,
	APP_OTA_CMP_APP_SIZE,
	APP_OTA_EARSE_FLASH,
	APP_OTA_WRITE_DATA,
	APP_OTA_CMP_APP_CHECK_SUM,
	APP_OTA_BOOT_JUMP_APP,
	APP_OTA_MAX
}xAppOtaStep_t;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/


/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern void AppOta_Init(void);
extern void AppOta_ResponseHandShake(uint8_t* pdata,uint8_t len);
extern void AppOta_ResponseAppToBoot(uint8_t* pdata,uint8_t len);
extern void AppOta_ResponseGetSeed(uint8_t* pdata,uint8_t len);
extern void AppOta_ResponseCalKey(uint8_t* pdata,uint8_t len);
extern void AppOta_ResponseStartAddr(uint8_t* pdata,uint8_t len);
extern void AppOta_ResponseTotalSize(uint8_t* pdata,uint8_t len);
extern void AppOta_ResponseEarseFlash(uint8_t* pdata,uint8_t len);
extern void AppOta_ResponseWriteData(uint8_t* pdata,uint8_t len);
extern void AppOta_ResponseCheckSumData(uint8_t* pdata,uint8_t len);
extern void AppOta_ResponseBootJumpApp(uint8_t* pdata,uint8_t len);
extern void AppOta_JumpBecauseFailed(void);

extern void AppOta_10MainFunction(void);
#endif
/*EOF*/
