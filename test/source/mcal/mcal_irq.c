/*******************************************************************************
|  File Name:  mcal_irq.c
|  Description:  Implementation of the interrupt management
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
#include "mcal_irq.h"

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
static McalIrqCallBack IrqCallbackArray[eMcalMaxIrq];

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
Name            : McalIrq_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 中断管理初始化
|******************************************************************************/
void McalIrq_Init( void )
{
    for (uint8_t i = 0; i < eMcalMaxIrq; ++i) {
        IrqCallbackArray[i] = NULL;
    }
}

/*******************************************************************************
Name            : McalIrq_Config
Parameters(in)  : eIrqIndex:中断序号
Parameters(out) : bEnable:中断使能参数
Return value    : 0-success
                  others-fail
Description     : 中断配置函数接口
|******************************************************************************/
int32_t McalIrq_Config( eMcalIrqtype_e eIrqIndex, bool bEnable )
{
    if ( ( eIrqIndex >= eMcalMaxIrq ) && ( eIrqIndex < eMcalADCIrq ) ) {
        return -1;
    }

    return 0;
}

/*******************************************************************************
Name            : McalIrq_CallbackRegistered
Parameters(in)  : eIrqIndex:中断序号
Parameters(out) : CB:中断回调函数
Return value    : 0-success
                  others-fail
Description     : 注册中断函数接口
|******************************************************************************/
int32_t McalIrq_CallbackRegistered( eMcalIrqtype_e eIrqIndex, McalIrqCallBack CB )
{
    if ( ( eIrqIndex >= eMcalMaxIrq ) && ( eIrqIndex < eMcalADCIrq ) ) {
        return -1;
    }

    IrqCallbackArray[eIrqIndex] = CB;

    return 0;
}

/*******************************************************************************
Name            : TMR0_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 定时器0中断函数
|******************************************************************************/
void TMR0_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalTimer0Irq] ) {
        IrqCallbackArray[eMcalTimer0Irq]();
    }
}

/*******************************************************************************
Name            : TMR1_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 定时器1中断函数
|******************************************************************************/
void TMR1_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalTimer1Irq] ) {
        IrqCallbackArray[eMcalTimer1Irq]();
    }
}

/*******************************************************************************
Name            : TMR2_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 定时器2中断函数
|******************************************************************************/
void TMR2_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalTimer2Irq] ) {
        IrqCallbackArray[eMcalTimer2Irq]();
    }
}

/*******************************************************************************
Name            : TMR3_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 定时器3中断函数
|******************************************************************************/
void TMR3_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalTimer3Irq] ) {
        IrqCallbackArray[eMcalTimer3Irq]();
    }
}

/*******************************************************************************
Name            : ADC_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : adc中断函数
|******************************************************************************/
void ADC_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalADCIrq] ) {
        IrqCallbackArray[eMcalADCIrq]();
    }
}

/*******************************************************************************
Name            : PWMX_SPI1_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : pwm中断函数
|******************************************************************************/
void PWMX_SPI1_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalPwmIrq] ) {
        IrqCallbackArray[eMcalPwmIrq]();
    }
}

/*******************************************************************************
Name            : GPIOA_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : gpio组A中断函数
|******************************************************************************/
void GPIOA_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalGpioAIrq] ) {
        IrqCallbackArray[eMcalGpioAIrq]();
    }
}

/*******************************************************************************
Name            : GPIOB_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : gpio组B中断函数
|******************************************************************************/
void GPIOB_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalGpioBIrq] ) {
        IrqCallbackArray[eMcalGpioBIrq]();
    }
}

/*******************************************************************************
Name            : USART0_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 串口0中断函数
|******************************************************************************/
void USART0_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalUart0Irq] ) {
        IrqCallbackArray[eMcalUart0Irq]();
    }
}

/*******************************************************************************
Name            : USART1_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 串口1中断函数
|******************************************************************************/
void USART1_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalUart1Irq] ) {
        IrqCallbackArray[eMcalUart1Irq]();
    }
}

/*******************************************************************************
Name            : USART2_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 串口2中断函数
|******************************************************************************/
void USART2_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalUart2Irq] ) {
        IrqCallbackArray[eMcalUart2Irq]();
    }
}

/*******************************************************************************
Name            : UART3_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 串口3中断函数
|******************************************************************************/
void UART3_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalUart3Irq] ) {
        IrqCallbackArray[eMcalUart3Irq]();
    }
}

/*******************************************************************************
Name            : UART4_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 串口4中断函数
|******************************************************************************/
void UART4_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalUart3Irq] ) {
        IrqCallbackArray[eMcalUart3Irq]();
    }
}

/*******************************************************************************
Name            : I2C_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : iic中断函数
|******************************************************************************/
void I2C_IRQHandler( void )
{
    if ( IrqCallbackArray[eMcalI2cIrq] ) {
        IrqCallbackArray[eMcalI2cIrq]();
    }
}
