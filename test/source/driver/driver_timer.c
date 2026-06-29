/*******************************************************************************
|  File Name:  driver_timer.c
|  Description:  Implementation of the timer driver interface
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

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "driver_timer.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : DriverTimer_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 驱动层Timer初始化接口
|******************************************************************************/
void DriverTimer_Init( void )
{
    McalTimer_Init();
}

/*******************************************************************************
Name            : DriverTimer_Start
Parameters(in)  : eID:定时器序号
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 驱动层Timer启动指定定时器接口
|******************************************************************************/
int32_t DriverTimer_Start( eDriverTimerID_e eID )
{
    return McalTimer_Start( (eMcalTimerIndex_e)eID );
}

/*******************************************************************************
Name            : DriverTimer_Stop
Parameters(in)  : eID:定时器序号
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 驱动层Timer停止指定定时器接口
|******************************************************************************/
int32_t DriverTimer_Stop( eDriverTimerID_e eID )
{
    return McalTimer_Stop( (eMcalTimerIndex_e)eID );
}

/*******************************************************************************
Name            : DriverTimer_CallbackRegistered
Parameters(in)  : eID:定时器序号
                  CB:定时器中断回调函数
                  ucCallbackIdx:中断回调函数序号
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 驱动层Timer注册指定定时器中断回调函数接口
|******************************************************************************/
int32_t DriverTimer_CallbackRegistered( eDriverTimerID_e eID, DriverTimerCallBack CB, uint8_t ucCallbackIdx )
{
    return McalTimer_CallbackRegistered( (eMcalTimerIndex_e)eID, CB, ucCallbackIdx );
}

/*******************************************************************************
Name            : DriverTimer_PwmChannelCfg
Parameters(in)  : eChannel:定时器PWM通道序号
                  usDuty:Pwm占空比
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 驱动层Timer设置指定定时器PWM占空比接口
|******************************************************************************/
int32_t DriverTimer_PwmChannelCfg( eDriverPwmChannel_e eChannel, uint16_t usDuty )
{
    return McalTimer_PwmChannelCfg( (eMcalTimerPwm_e)eChannel, usDuty );
}
