/*******************************************************************************
|  File Name:  driver_adc.c
|  Description:  Implementation of the ADC driver interface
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
#include "driver_adc.h"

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
Name            : DriverAdc_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 驱动层ADC初始化接口
|******************************************************************************/
void DriverAdc_Init( void )
{
    McalAdc_Init();
}

/*******************************************************************************
Name            : DriverAdc_Start
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 驱动层ADC启动接口
|******************************************************************************/
void DriverAdc_Start( void )
{
    McalAdc_Start();
}

/*******************************************************************************
Name            : DriverAdc_Stop
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 驱动层ADC停止接口
|******************************************************************************/
void DriverAdc_Stop( void )
{
    McalAdc_Stop();
}

/*******************************************************************************
Name            : DriverAdc_GetCode
Parameters(in)  : eChannel:ADC通道
Parameters(out) : pusData:ADC通道数据缓存地址指针
Return value    : 0-success
                  others-fail
Description     : 驱动层ADC获取指定通道数字量值接口
|******************************************************************************/
int32_t DriverAdc_GetCode( eDriverAdcChannel_e eChannel, uint16_t* pusData )
{
    return McalAdc_GetCode( (eMcalAdcChannel_e)eChannel, pusData );
}

/*******************************************************************************
Name            : DriverAdc_GetTemperatureCode
Parameters(in)  : None
Parameters(out) : None
Return value    : 温度数字量值
Description     : 驱动层ADC获取温度数字量值接口
|******************************************************************************/
uint16_t DriverAdc_GetTemperatureCode( void )
{
    return McalAdc_GetTemperatureCode();
}

/*******************************************************************************
Name            : DriverAdc_GetVDDValue
Parameters(in)  : None
Parameters(out) : None
Return value    : 供电电压值
Description     : 驱动层ADC获取供电电压值接口
|******************************************************************************/
int16_t DriverAdc_GetVDDValue( void )
{
    return McalAdc_GetVDDValue();
}

/*******************************************************************************
Name            : DriverAdc_CallbackRegistered
Parameters(in)  : CB:ADC采集完成回调函数
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 驱动层ADC采集完成回调函数注册接口
|******************************************************************************/
int32_t DriverAdc_CallbackRegistered( DriverAdcCallBack CB )
{
    return McalAdc_CallbackRegistered( CB );
}
