/*******************************************************************************
|  File Name:  mcal_pwm.c
|  Description:  Implementation of the pwm management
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
#include "mcal_pwm.h"
#include "mcal_irq.h"
#include "mcal_timer.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

#define MCAL_PWM_TMAX_SET( MaxVal ) 

#define MCAL_PWM4_TCMP_SET( CmpVal ) 
#define MCAL_PWM5_TCMP_SET( CmpVal ) 
#define MCAL_PWM6_TCMP_SET( CmpVal ) 
#define MCAL_PWM7_TCMP_SET( CmpVal ) 
#define MCAL_PWM8_TCMP_SET( CmpVal ) 
#define MCAL_PWM9_TCMP_SET( CmpVal ) 

#define MCAL_PWM_POLAR_HIGH( Channel )   
#define MCAL_PWM_POLAR_LOW( Channel )      

#define MCAL_PWM_ENABLE( Channel )      
#define MCAL_PWM_DISABLE( Channel )     

#define MCAL_PWM_GET_IRQ_FLAG()   
#define MCAL_PWM_IRQ_FLAG_CLEAN() 
#define MCAL_PWM_IRQ_ENABLE()     

#define MCAL_PWM_STIM_CHANNEL  

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eStimChannelLeft = 0,
    eStimChannelRight1,
    eStimChannelRight2,
} eStimPwmChannel_e;

typedef enum {
    eStimContinueMode = 0,
    eStimCountMode
} eStimPwmMode_e;

typedef enum {
    ePwmCountIdle = 0,
    ePwmCountStart,
    ePwmCountEnd
} eStimPwmCountState_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    uint16_t usTcmp[3];
    uint16_t usTmax;
    uint16_t usCount;
    uint16_t usCmpCount;
    uint16_t usCfgCount;
    uint8_t ucMode;
    uint8_t ucRuningMode;
    uint8_t ucRuning;
    uint8_t ucFreqChange;
    uint8_t ucDoPwmOnce;
} xStimPwm_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static volatile uint8_t s_ucPwmOutput = true;
static volatile xStimPwm_t s_xPwmHandle = { 0 };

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
Name            : UserPwm_OutputHandle
Parameters(in)  : bAble:输出控制参数
Parameters(out) : None
Return value    : None
Description     : 控制PWM输出
|******************************************************************************/
static inline void McalPwm_OutputHandle( bool bAble )
{

}

/*******************************************************************************
Name            : McalPwm_IRQHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : PWM中断回调，配合PWM定时中断回调实现低频软件控制波形输出处理
|******************************************************************************/
static void McalPwm_IRQHandler( void )
{
    /* 每一帧PWM结束会进这个中断,PWM不开也有中断，诡异的外设无法停止 */
    if( 1 ) {

        if ( s_xPwmHandle.ucFreqChange && s_xPwmHandle.ucRuning ) {
            s_xPwmHandle.ucFreqChange = false;

            if ( s_xPwmHandle.ucRuningMode != s_xPwmHandle.ucMode ) {
                s_xPwmHandle.ucRuningMode = s_xPwmHandle.ucMode;
                if ( s_xPwmHandle.ucRuningMode == eStimCountMode ) {
                    /* 硬件控制每一帧结束不会关闭PWM，软件控制每一帧结束会关闭PWM，
                     * 故硬件切软件要关闭PWM同时更新计数比较值并清除软件计数值，
                     * 软件控制每一帧结束会关闭PWM，故软件切硬件要重启PWM */
                    s_xPwmHandle.usCmpCount = s_xPwmHandle.usCfgCount;
                    s_xPwmHandle.usCount = 0;
                    McalPwm_OutputHandle( false );
                }
            }
        }

        if ( ( s_xPwmHandle.ucRuningMode == eStimCountMode ) && s_xPwmHandle.ucRuning ) {
            if ( s_xPwmHandle.ucDoPwmOnce == ePwmCountStart ) {
                s_xPwmHandle.ucDoPwmOnce = ePwmCountEnd;
                McalPwm_OutputHandle( true );
            } else if ( s_xPwmHandle.ucDoPwmOnce == ePwmCountEnd ) {
                s_xPwmHandle.ucDoPwmOnce = ePwmCountIdle;
                McalPwm_OutputHandle( false );
            }
        } else if ( ( s_xPwmHandle.ucRuningMode == eStimContinueMode ) && s_xPwmHandle.ucRuning ) {
            McalPwm_OutputHandle( true );
        } else {
            McalPwm_OutputHandle( false );
        }
    }
}

/*******************************************************************************
Name            : McalPwm_TimerIRQHandler
Parameters(in)  : Arg:参数指针
Parameters(out) : None
Return value    : None
Description     : PWM定时中断回调，配合PWM中断实现低频软件控制波形输出处理
|******************************************************************************/
static void McalPwm_TimerIRQHandler( void* Arg )
{
    if ( ( s_xPwmHandle.ucRuningMode == eStimCountMode ) && s_xPwmHandle.ucRuning ) {
        if ( ++s_xPwmHandle.usCount >= s_xPwmHandle.usCmpCount ) {
            s_xPwmHandle.usCount = 0;
            s_xPwmHandle.usCmpCount = s_xPwmHandle.usCfgCount;
            s_xPwmHandle.ucDoPwmOnce = ePwmCountStart;
        }
    }
}


/*******************************************************************************
Name            : McalPwm_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化电刺激桥臂控制PWM
|******************************************************************************/
void McalPwm_Init( void )
{
    McalIrq_Config( eMcalPwmIrq, true );
    McalIrq_CallbackRegistered( eMcalPwmIrq, McalPwm_IRQHandler );
    McalTimer_CallbackRegistered( eTimerIndex1, McalPwm_TimerIRQHandler, 1 );
}

/*******************************************************************************
Name            : McalPwm_StimStart
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激桥臂控制PWM控制开启
|******************************************************************************/
void McalPwm_StimStart( void )
{
    if ( s_xPwmHandle.ucRuning == false ) {
        if ( s_xPwmHandle.ucRuningMode == eStimCountMode ) {
            s_xPwmHandle.usCount = 0;
            s_xPwmHandle.usCmpCount = s_xPwmHandle.usCfgCount;
        }
        /* 置位标志即可，中断里会开启PWM输出 */
        s_xPwmHandle.ucRuning = true;
    }
}

/*******************************************************************************
Name            : McalPwm_StimStop
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 电刺激桥臂控制PWM控制关闭
|******************************************************************************/
void McalPwm_StimStop( void )
{
    if ( s_xPwmHandle.ucRuning ) {
        /* 清除标志即可，中断里会停止PWM输出 */
        s_xPwmHandle.ucRuning = false;
    }
}

/*******************************************************************************
Name            : McalPwm_OutputSet
Parameters(in)  : bEnable:桥臂输出控制参数
Parameters(out) : None
Return value    : None
Description     : 电刺激桥臂控制PWM输出控制，只控制输出，不打断控制时序逻辑
|******************************************************************************/
void McalPwm_OutputSet( bool bEnable )
{
    s_ucPwmOutput = bEnable;
}

/*******************************************************************************
Name            : McalPwm_StimChannelCfg
Parameters(in)  : usFreq:PWM频率参数
                  usPulseWidthUs:PWM脉宽参数
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 电刺激桥臂控制PWM参数设置
|******************************************************************************/
int32_t McalPwm_StimChannelCfg( uint16_t usFreq, uint16_t usPulseWidthUs )
{
    int32_t siRet = 0;
    uint32_t temp = 0;

    if ( usPulseWidthUs < 10) {
        siRet = -2;
    } else {
        if ( usFreq < 100 ) {
            s_xPwmHandle.ucMode = eStimCountMode;
            s_xPwmHandle.usTmax = MCAL_PWM_SRC_CLK / 500;
            s_xPwmHandle.usCfgCount = 1000 * 10 / usFreq - 2;
        } else {
            s_xPwmHandle.ucMode = eStimContinueMode;
            s_xPwmHandle.usTmax = MCAL_PWM_SRC_CLK * 10 / usFreq;
        }

        s_xPwmHandle.usTcmp[eStimChannelLeft] = s_xPwmHandle.usTmax - usPulseWidthUs * 4 / 10;
        s_xPwmHandle.usTcmp[eStimChannelRight1] = s_xPwmHandle.usTmax - usPulseWidthUs * 2 * 4 / 10;
        s_xPwmHandle.usTcmp[eStimChannelRight2] = s_xPwmHandle.usTmax - usPulseWidthUs * 3 * 4 / 10;
        if ( s_xPwmHandle.ucRuning ) {
            s_xPwmHandle.ucFreqChange = true;
        } else {
            s_xPwmHandle.ucRuningMode = s_xPwmHandle.ucMode;
        }
    }

    return siRet;
}
