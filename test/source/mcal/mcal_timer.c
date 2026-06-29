/*******************************************************************************
|  File Name:  mcal_timer.c
|  Description:  Implementation of the timer management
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
#include "mcal_timer.h"
#include "mcal_irq.h"

#include "gd32f30x.h"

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
static uint32_t s_ulSysClock;
#if ( MCAL_TIMER_0_CALLBACK_FUN_NUM > 0 )
static McalTimerCallBack Timer0CallBackFunArray[MCAL_TIMER_0_CALLBACK_FUN_NUM] = { 0 };
#endif
#if ( MCAL_TIMER_1_CALLBACK_FUN_NUM > 0 )
static McalTimerCallBack Timer1CallBackFunArray[MCAL_TIMER_1_CALLBACK_FUN_NUM] = { 0 };
#endif
#if ( MCAL_TIMER_2_CALLBACK_FUN_NUM > 0 )
static McalTimerCallBack Timer2CallBackFunArray[MCAL_TIMER_2_CALLBACK_FUN_NUM] = { 0 };
#endif
#if ( MCAL_TIMER_3_CALLBACK_FUN_NUM > 0 )
static McalTimerCallBack Timer3CallBackFunArray[MCAL_TIMER_3_CALLBACK_FUN_NUM] = { 0 };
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

#if ( MCAL_TIMER_0_CALLBACK_FUN_NUM > 0 )
/*******************************************************************************
Name            : McalTimer_Timer0IRQHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 定时器0中断处理函数
|******************************************************************************/
static void McalTimer_Timer0IRQHandle( void )
{

}
#endif

#if ( MCAL_TIMER_1_CALLBACK_FUN_NUM > 0 )
/*******************************************************************************
Name            : McalTimer_Timer1IRQHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 定时器1中断处理函数
|******************************************************************************/
static void McalTimer_Timer1IRQHandle( void )
{

}
#endif

#if ( MCAL_TIMER_2_CALLBACK_FUN_NUM > 0 )
/*******************************************************************************
Name            : McalTimer_Timer2IRQHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 定时器2中断处理函数
|******************************************************************************/
static void McalTimer_Timer2IRQHandle( void )
{
    if( TMR2_GetITFlag( TMR0_3_IT_CYC_END ) ) {
        TMR2_ClearITFlag(TMR0_3_IT_CYC_END);

        for (uint8_t i = 0; i < MCAL_TIMER_2_CALLBACK_FUN_NUM; ++i) {
            if ( Timer2CallBackFunArray[i] != NULL ) {
                Timer2CallBackFunArray[i]();
            }
        }
    }
}
#endif

#if ( MCAL_TIMER_2_CALLBACK_FUN_NUM > 0 )
/*******************************************************************************
Name            : McalTimer_Timer3IRQHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 定时器3中断处理函数
|******************************************************************************/
static void McalTimer_Timer3IRQHandle( void )
{
    if( TMR3_GetITFlag( TMR0_3_IT_CYC_END ) ) {
        TMR3_ClearITFlag(TMR0_3_IT_CYC_END);

        for (uint8_t i = 0; i < MCAL_TIMER_3_CALLBACK_FUN_NUM; ++i) {
            if ( Timer3CallBackFunArray[i] != NULL ) {
                Timer3CallBackFunArray[i]();
            }
        }
    }
}
#endif

/*******************************************************************************
Name            : McalTimer_Timer0Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化定时器0
|******************************************************************************/
static void McalTimer_Timer0Init( void )
{
    timer_parameter_struct xTimerInitPara;

    /* T = clockdivision * ( period + 1 ) / 120000000 */
    xTimerInitPara.prescaler         = 0;
    xTimerInitPara.period            = 1199;
    xTimerInitPara.clockdivision     = TIMER_CKDIV_DIV1;
    xTimerInitPara.alignedmode       = TIMER_COUNTER_EDGE;
    xTimerInitPara.counterdirection  = TIMER_COUNTER_UP;
    xTimerInitPara.repetitioncounter = 0;
    
    rcu_periph_clock_enable( TIMER6 );
    timer_deinit( TIMER6 );
    timer_init( TIMER6, &xTimerInitPara );
    timer_disable( TIMER6 );
    
    McalIrq_CallbackRegistered( eMcalTimer0Irq, McalTimer_Timer0IRQHandle );
    McalIrq_Config( eMcalTimer0Irq, true );
}

/*******************************************************************************
Name            : McalTimer_Timer1Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化定时器1
|******************************************************************************/
static void McalTimer_Timer1Init( void )
{
    /* 1KHz PWM 空闲低电平 */

    McalIrq_CallbackRegistered( eMcalTimer1Irq, McalTimer_Timer1IRQHandle );
    McalIrq_Config( eMcalTimer1Irq, true );
}

/*******************************************************************************
Name            : McalTimer_Timer2Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化定时器2
|******************************************************************************/
static void McalTimer_Timer2Init( void )
{

}

/*******************************************************************************
Name            : McalTimer_Timer3Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化定时器3
|******************************************************************************/
static void McalTimer_Timer3Init( void )
{

}

/*******************************************************************************
Name            : McalTimer_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化定时器0,1,2,3
|******************************************************************************/
void McalTimer_Init( void )
{
    McalTimer_Timer0Init();
    McalTimer_Timer1Init();
    McalTimer_Timer2Init();
    McalTimer_Timer3Init();
}

/*******************************************************************************
Name            : McalTimer_Start
Parameters(in)  : eIndex:定时器序号
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 启动指定定时器
|******************************************************************************/
int32_t McalTimer_Start( eMcalTimerIndex_e eIndex )
{
    if ( eIndex > eTimerIndex3 ) {
        return -1;
    }

    timer_enable( eIndex );

    return 0;
}

/*******************************************************************************
Name            : McalTimer_Stop
Parameters(in)  : eIndex:定时器序号
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 停止指定定时器
|******************************************************************************/
int32_t McalTimer_Stop( eMcalTimerIndex_e eIndex )
{
    if ( eIndex > eTimerIndex3 ) {
        return -1;
    }

    timer_disable( eIndex );
    
    return 0;
}

/*******************************************************************************
Name            : McalTimer_CallbackRegistered
Parameters(in)  : eIndex:定时器序号
                  CB:定时器中断回调函数
                  ucCallbackIdx:中断回调函数序号
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 注册指定定时器中断回调函数
|******************************************************************************/
int32_t McalTimer_CallbackRegistered( eMcalTimerIndex_e eIndex, McalTimerCallBack CB, uint8_t ucCallbackIdx )
{
    if ( eIndex > eTimerIndex3 ) {
        return -1;
    }

    if ( eIndex == eTimerIndex0 ) {
        if ( ucCallbackIdx >= MCAL_TIMER_0_CALLBACK_FUN_NUM ) {
            return -2;
        }
#if ( MCAL_TIMER_1_CALLBACK_FUN_NUM > 0)
        Timer0CallBackFunArray[ucCallbackIdx] = CB;
#endif
    } else if ( eIndex == eTimerIndex1 ) {
        if ( ucCallbackIdx >= MCAL_TIMER_1_CALLBACK_FUN_NUM ) {
            return -2;
        }
#if ( MCAL_TIMER_1_CALLBACK_FUN_NUM > 0)
        Timer1CallBackFunArray[ucCallbackIdx] = CB;
#endif
    } else if ( eIndex == eTimerIndex2 ) {
        if ( ucCallbackIdx >= MCAL_TIMER_2_CALLBACK_FUN_NUM ) {
            return -2;
        }
#if ( MCAL_TIMER_2_CALLBACK_FUN_NUM > 0)
        Timer2CallBackFunArray[ucCallbackIdx] = CB;
#endif
    } else if ( eIndex == eTimerIndex3 ) {
        if ( ucCallbackIdx >= MCAL_TIMER_3_CALLBACK_FUN_NUM ) {
            return -2;
        }
#if ( MCAL_TIMER_3_CALLBACK_FUN_NUM > 0)
        Timer3CallBackFunArray[ucCallbackIdx] = CB;
#endif
    }

    return 0;
}

/*******************************************************************************
Name            : McalTimer_PwmChannelCfg
Parameters(in)  : eChannel:定时器PWM通道序号
                  usDuty:Pwm占空比
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 设置指定定时器PWM占空比
|******************************************************************************/
int32_t McalTimer_PwmChannelCfg( eMcalTimerPwm_e eChannel, uint16_t usDuty )
{
    static uint16_t s_usTimerLedDuty = 0;
    static uint16_t s_usTimerBoostDuty = 0;
    static uint16_t s_usTimerStimOffDuty = 0;

    if ( ( eChannel < eTimerPwmLed ) || ( eChannel >= eTimerPwmChannelMax ) ) {
        return -1;
    }


    return 0;
}
