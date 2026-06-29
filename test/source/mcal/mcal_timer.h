/*******************************************************************************
|  File Name:  mcal_timer.h
|  Description:  Head file of the timer management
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

#ifndef _MCAL_TIMER_H_
#define _MCAL_TIMER_H_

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
#define MCAL_TIMER_0_CALLBACK_FUN_NUM   1
#define MCAL_TIMER_1_CALLBACK_FUN_NUM   4
#define MCAL_TIMER_2_CALLBACK_FUN_NUM   0
#define MCAL_TIMER_3_CALLBACK_FUN_NUM   0

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eTimerIndex0 = 0,
    eTimerIndex1,
    eTimerIndex2,
    eTimerIndex3,
    eTimerIndexMax
} eMcalTimerIndex_e;

typedef enum {
    eTimerPwmLed = eTimerIndex1,
    eTimerPwmBoost = eTimerIndex2,
    eTimerPwmStimOff = eTimerIndex3,
    eTimerPwmChannelMax,
} eMcalTimerPwm_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void (*McalTimerCallBack)( void* );

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void McalTimer_Init( void );
int32_t McalTimer_Start( eMcalTimerIndex_e eIndex );
int32_t McalTimer_Stop( eMcalTimerIndex_e eIndex );
int32_t McalTimer_CallbackRegistered( eMcalTimerIndex_e eIndex, McalTimerCallBack CB, uint8_t ucCallbackIdx );
int32_t McalTimer_PwmChannelCfg( eMcalTimerPwm_e eChannel, uint16_t usDuty );

#ifdef __cplusplus
}
#endif

#endif /* _MCAL_TIMER_H_ */
