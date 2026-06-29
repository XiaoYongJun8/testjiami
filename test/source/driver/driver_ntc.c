/*******************************************************************************
|  File Name:  driver_ntc.c
|  Description:  Implementation of the Negative Temperature Coefficient management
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
#include "driver_ntc.h"
#include "driver_adc.h"
#include "utils_log.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define DRIVER_METHOD_LOOK_TABLE
//#define DRIVER_METTHOD_B_VALUE

//温度表格中的温度数  -40°C~125°C
#define DRIVER_NTC_TEMPERATURE_STEP     34

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static int16_t s_ssTempeRatureArray[eNTCChannelMax] = { 0 };
/* 10R -40℃~125℃ */
static const uint32_t s_ulTempTableArray[DRIVER_NTC_TEMPERATURE_STEP] = {
    /* -40~-10℃ */
    19565,  14817,  11334,  8756,   6823,   5365,   4250,
    /* -5~25℃ */
    3389,   2722,   2202,   1792,   1467,   1208,   1000,
    /* 30~60℃ */
    831,    694,    583,    491,    416,    353,    301,
    /* 65~95℃ */
    258,    222,    192,    166,    145,    126,    111,
    /* 100~125℃ */
    97,     85,     75,     67,     59,     53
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

#ifdef DRIVER_METTHOD_B_VALUE
/*******************************************************************************
Name            : DriverNTC_GetTemperatureWithBValue
Parameters(in)  : ulResistance:阻值Ohm
                  usBValue:NTC器件B值
                  ssRefTemperature:参考温度℃
                  usRefResistance:参考温度下阻值Ohm
Parameters(out) : None
Return value    : 传感器实时温度℃
Description     : B值法（公式法）计算NTC温度值
|******************************************************************************/
static int16_t DriverNTC_CalculateTemperatureWithBValue(uint32_t ulResistance, uint16_t usBValue, int16_t ssRefTemperature, uint16_t usRefResistance)
{
    int16_t siTemperature = 0;
    float fTemp = 0.0f;

    fTemp = logf( Resistance * 1.0f / RefResistance ) / BValue;
    fTemp += 1 / ( KELVIN_FACTOR + RefTemperature );
    fTemp = 1 / fTemp;
    siTemperature = (int16_t)( ( fTemp - KELVIN_FACTOR ) * 10 );

    if ( siTemperature < -400 ) {
        siTemperature = -400;
    }

    return siTemperature;
}
#endif

#ifdef DRIVER_METHOD_LOOK_TABLE
/*******************************************************************************
Name            : DriverNTC_CalculateChannel1
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 查表获取NTC通道一温度值
|******************************************************************************/
static void DriverNTC_CalculateChannel1( void )
{
    uint16_t usADCValue = 0;
    int16_t ssVDDValue = 0;
    int16_t ssNTCValue = 0;
    float fAdcVoltage = 0.0;
    float fAdcCurrent = 0.0;
    uint32_t ulResistor = 0;
    uint16_t usIndex = 0;
    uint32_t ulTempNumP = 0;
    uint32_t ulTempNumN = 0;
    uint32_t ulTempRealValue = 0;
    uint32_t Temp_M = 0;
    uint32_t Temp_D = 0;

    DriverAdc_GetCode( eDriverAdcNTC, &usADCValue );
    ssVDDValue = DriverAdc_GetVDDValue();
    ssNTCValue = MCAL_ADC_CODE_TO_VOLTAGE( usADCValue );

    if ( ssNTCValue > ssVDDValue ) {
        ssNTCValue = ssVDDValue;
    } else if ( ssNTCValue < 0 ) {
        ssNTCValue = 0;
    }

    /* 单位mV */
    fAdcVoltage = ssNTCValue * 1.0f;
    /* 单位mA  20000对应20k */
    fAdcCurrent = (ssVDDValue - fAdcVoltage) / 20000;
    /* 单位1R  防止被除数太小 */
    ulResistor = fAdcVoltage / ( fAdcCurrent + 0.000001f );
    /* 单位10R */
    ulResistor = ulResistor * 0.1f;

    /* 根据电阻值查表温度值 */
    for( usIndex = 0; usIndex < DRIVER_NTC_TEMPERATURE_STEP; usIndex++ ) {
        if( ulResistor > s_ulTempTableArray[usIndex] ) {
            if ( usIndex == 0 ) {
                break;
            }
            ulTempNumP = usIndex;
            Temp_D = s_ulTempTableArray[ulTempNumN] - s_ulTempTableArray[ulTempNumP] + 1;
            Temp_M = s_ulTempTableArray[ulTempNumN] - ulResistor;
            /* 放大10倍 */
            ulTempRealValue = 50 * Temp_M / Temp_D;
            /* 最终温度放大10倍，且-40°C的偏置，如果数值为500，则温度为(500-400)/10=10℃ */
            ulTempRealValue = ulTempRealValue + ulTempNumN * 10 * 5;
            break;
        } else {
            ulTempNumN = usIndex;
            if ( ulTempNumN == ( DRIVER_NTC_TEMPERATURE_STEP - 1 ) ) {
                ulTempRealValue = ulTempNumN * 10 * 5;
            }
        }
    }

    s_ssTempeRatureArray[0] = ulTempRealValue;
}
#endif

/*******************************************************************************
Name            : DriverNTC_1SFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化NTC
|******************************************************************************/
void DriverNTC_Init( void )
{

}

/*******************************************************************************
Name            : DriverNTC_GetTempeRature
Parameters(in)  : eChannel:NTC通道
Parameters(out) : None
Return value    : 指定NTC通道温度℃
Description     : 获取指定NTC通道温度值
|******************************************************************************/
int16_t DriverNTC_GetTempeRature( eNTCChannel_e eChannel )
{
    return ( s_ssTempeRatureArray[eChannel] - 400 );
}

/*******************************************************************************
Name            : DriverNTC_1SFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : NTC循环处理驱动函数，更新NTC值
|******************************************************************************/
void DriverNTC_1000MSFunction( void )
{
    DriverNTC_CalculateChannel1();
}
