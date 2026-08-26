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

#if!defined (__APPPUMP_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define __APPPUMP_H_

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
	APPPUMP_HOLDPRESS = 1,
	APPPUMP_NOHOLDPRESS,
}xAppPumpMode_e;
typedef enum{
	APPPUMP_INIT = 0,
	APPPUMP_OPEN_TO_TARGET_VAL,/*开启气泵充气到指定目标值*/
	APPPUMP_STOP_NO_DEFLATE,       /*停止充气但不放气*/
	APPPUMP_STOP_AND_DEFLATE,       /*停止充气且泄气*/
	APPPUMP_KEEP_TARGET_VAL,	   /*保压模式*/
}xAppPumpJustMode_e;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
	uint8_t  ucPressMode;  //保压和非保压
	uint16_t usTargetPressmmhg; //目标压力值
	uint16_t usBounTime;        //充气时间
	uint8_t  ucPressAdjustMode; //xAppPumpJustMode_e
	uint8_t  ucPressGather;     //1:开启气压值上报 2：停止气压值上报
	uint8_t  ucBounSpeed;
}xAppPumpSetPara_t;

typedef struct {
	xAppPumpSetPara_t xPumpConfigPara;//参数设置
	float fGatherPress;    //adc采集到的压力值
	uint8_t ucReportPressBuff[8];//上报压力缓存冲区
	uint8_t ucGatherPressCount;  //开启采集的时候，采集到4个压力值上报
	LibFilterStruct xFilter;
}xAppPumpHandle_t;

/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern void AppPump_Init(void);

extern int AppPump_SetBounSpeed(uint8_t speed);
extern int AppPump_SetRunPara(uint8_t mode,uint16_t pressval,uint16_t bountime);
extern int AppPump_SetCtrlCmd(uint8_t mode);
extern int AppPump_SetPressGatherCmd(uint8_t gather);

extern void AppPump_10MsReportMcu1PressValue(void);
extern void AppPump_Mcu110MsMainFunction(void);

#endif
/*EOF*/
