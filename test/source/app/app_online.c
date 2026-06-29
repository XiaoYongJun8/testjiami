/*******************************************************************************
|  File Name:  app_online.c
|  Description:  Implementation of the online monitor application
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
#include "driver_ble.h"
#include "driver_wdog.h"
#include "driver_sys.h"
#include "utils_log.h"

#include "app_online.h"
#include "app_power.h"
#include "app_stim.h"
#include "app_emg.h"
#include "app_com.h"
#include "app_led.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define APP_ONLINE_OVERTIME         (10 * 60 * 1000 / 100)
#define APP_ONLINE_BLELINK_OVERTIME (10 * 60 * 1000 / 100)
#define APP_ONLINE_WDG_OVERTIME     (5 * 1000 / 100)

//#define APP_ONLINE_DEBUG
#ifdef APP_ONLINE_DEBUG
#define AppOnline_Print    UTILS_LOG_DEBUG
#else
#define AppOnline_Print(...)
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    /* 前台 */
    eAppOnlineFront = 0,
    /* 后台 */
    eAppOnlineBack,
} eAppOnlineState_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static eAppOnlineState_e s_eOnlineStateNow = eAppOnlineFront;
static eAppOnlineState_e s_eOnlineStateLast = eAppOnlineFront;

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
Name            : AppOnline_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 在线监测模块初始化
|******************************************************************************/
void AppOnline_Init( void )
{

}

/*******************************************************************************
Name            : AppOnline_100MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 在线监测模块循环处理
|******************************************************************************/
void AppOnline_100MSFunction( void )
{
    static uint16_t s_usWdogCnt = 0;
    static uint8_t s_ucEnWdog = 0;
    static uint16_t s_usBleLinkCnt = 0;
    static eBLESlaveState_e s_eLastConState = eBLESlaveUnconnect;

    uint8_t ucWdogInfo = AppCom_GetWdogInfo();
//    eAppEmgCmd_e eEmgWorkCmd = AppEmg_GetWorkCmd();
    eBLESlaveState_e eBLEConnectState = DriverBLE_GetConnectState();

    /*使能软件看门狗*/
    if( ucWdogInfo == 1 ) {
        AppCom_ClearWdogInfo();
        s_ucEnWdog = true;
        s_usWdogCnt = 0;
    } else if(ucWdogInfo == 2) {
        AppCom_ClearWdogInfo();
        s_ucEnWdog = false;
        s_usWdogCnt = 0;
    }

    if( s_ucEnWdog == true ) {
        ++s_usWdogCnt;
        if( s_usWdogCnt >= APP_ONLINE_OVERTIME ) {
            /* 心跳超时10min关机睡觉 */
            AppPower_SetPowerStatus( ePowerWaitDown );
        } else if( s_usWdogCnt >= APP_ONLINE_WDG_OVERTIME ) {
//            /* 心跳超时5S,如果采集或电刺激在工作，关闭电刺激和采集 */
//            if( ( eEmgWorkCmd == eEmgCmdStart ) || AppStim_IsWorking() ) {
//                AppEmg_SetWorkCmd( eEmgCmdStop );
//                AppStim_SetWorkCmd( eAppStimCmdStopNomal );
//                AppLed_SetLedStatus( eLedStatusBLELisent );
//            }
        }
    }

    if( eBLEConnectState == eBLESlaveUnconnect ) {
        /* 断连回调 */
        if ( s_eLastConState != eBLEConnectState ) {
            s_eLastConState = eBLEConnectState;
//            if( ( eEmgWorkCmd == eEmgCmdStart ) || AppStim_IsWorking() ) {
//                AppEmg_SetWorkCmd( eEmgCmdStop );
//                AppStim_SetWorkCmd( eAppStimCmdStopNomal );
//                AppLed_SetLedStatus( eLedStatusBLELisent );
//            }
        }

        ++s_usBleLinkCnt;
        if( s_usBleLinkCnt >= APP_ONLINE_BLELINK_OVERTIME ) {
            /* 开机后蓝牙超10min未连接关机睡觉 */
            AppPower_SetPowerStatus( ePowerWaitDown );
        }
    } else {
        /* 连接回调 */
        if ( s_eLastConState != eBLEConnectState ) {
            s_eLastConState = eBLEConnectState;
            /* todo */
        }
        s_usBleLinkCnt = 0;
    }

    DriverWdog_FeedDog();
}

/*******************************************************************************
Name            : AppOnline_SetFrontBackState
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 设置前后台状态
|******************************************************************************/
void AppOnline_SetFrontBackState( uint8_t ucState, uint8_t ucTimeSecond )
{
    if( ucState == eAppOnlineFront ) {
        /* App处于前台 获取看门狗超时时间 */
        s_eOnlineStateNow = eAppOnlineFront;
//        /* 取消电刺激定时停止 */
//        AppStim_TimelyStopSet( 0, 0 );
    } else if( ucState == eAppOnlineBack ) {
        /* App处于后台 设定电刺激定时停止 */
        s_eOnlineStateNow = eAppOnlineBack;
        /* App从前台切到后台 开启电刺激定时停止 */
        if( s_eOnlineStateLast == eAppOnlineFront ) {
//            AppStim_TimelyStopSet( 1, ucTimeSecond );
        }
    }

    /* 保存上次的状态 */
    s_eOnlineStateLast = s_eOnlineStateNow;
}

/*******************************************************************************
Name            : AppOnline_IsBack
Parameters(in)  : None
Parameters(out) : None
Return value    : 当前在线状态是否处于后台
Description     : 获取当前在线状态是否处于后台
|******************************************************************************/
bool AppOnline_IsBack( void )
{
    return ( s_eOnlineStateNow == eAppOnlineBack );
}
