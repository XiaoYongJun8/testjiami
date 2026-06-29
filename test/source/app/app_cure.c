/*******************************************************************************
|  File Name:  app_cure.c
|  Description:  Implementation of the cure plan application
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

#include "app_cure.h"
#include "app_stim.h"
#include "app_emg.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define APPCURE_RUN_TIME        1
#define APPCURE_STIM_STOP_TIME  10

//#define APP_CURE_DEBUG
#ifdef APP_CURE_DEBUG
#define AppCure_Print    UTILS_LOG_DEBUG
#else
#define AppCure_Print(...)
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    eAppCureState_e eCureState;
    uint16_t usStimStopCnt;
    uint8_t ucNeedInit;
} xAppCureHandle_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static xAppCureHandle_t s_xAppCureHandle;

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
Name            : AppCure_IdleHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 治疗管理空闲处理
|******************************************************************************/
static void AppCure_IdleHandle( void )
{
    eAppEmgCmd_e eEmgWorkCmd = AppEmg_GetWorkCmd();
    eStimWorkCmd_e eStimWorkCmd = AppStim_GetWorkCmd();

    if( eEmgWorkCmd == eEmgCmdStart ) {
        s_xAppCureHandle.eCureState = eCureEmg;
    } else if( ( eStimWorkCmd == eAppStimCmdStartNomal ) || ( eStimWorkCmd == eAppStimCmdStartVary ) ) {
        s_xAppCureHandle.eCureState = eCureStim;
    } else {
        s_xAppCureHandle.eCureState = eCureIdle;
    }

    if( s_xAppCureHandle.ucNeedInit == true ) {
        AppStim_PowerOff();
        MCAL_GPIO_APP_EMG_LDOCLOSE();
        MCAL_GPIO_APP_STIM_RELAYON();
        s_xAppCureHandle.ucNeedInit = false;
    }
}

/*******************************************************************************
Name            : AppCure_StimHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 治疗管理刺激处理
|******************************************************************************/
static void AppCure_StimHandle( void )
{
    bool bStimWorkState = AppStim_IsWorking();
    eAppEmgCmd_e eEmgWorkCmd = AppEmg_GetWorkCmd();

    s_xAppCureHandle.ucNeedInit = true;

    AppStim_ProcessHandle1MSFunction();

    if( ( bStimWorkState == 0 ) || ( eEmgWorkCmd == eEmgCmdStart ) ) {
        if( ++s_xAppCureHandle.usStimStopCnt >= ( APPCURE_STIM_STOP_TIME / APPCURE_RUN_TIME ) ) {
            s_xAppCureHandle.eCureState = eCureIdle;
            s_xAppCureHandle.usStimStopCnt = 0;
        }
    }
}

/*******************************************************************************
Name            : AppCure_EmgHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 治疗管理采集处理
|******************************************************************************/
static void AppCure_EmgHandle( void )
{
    eAppEmgCmd_e eEmgWorkCmd = AppEmg_GetWorkCmd();
    eStimWorkCmd_e eStimWorkCmd = AppStim_GetWorkCmd();

    s_xAppCureHandle.ucNeedInit = true;

    if( ( eStimWorkCmd == eAppStimCmdStartNomal ) ||  ( eStimWorkCmd == eAppStimCmdStartVary ) || ( eEmgWorkCmd == eEmgCmdStop ) ) {
        AppEmg_SetWorkCmd( eEmgCmdStop );
        s_xAppCureHandle.eCureState = eCureIdle;
    } else if( eEmgWorkCmd == eEmgCmdStart ) {
        AppEmg_1MSFunction();
    }
}

/*******************************************************************************
Name            : AppCure_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化治疗管理应用模块
|******************************************************************************/
void AppCure_Init( void )
{
    memset( &s_xAppCureHandle, 0, sizeof( s_xAppCureHandle ) );
    s_xAppCureHandle.eCureState = eCureIdle;
}

/*******************************************************************************
Name            : AppCure_1MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 治疗管理循环处理函数
|******************************************************************************/
void AppCure_1MSFunction( void )
{
    switch( s_xAppCureHandle.eCureState ) {
    case eCureIdle: {
        AppCure_IdleHandle();
        break;
    }
    case eCureStim: {
        AppCure_StimHandle();
        break;
    }
    case eCureEmg: {
        AppCure_EmgHandle();
        break;
    }
    default: {
        break;
    }
    }
}

/*******************************************************************************
Name            : AppCure_GetCureState
Parameters(in)  : None
Parameters(out) : None
Return value    : 当前治疗状态
Description     : 获取当前治疗状态
|******************************************************************************/
eAppCureState_e AppCure_GetCureState( void )
{
    return s_xAppCureHandle.eCureState;
}
