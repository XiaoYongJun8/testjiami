/*******************************************************************************
|  File Name:  app_motor.c
|  Description:  Implementation of the motor application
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
#include "driver_gpio.h"
#include "utils_log.h"
#include "app_motor.h"
#include "app_com.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
//#define APP_MOTOR_DEBUG
#ifdef APP_MOTOR_DEBUG
#define AppMotor_Print    UTILS_LOG_DEBUG
#else
#define AppMotor_Print(...)
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eMotorJobOK = 0,
    eMotorJobFailed,
    eMotorJobPending
} eMotorJobResult_e;

typedef enum {
    eMotorJobIdle = 0,
    eMotorJobVibrate,
} eMotorJob_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    eMotorJobResult_e eJobResult;
    eMotorJob_e eJob;
    /* 震动时间 单位：0.1s 范围：1~10.0s */
    uint16_t usTargetWorkTime;
    /* 间隔时间 单位：0.1s 范围：1~10.0s */
    uint16_t usInterWorkTime;
    /* 震动次数 1~100 */
    uint16_t usWorkTimes;
    uint16_t usTargetWorkCount;
    uint16_t usInterWorkCount;
    uint16_t usWorkTimesCount;
} xMotorInstance_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static xMotorInstance_t s_xMotorInstance;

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
Name            : AppMotor_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电动马达初始化函数
|******************************************************************************/
void AppMotor_Init( void )
{
    memset( &s_xMotorInstance, 0, sizeof( s_xMotorInstance ) );
    s_xMotorInstance.eJob = eMotorJobIdle;
    s_xMotorInstance.eJobResult = eMotorJobOK;
}

/*******************************************************************************
Name            : AppMotor_100MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电动马达循环处理函数
|******************************************************************************/
void AppMotor_100MSFunction( void )
{
    if( eMotorJobPending == s_xMotorInstance.eJobResult ) {
        if( s_xMotorInstance.usTargetWorkCount < s_xMotorInstance.usTargetWorkTime ) {
            MCAL_GPIO_APP_MOTO_ENABLE();
            /* 单次震动时间已到达 */
            if( ++s_xMotorInstance.usTargetWorkCount >= s_xMotorInstance.usTargetWorkTime ) {
                /* 工作次数增加 */
                s_xMotorInstance.usWorkTimesCount++;
                s_xMotorInstance.usInterWorkCount = 0;
            }
        } else {
            /* 休息时间 */
            MCAL_GPIO_APP_MOTO_DISABLE();
            if( ++s_xMotorInstance.usInterWorkCount >= s_xMotorInstance.usInterWorkTime ) {
                s_xMotorInstance.usTargetWorkCount = 0;
            }
            /* 工作次数已到达 */
            if ( s_xMotorInstance.usWorkTimesCount >= s_xMotorInstance.usWorkTimes ) {
                s_xMotorInstance.eJobResult = eMotorJobOK;
                s_xMotorInstance.usInterWorkCount = 0;
            }
        }
    }
}

/*******************************************************************************
Name            : AppMotor_IfVibrate
Parameters(in)  : None
Parameters(out) : None
Return value    : true-振动工作中 false-非振动工作中
Description     : 电动马达振动状态获取函数
|******************************************************************************/
bool AppMotor_IfVibrate( void )
{
    if( s_xMotorInstance.eJobResult == eMotorJobPending ) {
        return true;
    } else {
        return false;
    }
}

/*******************************************************************************
Name            : AppMotor_StartVibrate
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电动马达振动启动函数
|******************************************************************************/
eAppMotorRet_e AppMotor_StartVibrate( uint16_t usTargetTime, uint16_t usInterTime, uint16_t usRepeatTimes )
{
    if( AppCom_GetDeviceType() != eDevicMain ) {
        return eAppMotorDeviceError;
    }

    if( AppMotor_IfVibrate() ) {
        return eAppMotorRuningError;
    }

    /* 参数合法验证 */
    if( ( usTargetTime < 1 ) || ( usTargetTime > 100 ) ) {
        return eAppMotorTargetError;
    }

    if( ( usInterTime < 1 ) || ( usInterTime > 100 ) ) {
        return eAppMotorIntervalError;
    }
    if( ( usRepeatTimes < 1 ) || ( usRepeatTimes > 100 ) ) {
        return eAppMotorRepeatError;
    }

    s_xMotorInstance.usTargetWorkTime = usTargetTime;
    s_xMotorInstance.usInterWorkTime = usInterTime;
    s_xMotorInstance.usWorkTimes = usRepeatTimes;

    s_xMotorInstance.usTargetWorkCount = 0;
    s_xMotorInstance.usInterWorkCount = 0;
    s_xMotorInstance.usWorkTimesCount = 0;

    s_xMotorInstance.eJobResult = eMotorJobPending;
    s_xMotorInstance.eJob = eMotorJobIdle;

    MCAL_GPIO_APP_MOTO_DISABLE();

    return eAppMotorOK;
}
