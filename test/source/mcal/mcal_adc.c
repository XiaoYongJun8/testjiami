/*******************************************************************************
|  File Name:  mcal_adc.c
|  Description:  Implementation of the analog to digital converter management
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
#include "mcal_adc.h"
#include "mcal_timer.h"
#include "mcal_irq.h"
#include "mcal_sys.h"

#include "gd32f30x.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define MCAL_ADC_SCAN_CH_NUM     14

#define MCAL_ADC_VDD_CHANNEL     ( MCAL_ADC_SCAN_CH_NUM )
#define MCAL_ADC_TEMP_CHANNEL    ( MCAL_ADC_SCAN_CH_NUM + 1 )
#define MCAL_ADC_CHANNEL_SUM     ( MCAL_ADC_SCAN_CH_NUM + 2 )

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eAdcChannelTypeGpio,
    eAdcChannelTypeGpioGain0,
    eAdcChannelTypeVDD,
    eAdcChannelTypeTemp
} eAdcChannelType_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    uint8_t ucRunning;
    McalAdcCallBack AdcCallBackFun;
} xAdcCtrl_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
volatile int32_t g_siADCCalibValue = 0;
static volatile xAdcCtrl_t s_xAdcCtrlHandle = { 0 };
static volatile uint16_t s_usAdcDMABuffArray[MCAL_ADC_CHANNEL_SUM];
static volatile uint16_t s_usAdcDataBuffArray[MCAL_ADC_CHANNEL_SUM];

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static void McalAdc_AdcHandel( void );

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : McalAdc_GpioSampleInit
Parameters(in)  : eSpeed:adc采样速率
                  eGain:adc增益
Parameters(out) : None
Return value    : None
Description     : 初始化外部采集通道
|******************************************************************************/
static void McalAdc_GpioSampleInit( void )
{

}

/*******************************************************************************
Name            : McalAdc_TempSampleInit
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化内部温度采集通道
|******************************************************************************/
static void McalAdc_TempSampleInit( void )
{

}

/*******************************************************************************
Name            : McalAdc_VDDSampleInit
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化内部VDD采集通道
|******************************************************************************/
static void McalAdc_VDDSampleInit( void )
{

}

/*******************************************************************************
Name            : McalAdc_DefaultAdcInit
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化adc默认配置
|******************************************************************************/
static void McalAdc_DefaultAdcInit( void )
{
    dma_parameter_struct xDmaParameter;
    
    /****************************************************************/
    /* 配置时钟 */
    rcu_periph_clock_enable( RCU_ADC0 );
    rcu_periph_clock_enable( RCU_DMA0 );
    rcu_adc_clock_config( RCU_CKADC_CKAPB2_DIV6 );
    
    /****************************************************************/
    /* 配置DMA */
    dma_deinit( DMA0, DMA_CH0 );

    xDmaParameter.periph_addr  = ( uint32_t )( &ADC_RDATA( ADC0 ) );
    xDmaParameter.periph_inc   = DMA_PERIPH_INCREASE_DISABLE;
    xDmaParameter.memory_addr  = ( uint32_t )( &s_usAdcDMABuffArray );
    xDmaParameter.memory_inc   = DMA_MEMORY_INCREASE_ENABLE;
    xDmaParameter.periph_width = DMA_PERIPHERAL_WIDTH_16BIT;
    xDmaParameter.memory_width = DMA_MEMORY_WIDTH_16BIT;
    xDmaParameter.direction    = DMA_PERIPHERAL_TO_MEMORY;
    xDmaParameter.number       = MCAL_ADC_CHANNEL_SUM;
    xDmaParameter.priority     = DMA_PRIORITY_HIGH;
    
    dma_init( DMA0, DMA_CH0, &xDmaParameter );
    dma_circulation_enable( DMA0, DMA_CH0 );
    dma_channel_enable( DMA0, DMA_CH0 );
    
    /****************************************************************/
    /* 配置ADC通道 */
    adc_mode_config( ADC_MODE_FREE );
    adc_resolution_config( ADC0, ADC_RESOLUTION_12B );
    adc_special_function_config( ADC0, ADC_CONTINUOUS_MODE, ENABLE );
    adc_special_function_config( ADC0, ADC_SCAN_MODE, ENABLE );
    adc_data_alignment_config( ADC0, ADC_DATAALIGN_RIGHT );
    adc_channel_length_config( ADC0, ADC_REGULAR_CHANNEL, MCAL_ADC_CHANNEL_SUM );

    adc_regular_channel_config( ADC0, 0, ADC_CHANNEL_0, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 1, ADC_CHANNEL_1, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 2, ADC_CHANNEL_4, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 3, ADC_CHANNEL_6, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 4, ADC_CHANNEL_7, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 5, ADC_CHANNEL_8, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 6, ADC_CHANNEL_9, ADC_SAMPLETIME_55POINT5 );

    adc_regular_channel_config( ADC0, 7, ADC_CHANNEL_16, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 8, ADC_CHANNEL_17, ADC_SAMPLETIME_55POINT5 );
    
    /****************************************************************/
    /* 配置ADC为软件启动 */
    adc_external_trigger_source_config( ADC0, ADC_REGULAR_CHANNEL, ADC0_1_2_EXTTRIG_REGULAR_NONE );
    adc_external_trigger_config( ADC0, ADC_REGULAR_CHANNEL, ENABLE );
    /* 使能内部温度传感器和内部VREF通道 */
    adc_tempsensor_vrefint_enable();												

    adc_dma_mode_enable( ADC0 );
    adc_enable( ADC0 );
    McalSys_DelayMs( 1 );
    adc_calibration_enable( ADC0 );
    adc_software_trigger_enable( ADC0, ADC_REGULAR_CHANNEL );
}

/*******************************************************************************
Name            : McalAdc_AdcHandel
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : adc中断处理
|******************************************************************************/
static void McalAdc_AdcHandel( void )
{

}

/*******************************************************************************
Name            : McalAdc_TimerHandel
Parameters(in)  : Arg:参数指针
Parameters(out) : None
Return value    : None
Description     : adc定时回调函数
|******************************************************************************/
static void McalAdc_TimerHandel( void* Arg )
{

}

/*******************************************************************************
Name            : McalAdc_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化adc
|******************************************************************************/
void McalAdc_Init( void )
{
    McalAdc_DefaultAdcInit();
    McalTimer_CallbackRegistered( eTimerIndex0, McalAdc_TimerHandel, 0);
    McalAdc_Start();
}

/*******************************************************************************
Name            : McalAdc_Start
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 启动adc采集
|******************************************************************************/
void McalAdc_Start( void )
{
    if ( s_xAdcCtrlHandle.ucRunning == false) {
        s_xAdcCtrlHandle.ucRunning = true;
        McalTimer_Start( eTimerIndex0 );
    }
}

/*******************************************************************************
Name            : McalAdc_Stop
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 停止adc采集
|******************************************************************************/
void McalAdc_Stop( void )
{
    if ( s_xAdcCtrlHandle.ucRunning == true) {
        s_xAdcCtrlHandle.ucRunning = false;
        McalTimer_Stop( eTimerIndex0 );
    }
}

/*******************************************************************************
Name            : McalAdc_GetCode
Parameters(in)  : eChannel:adc通道号
Parameters(out) : pusData:adc通道数据缓存指针地址
Return value    : 0-success
                  others-fail
Description     : 读取adc采集缓存值
|******************************************************************************/
int32_t McalAdc_GetCode( eMcalAdcChannel_e eChannel, uint16_t* pusData )
{
    int32_t siRet = 0;

    if (eChannel >= eMcalChannelMax) {
        siRet = -1;
    } else if (s_xAdcCtrlHandle.ucRunning == false) {
        siRet = -2;
    } else if (pusData == NULL) {
        siRet = -3;
    } else {
        (*pusData) = s_usAdcDataBuffArray[eChannel];
    }

    return siRet;
}

/*******************************************************************************
Name            : McalAdc_GetTemperatureCode
Parameters(in)  : None
Parameters(out) : None
Return value    : 内部温度测量结果
Description     : 读取内部温度测量adc值，满足蓝牙库需要
|******************************************************************************/
uint16_t McalAdc_GetTemperatureCode( void )
{
    return s_usAdcDataBuffArray[MCAL_ADC_TEMP_CHANNEL];
}

/*******************************************************************************
Name            : McalAdc_GetVDDValue
Parameters(in)  : None
Parameters(out) : None
Return value    : 内部VDD测量结果
Description     : 读取内部输入VDD测量adc值（mV）
|******************************************************************************/
int16_t McalAdc_GetVDDValue( void )
{
    int16_t ssVol = 0;

    return ssVol;
}

/*******************************************************************************
Name            : McalAdc_CallbackRegistered
Parameters(in)  : CB:adc转换完成回调函数
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 读取内部输入VDD测量adc值（mV）
|******************************************************************************/
int32_t McalAdc_CallbackRegistered( McalAdcCallBack CB )
{
    if ( CB == NULL ) {
        return -1;
    }

    s_xAdcCtrlHandle.AdcCallBackFun = CB;

    return 0;
}
