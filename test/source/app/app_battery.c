/*******************************************************************************
|  File Name:  app_battery.c
|  Description:  Implementation of the battery management application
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
#include <stdlib.h>

#include "config_platform.h"
#include "utils_log.h"
#include "utils_crc16modbus.h"
#include "utils_shell.h"
#include "driver_gpio.h"
#include "driver_sys.h"
#include "driver_wdog.h"
#include "driver_adc.h"
#include "driver_ntc.h"
#include "driver_timer.h"
#include "driver_ble.h"
#include "driver_flash.h"

#include "app_battery.h"
#include "app_power.h"
#include "app_emg.h"
#include "app_stim.h"
#include "app_led.h"
#include "app_motor.h"
#include "app_com.h"
#include "app_task.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define  APP_BATTERY_RUN_TIME          10
/* 电池电压滤波数组 */
#define  APP_BATTERY_FILTER_NUM        512
/* 电池电压采集有效 */
#define  APP_BATTERY_CALVALUE_VAILED   3
/* 电池欠压电压 3.75v */
#define  APP_BATTERY_UNDER_VOL         3300
/* 电池禁止工作电压 */
#define  APP_BATTERY_ABNORMAL_VOL      3000
/* 电池开机阈值电压 */
#define  APP_BATTERY_TURN_ON_VOL       3100
/* 电池满电阈值电压 */
#define  APP_BATTERY_FULL_VOL          4150
/* 充电引脚判断满电时间 */
#define  APP_BATTERY_JUDGE_PIN_FULL_TIME   ( 3000 / APP_BATTERY_RUN_TIME )
/* 电池电压判断满电时间 2小时 */
#define  APP_BATTERY_JUDGE_FULL_TIME       ( 2 * 1000 * 60 * 60 / APP_BATTERY_RUN_TIME )
/* 电池电压判断欠电时间 5S */
#define  APP_BATTERY_JUDGE_UNDERVOL_TIME   ( 5 * 1000 / APP_BATTERY_RUN_TIME )
/* 限流充电温度15度,单位0.1℃ */
#define  APP_BATTERY_LIMIT_CURR_TEMP       ( 150 )
/* 电池电压采集增益，用的时候注意宏展开，实际值 1.01 */
#define  APP_BATTERY_GAIN               1010UL / 1000UL
/* 电池电压采集分压，用的时候注意宏展开，实际值 2 */
#define  APP_BATTERY_DIVISION           2000UL / 1000UL

//#define APP_BATTERY_DEBUG
#ifdef APP_BATTERY_DEBUG
#define AppBattery_Print    UTILS_LOG_DEBUG
#else
#define AppBattery_Print(...)
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct xBatteryContext {
    eBatteryStatus_e eBatteryStatus;
    eBatteryStatus_e eLastBatteryStatus;
    uint32_t ulBatteryVol;
    uint16_t usVolAdc;
    uint8_t ucBatteryPrecent;
    uint8_t ucUpdateBatteryPrecent;
} xBatteryContext_t;

typedef struct {
    int32_t siBattteryCabParam;
    uint16_t usCRC;
    uint16_t usReserve;
} xBatteryCalibrate_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static int16_t s_ssBatteryFilterArray[APP_BATTERY_FILTER_NUM];
static bool s_bBatteryValueVailed = false;
static uint16_t s_usBatAdc;
static uint16_t s_usVbatLPF;
static uint16_t s_usVbatFF;
static xBatteryContext_t s_xBatteryContext;
static int32_t s_siCabParam;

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
Name            : AppBattery_Init
Parameters(in)  : pArg1:参数1指针
                  pArg2:参数2指针
Parameters(out) : None
Return value    : 参数1与参数2的差值
Description     : 电池管理电池电压排序判断函数
|******************************************************************************/
static int AppBattery_CmpBatteryAdcVal( const void* pArg1, const void* pArg2 )
{
    return *(uint16_t*)pArg1 - *(uint16_t*)pArg2;
}

/*******************************************************************************
Name            : AppBattery_FindBateryVolMostFrequent
Parameters(in)  : pssData:指向电池电压值指针
                  siDataLen:电池电压值长度
Parameters(out) : None
Return value    : 出现次数最多的电压值
Description     : 电池管理查找电池电压数据组中出现次数最多的值
|******************************************************************************/
static int16_t AppBattery_FindBateryVolMostFrequent( int16_t* pssData, int32_t siDataLen )
{
    int16_t ssMaxCount = 1;
    int16_t ssCurrentCount = 1;
    int16_t ssMostFrequentData = pssData[0];

    /* 遍历数据 */
    for ( int i = 1; i < siDataLen; i++ ) {
        /* 前面和后面出现的相同次数加加 */
        if ( pssData[i] == pssData[i - 1] ) {
            ssCurrentCount++;
        } else {
            /* 如果不同 */
            if ( ssCurrentCount > ssMaxCount ) {
                ssMaxCount = ssCurrentCount;
                ssMostFrequentData = pssData[i - 1];
            }
            ssCurrentCount = 1;
        }
    }
    /* 检查最后一个元素 */
    if ( ssCurrentCount > ssMaxCount ) {
        ssMaxCount = ssCurrentCount;
        ssMostFrequentData = pssData[siDataLen - 1];
    }

    return ssMostFrequentData;
}

/*******************************************************************************
Name            : AppBattery_CheckFull
Parameters(in)  : None
Parameters(out) : None
Return value    : 充满判断结果
Description     : 电池管理充满判断
|******************************************************************************/
static bool AppBattery_CheckFull( void )
{
    static uint32_t s_ulCheckFullCount = 0;
    static bool s_bFlagChange = 0;
    bool bFullFlag = 0;

    /* 充电芯片引脚指示满电 */
    if ( IS_CHARGE_FULL() ) {
        if ( s_bFlagChange == 0 ) {
            s_ulCheckFullCount = 0;
            s_bFlagChange = 1;
        }
        if ( s_ulCheckFullCount < APP_BATTERY_JUDGE_PIN_FULL_TIME ) {
            s_ulCheckFullCount++;
        } else {
            s_ulCheckFullCount = 0;
            bFullFlag = 1;
        }
    } else {
        /* 电池电压判断满电 */
        if ( s_bFlagChange == 1 ) {
            s_ulCheckFullCount = 0;
            s_bFlagChange = 0;
        }
        if( s_xBatteryContext.ulBatteryVol >= APP_BATTERY_FULL_VOL ) {
            if ( s_ulCheckFullCount < APP_BATTERY_JUDGE_FULL_TIME ) {
                s_ulCheckFullCount++;
            } else {
                s_ulCheckFullCount = 0;
                bFullFlag = 1;
            }
        } else {
            s_ulCheckFullCount = 0;
        }
    }

    return bFullFlag;
}

/*******************************************************************************
Name            : AppBattery_ChargeingLimit
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理充电限流处理
|******************************************************************************/
static void AppBattery_ChargeingLimit( void )
{
    static uint16_t s_usLimitCnt = 0;
    static uint16_t s_usUnlimitCnt = 0;
    static bool s_bLimitFlag = true;
    int16_t ssTemp;

    ssTemp = DriverNTC_GetTempeRature( eNTCChannel1 );
    /* 当前为限流状态 */
    if( s_bLimitFlag == true ) {
        /* 设定限流40mA */
        MCAL_GPIO_APP_SET_CHGLIMIT();
        /* 大于门限温度 15℃ */
        if( ssTemp > APP_BATTERY_LIMIT_CURR_TEMP ) {
            s_usUnlimitCnt++;
            /* 1000*10ms = 10s */
            if( s_usUnlimitCnt > 1000 ) {
                s_usUnlimitCnt = 0;
                /* 切换不限流状态 */
                s_bLimitFlag = false;
                MCAL_GPIO_APP_SET_CHGUNLIMIT();
            }
        } else {
            s_usUnlimitCnt = 0;
        }
    } else {
        /* 当前为不限流状态 */
        /* 不限流 T20硬件限流96mA */
        MCAL_GPIO_APP_SET_CHGUNLIMIT();
        /* 小于门限温度 15℃ */
        if( ssTemp < APP_BATTERY_LIMIT_CURR_TEMP ) {
            s_usLimitCnt++;
            /* 1000*10ms = 10s */
            if( s_usLimitCnt > 1000 ) {
                s_usLimitCnt = 0;
                /* 切换限流状态 */
                s_bLimitFlag = true;
                MCAL_GPIO_APP_SET_CHGLIMIT();
            }
        } else {
            s_usLimitCnt = 0;
        }
    }
}

/*******************************************************************************
Name            : AppBattery_BateryPrecentHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理电量百分比处理
|******************************************************************************/
static void AppBattery_BateryPrecentHandle( void )
{
    static uint8_t s_ucHandleMode = 0;
    static uint8_t s_ucDelayCnt = 0;
    ePowerResetReason_e eResetReason = AppPower_GetResetReason();

    /* 刚开机 */
    if( s_ucHandleMode == 0 ) {
        /* 等待开机成功才开始进行电池数据采集 */
        if( ( s_xBatteryContext.eBatteryStatus != eBatteryCharging ) && ( AppPower_GetPowerStatus() != ePowerWorking ) ) {
            return;
        }

        DriverAdc_GetCode( eDriverAdcBattery, &s_usBatAdc );
        s_usBatAdc = DriverADC_CodeToVoltage( s_usBatAdc ) * APP_BATTERY_DIVISION;
        s_usBatAdc = s_usBatAdc * APP_BATTERY_GAIN;
        if( eResetReason != eOTAEndReset ) {
            /* 一阶低通滤波 */
            s_usVbatFF = ( s_usBatAdc * 1 + s_usVbatLPF * 7 ) >> 3;
            s_usVbatLPF = s_xBatteryContext.usVolAdc;
            s_xBatteryContext.usVolAdc = s_usVbatFF;
            s_xBatteryContext.ulBatteryVol = s_xBatteryContext.usVolAdc;
            s_bBatteryValueVailed = 1;
            s_ucHandleMode = 1;
        } else if( eResetReason == eOTAEndReset ) {
            s_usVbatFF = ( s_usBatAdc * 1 + s_usVbatLPF * 7 ) >> 3;
            s_usVbatLPF = s_xBatteryContext.usVolAdc;
            s_xBatteryContext.usVolAdc = s_usVbatFF;
            s_xBatteryContext.ulBatteryVol = s_xBatteryContext.usVolAdc;
            s_bBatteryValueVailed = 1;
            s_ucHandleMode = 1;
        }
    } else {
        /* 开机后 */
        if( AppEmg_GetWorkCmd() == eEmgCmdStart ) {
            s_ucDelayCnt = 1;
            return ;
        }

        if( AppStim_IsWorking() ) {
            s_ucDelayCnt = 1;
            return ;
        }

        if( AppMotor_IfVibrate() ) {
            s_ucDelayCnt = 1;
            return ;
        }

        if ( s_ucDelayCnt ) {
            s_ucDelayCnt--;
            return ;
        }

        DriverAdc_GetCode( eDriverAdcBattery, &s_usBatAdc );
        s_usBatAdc = DriverADC_CodeToVoltage( s_usBatAdc ) ;
        s_usBatAdc = s_usBatAdc * APP_BATTERY_DIVISION;
        s_usBatAdc = s_usBatAdc * APP_BATTERY_GAIN;
        s_usVbatFF = ( s_usBatAdc * 1 + s_usVbatLPF * 7 ) >> 3;
        s_usVbatLPF = s_xBatteryContext.usVolAdc;
        s_xBatteryContext.usVolAdc = s_usVbatFF;
        s_xBatteryContext.ulBatteryVol = s_xBatteryContext.usVolAdc;
    }
}

/*******************************************************************************
Name            : AppBattery_ChargeingHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理充电处理
|******************************************************************************/
static void AppBattery_ChargeingHandle( void )
{
    /* 获取采集命令 */
    eAppEmgCmd_e eEmgWorkCmd = AppEmg_GetWorkCmd();

    if( s_xBatteryContext.eLastBatteryStatus != s_xBatteryContext.eBatteryStatus ) {
        s_xBatteryContext.eLastBatteryStatus = s_xBatteryContext.eBatteryStatus;
        /* 由于充电中无法关机，故该操作只关闭LDO输出，VBUS掉电后自动关机 */
        AppPower_SetPowerStatus( ePowerWaitDown );
        /* 充电使能开 */
        MCAL_GPIO_APP_ENABLE_CHG();
        /* 黄色灯光关闭 */
        MCAL_GPIO_APP_YELLOW_LEDCLOSE();
        /* 如果充电中在采集或者采集停止采集或者采集 */
        if( ( eEmgWorkCmd == eEmgCmdStart ) || AppStim_IsWorking() ) {
            AppEmg_SetWorkCmd( eEmgCmdStop );
            AppStim_SetWorkCmd( eAppStimCmdStopNomal );
        }
    } else {
        /* 黄色灯光关闭 */
        MCAL_GPIO_APP_YELLOW_LEDCLOSE();
        /* 到充电灯语 */
        AppLed_SetLedStatus( eLedStatusCharging );
        /* 关闭电源LDO */
        AppPower_SetPowerStatus( ePowerWaitDown );
        /* 充电过程中关闭广播 */
        DriverBLE_SetAdvertising( false , 50 );
        /* 判断是否充满 */
        if( AppBattery_CheckFull() ) {
            /* 充电使能关 */
            MCAL_GPIO_APP_DISABLE_CHG();
            s_xBatteryContext.eBatteryStatus = eBatteryFull;
        }
    }

    /* 充电限流管理 */
    AppBattery_ChargeingLimit();
}

/*******************************************************************************
Name            : AppBatery_IdleHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理空闲（初始化后）处理
|******************************************************************************/
static void AppBatery_IdleHandle( void )
{
    if ( IS_CHARGING() ) {
        s_xBatteryContext.eBatteryStatus = eBatteryCharging;
    } else {
        s_xBatteryContext.eBatteryStatus = eBatteryDisharging;
    }
}

/*******************************************************************************
Name            : AppBatery_DisChargeHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理放电处理
|******************************************************************************/
static void AppBatery_DisChargeHandle( void )
{
    /* 采集到有效数据 */
    if ( s_bBatteryValueVailed ) {
        if( IS_CHARGING() ) {
            s_xBatteryContext.eBatteryStatus = eBatteryCharging;
        } else {
            if( s_xBatteryContext.ulBatteryVol <= APP_BATTERY_UNDER_VOL ) {
                s_xBatteryContext.eBatteryStatus = eBatteryUnderVol;
            }
        }
    }
}

/*******************************************************************************
Name            : AppBatery_UnderVolHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理欠电处理
|******************************************************************************/
static void AppBatery_UnderVolHandle( void )
{
    if( IS_CHARGING() ) {
        s_xBatteryContext.eBatteryStatus = eBatteryCharging;
    } else {
        if( s_xBatteryContext.ulBatteryVol <= APP_BATTERY_ABNORMAL_VOL ) {
            s_xBatteryContext.eBatteryStatus = eBatteryAbnomal;
        } else if(s_xBatteryContext.ulBatteryVol > APP_BATTERY_UNDER_VOL ) {
            s_xBatteryContext.eBatteryStatus = eBatteryDisharging;
        }
    }
}

/*******************************************************************************
Name            : AppBatery_FullHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理满电处理
|******************************************************************************/
static void AppBatery_FullHandle( void )
{
    static bool s_bMotorFlag = false;
    static uint16_t s_usCount2S = 0;

    DriverTimer_PwmChannelCfg( ePwmChannelLed, 0 );

    if( !s_bMotorFlag ) {
        if ( AppMotor_StartVibrate( 20, 1, 1 ) == eAppMotorOK ) {
            s_bMotorFlag = true;
        } else if ( AppCom_GetDeviceType() != eDevicMain ) {
            s_bMotorFlag = true;
        }
    } else {
        if ( AppCom_GetDeviceType() != eDevicMain ) {
            if ( ++s_usCount2S < 200 ) {
                return;
            }
        }

        if ( AppMotor_IfVibrate() == false ) {
            AppPower_SetPowerStatus( ePowerWaitDown );
        }
    }
}

/*******************************************************************************
Name            : AppBatery_AbnormalHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理异常处理
|******************************************************************************/
static void AppBatery_AbnormalHandle( void )
{
    if( IS_CHARGING() ) {
        s_xBatteryContext.eBatteryStatus = eBatteryCharging;
    } else {
        if( s_xBatteryContext.ulBatteryVol > APP_BATTERY_ABNORMAL_VOL ) {
            s_xBatteryContext.eBatteryStatus = eBatteryDisharging;
        }
    }
}

/*******************************************************************************
Name            : AppBatery_BeforeDownHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理关机前处理
|******************************************************************************/
static void AppBatery_BeforeDownHandle( void )
{
    if( IS_CHARGING() ) {
        s_xBatteryContext.eBatteryStatus = eBatteryCharging;
    } else {
        if( s_xBatteryContext.ulBatteryVol <= APP_BATTERY_ABNORMAL_VOL ) {
            s_xBatteryContext.eBatteryStatus = eBatteryAbnomal;
        }
    }
}

/*******************************************************************************
Name            : AppTask_BatCabFun
Parameters(in)  : pxShell:命令行句柄指针
                  ArgNum:命令参数数量
                  pArg:命令参数二级指针
Parameters(out) : None
Return value    : None
Description     : 电池管理电压校准命令处理函数
|******************************************************************************/
static void AppTask_BatCabFun( xShell_t* pxShell, int ArgNum, char** pArg )
{
    char* pEndptr;
    int32_t siBatteryVolCab;
    int32_t siRet = 0;

    if ( ArgNum == 1 ) {
        siRet = AppBattery_GetCalibrateParam();
        pxShell->xShellPrintf( pxShell, true, "calibrate  parameter %d", s_siCabParam );
        return;
    }

    siBatteryVolCab = (int32_t)strtol( pArg[1], &pEndptr, 10 );
    if ( pEndptr == pArg[1] ) {
        pxShell->xShellPrintf( pxShell, true, "Error parameter format" );
    } else {
        siRet = AppBattery_SetCalibrateParam( siBatteryVolCab );
        pxShell->xShellPrintf( pxShell, true, "Update parameter to %d %d", s_siCabParam, siRet );
    }
}

/*******************************************************************************
Name            : AppBattery_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理初始化
|******************************************************************************/
void AppBattery_Init( void )
{
    memset( s_ssBatteryFilterArray, 0, sizeof( s_ssBatteryFilterArray ) );
    memset( &s_xBatteryContext, 0, sizeof( s_xBatteryContext ) );
    s_xBatteryContext.eBatteryStatus = eBatteryIdle;

    xCmdCfg_t xTaskCmd = { 0 };
    xTaskCmd.Fun = AppTask_BatCabFun;
    xTaskCmd.pucName = "batcab";
    AppTask_ShellCmdRegister( &xTaskCmd );

    AppBattery_GetCalibrateParam();

    AppBattery_JudgeOpen();
}

/*******************************************************************************
Name            : AppBattery_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理初始化
|******************************************************************************/
void AppBattery_10MSFunction( void )
{
    /* 上电要延时一会等待电压波动稳定 */
    AppBattery_BateryPrecentHandle();

    /* 电池状态管理 */
    switch( s_xBatteryContext.eBatteryStatus ) {
    case eBatteryIdle: {
        AppBatery_IdleHandle();
        break;
    }
    case eBatteryDisharging: {
        AppBatery_DisChargeHandle();
        break;
    }
    case eBatteryUnderVol: {
        AppBatery_UnderVolHandle();
        break;
    }
    case eBatteryAbnomal: {
        AppBatery_AbnormalHandle();
        break;
    }
    case eBatteryCharging: {
        AppBattery_ChargeingHandle();
        break;
    }
    case eBatteryFull: {
        AppBatery_FullHandle();
        break;
    }
    case eBatteryBeforDown: {
        AppBatery_BeforeDownHandle();
        break;
    }
    default: {
        s_xBatteryContext.eBatteryStatus = eBatteryIdle;
        break;
    }
    }
}

/*******************************************************************************
Name            : AppBattery_JudgeOpen
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电池管理开机判断
|******************************************************************************/
void AppBattery_JudgeOpen( void )
{
    ePowerResetReason_e eResetReason = AppPower_GetResetReason();
    int16_t ssBatVoltageArray[128];
    uint32_t ulBatVoltage;
    uint8_t ucRepeatTime = 50;

    /* 充电开机，忽略当前电量 */
    if ( IS_CHARGING() ) {
        return;
    }

    DriverWdog_FeedDog();
    DriverSys_DelayMs( 100 );
    DriverWdog_FeedDog();

    for( int iterator = 0; iterator < 128; iterator++ ) {
        DriverAdc_GetCode( eDriverAdcBattery, (uint16_t*)&ssBatVoltageArray[iterator] );
        DriverSys_DelayMs(1);
        DriverWdog_FeedDog();
        ssBatVoltageArray[iterator] = DriverADC_CodeToVoltage( ssBatVoltageArray[iterator] ) * APP_BATTERY_DIVISION;
    }

    qsort( ssBatVoltageArray, 128, sizeof(int16_t), AppBattery_CmpBatteryAdcVal );
    ulBatVoltage = ssBatVoltageArray[127];
    /* OTA 更新开机默认电量充足 */
    if ( ( ulBatVoltage < APP_BATTERY_TURN_ON_VOL ) && ( eResetReason == ePowerOnReset ) ) {
        /* 没电就在这里等复位吧 */
        while(1);
    } else {
        s_xBatteryContext.usVolAdc = ulBatVoltage;
        s_usVbatLPF = ulBatVoltage;
        do {
            /* 一阶低通滤波 */
            s_usVbatFF = ( ssBatVoltageArray[60 + ucRepeatTime] * 1 + s_usVbatLPF * 7 ) >> 3;
            s_usVbatLPF = s_xBatteryContext.usVolAdc;
            s_xBatteryContext.usVolAdc = s_usVbatFF;
            ucRepeatTime--;
        } while( ucRepeatTime > 0 );
        s_xBatteryContext.ulBatteryVol = s_xBatteryContext.usVolAdc;
    }

    UTILS_LOG_INFO( "JudgeOpeBatteryVal:[%d] %d %d", ulBatVoltage, s_xBatteryContext.ulBatteryVol, s_xBatteryContext.usVolAdc );
}

/*******************************************************************************
Name            : AppBattery_GetBatteryPrecent
Parameters(in)  : None
Parameters(out) : pucBatPrecent:电量百分比缓存指针
Return value    : true-获取成功
                  true-获取失败
Description     : 电池管理电量百分比获取
|******************************************************************************/
bool AppBattery_GetBatteryPrecent( uint8_t* pucBatPrecent )
{
    if( s_bBatteryValueVailed ) {
        *pucBatPrecent = s_xBatteryContext.ucUpdateBatteryPrecent;
        return true;
    } else {
        *pucBatPrecent = 0;
        return false;
    }
}

/*******************************************************************************
Name            : AppBattery_GetBatteryVol
Parameters(in)  : None
Parameters(out) : None
Return value    : 电池电压
Description     : 电池管理电池电压获取
|******************************************************************************/
uint32_t AppBattery_GetBatteryVol( void )
{
    return s_xBatteryContext.ulBatteryVol;
}

/*******************************************************************************
Name            : AppBattery_GetBatteryVolOfLowFilter
Parameters(in)  : None
Parameters(out) : None
Return value    : 一阶低通滤波后电池电压
Description     : 电池管理一阶低通滤波后电池电压获取
|******************************************************************************/
uint32_t AppBattery_GetBatteryVolOfLowFilter( void )
{
    return ( ( s_xBatteryContext.usVolAdc - s_siCabParam ) * 4095 / 6000 );
}

/*******************************************************************************
Name            : AppBattery_GetBatteryStatus
Parameters(in)  : None
Parameters(out) : None
Return value    : 工作状态
Description     : 电池管理电池工作状态获取
|******************************************************************************/
eBatteryStatus_e AppBattery_GetBatteryStatus( void )
{
    return s_xBatteryContext.eBatteryStatus;
}

/*******************************************************************************
Name            : AppBattery_GetCalibrateParam
Parameters(in)  : None
Parameters(out) : None
Return value    : 电池电压补偿参数
Description     : 电池管理电池电压补偿参数获取
|******************************************************************************/
int32_t AppBattery_GetCalibrateParam( void )
{
    int32_t siRet;
    uint16_t usCrcCheck;
    uint8_t ucBlockBuffArray[16];
    xBatteryCalibrate_t* pxCabParam = (xBatteryCalibrate_t*)ucBlockBuffArray;

    siRet = DriverFlash_Read( CFG_BLOCK6_INFO_ADDRESS, ucBlockBuffArray, 8 );
    if ( siRet == 0 ) {
        usCrcCheck = UtilsCRC16Modbus_Calculate( (uint8_t*)ucBlockBuffArray, sizeof( int32_t ) );
        if ( usCrcCheck == pxCabParam->usCRC ) {
            s_siCabParam = pxCabParam->siBattteryCabParam;
        } else {
            s_siCabParam = 0;
        }
    } else {
        s_siCabParam = 0;
    }

    return s_siCabParam;
}

/*******************************************************************************
Name            : AppBattery_SetCalibrateParam
Parameters(in)  : siParam:电池电压补偿参数
Parameters(out) : None
Return value    : 0-success others-fail
Description     : 电池管理电池电压补偿参数设置
|******************************************************************************/
int32_t AppBattery_SetCalibrateParam( int32_t siParam )
{
    int32_t siRet;
    uint16_t usCrcCheck;
    uint8_t ucBlockBuffArray[16];
    xBatteryCalibrate_t xCabParamTemp;
    xBatteryCalibrate_t* pxCabParam = (xBatteryCalibrate_t*)ucBlockBuffArray;

    siRet = DriverFlash_Erase( CFG_BLOCK6_INFO_ADDRESS, CFG_FLASH_BLOCK_SIZE );
    if( siRet != 0 ) {
        s_siCabParam = 0;
        return 1;
    }
    xCabParamTemp.siBattteryCabParam = siParam;
    pxCabParam->siBattteryCabParam = siParam;
    usCrcCheck = UtilsCRC16Modbus_Calculate( ucBlockBuffArray, sizeof( int32_t ) );
    xCabParamTemp.usCRC = usCrcCheck;
    pxCabParam->usCRC = usCrcCheck;
    /* 8字节对齐访问 */
    siRet = DriverFlash_Write( CFG_BLOCK6_INFO_ADDRESS, ucBlockBuffArray, 8 );
    if ( siRet != 0 ) {
        s_siCabParam = 0;
        return 2;
    } else {
        memset( ucBlockBuffArray, 0, 8 );
        siRet = DriverFlash_Read( CFG_BLOCK6_INFO_ADDRESS, ucBlockBuffArray, 8 );
        if ( siRet != 0 ) {
            s_siCabParam = 0;
        } else {
            if ( ( xCabParamTemp.siBattteryCabParam == pxCabParam->siBattteryCabParam ) && ( xCabParamTemp.usCRC == pxCabParam->usCRC ) ) {
                s_siCabParam = siParam;
            } else {
                siRet = 3;
                s_siCabParam = 0;
            }
        }
    }

    return siRet;
}
