/*******************************************************************************
|  File Name:  app_fan.h
|  Description:  Head file of the fan control application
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
| 2026-06-25    01.00.00     CM        Creation
|
|******************************************************************************/

#ifndef _APP_FAN_H_
#define _APP_FAN_H_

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
/* 风扇转速百分比范围 */
#define APP_FAN_SPEED_MIN                   (0U)
#define APP_FAN_SPEED_MAX                   (100U)

/* 堵转检测超时时间范围 单位：100ms */
#define APP_FAN_STALL_TIMEOUT_MIN           (5U)
#define APP_FAN_STALL_TIMEOUT_MAX           (100U)

/* 堵转自动重启次数范围 */
#define APP_FAN_RETRY_TIMES_MIN             (0U)
#define APP_FAN_RETRY_TIMES_MAX             (10U)

/* 堵转保护重启延迟时间范围 单位：100ms */
#define APP_FAN_RETRY_DELAY_MIN             (1U)
#define APP_FAN_RETRY_DELAY_MAX             (100U)

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eAppFanOK = 0,
    eAppFanDeviceError,
    eAppFanRuningError,
    eAppFanSpeedError,
    eAppFanStallTimeoutError,
    eAppFanRetryTimesError,
    eAppFanRetryDelayError,
} eAppFanRet_e;

typedef enum {
    eFanJobOK = 0,
    eFanJobFailed,
    eFanJobPending
} eFanJobResult_e;

typedef enum {
    eFanJobIdle = 0,
    eFanJobRunning,
    eFanJobStallRetry,
    eFanJobStallLocked,
} eFanJob_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
/* 风扇配置参数 */
typedef struct {
    /* 目标转速百分比 0~100 */
    uint8_t ucTargetSpeed;
    /* 堵转检测超时时间 单位：100ms */
    uint8_t ucStallTimeout;
    /* 堵转后自动重启次数 0~10 */
    uint8_t ucRetryTimes;
    /* 堵转重启延迟时间 单位：100ms */
    uint8_t ucRetryDelay;
} xFanConfig_t;

/* 风扇状态信息 */
typedef struct {
    /* 当前转速百分比 */
    uint8_t ucCurrentSpeed;
    /* 堵转标志 */
    bool bIsStall;
    /* 已重试次数 */
    uint8_t ucRetryCount;
} xFanStatus_t;

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void AppFan_Init( void );
void AppFan_100MSFunction( void );
eAppFanRet_e AppFan_SetSpeed( uint8_t ucSpeed );
eAppFanRet_e AppFan_Start( xFanConfig_t *pxConfig );
void AppFan_Stop( void );
bool AppFan_IfRunning( void );
void AppFan_GetStatus( xFanStatus_t *pxStatus );
void AppFan_TachInterruptHandler( void );

#ifdef __cplusplus
}
#endif

#endif /* _APP_FAN_H_ */