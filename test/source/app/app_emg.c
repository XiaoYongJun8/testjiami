/*******************************************************************************
|  File Name:  app_emg.c
|  Description:  Implementation of the EMG data handle application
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
#include "driver_adc.h"
#include "driver_gpio.h"
#include "driver_timer.h"
#include "utils_ringbuff.h"
#include "utils_filter.h"

#include "app_emg.h"
#include "app_power.h"
#include "app_com.h"
#include "app_led.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* 硬件放大电路参数配置 */
#define APP_EMG_HARD_FILTER_3V       1
#define APP_EMG_HARD_FILTER_5V       2
#define APP_EMG_HARD_FILTER_TYPE     APP_EMG_HARD_FILTER_3V

#if (APP_EMG_HARD_FILTER_TYPE == APP_EMG_HARD_FILTER_5V)
/* 硬件放大增益倍数，理论计算值+微调确定最终值 */
#define APP_EMG_HARD_GAIN            (1010)
#else
/* 硬件放大增益倍数，理论计算值+微调确定最终值 */
#define APP_EMG_HARD_GAIN            (1167)
#endif

#define APP_USE_DATA_CONSISTENCY_TEST   0
#define APP_DATA_TIME_STAMP_SIZE        4
#define APP_EMG_DATA_UPLOAD_LENGTH      1

#define APP_EMG_DATA_FRAME_LENGTH       ( APP_EMG_SAMP_TIMES * APP_EMG_ADC_VAL_SIZE )
#define APP_EMG_DATA_FRAME_NUMBER       ( APP_EMG_CHNUM * APP_EMG_DATA_UPLOAD_LENGTH )

//#define APP_EMG_DEBUG
#ifdef APP_EMG_DEBUG
#define AppEMG_Print    UTILS_LOG_DEBUG
#else
#define AppEMG_Print(...)
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eErrorNone = 0,
    eErrorLostPoint,
    eErrorBuffFull,
    eErrorMAX,
} eEMGError_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    /* 肌电采集数据时间戳 */
    uint32_t ulTimeStamp;
    /* 采集命令/工作状态 */
    eAppEmgCmd_e eWorkCmd;
    /* 继电器延时计数器：100ms */
    uint16_t usRealyCnt;
    /* 采集数据待上传标志位 */
    uint8_t ucReportFlag;
    /* ADC采集数据获取成功标志位 */
    uint8_t ucAdcDataGetFlag;
    /* 肌电采集数据上传长度计数,长度为16个点 */
    uint8_t ucReportCnt[APP_EMG_CHNUM];
} xAppEmgHandle_t;

/* 模拟RTC肌电采集数据时间戳 */
typedef struct {
    uint8_t ucCountSelf;
    uint32_t ulCountRTC;
} xRTCSimulate_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
/* 肌电数据上传控制句柄 */
static volatile xAppEmgHandle_t s_xAppEmgHandle;
/* 50Hz陷波后的输出 */
static float s_fNothFliterBuffArray[APP_EMG_CHNUM][APP_EMG_SAMP_TIMES];
/* 肌电数据环形缓冲区 */
static volatile uint16_t s_usEmgAdcBuffArray[APP_EMG_CHNUM][2048];
/* 肌电数据环形缓冲区句柄 */
static volatile xRingBuffer_t s_xEmgBuffCtrlArray[APP_EMG_CHNUM];
/* 肌电数据陷波缓冲 */
static int16_t s_ssEmgRawBuffFliterArray[APP_EMG_CHNUM][APP_EMG_DATA_FRAME_LENGTH];
/* 肌电数据上传缓冲 */
static uint8_t s_ucEmgRawBuffUploadArray[APP_EMG_DATA_FRAME_LENGTH * APP_EMG_DATA_FRAME_NUMBER + APP_DATA_TIME_STAMP_SIZE];
/* 软件模拟RTC计数器 */
static volatile xRTCSimulate_t xEMGTimer = { 0 };
/* 肌电采集错误 */
static volatile eEMGError_e s_eErrorEMG = eErrorNone;

#if APP_USE_DATA_CONSISTENCY_TEST
static int16_t s_ssDataConsistencyCntCompareArray[APP_EMG_CHNUM] = { 0 };
static int16_t s_ssDataConsistencyCntLastArray[APP_EMG_CHNUM];
static int16_t s_ssDataConsistencyCntLastLastArray[APP_EMG_CHNUM];
static int16_t s_ssDataConsistencyCnt = 0;
#endif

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
Name            : AppEmg_GetAdcValue
Parameters(in)  : Arg:参数指针
Parameters(out) : None
Return value    : None
Description     : ADC采集完成回调函数，ADC采集完成一个肌电数据点中断调用一次，将肌电数据放入缓冲区
|******************************************************************************/
static inline int16_t AppEmg_ConvertedAdcValue( uint16_t usADCVal )
{
    int16_t ssADCVal;

    /* 使用CH585M内部adc */
    ssADCVal = DriverADC_CodeToVoltage( usADCVal );
    /* 这个ADC能采集到负值，不需要负值 */
    if ( ssADCVal < 0 ) {
        ssADCVal = 0;
    }
    /* 手动去除直流分量，否则滤波器震荡 */
    ssADCVal -= 1500;

    return ssADCVal;
}

/*******************************************************************************
Name            : AppEmg_GetAdcValue
Parameters(in)  : Arg:参数指针
Parameters(out) : None
Return value    : None
Description     : ADC采集完成回调函数，ADC采集完成一个肌电数据点中断调用一次，将肌电数据放入缓冲区
|******************************************************************************/
static void AppEmg_GetAdcValue( void* Arg )
{
    uint16_t usADCBuffArray[APP_EMG_CHNUM] = { 0 };
    int16_t ssADCBuffArray[APP_EMG_CHNUM] = { 0 };
    int32_t siRet = 0;

    /* 肌电采集开始判断 */
    if ( s_xAppEmgHandle.eWorkCmd == eEmgCmdStart ) {
#if APP_USE_DATA_CONSISTENCY_TEST
        /* 测试数据链路传递数据一致性 */
        if ( s_ssDataConsistencyCnt < APP_EMG_SAMPLE_FREQ ) {
            s_ssDataConsistencyCnt++;
        } else {
            s_ssDataConsistencyCnt = 0;
        }

        ssADCBuffArray[APP_EMG_CHANNEL_1] = s_ssDataConsistencyCnt;
        ssADCBuffArray[APP_EMG_CHANNEL_2] = s_ssDataConsistencyCnt;
#else /* USE_DATA_CONSISTENCY_TEST */
        /********************************肌电采集——读取ADC数据 ********************************/
        /* 读取ADC转换结果 */
        siRet = DriverAdc_GetCode( eDriverAdcEMG1, &usADCBuffArray[APP_EMG_CHANNEL_1] );
        if ( siRet == 0 ) {
            /* 根据datasheet转换成真实数据 */
            ssADCBuffArray[APP_EMG_CHANNEL_1] = AppEmg_ConvertedAdcValue( usADCBuffArray[APP_EMG_CHANNEL_1] );
        } else {
            s_eErrorEMG = eErrorLostPoint;
        }

#if APP_EMG_CHNUM == 2
        /* 读取ADC转换结果 */
        siRet = DriverAdc_GetCode( eDriverAdcEMG2, &usADCBuffArray[APP_EMG_CHANNEL_2] );
        if ( siRet == 0 ) {
            /* 根据datasheet转换成真实数据 */
            ssADCBuffArray[APP_EMG_CHANNEL_2] = AppEmg_ConvertedAdcValue( usADCBuffArray[APP_EMG_CHANNEL_2] );
        } else {
            s_eErrorEMG = eErrorLostPoint;
        }
#endif

#endif /* USE_DATA_CONSISTENCY_TEST */

        /* 检查缓冲区空间 */
        if( UtilsRingBuffer_SurplusSpaceGet( &s_xEmgBuffCtrlArray[APP_EMG_CHANNEL_1] ) >= APP_EMG_ADC_VAL_SIZE ) {
            /* 数据写入环形缓冲区 */
            UtilsRingBuffer_Write( &s_xEmgBuffCtrlArray[APP_EMG_CHANNEL_1], (uint8_t*)&ssADCBuffArray[APP_EMG_CHANNEL_1], APP_EMG_ADC_VAL_SIZE );
        } else {
            s_eErrorEMG = eErrorBuffFull;
        }
#if APP_EMG_CHNUM == 2
        /* 检查缓冲区空间 */
        if( UtilsRingBuffer_SurplusSpaceGet( &s_xEmgBuffCtrlArray[APP_EMG_CHANNEL_2] ) >= APP_EMG_ADC_VAL_SIZE ) {
            /* 数据写入环形缓冲区 */
            UtilsRingBuffer_Write( &s_xEmgBuffCtrlArray[APP_EMG_CHANNEL_2], (uint8_t*)&ssADCBuffArray[APP_EMG_CHANNEL_2], APP_EMG_ADC_VAL_SIZE );
        } else {
            s_eErrorEMG = eErrorBuffFull;
        }
#endif
    } else {
        s_xAppEmgHandle.usRealyCnt = 0;
    }
}

/*******************************************************************************
Name            : AppEmg_TimerIrq
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 肌电数据时间戳同步
|******************************************************************************/
static void AppEmg_TimerIrq( void* Arg )
{
    static uint8_t s_ucRTCFlag = false;

    if ( s_xAppEmgHandle.eWorkCmd == eEmgCmdStart ) {
        if (++xEMGTimer.ucCountSelf > 31)
        {
            xEMGTimer.ucCountSelf = 0;
            if ( xEMGTimer.ulCountRTC == 0 ) {
                xEMGTimer.ulCountRTC++;
            } else if ( ( xEMGTimer.ulCountRTC % 3365 ) != 0 ) {
                xEMGTimer.ulCountRTC++;
            } else {
                if ( s_ucRTCFlag == false ) {
                    s_ucRTCFlag = true;
                } else {
                    s_ucRTCFlag = false;
                    xEMGTimer.ulCountRTC++;
                }
            }
        }
    }
}

/*******************************************************************************
Name            : AppEmg_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 肌电采集初始化
|******************************************************************************/
void AppEmg_Init( void )
{
    for( int i = 0; i < APP_EMG_CHNUM; i++ ) {
        UtilsRingBuffer_Init( &s_xEmgBuffCtrlArray[i], (uint8_t*)s_usEmgAdcBuffArray[i], sizeof( s_usEmgAdcBuffArray[i] ) );
    }

    DriverAdc_CallbackRegistered( AppEmg_GetAdcValue );
}

/*******************************************************************************
Name            : AppEmg_1MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 肌电采集循环处理
|******************************************************************************/
void AppEmg_1MSFunction( void )
{
    /* 打开固态继电器，延时400ms模式后，采集真实的肌电数值 */
    if ( s_xAppEmgHandle.usRealyCnt < APP_EMG_RELAY_TIME ) {
        MCAL_GPIO_APP_EMG_RELAYON();
        MCAL_GPIO_APP_STIM_BOOST_DISABLE();
        MCAL_GPIO_APP_EMG_LDOOPEN();
        s_xAppEmgHandle.usRealyCnt++;
    }
}

/*******************************************************************************
Name            : AppEmg_SetWorkCmd
Parameters(in)  : eCmd:新命令
Parameters(out) : None
Return value    : None
Description     : 肌电采集命令设置
|******************************************************************************/
int32_t AppEmg_SetWorkCmd( eAppEmgCmd_e eCmd )
{
    switch( eCmd ) {
    /* 肌电采集开始 */
    case eEmgCmdStart: {
        if ( s_xAppEmgHandle.eWorkCmd != eEmgCmdStart ) {
            DRIVER_ADC_CRITICAL_ENTRY();
            for( int i = 0; i < APP_EMG_CHNUM; i++ ) {
                UtilsRingBuffer_Clean( &s_xEmgBuffCtrlArray[i], s_xEmgBuffCtrlArray[i].ulBufferSize );
#if APP_USE_DATA_CONSISTENCY_TEST
                s_ssDataConsistencyCntCompareArray[i] = 0;
                s_ssDataConsistencyCntLastArray[i] = 0;
                s_ssDataConsistencyCntLastLastArray[i] = 0;
            }
            s_ssDataConsistencyCnt = 0;
#else
            }
#endif
            DRIVER_ADC_CRITICAL_EXIT();
            MCAL_GPIO_APP_STIM_BOOST_DISABLE();
            MCAL_GPIO_APP_EMG_LDOOPEN();
            xEMGTimer.ucCountSelf = 0;
            xEMGTimer.ulCountRTC = 0;
            s_xAppEmgHandle.eWorkCmd = eEmgCmdStart;
            AppLed_SetLedStatus( eLedStatusEmg );
        }
        break;
    }
    /* 肌电采集停止 */
    case eEmgCmdStop: {
        s_xAppEmgHandle.eWorkCmd = eEmgCmdStop;
        AppLed_SetLedStatus( eLedStatusBLELisent );
        break;
    }
    default: {
        return -1;
        break;
    }
    }

    return 0;
}

/*******************************************************************************
Name            : AppEmg_GetWorkCmd
Parameters(in)  : None
Parameters(out) : None
Return value    : 肌电采集命令
Description     : 肌电采集命令获取
|******************************************************************************/
eAppEmgCmd_e AppEmg_GetWorkCmd( void )
{
    return s_xAppEmgHandle.eWorkCmd;
}

/*******************************************************************************
Name            : AppEmg_DataHandleFuntion
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 肌电采集数据循环处理
|******************************************************************************/
void AppEmg_DataHandleFuntion( void )
{
    int16_t sTemp;
    uint8_t* ucpToTemp = (uint8_t*)&sTemp;
    uint8_t* ucpToUploadBuff[2];

    ucpToUploadBuff[0] = s_ucEmgRawBuffUploadArray;
    ucpToUploadBuff[1] = &s_ucEmgRawBuffUploadArray[APP_EMG_DATA_FRAME_LENGTH * APP_EMG_DATA_UPLOAD_LENGTH];

    DRIVER_ADC_CRITICAL_ENTRY();
    for( int i = 0; i < APP_EMG_CHNUM; i++ ) {
        if ( UtilsRingBuffer_ItemsCountGet( &s_xEmgBuffCtrlArray[i]) >= APP_EMG_DATA_FRAME_LENGTH ) {
            AppPower_IdleClear();
            if ( UtilsRingBuffer_Read( &s_xEmgBuffCtrlArray[i], (uint8_t*)s_ssEmgRawBuffFliterArray[i], APP_EMG_DATA_FRAME_LENGTH ) == APP_EMG_DATA_FRAME_LENGTH ) {
                if( i == ( APP_EMG_CHNUM - 1 ) ) {s_xAppEmgHandle.ucAdcDataGetFlag = 1;}
            }
        }
    }
    DRIVER_ADC_CRITICAL_EXIT();

    if ( s_xAppEmgHandle.ucAdcDataGetFlag ) {
        s_xAppEmgHandle.ucAdcDataGetFlag = 0;
        for( int i = 0; i < APP_EMG_CHNUM; i++ ) {
            for ( int count = 0; count < APP_EMG_SAMP_TIMES; count++ ) {
                s_fNothFliterBuffArray[i][count] = UtilsFilter_NotchCalculate( i, s_ssEmgRawBuffFliterArray[i][count] );
                if ( s_xAppEmgHandle.usRealyCnt < APP_EMG_RELAY_TIME ) {
                    sTemp = 0;
                } else {
                    sTemp = (int16_t)s_fNothFliterBuffArray[i][count];
                }
                ucpToUploadBuff[i][count * 2 + s_xAppEmgHandle.ucReportCnt[i] * APP_EMG_DATA_FRAME_LENGTH] = ucpToTemp[1];
                ucpToUploadBuff[i][count * 2 + 1 + s_xAppEmgHandle.ucReportCnt[i] * APP_EMG_DATA_FRAME_LENGTH] = ucpToTemp[0];
            }
            s_xAppEmgHandle.ucReportCnt[i]++;
            if ( s_xAppEmgHandle.ucReportCnt[i] >= APP_EMG_DATA_UPLOAD_LENGTH ) {
                s_xAppEmgHandle.ucReportCnt[i] = 0;
                if( i == ( APP_EMG_CHNUM - 1 ) ) {
                    s_xAppEmgHandle.ucReportFlag = 1;
                    s_ucEmgRawBuffUploadArray[sizeof( s_ucEmgRawBuffUploadArray ) - 4] = ( xEMGTimer.ulCountRTC >> 24 ) & 0xff;
                    s_ucEmgRawBuffUploadArray[sizeof( s_ucEmgRawBuffUploadArray ) - 3] = ( xEMGTimer.ulCountRTC >> 16 ) & 0xff;
                    s_ucEmgRawBuffUploadArray[sizeof( s_ucEmgRawBuffUploadArray ) - 2] = ( xEMGTimer.ulCountRTC >> 8 ) & 0xff;
                    s_ucEmgRawBuffUploadArray[sizeof( s_ucEmgRawBuffUploadArray ) - 1] = xEMGTimer.ulCountRTC & 0xff;
                    xEMGTimer.ulCountRTC++;
                }
            }
        }
    }

    if( s_xAppEmgHandle.ucReportFlag ) {
        s_xAppEmgHandle.ucReportFlag = 0;
#if APP_USE_DATA_CONSISTENCY_TEST
        for ( int channel=0; channel < APP_EMG_CHNUM; channel++ ) {
            for ( int idx_cnt = 0; idx_cnt < APP_EMG_SAMP_TIMES; idx_cnt++ ) {
                if ( s_ssDataConsistencyCntCompareArray[channel] < APP_EMG_SAMPLE_FREQ ) {
                    s_ssDataConsistencyCntCompareArray[channel]++;
                } else {
                    s_ssDataConsistencyCntCompareArray[channel] = 0;
                }

                if ( s_ssEmgRawBuffFliterArray[channel][idx_cnt] != s_ssDataConsistencyCntCompareArray[channel] ) {
                    AppEMG_Print( "Data consistency err %d %d %d %d %d", channel, s_ssDataConsistencyCntLastLastArray[channel], s_ssDataConsistencyCntLastArray[channel], s_ssEmgRawBuffFliterArray[channel][idx_cnt], s_ssDataConsistencyCntCompareArray[channel] );
                }
                s_ssDataConsistencyCntLastLastArray[channel] = s_ssDataConsistencyCntLastArray[channel];
                s_ssDataConsistencyCntLastArray[channel] = s_ssDataConsistencyCntCompareArray[channel];
            }
        }
#endif
         AppCom_SendCmd( eAppComCmdEmgData, (uint8_t*)s_ucEmgRawBuffUploadArray, sizeof( s_ucEmgRawBuffUploadArray ) );
    }

    if ( s_eErrorEMG != eErrorNone ) {
        UTILS_LOG_ERROR( "Error %d", s_eErrorEMG );
        s_eErrorEMG = eErrorNone;
    }
}
