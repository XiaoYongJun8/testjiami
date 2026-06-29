/*******************************************************************************
|  File Name:  app_battery.h
|  Description:  Head file of the battery management application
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

#ifndef _APP_BATTERY_H_
#define _APP_BATTERY_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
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
    /* 电池未初始化 */
    eBatteryIdle = 0,
    /* 电池充满 */
    eBatteryFull,
    /* 电池欠压 */
    eBatteryUnderVol,
    /* 电池充电中 */
    eBatteryCharging,
    /* 电池放电中 */
    eBatteryDisharging,
    /* 电池异常或者电池检测通路异常 */
    eBatteryAbnomal,
    /* 电池关机前处理 */
    eBatteryBeforDown,
} eBatteryStatus_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void AppBattery_Init( void );
void AppBattery_10MSFunction( void );
void AppBattery_JudgeOpen( void );
bool AppBattery_GetBatteryPrecent( uint8_t* pucBatPrecent );
uint32_t AppBattery_GetBatteryVol( void );
uint32_t AppBattery_GetBatteryVolOfLowFilter( void );
eBatteryStatus_e AppBattery_GetBatteryStatus( void );
int32_t AppBattery_GetCalibrateParam( void );
int32_t AppBattery_SetCalibrateParam( int32_t siParam );

#ifdef __cplusplus
}
#endif

#endif /* _APP_BATTERY_H_ */
