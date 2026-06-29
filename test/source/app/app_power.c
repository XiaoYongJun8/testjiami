/*******************************************************************************
|  File Name:  app_power.c
|  Description:  Implementation of the power management application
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
#include "utils_log.h"
#include "driver_gpio.h"
#include "driver_button.h"
#include "driver_sys.h"

#include "app_power.h"
#include "app_stim.h"
#include "app_emg.h"
#include "app_battery.h"
#include "app_led.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define APP_POWER_RUN_TIMEMS    10
#define APP_POWER_IDLE_TIME    ( 1000 / APP_POWER_RUN_TIMEMS )

#define APP_POWER_DEBUG
#ifdef APP_POWER_DEBUG
#define AppPower_Print    UTILS_LOG_DEBUG
#else
#define AppPower_Print(...)
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static ePowerStatus_e s_ePowerStatus = ePowerStart;
static ePowerResetReason_e s_ePowerResetReason = ePowerOnReset;
/* 首次按键开机指示，防止开机后立即关机 */
static bool s_bPowerOnFlag = false;
static bool s_ucPowerDownByOthers = false;
static uint8_t s_ucPowerIdleCnt = 5;
static xButton_t s_xPowerButton = { 0 };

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
Name            : AppPower_ButtonUpHandler
Parameters(in)  : Arg:参数指针
Parameters(out) : None
Return value    : None
Description     : 电源管理按键抬起回调
|******************************************************************************/
static void AppPower_ButtonUpHandler( void* Arg )
{
    s_bPowerOnFlag = true;
}

/*******************************************************************************
Name            : AppPower_GetButtonLevel
Parameters(in)  : Arg:参数指针
Parameters(out) : None
Return value    : None
Description     : 电源管理按键长按开机回调
|******************************************************************************/
static void AppPower_ButtonLongPressStartHandler( void* Arg )
{
    /* 长按1S开机 */
    if( s_ePowerStatus == ePowerStart ) {
        /* 设备上电 */
        MCAL_GPIO_APP_ENABLE_PWRLDO();;
        /* 设备电源正在工作 */
        s_ePowerStatus = ePowerWorking;
        /* 复位原因设备上电 */
        s_ePowerResetReason = ePowerOnReset;
        /* 开机动画触发 */
        AppLed_SetLedStatus( eLedStatusSystemUp );
    }
}

/*******************************************************************************
Name            : AppPower_ButtonLongPress1SHandler
Parameters(in)  : Arg:参数指针
Parameters(out) : None
Return value    : None
Description     : 电源管理按键长按关机回调
|******************************************************************************/
static void AppPower_ButtonLongPress1SHandler( void* Arg )
{
    if( ( s_ePowerStatus == ePowerWorking ) && s_bPowerOnFlag ) {
        s_ePowerStatus = ePowerWaitDown;
        /* 关机动画触发 */
        AppLed_SetLedStatus( eLedStatusSystemDown );
    }
}

/*******************************************************************************
Name            : AppPower_GetButtonLevel
Parameters(in)  : None
Parameters(out) : None
Return value    : true-按下
                  false-抬起
Description     : 电源管理按键状态读取
|******************************************************************************/
static bool AppPower_GetButtonLevel( void )
{
    return IS_KEY_PRESS();
}

/*******************************************************************************
Name            : AppPower_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电源管理初始化
|******************************************************************************/
void AppPower_Init( void )
{
    DriverButton_Add( &s_xPowerButton, AppPower_GetButtonLevel, true );
    DriverButton_EventRegister( &s_xPowerButton, AppPower_ButtonUpHandler, eButtonPressUp );
    DriverButton_EventRegister( &s_xPowerButton, AppPower_ButtonLongPressStartHandler, eButtonLongPressStart );
    DriverButton_EventRegister( &s_xPowerButton, AppPower_ButtonLongPress1SHandler, eButtonLongPress1s );
}

/*******************************************************************************
Name            : AppPower_10MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电源管理循环处理
|******************************************************************************/
void AppPower_10MSFunction( void )
{
    if( s_ePowerStatus == ePowerWaitDown ) {
        /* 等待关机前事件处理完成 */
        if ( s_ucPowerDownByOthers ) {
            s_ePowerStatus = ePowerEnd;
        }
    }

    if ( ++s_ucPowerIdleCnt >= APP_POWER_IDLE_TIME ) {
        s_ucPowerIdleCnt = APP_POWER_IDLE_TIME;
    }
}

/*******************************************************************************
Name            : AppPower_10MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电源管理复位源处理
|******************************************************************************/
void AppPower_ResetReasonCheck( void )
{
    uint8_t ucResetReason = DriverSys_GetResetSource();

    /* 非按键开机处理，按键开机处理在按键事件回调里处理 */
    if( !AppPower_GetButtonLevel() ) {
        /* 没有插上充电器，所以是OTA升级开机或者看门狗异常复位 */
        if( ( !IS_CHARGING() ) && ( ( ucResetReason == eResetBySoftware ) || ( ucResetReason == eResetByWdog ) ) ) {
            MCAL_GPIO_APP_ENABLE_PWRLDO();
            s_ePowerStatus = ePowerWorking;
            s_ePowerResetReason = eOTAEndReset;
            /* 开机动画触发 */
            AppLed_SetLedStatus( eLedStatusSystemUp );
            /* 允许关机 */
            s_bPowerOnFlag = true;
        } else {
            /* 插上充电器由充电器供电 */
            s_ePowerResetReason = eChargingReset;
        }
    }
}

/*******************************************************************************
Name            : AppPower_IdleFuntion
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电源管理空闲循环处理
|******************************************************************************/
void AppPower_IdleFuntion( void )
{
    if ( s_ePowerStatus == ePowerEnd ) {
        MCAL_GPIO_APP_DISABLE_PWRLDO();
    }
    if ( s_ucPowerIdleCnt >= APP_POWER_IDLE_TIME ) {
        DriverSys_IntoPowerLess();
    }
}

/*******************************************************************************
Name            : AppPower_IdleFuntion
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电源管理空闲计数清除
|******************************************************************************/
void AppPower_IdleClear( void )
{
    s_ucPowerIdleCnt = 0;
}

/*******************************************************************************
Name            : AppPower_GetPowerStatus
Parameters(in)  : None
Parameters(out) : None
Return value    : 电源状态
Description     : 电源管理获取电源状态
|******************************************************************************/
ePowerStatus_e AppPower_GetPowerStatus( void )
{
    return s_ePowerStatus;
}

/*******************************************************************************
Name            : AppPower_SetPowerStatus
Parameters(in)  : eNewState:新电源状态
Parameters(out) : None
Return value    : 电源状态
Description     : 电源管理设置电源状态
|******************************************************************************/
void AppPower_SetPowerStatus( ePowerStatus_e eNewState )
{
    if ( s_ePowerStatus == ePowerEnd ) {
        return;
    }

    s_ucPowerDownByOthers = true;
    s_ePowerStatus = eNewState;
}

/*******************************************************************************
Name            : AppPower_GetResetReason
Parameters(in)  : None
Parameters(out) : None
Return value    : 电源复位源
Description     : 电源管理获取电源复位源
|******************************************************************************/
ePowerResetReason_e AppPower_GetResetReason( void )
{
    return s_ePowerResetReason;
}
