/*******************************************************************************
|  File Name:  app_stim.c
|  Description:  Implementation of the electrical stimulation application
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
#include "driver_stimpwm.h"
#include "driver_timer.h"

#include "app_stim.h"
#include "app_com.h"
#include "app_led.h"
#include "app_online.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* 最小脉宽 单位:us */
#define APP_STIM_PW_MIN              30
/* 最大脉宽 单位:us */
#define APP_STIM_PW_MAX              500
/* 最小频率 单位:0.1Hz */
#define APP_STIM_FREQ_MIN            10
/* 最大频率 单位:0.1Hz */
#define APP_STIM_FREQ_MAX            5000
/* 最小上升时间 单位:0.1s */
#define APP_STIM_UP_TIME_MIN         0
/* 最大上升时间 单位:0.1s */
#define APP_STIM_UP_TIME_MAX         200
/* 最小下降时间 单位:0.1s */
#define APP_STIM_DN_TIME_MIN         0
/* 最大下降时间 单位:0.1s */
#define APP_STIM_DN_TIME_MAX         200
/* 最小变频时间 单位:0.1s */
#define APP_STIM_VA_TIME_MIN         20
/* 最大变频时间 单位:0.1s */
#define APP_STIM_VA_TIME_MAX         500
/* 最小电流 单位:0.1mA */
#define APP_STIM_CURR_MIN            0
/* 最大电流 单位:0.1mA */
#define APP_STIM_CURR_MAX            800
/* 变频间隔时间 ms */
#define APP_STIM_VARY_INTEL          100

#define APP_STIM_OFF_TIME_UNDER_FREQ_20    ( 5000 / 100 )
#define APP_STIM_OFF_TIME_OVER_FREQ_20     ( 2500 / 100 )

//#define APP_STIM_DEBUG
#ifdef APP_STIM_DEBUG
#define AppStim_Print    UTILS_LOG_DEBUG
#else
#define AppStim_Print(...)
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
static volatile xAppStimHandle_t s_xAppStimHandle;
static xAppStimParaCfg_t s_xAppStimParaCfg = { 0 };
static xAppStimTimerCfg_t s_xAppStimTimerCfg = {
    .ucEnable = 0,
    .ulSetTime = 60000,
    .ulCnt = 0,
};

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
Name            : AppStim_ParaUpdata
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激参数更新
|******************************************************************************/
static void AppStim_ParaUpdata( void )
{
    memcpy( (uint8_t*)&s_xAppStimHandle.xParaCfg, (uint8_t*)&s_xAppStimParaCfg, sizeof( s_xAppStimParaCfg ) );
    /* ms 单位 */
    s_xAppStimHandle.ulUpTimeCnt = 0;
    /* ms 单位 */
    s_xAppStimHandle.ulDnTimeCnt = s_xAppStimHandle.xParaCfg.ulDnTime;
    /* ms 单位 */
    s_xAppStimHandle.ulVaryTimeCnt = 0;
}

/*******************************************************************************
Name            : AppStim_BoostDutyCalc
Parameters(in)  : usCurrent:设定电流值
Parameters(out) : None
Return value    : None
Description     : 电刺激根据设定电流计算电刺激升压PWM占空比
|******************************************************************************/
static uint16_t AppStim_BoostDutyCalc( uint16_t usCurrent )
{
    uint16_t usDuty = 0;

    /* 50mA以上 */
    if ( usCurrent > 500 ) {
        usDuty = ( ( ( 0.05535f * usCurrent + 2 * ( 0.00096f * usCurrent + 5.8f ) ) / 31.0f ) / 3.0f ) * 400;
    } else if ( usCurrent > 50 ) {
        /* 5mA以上 */
        usDuty = ( ( ( 0.05532f * usCurrent + 2 * ( 0.00096f * usCurrent + 5.8f ) ) / 31.0f ) / 3.0f ) * 400;
    } else if ( usCurrent > 30 ) {
        /* 3mA以上 */
        usDuty = ( ( ( 0.05102f * usCurrent + 2 * ( 0.00096f * usCurrent + 5.8f ) ) / 31.0f ) / 3.0f ) * 400;
    } else {
        /* 3mA以下 */
        usDuty = ( ( ( 0.0698f * usCurrent + 10.694f ) / 31.0f ) / 3.0f ) * 400;
    }

    /* 占空比限幅 */
    if ( usDuty > ( 400 - 50 ) ) {
        usDuty = 400 - 50;
    }

    return usDuty;
}

/*******************************************************************************
Name            : AppStim_VFHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激变频处理
|******************************************************************************/
static void AppStim_VFHandler( void )
{
    int32_t siFreqTemp;
    int32_t siPwTemp;
    int32_t siCntTemp;
    int32_t siTimeTemp;

    s_xAppStimHandle.ulVaryTimeCnt += APP_STIM_VARY_INTEL;
    siTimeTemp = s_xAppStimHandle.xParaCfg.ulVaryTime;

    /* 频率1到频率2阶段 */
    if( s_xAppStimHandle.ulVaryTimeCnt < s_xAppStimHandle.xParaCfg.ulVaryTime ) {
        siCntTemp = s_xAppStimHandle.ulVaryTimeCnt;
        /* 频率计算 */
        siFreqTemp = (int32_t)s_xAppStimHandle.xParaCfg.usFreq2 - (int32_t)s_xAppStimHandle.xParaCfg.usFreq1;
        siFreqTemp = siFreqTemp * siCntTemp / siTimeTemp;
        s_xAppStimHandle.usFreqSet = s_xAppStimHandle.xParaCfg.usFreq1 + siFreqTemp;

        /* 脉宽计算 */
        siPwTemp = (int32_t)s_xAppStimHandle.xParaCfg.usPw2 - (int32_t)s_xAppStimHandle.xParaCfg.usPw1;
        siPwTemp = siPwTemp * siCntTemp / siTimeTemp;
        s_xAppStimHandle.usPwSet = s_xAppStimHandle.xParaCfg.usPw1 + siPwTemp;
    } else if( s_xAppStimHandle.ulVaryTimeCnt < (2 * s_xAppStimHandle.xParaCfg.ulVaryTime ) ) {
        /* 频率2到频率3阶段 */
        siCntTemp = s_xAppStimHandle.ulVaryTimeCnt - s_xAppStimHandle.xParaCfg.ulVaryTime;
        /* 频率计算 */
        siFreqTemp = (int32_t)s_xAppStimHandle.xParaCfg.usFreq3 - (int32_t)s_xAppStimHandle.xParaCfg.usFreq2;
        siFreqTemp = siFreqTemp * siCntTemp / siTimeTemp;
        s_xAppStimHandle.usFreqSet = s_xAppStimHandle.xParaCfg.usFreq2 + siFreqTemp;

        /* 脉宽计算 */
        siPwTemp = (int32_t)s_xAppStimHandle.xParaCfg.usPw3 - (int32_t)s_xAppStimHandle.xParaCfg.usPw2;
        siPwTemp = siPwTemp * siCntTemp / siTimeTemp;
        s_xAppStimHandle.usPwSet = s_xAppStimHandle.xParaCfg.usPw2 + siPwTemp;
    } else {
        /* 变频周期结束 */
        s_xAppStimHandle.ulVaryTimeCnt = 0;
    }

    /* PWM参数更新 */
    DriverStimPwm_ParamCfg( s_xAppStimHandle.usFreqSet, s_xAppStimHandle.usPwSet );
}

/*******************************************************************************
Name            : AppStim_OffCompareVoltageSet
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激上升下降处理
|******************************************************************************/
static void AppStim_OffCompareVoltageSet( uint16_t usCurrent )
{
    static float s_fDuty;

    if ( usCurrent >= 150 ) {
        s_fDuty = 100;
    } else if ( ( usCurrent >= 40 ) && ( usCurrent <= 145 ) ) {
        s_fDuty = (float)( ( 1.0f ) * ( 6.3333f * ( usCurrent * 1.0f / 10 ) + 1.3333f ) );
    } else if ( ( usCurrent >= 20 ) && ( usCurrent <= 35 ) ) {
        s_fDuty = (float)( ( 1.0f ) * ( 6.6667f * ( usCurrent * 1.0f / 10 ) + 1.6667f ) );
    }

    DriverTimer_PwmChannelCfg( ePwmChannelStimOff, s_fDuty );
}

/*******************************************************************************
Name            : AppStim_UpDownJudgeTime1MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激上升下降处理
|******************************************************************************/
static void AppStim_UpDownJudgeTime1MSFunction( void )
{
    /* 上升时间计数器 */
    if ( s_xAppStimHandle.eWorkState == eStimStateRise ) {
        if ( s_xAppStimHandle.ulUpTimeCnt < s_xAppStimHandle.xParaCfg.ulUpTime ) {
            s_xAppStimHandle.ulUpTimeCnt++;
            s_xAppStimHandle.usCurSetBuf = s_xAppStimHandle.usCurSet * s_xAppStimHandle.ulUpTimeCnt / s_xAppStimHandle.xParaCfg.ulUpTime;
        } else {
            s_xAppStimHandle.usCurSetBuf = s_xAppStimHandle.usCurSet;
        }
        s_xAppStimHandle.usBoostDuty = AppStim_BoostDutyCalc( s_xAppStimHandle.usCurSetBuf );
        AppStim_OffCompareVoltageSet( s_xAppStimHandle.usCurSetBuf );
    } else if ( s_xAppStimHandle.eWorkState == eStimStateFall ) {
        /* 下降时间计数器 */
        if ( ( s_xAppStimHandle.ulDnTimeCnt > 0 ) && ( s_xAppStimHandle.xParaCfg.ulDnTime > 0 ) ) {
            s_xAppStimHandle.ulDnTimeCnt--;
            s_xAppStimHandle.usCurSetBuf = s_xAppStimHandle.usCurSet * s_xAppStimHandle.ulDnTimeCnt / s_xAppStimHandle.xParaCfg.ulDnTime;
        } else {
            s_xAppStimHandle.usCurSetBuf = 0;
        }
        s_xAppStimHandle.usBoostDuty = AppStim_BoostDutyCalc( s_xAppStimHandle.usCurSetBuf );
        AppStim_OffCompareVoltageSet( s_xAppStimHandle.usCurSetBuf );
    } else if( s_xAppStimHandle.eWorkState == eStimStateHold ) {
        /* 变频模式下更新频率和脉宽 */
        if( s_xAppStimHandle.ucVaryEnable == 1 ) {
            s_xAppStimHandle.usVaryIntelCnt++;
            if( s_xAppStimHandle.usVaryIntelCnt >= APP_STIM_VARY_INTEL ) {
                s_xAppStimHandle.usVaryIntelCnt = 0;
                AppStim_VFHandler();
            }
        } else {
            s_xAppStimHandle.usVaryIntelCnt = 0;
        }
    }

    if ( s_xAppStimHandle.usCurSetBuf == 0 ) {
        DriverStimPwm_OutputSet( false );
    } else {
        DriverStimPwm_OutputSet( true );
    }
}

/*******************************************************************************
Name            : AppStim_BoostJugde1MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激升压处理
|******************************************************************************/
static void AppStim_BoostJugde1MSFunction( void )
{
    if ( AppStim_IsWorking() ) {
        DriverTimer_PwmChannelCfg( ePwmChannelBoost, s_xAppStimHandle.usBoostDuty );
    } else if ( s_xAppStimHandle.eWorkState == eStimStateInit) {
        DriverTimer_PwmChannelCfg( ePwmChannelBoost, 0 );
    }
}

/*******************************************************************************
Name            : AppStim_TimelyStopHandler1MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激定时停止处理
|******************************************************************************/
static void AppStim_TimelyStopHandler1MSFunction( void )
{
    if( AppStim_IsWorking() ) {
        if( s_xAppStimTimerCfg.ucEnable == true ) {
            s_xAppStimTimerCfg.ulCnt++;
            if( s_xAppStimTimerCfg.ulCnt >= s_xAppStimTimerCfg.ulSetTime ) {
                s_xAppStimTimerCfg.ulCnt = 0;
                s_xAppStimTimerCfg.ucEnable = 0;
                s_xAppStimHandle.eWorkCmd = eAppStimCmdStopNomal;
                AppLed_SetLedStatus( eLedStatusBLELisent );
            }
        }
    } else {
       s_xAppStimTimerCfg.ulCnt = 0;
    }
}

/*******************************************************************************
Name            : AppStim_SelfTest
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激内部测试
|******************************************************************************/
static void AppStim_SelfTest( void )
{
    xStimPulseCfg_t xPulse;
    xStimFreqCfg_t xFreq;
    xStimCurrentCfg_t xCurrent;
    xStimTimeCfg_t xTime;
    xStimWorkCtrl_t xWorkCtrl;

    s_xAppStimHandle.eWorkState = eStimStateInit;

    xPulse.ucChan = 0;
    xPulse.ucPw1High = 1;
    xPulse.ucPw1Low = 0x2C;
    xPulse.ucPw2High = 0;
    xPulse.ucPw2Low = 0;
    xPulse.ucPw3High = 0;
    xPulse.ucPw3Low = 0;
    xPulse.ucReserved = 0;
    AppStim_ParaSetPwWithoutParaCheck( &xPulse );

    xFreq.ucChan = 0;
    xFreq.ucFreq1High = 3;
    xFreq.ucFreq1Low = 0xE8;
    xFreq.ucFreq2High = 0;
    xFreq.ucFreq2Low = 0;
    xFreq.ucFreq3High = 0;
    xFreq.ucFreq3Low = 0;
    xFreq.ucReserved = 0;
    AppStim_ParaSetFreqWithoutParaCheck( &xFreq );

    xCurrent.ucChan = 0;
    xCurrent.ucSettingMode = 0x01;
    xCurrent.ucCurrentHigh = 3;
    xCurrent.ucCurrentLow = 0x20;
    xCurrent.ucReserved = 0;
    AppStim_ParaSetCurrWithoutParaCheck( &xCurrent );

    xTime.ucChan = 0;
    xTime.ucFallTimeHigh = 0;
    xTime.ucFallTimeLow = 0;
    xTime.ucRiseTimeHigh  = 0;
    xTime.ucRiseTimeLow = 0;
    xTime.ucVaryTimeHigh = 0;
    xTime.ucVaryTimeLow = 0;
    xTime.ucReservedArray[0] = 0;
    xTime.ucReservedArray[1] = 0;
    xTime.ucReservedArray[2] = 0;
    xTime.ucReservedArray[3] = 0;
    xTime.ucReservedArray[4] = 0;
    AppStim_ParaSetTime( &xTime );

    xWorkCtrl.ucChan = 0;
    xWorkCtrl.ucStimOffCmd = eStimOffIgnored;
    xWorkCtrl.ucStimWorkCmd = 0x01;
    xWorkCtrl.ucReserved = 0;
    AppStim_ParaSetCtrl( &xWorkCtrl );
}

/*******************************************************************************
Name            : AppStim_OffDetect
Parameters(in)  : Arg:参数指针
Parameters(out) : None
Return value    : None
Description     : 电刺激脱落监测回调
|******************************************************************************/
static void AppStim_OffDetect( void* Arg )
{
    if( AppStim_IsWorking() ) {
        /* 脱落计数清0 */
        s_xAppStimHandle.ulStimOffCnt = 0;
    }
}

/*******************************************************************************
Name            : AppStim_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激模块初始化
|******************************************************************************/
void AppStim_Init( void )
{
    memset( (uint8_t*)&s_xAppStimHandle, 0, sizeof( s_xAppStimHandle ) );
    memset( (uint8_t*)&s_xAppStimParaCfg, 0, sizeof( s_xAppStimParaCfg ) );

    s_xAppStimHandle.eStimOffCmd = eStimOffInit;
    s_xAppStimHandle.eStimOffState = eStimOffStateNone;
    s_xAppStimHandle.eWorkCmd = eAppStimCmdInit;
    s_xAppStimHandle.eWorkState = eStimStateInit;

    DriverGpio_CallbackRegistered( AppStim_OffDetect );
}

/*******************************************************************************
Name            : AppStim_1MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激循环处理1ms
|******************************************************************************/
void AppStim_1MSFunction( void )
{
    AppStim_UpDownJudgeTime1MSFunction();
    AppStim_BoostJugde1MSFunction();
    AppStim_TimelyStopHandler1MSFunction();
}

/*******************************************************************************
Name            : AppStim_ProcessHandle1MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激状态循环处理1ms
|******************************************************************************/
void AppStim_ProcessHandle1MSFunction( void )
{
    static uint16_t s_usReleaseCnt;

    switch ( s_xAppStimHandle.eWorkState ) {
    /**
     * 0.初始化状态机
     * 该状态主要初始化状态机中使用的变量
     * 初始化完成后等待工作指令
     */
    case eStimStateInit: {
        s_xAppStimHandle.eWorkState = eStimStateWait;
        s_xAppStimHandle.usBoostDuty = 0;
        break;
    }
    /**
     * 1.等待电刺激指令状态机
     * 在该状态中等待电刺激开始指令, 如果是Work_Rest模式,等待WORK状态
     * 接收到开始电刺激指令, 判断电刺激指令是否有效, 有效跳转FSM_UP_STATE
     */
    case eStimStateWait: {
        /* 电刺激开始 */
        if ( ( s_xAppStimHandle.eWorkCmd == eAppStimCmdStartNomal ) || ( s_xAppStimHandle.eWorkCmd == eAppStimCmdStartVary ) ) {
            /* 是否变频模式 */
            if( s_xAppStimHandle.eWorkCmd == eAppStimCmdStartVary ) {
                s_xAppStimHandle.ucVaryEnable = 1;
                s_xAppStimHandle.usVaryIntelCnt = 0;
            } else {
                s_xAppStimHandle.ucVaryEnable = 0;
            }

            s_xAppStimHandle.eWorkCmd = eAppStimCmdInit;

            /* 刺激参数电刺激过程中不能刷新参数，只有停止后再次启动才能改变 */
            AppStim_ParaUpdata();
            /* 隔离关闭 */
            MCAL_GPIO_APP_STIM_RELAYON();
            /* BOOST升压芯片使能 */
            MCAL_GPIO_APP_STIM_BOOST_ENABLE();
            /* LDO5V使能开 */
            MCAL_GPIO_APP_EMG_LDOOPEN();
            /* 电刺激高压泄放关 */
            MCAL_GPIO_APP_CLOSE_RELEASE_STIMVOL();
            /* PWM参数初始化 */
            DriverStimPwm_ParamCfg( s_xAppStimHandle.xParaCfg.usFreq1,  s_xAppStimHandle.xParaCfg.usPw1 );
            /* 开始输出波形 */
            DriverStimPwm_StimStart();

            /* 如果APP处于后台则开启定时停止功能 */
            if( AppOnline_IsBack() ) {
                AppStim_TimelyStopSet( 1,0 );
            }

            s_xAppStimHandle.eWorkState = eStimStateRise;
        } else if ( s_xAppStimHandle.eWorkCmd == eAppStimCmdStopNomal ) {
            /* 电刺激停止 */
            s_xAppStimHandle.eWorkCmd = eAppStimCmdInit;
            s_xAppStimHandle.eWorkState = eStimStateStop;
        }
        /* 接收到电刺激立即停止指令 */
        if ( s_xAppStimHandle.eWorkCmd == eAppStimCmdStopNow ) {
            s_xAppStimHandle.eWorkCmd = eAppStimCmdInit;
            s_xAppStimHandle.eWorkState = eStimStateStop;
        }
        break;
    }
    /* 2.STIM_UP_STATE 电刺激波形上升状态
     * 根据上升时间计算每次电流增加的步长 
     */
    case eStimStateRise: {
        /* 上升时间处理 */
        if ( s_xAppStimHandle.ulUpTimeCnt >= s_xAppStimHandle.xParaCfg.ulUpTime ) {
            s_xAppStimHandle.eWorkState = eStimStateHold;
        }

        /* 接收到电刺激停止指令 */
        if ( s_xAppStimHandle.eWorkCmd == eAppStimCmdStopNomal ) {
            s_xAppStimHandle.eWorkCmd = eAppStimCmdInit;
            s_xAppStimHandle.eWorkState = eStimStateStop;
        }
        /* 接收到电刺激立即停止指令 */
        if ( s_xAppStimHandle.eWorkCmd == eAppStimCmdStopNow ) {
            s_xAppStimHandle.eWorkCmd = eAppStimCmdInit;
            s_xAppStimHandle.eWorkState = eStimStateStop;
        }
        break;
    }
    /* 3.STIM_HOLD_STATE 保持工作状态
     * 电刺激输出上升完成后跳转至该状态中, 该状态中主要实现输出电流的调节功能及电极脱落检测功能
     * 其中,电流调节功能最好使用PI的方式, 这样快速有效
     */
    case eStimStateHold: {
        /* 电流调整更新,同时更新Boost升压PWM */
        s_xAppStimHandle.usCurSetBuf = s_xAppStimHandle.usCurSet;
        /* 升压PWM占空比计算，该值除以4就是占空比 */
        s_xAppStimHandle.usBoostDuty = AppStim_BoostDutyCalc( s_xAppStimHandle.usCurSetBuf );
        /* Stop指令或者Work时间到达需要下降时间的时候 */
        if ( s_xAppStimHandle.eWorkCmd == eAppStimCmdStopNomal ) {
            s_xAppStimHandle.eWorkCmd = eAppStimCmdInit;
            s_xAppStimHandle.eWorkState = eStimStateFall;
        }
        /* 接收到电刺激立即停止指令 */
        if ( s_xAppStimHandle.eWorkCmd == eAppStimCmdStopNow ) {
            s_xAppStimHandle.eWorkCmd = eAppStimCmdInit;
            s_xAppStimHandle.eWorkState = eStimStateStop;
        }
        break;
    }
    /* 4.FSM_DOWN_STATE 电刺激波形下降状态
     * 等待下降计数值减为0，跳转stop状态
     */
    case eStimStateFall: {
         /* 下降时间到达需要判断是手机端发送的Stop还是Rest
          * 需要规避Stim.Dn_Time=0的情况 */
        if ( s_xAppStimHandle.ulDnTimeCnt == 0 ) {
            s_xAppStimHandle.eWorkState = eStimStateStop;
        }
        /* 接收到电刺激立即停止指令 */
        if ( s_xAppStimHandle.eWorkCmd == eAppStimCmdStopNow ) {
            s_xAppStimHandle.eWorkCmd = eAppStimCmdInit;
            s_xAppStimHandle.eWorkState = eStimStateStop;
        }
        break;
    }
    /* 5.FSM_STOP_STATE 停止状态
     * 该状态直接将输出值将至最小, 然后返回等待电刺激状态机中
     */
    case eStimStateStop: {
        /* BOOST升压芯片失能 */
        MCAL_GPIO_APP_STIM_BOOST_DISABLE();
        /* 电刺激高压泄放开 */
        MCAL_GPIO_APP_OPEN_RELEASE_STIMVOL();
        /* 关闭电刺激PWM */
        DriverStimPwm_StimStop();

        s_usReleaseCnt++;
        if ( s_usReleaseCnt > 500 ) {
            s_usReleaseCnt = 0;
            /* 电刺激高压泄放关 */
            MCAL_GPIO_APP_CLOSE_RELEASE_STIMVOL();
            s_xAppStimHandle.eWorkState = eStimStateRelease;
        }

        s_xAppStimHandle.usBoostDuty = 0;

        break;
    }
    case eStimStateRelease: {
        s_xAppStimHandle.eWorkState  = eStimStateInit;
        /* 电刺激高压泄放关 */
        MCAL_GPIO_APP_CLOSE_RELEASE_STIMVOL();
        break;
    }
    /* 6.FSM_FAULT_STATE 故障状态
     * 该状态是电极线脱落需要处理的一个流程, 电极线脱落后
     */
    case eStimStateFault: {
        break;
    }
    default: {
        break;
    }
    }
}

/*******************************************************************************
Name            : AppStim_100MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激循环处理100ms
|******************************************************************************/
void AppStim_100MSFunction( void )
{
    uint32_t ulStimOffCntMax;

    if ( s_xAppStimParaCfg.usFreq1 <= 20 ) {
        ulStimOffCntMax = APP_STIM_OFF_TIME_UNDER_FREQ_20;
    } else {
        ulStimOffCntMax = APP_STIM_OFF_TIME_OVER_FREQ_20;
    }

    /* 电刺激状态 */
    if ( AppStim_IsWorking() ) {
        // 监测电极脱落
        s_xAppStimHandle.ulStimOffCnt++;
        if ( s_xAppStimHandle.ulStimOffCnt < ulStimOffCntMax ) {
            /* 电极未脱落 */
            s_xAppStimHandle.eStimOffState = eStimOffStateNone;
        } else if ( s_xAppStimHandle.ulStimOffCnt >= ulStimOffCntMax ) {
            /* 2mA以下屏蔽脱落检测 */
            if ( s_xAppStimHandle.usCurSetBuf < 20 ) {
                s_xAppStimHandle.eStimOffState = eStimOffStateNone;
                s_xAppStimHandle.ulStimOffCnt = 0;
                return;
            }
            /* 1正常 2屏蔽 */
            if ( s_xAppStimHandle.eStimOffCmd == eStimOffNormal ) {
                /* 小于2mA不报 */
                if ( s_xAppStimHandle.usCurSetBuf < 20 ) {
                    s_xAppStimHandle.eStimOffState = eStimOffStateNone;
                    s_xAppStimHandle.ulStimOffCnt = 0;
                    return;
                } else if ( ( s_xAppStimHandle.usCurSetBuf >= 20 ) && ( s_xAppStimHandle.usCurSetBuf <= 35 ) ) {
                    /* 2-3.5mA如果脉宽大于等于100us上报脱落 */
                    /* 定频电刺激时 */
                    if ( ( s_xAppStimParaCfg.usPw1 < 100 ) && ( s_xAppStimParaCfg.usPw2 < 100 ) && ( ( s_xAppStimParaCfg.usPw3 < 100 ) ) ) {
                        s_xAppStimHandle.eStimOffState = eStimOffStateNone;
                        s_xAppStimHandle.ulStimOffCnt = 0;
                        return;
                    } else {
                        /* 电极脱落 */
                        s_xAppStimHandle.eStimOffState = eStimOffStateDetected;
                        /* 电刺激停止 */
                        s_xAppStimHandle.eWorkCmd = eAppStimCmdStopNomal;
                        /* 上报脱落 */
                        AppCom_ReportStimOffStatus( 0 );
//                        /* 灯效切换 */
//                        AppLed_SetLedStatus( eLedStatusBLELisent );
                        /* 脱落后 停止输出比较电压 */
                        DriverTimer_PwmChannelCfg( ePwmChannelStimOff, 0);
                        return;
                    }
                }

                /* 如果设置电流大于2mA，报脱落 */
                if ( s_xAppStimHandle.usCurSetBuf >= 20 ) {
                    /* 电极脱落 */
                    s_xAppStimHandle.eStimOffState = eStimOffStateDetected;
                    /* 电刺激停止 */
                    s_xAppStimHandle.eWorkCmd = eAppStimCmdStopNomal;
                    /* 上报脱落 */
                    AppCom_ReportStimOffStatus( 0 );
//                    /* 灯效切换 */
//                    AppLed_SetLedStatus( eLedStatusBLELisent );
                    /* 脱落后 停止输出比较电压 */
                    DriverTimer_PwmChannelCfg( ePwmChannelStimOff, 0);
                } else {
                    /* 如果设置电流小于2mA，不报脱落 */
                    s_xAppStimHandle.eStimOffState = eStimOffStateNone;
                    s_xAppStimHandle.ulStimOffCnt = 0;
                }
            } else if ( s_xAppStimHandle.eStimOffCmd == eStimOffIgnored ) {
                /* 电极不脱落 */
                s_xAppStimHandle.eStimOffState = eStimOffStateNone;
            }
        }
    } else {
        s_xAppStimHandle.ulStimOffCnt = 0;
        /* 电极未脱落 */
        s_xAppStimHandle.eStimOffState = eStimOffStateNone;
    }
}

/*******************************************************************************
Name            : AppStim_ParaSetPwWithoutParaCheck
Parameters(in)  : pxParam:脉宽参数指针
Parameters(out) : None
Return value    : 0
Description     : 电刺激设置脉宽参数（无校验）
|******************************************************************************/
int32_t AppStim_ParaSetPwWithoutParaCheck( xStimPulseCfg_t* pxParam )
{
    uint16_t usPwTempArray[3] = { 0 };

    /* 高低位组合,大小端转换 */
    usPwTempArray[0] = ( pxParam->ucPw1High << 8 ) | pxParam->ucPw1Low;
    usPwTempArray[1] = ( pxParam->ucPw2High << 8 ) | pxParam->ucPw2Low;
    usPwTempArray[2] = ( pxParam->ucPw3High << 8 ) | pxParam->ucPw3Low;

    for( uint8_t i = 0; i < 3; i++ ) {
        if ( i == 0 ) {
            if ( usPwTempArray[0] < APP_STIM_PW_MIN ) {
                usPwTempArray[0] = APP_STIM_PW_MIN;
            }
            if ( usPwTempArray[0] > APP_STIM_PW_MAX ) {
                usPwTempArray[0] = APP_STIM_PW_MAX;
            }
        } else {
            /* 脉宽2 3 定频模式为0 */
            if( usPwTempArray[i] != 0 ) {
                if ( usPwTempArray[i] < APP_STIM_PW_MIN ) {
                    usPwTempArray[i] = APP_STIM_PW_MIN;
                }
                if ( usPwTempArray[i] > APP_STIM_PW_MAX ) {
                    usPwTempArray[i] = APP_STIM_PW_MAX;
                }
            }
        }
    }

    /* 参数设定,脉宽补偿4us */
    s_xAppStimParaCfg.usPw1 = usPwTempArray[0] + 4;
    s_xAppStimParaCfg.usPw2 = usPwTempArray[1] + 4;
    s_xAppStimParaCfg.usPw3 = usPwTempArray[2] + 4;
    s_xAppStimHandle.xParaSetFlag.usPw = 1;

    return 0;
}

/*******************************************************************************
Name            : AppStim_ParaSetPw
Parameters(in)  : pxParam:脉宽参数指针
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 电刺激设置脉宽参数（有校验）
|******************************************************************************/
int32_t AppStim_ParaSetPw( xStimPulseCfg_t *pxParam )
{
    uint16_t usPwTempArray[3] = { 0 };

    /* 高低位组合,大小端转换 */
    usPwTempArray[0] = ( pxParam->ucPw1High << 8 ) | pxParam->ucPw1Low;
    usPwTempArray[1] = ( pxParam->ucPw2High << 8 ) | pxParam->ucPw2Low;
    usPwTempArray[2] = ( pxParam->ucPw3High << 8 ) | pxParam->ucPw3Low;

    /* 参数合法性检查 */
    for( uint8_t i = 0; i < 3; i++ ) {
        if( ( usPwTempArray[i] < APP_STIM_PW_MIN ) || ( usPwTempArray[i] > APP_STIM_PW_MAX ) ) {
            /* 脉宽1必须有效 */
            if( i == 0 )  {
                /* 返回脉宽1设定失败 */
                return 0x14;
            } else {
                /* 脉宽2 3 定频模式为0 */
                if( usPwTempArray[i] != 0 ) {
                    if( i == 1 ) {
                        /* 返回设定失败 */
                        return 0x15;
                    } else {
                        /* 返回设定失败 */
                        return 0x16;
                    }
                }
            }
        }
    }

    /* 参数设定, 脉宽补偿4us */
    s_xAppStimParaCfg.usPw1 = usPwTempArray[0] + 4;
    s_xAppStimParaCfg.usPw2 = usPwTempArray[1] + 4;
    s_xAppStimParaCfg.usPw3 = usPwTempArray[2] + 4;
    s_xAppStimHandle.xParaSetFlag.usPw = 1;

    return 0;
}

/*******************************************************************************
Name            : AppStim_ParaSetFreqWithoutParaCheck
Parameters(in)  : pxParam:频率参数指针
Parameters(out) : None
Return value    : 0
Description     : 电刺激设置频率参数（无校验）
|******************************************************************************/
int32_t AppStim_ParaSetFreqWithoutParaCheck( xStimFreqCfg_t *pxParam )
{
    uint16_t usFreqTemp[3] = {0};

    /* 高低位组合 */
    usFreqTemp[0] = ( pxParam->ucFreq1High << 8 ) | pxParam->ucFreq1Low;
    usFreqTemp[1] = ( pxParam->ucFreq2High << 8 ) | pxParam->ucFreq2Low;
    usFreqTemp[2] = ( pxParam->ucFreq3High << 8 ) | pxParam->ucFreq3Low;

    for( uint8_t i = 0; i < 3; i++ ) {
        if ( i == 0 ) {
            if ( usFreqTemp[0] < APP_STIM_FREQ_MIN ) {
                usFreqTemp[0] = APP_STIM_FREQ_MIN;
            }
            if ( usFreqTemp[0] > APP_STIM_FREQ_MAX ) {
                usFreqTemp[0] = APP_STIM_FREQ_MAX;
            }
        } else {
            /* 频率2 3 定频模式为0 */
            if( usFreqTemp[i] != 0 ) {
                if ( usFreqTemp[i] < APP_STIM_FREQ_MIN ) {
                    usFreqTemp[i] = APP_STIM_FREQ_MIN;
                }
                if ( usFreqTemp[i] > APP_STIM_FREQ_MAX ) {
                    usFreqTemp[i] = APP_STIM_FREQ_MAX;
                }
            }
        }
    }

    /* 电刺激波形频率参数设定 */
    s_xAppStimParaCfg.usFreq1 = usFreqTemp[0];
    s_xAppStimParaCfg.usFreq2 = usFreqTemp[1];
    s_xAppStimParaCfg.usFreq3 = usFreqTemp[2];
    s_xAppStimHandle.xParaSetFlag.usFreq = 1;

    return 0;
}

/*******************************************************************************
Name            : AppStim_ParaSetFreq
Parameters(in)  : pxParam:频率参数指针
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 电刺激设置频率参数（有校验）
|******************************************************************************/
int32_t AppStim_ParaSetFreq( xStimFreqCfg_t *pxParam )
{
    uint16_t usFreqTemp[3] = {0};

    /* 高低位组合 */
    usFreqTemp[0] = ( pxParam->ucFreq1High << 8 ) | pxParam->ucFreq1Low;
    usFreqTemp[1] = ( pxParam->ucFreq2High << 8 ) | pxParam->ucFreq2Low;
    usFreqTemp[2] = ( pxParam->ucFreq3High << 8 ) | pxParam->ucFreq3Low;

    /* 参数合法性检查 */
    for( uint8_t i = 0; i < 3; i++ ) {
        // 超出上下限
        if( ( usFreqTemp[i] < APP_STIM_FREQ_MIN ) || ( usFreqTemp[i] > APP_STIM_FREQ_MAX ) ) {
            /* 频率1 必须有效 */
            if( i == 0 ) {
                /* 返回设定失败 */
                return 0x11;
            } else {
                /* 频率2 3 定频模式为0 */
                if( usFreqTemp[i] != 0 ) {
                    if( i==1 ) {
                        /* 返回设定失败 */
                        return 0x12;
                    } else {
                        /* 返回设定失败 */
                        return 0x13;
                    }
                }
            }
        }
    }

    /* 电刺激波形频率参数设定，单位0.1Hz */
    s_xAppStimParaCfg.usFreq1 = usFreqTemp[0];
    s_xAppStimParaCfg.usFreq2 = usFreqTemp[1];
    s_xAppStimParaCfg.usFreq3 = usFreqTemp[2];
    s_xAppStimHandle.xParaSetFlag.usFreq = 1;

    return 0;
}

/*******************************************************************************
Name            : AppStim_ParaSetCurrWithoutParaCheck
Parameters(in)  : pxParam:电流参数指针
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 电刺激设置电流参数（无校验）
|******************************************************************************/
int32_t AppStim_ParaSetCurrWithoutParaCheck( xStimCurrentCfg_t *pxParam )
{
    uint8_t ucMode;
    uint16_t usCurrTemp = 0;

    ucMode = pxParam->ucSettingMode;
    usCurrTemp = ( pxParam->ucCurrentHigh << 8 ) | pxParam->ucCurrentLow;

    /* 参数合法性检查 */
    if ( ( ucMode != eStimCurrentSet ) && ( ucMode != eStimCurrentAdjust ) ) {
        return 0x1A;
    }

    if ( ( usCurrTemp < APP_STIM_CURR_MIN ) || ( usCurrTemp > APP_STIM_CURR_MAX ) ) {
        if ( usCurrTemp < APP_STIM_CURR_MIN ) {
            return 0x1A;
        } else if ( usCurrTemp >= APP_STIM_CURR_MAX ) {
            usCurrTemp = APP_STIM_CURR_MAX;
        }
    }

    /* 电刺激电流参数设定 */
    if( ucMode == eStimCurrentSet ) {
        /* 电流设定模式,直接设置 */
        s_xAppStimHandle.usCurSet = usCurrTemp;
        s_xAppStimHandle.xParaSetFlag.usCur = 1;
    } else {
        /* 调节模式,电流调节模式,保持时设置 */
        if( s_xAppStimHandle.eWorkState == eStimStateHold ) {
            s_xAppStimHandle.usCurSet = usCurrTemp;
        }
    }
    /* 每次调电流前先清零脱落计数,重设脱落比较电压 */
    s_xAppStimHandle.ulStimOffCnt = 0;
    AppStim_OffCompareVoltageSet( s_xAppStimHandle.usCurSet );

    return 0;
}

/*******************************************************************************
Name            : AppStim_ParaSetCurr
Parameters(in)  : pxParam:电流参数指针
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 电刺激设置电流参数（有校验）
|******************************************************************************/
int32_t AppStim_ParaSetCurr( xStimCurrentCfg_t *pxParam )
{
    uint8_t ucMode;
    uint16_t usCurrTemp = 0;

    ucMode = pxParam->ucSettingMode;
    usCurrTemp = ( pxParam->ucCurrentHigh << 8 ) | pxParam->ucCurrentLow;

    /* 参数合法性检查 */
    if ( ( ucMode != eStimCurrentSet ) && ( ucMode != eStimCurrentAdjust ) ) {
        return 0x1A;
    }

    if( ( usCurrTemp < APP_STIM_CURR_MIN ) || ( usCurrTemp > APP_STIM_CURR_MAX ) ) {
        return 0x1A;
    }

    /* 电刺激电流参数设定 */
    if( ucMode == eStimCurrentSet ) {
        /* 电流设定模式,直接设置 */
        s_xAppStimHandle.usCurSet = usCurrTemp;
        s_xAppStimHandle.xParaSetFlag.usCur = 1;
    } else {
        /* 调节模式,电流调节模式,保持时设置 */
        if( s_xAppStimHandle.eWorkState == eStimStateHold ) {
            s_xAppStimHandle.usCurSet = usCurrTemp;
        }
    }
    /* 每次调电流前先清零脱落计数,重设脱落比较电压 */
    s_xAppStimHandle.ulStimOffCnt = 0;
    AppStim_OffCompareVoltageSet( s_xAppStimHandle.usCurSet );

    return 0;
}

/*******************************************************************************
Name            : AppStim_ParaSetTime
Parameters(in)  : pxParam:时间参数指针
Parameters(out) : None
Return value    : None
Description     : 电刺激设置时间参数（有校验）
|******************************************************************************/
int32_t AppStim_ParaSetTime( xStimTimeCfg_t *pxParam )
{
    uint16_t usRiseTimeTemp = 0;
    uint16_t usFallTimeTemp = 0;
    uint16_t usVaryTimeTemp = 0;

    /* 高低位组合 */
    usRiseTimeTemp = ( pxParam->ucRiseTimeHigh << 8 ) | pxParam->ucRiseTimeLow;
    usFallTimeTemp = ( pxParam->ucFallTimeHigh << 8 ) | pxParam->ucFallTimeLow;
    usVaryTimeTemp = ( pxParam->ucVaryTimeHigh << 8 ) | pxParam->ucVaryTimeLow;

    /* 参数合法性检查 */
    if( ( usRiseTimeTemp < APP_STIM_UP_TIME_MIN ) || ( usRiseTimeTemp > APP_STIM_UP_TIME_MAX ) ) {
        /* 返回设定失败 */
        return 0x17;
    }
    if( ( usFallTimeTemp < APP_STIM_DN_TIME_MIN ) || ( usFallTimeTemp > APP_STIM_DN_TIME_MAX ) ) {
        /* 返回设定失败 */
        return 0x18;
    }
    if( ( usVaryTimeTemp < APP_STIM_VA_TIME_MIN ) || ( usVaryTimeTemp > APP_STIM_VA_TIME_MAX ) ) {
        /* 定频模式，变频时间为0 */
        if( usVaryTimeTemp != 0 ) {
            /* 返回设定失败 */
            return 0x19;
        }
    }

    /* 电刺激升降时间参数设定，单位由0.1s转为1ms */
    s_xAppStimParaCfg.ulUpTime = usRiseTimeTemp * 100;
    s_xAppStimParaCfg.ulDnTime = usFallTimeTemp * 100;
    s_xAppStimParaCfg.ulVaryTime = usVaryTimeTemp * 100;

    /* App传来的变频时间除以2才是设备的变频时间 */
    s_xAppStimParaCfg.ulVaryTime = s_xAppStimParaCfg.ulVaryTime / 2;
    s_xAppStimHandle.xParaSetFlag.usTime = 1;

    return 0;
}

/*******************************************************************************
Name            : AppStim_ParaSetCtrl
Parameters(in)  : pxParam:控制参数指针
Parameters(out) : None
Return value    : None
Description     : 电刺激控制参数设置
|******************************************************************************/
int32_t AppStim_ParaSetCtrl( xStimWorkCtrl_t *pxParam )
{
    uint8_t ucStimOffTemp = 0;
    uint8_t ucWorkTemp = 0;

    ucStimOffTemp = pxParam->ucStimOffCmd;
    ucWorkTemp = pxParam->ucStimWorkCmd;

    /* 参数合法性检查 */
    if( ( ucStimOffTemp != eStimOffNormal ) && ( ucStimOffTemp != eStimOffIgnored ) ) {
        /* 返回设定失败 */
        return 0x1C;
    }

    if( ( ucWorkTemp != eAppStimCmdStartNomal ) && ( ucWorkTemp != eAppStimCmdStartVary ) && ( ucWorkTemp != eAppStimCmdStopNomal ) && ( ucWorkTemp != eAppStimCmdStopNow ) && ( ucWorkTemp != eAppStimCmdPowerOff ) ) {
        /* 返回设定失败 */
        return 0x1B;
    }

    /* 其他参数未设置时，不能启动 */
    if( ( ucWorkTemp == eAppStimCmdStartNomal ) || ( ucWorkTemp == eAppStimCmdStartVary ) ) {
        if( ( s_xAppStimHandle.xParaSetFlag.usPw == 0 ) || ( s_xAppStimHandle.xParaSetFlag.usFreq == 0 ) || ( s_xAppStimHandle.xParaSetFlag.usTime == 0 ) || ( s_xAppStimHandle.xParaSetFlag.usCur == 0 ) ) {
            /* 返回设定失败 */
            return 0x1B;
        }
    }

    /* 停止电刺激 */
    if( ucWorkTemp == eAppStimCmdStopNomal ) {
        DriverTimer_PwmChannelCfg( ePwmChannelStimOff, 0 );
    }

    /* 设定脱落比较电压 */
    if ( ( ucWorkTemp == eAppStimCmdStartNomal ) || ( ucWorkTemp == eAppStimCmdStartVary ) ) {
        AppStim_OffCompareVoltageSet( s_xAppStimHandle.usCurSet );
    }

    /* 参数设定 */
    s_xAppStimHandle.eStimOffCmd = (eAppStimOffCmd_e)ucStimOffTemp;
    s_xAppStimHandle.eWorkCmd = (eStimWorkCmd_e)ucWorkTemp;

    /* 关机指令,直接关机 */
    if( s_xAppStimHandle.eWorkCmd == eAppStimCmdPowerOff ) {
        // todo
    }

    return 0;
}

/*******************************************************************************
Name            : AppStim_TimelyStopSet
Parameters(in)  : ucEnable:定时停止使能参数
                  ucTimeSecond:定时停止时间S
Parameters(out) : None
Return value    : None
Description     : 电刺激定时停止设置
|******************************************************************************/
void AppStim_TimelyStopSet( uint8_t ucEnable, uint16_t ucTimeSecond )
{
    if( ucEnable == true ) {
        s_xAppStimTimerCfg.ucEnable = 1;
        /* 时间非0才会修改 */
        if( ucTimeSecond > 0 ) {
            /* s to ms */
            s_xAppStimTimerCfg.ulSetTime = ucTimeSecond * 1000;
        }
        s_xAppStimTimerCfg.ulCnt = 0;
    } else {
        s_xAppStimTimerCfg.ucEnable = 0;
    }
}

/*******************************************************************************
Name            : AppStim_PowerOff
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激电源关闭
|******************************************************************************/
void AppStim_PowerOff( void )
{
    s_xAppStimHandle.eWorkState = eStimStateInit;
    s_xAppStimHandle.usBoostDuty = 0;
    MCAL_GPIO_APP_CLOSE_RELEASE_STIMVOL();
    MCAL_GPIO_APP_STIM_BOOST_DISABLE();
    DriverStimPwm_StimStop();
}

/*******************************************************************************
Name            : AppStim_IsWorking
Parameters(in)  : None
Parameters(out) : None
Return value    : true-工作中
                  false-非工作中
Description     : 获取电刺激工作状态
|******************************************************************************/
bool AppStim_IsWorking( void )
{
    if( ( s_xAppStimHandle.eWorkState >= eStimStateRise ) &&  ( s_xAppStimHandle.eWorkState < eStimStateStop ) ) {
        return true;
    } else {
        return false;
    }
}

/*******************************************************************************
Name            : AppStim_GetWorkCmd
Parameters(in)  : None
Parameters(out) : None
Return value    : 刺激命令
Description     : 电刺激获取刺激命令
|******************************************************************************/
eStimWorkCmd_e AppStim_GetWorkCmd( void )
{
    return s_xAppStimHandle.eWorkCmd;
}

/*******************************************************************************
Name            : AppStim_SetWorkCmd
Parameters(in)  : eCmd:新刺激命令
Parameters(out) : None
Return value    : None
Description     : 电刺激设置刺激命令
|******************************************************************************/
void AppStim_SetWorkCmd( eStimWorkCmd_e eCmd )
{
    s_xAppStimHandle.eWorkCmd = eCmd;
}

/*******************************************************************************
Name            : AppStim_GetCurrent
Parameters(in)  : None
Parameters(out) : None
Return value    : 电流设定值
Description     : 获取电刺激电流设定值
|******************************************************************************/
uint16_t AppStim_GetCurrent( void )
{
    return s_xAppStimHandle.usCurSet;
}
