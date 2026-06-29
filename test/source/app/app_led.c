/*******************************************************************************
|  File Name:  app_led.c
|  Description:  Implementation of the Lighting effect application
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
#include "driver_aw210.h"
#include "driver_ble.h"
#include "driver_gpio.h"
#include "driver_timer.h"

#include "app_led.h"
#include "app_battery.h"
#include "app_com.h"
#include "app_emg.h"
#include "app_power.h"
#include "app_stim.h"
#include "app_motor.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define APP_LED_RUN_TIMEMS                      5
#define APP_LED_CHARING_TIMES                   5

#define APP_LED_BLECONTECTED_WHITE_FLASHTIME     1000
#define APP_LED_STIM_YELLOW_FLASHTIME            1000
#define APP_LED_EMGGATHER_YELLOW_FLASHTIME       500

#define APP_LED_OTA_RUNNING_FLASHTIME            500
#define APP_LED_OTA_ERROR_FLASHTIME              2000

#define APP_LED_UNDER_VOL_FLASHFREQ              250

#define APP_LED_CLOSEMACHINE_HOLDBRIGHT_TIME     ( 5000 / APP_LED_RUN_TIMEMS )
#define APP_LED_CLOSEMACHINE_HOLDFLASH_TIME      ( 10000 / APP_LED_RUN_TIMEMS )

#define APP_LED_CLOSEMACHINE_STARTVOL           3000
#define APP_LED_CLOSEMACHINE_ENDVOL             3300

#define APP_LED_WHITE_SET( duty )               DriverTimer_PwmChannelCfg( ePwmChannelLed, ( duty ) );

#define APP_LED_DEBUG
#ifdef APP_LED_DEBUG
#define AppLed_Print  UTILS_LOG_DEBUG
#else
#define AppLed_Print(...)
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
static eAppLedStatus_e s_eAppLedStatus = eLedStatusSystemInit;
static eAppLedStatus_e s_eAppLastLedStatus = eLedStatusSystemInit;
static eBLESlaveState_e s_eLastConState = eBLESlaveUnuse;
static uint16_t s_usBLEContectedCount = 0;
static uint16_t s_usStimLedCount = 0;
static uint16_t s_usEmgGatherLedCount = 0;
static uint16_t s_usUnderVolCount = 0;
static uint16_t s_usBLEOTACount = 0;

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
Name            : AppLed_ShowSystemUp
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 系统上电灯效
|******************************************************************************/
static void AppLed_ShowSystemUp( void )
{
    static bool s_bOnceFlag = false;

    /* 白灯常亮,震动一次 */
    if( !s_bOnceFlag ) {
        s_bOnceFlag = true;
        APP_LED_WHITE_SET( 100 );
//        AppMotor_StartVibrate( 5, 1, 1 );
    }
}

/*******************************************************************************
Name            : AppLed_ShowBleConnected
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 蓝牙连接灯效
|******************************************************************************/
static void AppLed_ShowBleConnected( void )
{
    s_usBLEContectedCount++;

    if( s_usBLEContectedCount == ( APP_LED_BLECONTECTED_WHITE_FLASHTIME / APP_LED_RUN_TIMEMS ) / 2 * 1 ) {
        APP_LED_WHITE_SET( 100 );
    } else if( s_usBLEContectedCount == ( APP_LED_BLECONTECTED_WHITE_FLASHTIME / APP_LED_RUN_TIMEMS ) / 2 * 2 ) {
        APP_LED_WHITE_SET( 0 );
        s_usBLEContectedCount = 0;
    }
}

/*******************************************************************************
Name            : AppLed_ShowUnderVol
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池低电灯效
|******************************************************************************/
static void AppLed_ShowUnderVol( void )
{
    static uint16_t s_usLedFlashCount = 0;

    s_usUnderVolCount++;

    if( s_usUnderVolCount <= APP_LED_CLOSEMACHINE_HOLDBRIGHT_TIME ) {
        APP_LED_WHITE_SET( 100 );
    } else if( s_usUnderVolCount <= ( APP_LED_CLOSEMACHINE_HOLDFLASH_TIME + APP_LED_CLOSEMACHINE_HOLDBRIGHT_TIME ) ) {
        s_usLedFlashCount++;
        if( s_usLedFlashCount == ( APP_LED_UNDER_VOL_FLASHFREQ / APP_LED_RUN_TIMEMS ) / 2 * 1 ) {
            APP_LED_WHITE_SET( 0 );
        } else if( s_usLedFlashCount == ( APP_LED_UNDER_VOL_FLASHFREQ / APP_LED_RUN_TIMEMS ) / 2 * 2 ) {
            APP_LED_WHITE_SET( 100 );
            s_usLedFlashCount = 0;
        }
    } else {
        AppPower_SetPowerStatus( ePowerWaitDown );
    }
}

/*******************************************************************************
Name            : AppLed_ShowBleconnect
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 蓝牙状态灯效
|******************************************************************************/
static void AppLed_ShowBleconnect( void )
{
    static bool s_bOnceFlag = false;
    eBLESlaveState_e eCurrentConState = DriverBLE_GetConnectState();

    MCAL_GPIO_APP_YELLOW_LEDCLOSE();

    if( s_eLastConState != eCurrentConState ) {
        switch( eCurrentConState ) {
        case eBLESlaveUnconnect: {
            s_usBLEContectedCount = 0;
            s_bOnceFlag = false;
            APP_LED_WHITE_SET( 100 );
            s_eLastConState = eCurrentConState;
            break;
        }
        case eBLESlaveConnecting: {
            break;
        }
        case eBLESlaveConnected: {
            AppLed_ShowBleConnected();
            if( !s_bOnceFlag ) {
//                AppMotor_StartVibrate( 5, 1, 1 );
            }
            s_bOnceFlag = true;
            s_eLastConState = eBLESlaveUnuse;
            break;
        }
        case eBLESlaveDisconnect: {
            break;
        }
        default: {
            break;
        }
        }
    }
}

/*******************************************************************************
Name            : AppLed_ShowSystemDown
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 系统关机灯效
|******************************************************************************/
static void AppLed_ShowSystemDown( void )
{
    static bool s_bOnceFlag = false;

    if( !s_bOnceFlag ) {
//        if( AppMotor_StartVibrate( 5, 1, 1 ) == eAppMotorOK ) {
//            s_bOnceFlag = true;
//        } else if ( AppCom_GetDeviceType() != eDevicMain ) {
//            s_bOnceFlag = true;
//        }
    } else {
//        if( AppMotor_IfVibrate() == false ) {
//            APP_LED_WHITE_SET( 0 );
//            MCAL_GPIO_APP_YELLOW_LEDCLOSE();
//            AppPower_SetPowerStatus( ePowerWaitDown );
//        }
    }
}

/*******************************************************************************
Name            : AppLed_CharingBreath
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 系统充电灯效
|******************************************************************************/
static void AppLed_CharingBreath( void )
{
    static uint8_t s_ucToggleFlag = 0;
    static uint8_t s_ucDuty = 100;
    static uint16_t s_usDutyChangeCount = 0;
    static uint16_t s_usdelay1s = 0;

//    if( AppBattery_GetBatteryStatus() == eBatteryCharging ) 
    if( eBatteryCharging ) 
        {
        /* 是否按键开机，按键开机后充电延时显示充电灯效 */
        if( AppPower_GetResetReason() == ePowerOnReset ) {
            if( ++s_usdelay1s >= 160 ) {
                s_usdelay1s = 160;
            }
        } else {
            s_usdelay1s = 160;
        }

        if( s_usdelay1s == 160 ) {
            if( s_ucToggleFlag == 0 ) {
                if( ++s_usDutyChangeCount >= 3 ) {
                    s_ucDuty--;
                    s_usDutyChangeCount = 0;
                    if( s_ucDuty == 0 ) {
                        s_ucToggleFlag = 1;
                    }
                    APP_LED_WHITE_SET( s_ucDuty );
                }
            } else {
                if( ++s_usDutyChangeCount >= 3 ) {
                    s_ucDuty++;
                    s_usDutyChangeCount = 0;
                    if( s_ucDuty == 100 ) {
                        s_ucToggleFlag = 0;
                    }
                    APP_LED_WHITE_SET( s_ucDuty );
                }
            }
        }
    } else {
        s_ucDuty = 100;
        s_ucToggleFlag = 0;
        s_usDutyChangeCount = 0;
        s_usdelay1s = 0;
    }
}

/*******************************************************************************
Name            : AppLed_ShowStimLed
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 系统电刺激灯效
|******************************************************************************/
static void AppLed_ShowStimLed( void )
{
    s_usStimLedCount++;
    APP_LED_WHITE_SET( 0 );//todo

    if ( s_usStimLedCount >= ( APP_LED_STIM_YELLOW_FLASHTIME / APP_LED_RUN_TIMEMS / 2 ) ) {
        MCAL_GPIO_APP_YELLOW_LEDTOGGLE();
        s_usStimLedCount = 0;
    }
}

/*******************************************************************************
Name            : AppLed_ShowEmgGatherLed
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 系统采集灯效
|******************************************************************************/
static void AppLed_ShowEmgGatherLed( void )
{
    s_usEmgGatherLedCount++;
    APP_LED_WHITE_SET( 0 );//todo

    if ( s_usEmgGatherLedCount >= ( APP_LED_EMGGATHER_YELLOW_FLASHTIME / APP_LED_RUN_TIMEMS / 2 ) ) {
        MCAL_GPIO_APP_YELLOW_LEDTOGGLE();
        s_usEmgGatherLedCount = 0;
    }
}

/*******************************************************************************
Name            : AppLed_OTARunning
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : OTA运行中灯效处理
|******************************************************************************/
static void AppLed_OTARunning( void )
{
    s_usBLEOTACount++;

    if( s_usBLEOTACount == ( APP_LED_OTA_RUNNING_FLASHTIME / APP_LED_RUN_TIMEMS ) / 2 * 1 ) {
        MCAL_GPIO_APP_YELLOW_LEDCLOSE();
        APP_LED_WHITE_SET( 100 );
    } else if( s_usBLEOTACount == ( APP_LED_OTA_RUNNING_FLASHTIME / APP_LED_RUN_TIMEMS ) / 2 * 2 ) {
        MCAL_GPIO_APP_YELLOW_LEDOPEN();
        APP_LED_WHITE_SET( 0 );
        s_usBLEOTACount = 0;
    }
}

/*******************************************************************************
Name            : AppLed_OTAError
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : OTA异常灯效处理
|******************************************************************************/
static void AppLed_OTAError( void )
{
    s_usBLEOTACount++;

    if( s_usBLEOTACount == ( APP_LED_OTA_ERROR_FLASHTIME / APP_LED_RUN_TIMEMS ) / 2 * 1 ) {
        MCAL_GPIO_APP_YELLOW_LEDOPEN();
        APP_LED_WHITE_SET( 0 );
    } else if( s_usBLEOTACount == ( APP_LED_OTA_ERROR_FLASHTIME / APP_LED_RUN_TIMEMS ) / 2 * 2 ) {
        MCAL_GPIO_APP_YELLOW_LEDCLOSE();
        APP_LED_WHITE_SET( 100 );
        s_usBLEOTACount = 0;
    }
}

/*******************************************************************************
Name            : AppLed_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : LED初始化
|******************************************************************************/
void AppLed_Init( void )
{

}

/*******************************************************************************
Name            : AppLed_5MSunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : LED循环处理5ms
|******************************************************************************/
void AppLed_5MSunction( void )
{
    static uint16_t s_usStopCnt = 0;
    uint16_t usGetBatVol = 0;

    /* 状态发生切换,灯效计数清空 */
    if( s_eAppLastLedStatus != s_eAppLedStatus ) {
        s_usBLEContectedCount = 0;
        s_usStimLedCount = 0;
        s_usEmgGatherLedCount = 0;
        s_eAppLastLedStatus = s_eAppLedStatus;
        s_usBLEOTACount = 0;
    }

//    usGetBatVol = AppBattery_GetBatteryVol();
    if( usGetBatVol <= APP_LED_CLOSEMACHINE_ENDVOL ) {
        if( ++s_usStopCnt >= 1500 / 5 ) {
            AppLed_SetLedStatus( eLedStatusSystemUnderVol );
        }
    } else {
        s_usStopCnt = 0;
    }

    switch( s_eAppLedStatus )
    {
        case eLedStatusSystemUp: {
            AppLed_ShowSystemUp();
            break;
        }
        case eLedStatusBLELisent: {
            AppLed_ShowBleconnect();
            break;
        }
        case eLedStatusCharging: {
            AppLed_CharingBreath();
            break;
        }
        case eLedStatusSystemDown: {
            AppLed_ShowSystemDown();
            break;
        }
        case eLedStatusEmg: {
            AppLed_ShowEmgGatherLed();
            break;
        }
        case eLedStatusStim: {
            AppLed_ShowStimLed();
            break;
        }
        case eLedStatusSystemUnderVol: {
            AppLed_ShowUnderVol();
            break;
        }
        case eLedStatusSystemOTA: {
            AppLed_OTARunning();
            break;
        }
        case eLedStatusSystemOTATimeout:
        case eLedStatusSystemOTAError: {
            AppLed_OTAError();
            break;
        }
        case eLedStatusSystemOTAEnd:{
            MCAL_GPIO_APP_YELLOW_LEDCLOSE();
            APP_LED_WHITE_SET( 0 );
            break;
        }
        default:break;
    }

    if( s_eAppLedStatus == eLedStatusSystemUp ) {
        if( AppCom_GetDeviceType() != eDevicMain ) {
            s_eAppLedStatus = eLedStatusBLELisent;
        } else {
//            if( AppMotor_IfVibrate() == 0 ) {
//                s_eAppLedStatus = eLedStatusBLELisent;
//            }
        }
    }
}

/*******************************************************************************
Name            : AppLed_50MSunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : LED循环处理50ms
|******************************************************************************/
void AppLed_50MSFunction( void )
{

}

/*******************************************************************************
Name            : AppLed_SetLedStatus
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : LED灯效设置
|******************************************************************************/
void AppLed_SetLedStatus( eAppLedStatus_e eLedState )
{
    if( ( s_eAppLedStatus == eLedStatusSystemDown ) || ( s_eAppLedStatus == eLedStatusCharging ) || ( s_eAppLedStatus == eLedStatusSystemUp ) || ( s_eAppLedStatus == eLedStatusSystemUnderVol ) ) {
        return;
    } else if( ( ( s_eAppLedStatus == eLedStatusSystemOTA ) || ( s_eAppLedStatus == eLedStatusSystemOTAError ) || ( s_eAppLedStatus == eLedStatusSystemOTAEnd ) || ( s_eAppLedStatus == eLedStatusSystemOTATimeout ) )
            && ( ( eLedState != eLedStatusSystemOTA ) && ( eLedState != eLedStatusSystemOTAEnd ) && ( eLedState != eLedStatusSystemOTATimeout ) && ( eLedState != eLedStatusSystemOTAError ) && ( eLedState != eLedStatusSystemDown ) ) ) {
        /* OTA系列灯效可以被关机灯效打断或互相打断 */
        return;
    }

    s_eAppLedStatus = eLedState;
}

/*******************************************************************************
Name            : AppLed_GetLedStatus
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : LED灯效获取
|******************************************************************************/
eAppLedStatus_e AppLed_GetLedStatus( void )
{
    return s_eAppLedStatus;
}
