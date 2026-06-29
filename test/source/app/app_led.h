/*******************************************************************************
|  File Name:  app_led.h
|  Description:  Head file of the Lighting effect application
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

#ifndef _APP_LED_H_
#define _APP_LED_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>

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
    eAppLedFlowWater0 = 0,
    eAppLedFlowWater1,
    eAppLedFlowWater2,
    eAppLedFlowWater3,
    eAppLedFlowWater4,
    eAppLedDigitalBelowOne = 5,
    eAppLedDigitalAboveOne = 7,
    eAppLedNumberLineRight = 12,
    eAppLedNumberLineLeft = 20,
    eAppLedMinFlag = 22,
    eAppLedBLEFlag = 23,
} eAppLedIndx_e;

typedef enum eAppLedStatus {
    /* 系统上电灯语 */
    eLedStatusSystemUp = 0,
    /* 监听蓝牙连接状态灯语 */
    eLedStatusBLELisent,
    /* 采集灯语 */
    eLedStatusBLELisentWithBattery,
    /* 方案运行灯语 */
    eLedStatusStartPlan,
    /* 方案暂停灯语 */
    eLedStatusPausePlan,
    /* 方案停止灯语 */
    eLedStatusStopPlan,
    /* 采集灯语 */
    eLedStatusEmg,
    /* 电刺激灯语 */
    eLedStatusStim,
    /* 电池充电灯语 */
    eLedStatusCharging,
    /* 系统断电灯语 */
    eLedStatusSystemDown,
    /* 系统低电灯语 */
    eLedStatusSystemUnderVol,
    /* OTA进行灯语 */
    eLedStatusSystemOTA,
    /* OTA超时灯语 */
    eLedStatusSystemOTATimeout,
    /* OTA异常灯语 */
    eLedStatusSystemOTAError,
    /* OTA异常灯语 */
    eLedStatusSystemOTAEnd,
    eLedStatusSystemInit
} eAppLedStatus_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void AppLed_Init( void );
void AppLed_5MSunction( void );
void AppLed_50MSFunction( void );
void AppLed_SetLedStatus(eAppLedStatus_e eLedState);
eAppLedStatus_e AppLed_GetLedStatus( void );

#ifdef __cplusplus
}
#endif

#endif /* _APP_LED_H_ */
