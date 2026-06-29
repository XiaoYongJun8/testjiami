/*******************************************************************************
|  File Name:  driver_timer.h
|  Description:  Head file of the timer driver interface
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

#ifndef _DRIVER_TIMER_H_
#define _DRIVER_TIMER_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>

#include "mcal_timer.h"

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
    eTimerID0 = eTimerIndex0,
    eTimerID1 = eTimerIndex1,
    eTimerID2 = eTimerIndex2,
    eTimerID3 = eTimerIndex3,
    eTimerIDMax = eTimerIndexMax
} eDriverTimerID_e;

typedef enum {
    ePwmChannelLed = eTimerPwmLed,
    ePwmChannelBoost = eTimerPwmBoost,
    ePwmChannelStimOff = eTimerPwmStimOff,
    ePwmChannelMax,
} eDriverPwmChannel_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void (*DriverTimerCallBack)( void* );

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void DriverTimer_Init( void );
int32_t DriverTimer_Start( eDriverTimerID_e eID );
int32_t DriverTimer_Stop( eDriverTimerID_e eID );
int32_t DriverTimer_CallbackRegistered( eDriverTimerID_e eID, DriverTimerCallBack CB, uint8_t ucCallbackIdx );
int32_t DriverTimer_PwmChannelCfg( eDriverPwmChannel_e eChannel, uint16_t usDuty );

#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_TIMER_H_ */
