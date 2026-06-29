/*******************************************************************************
|  File Name:  app_fan.c
|  Description:  Implementation of the fan control application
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
| 2026-06-25    01.00.00     CM        Creation
|
|******************************************************************************/

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <string.h>
#include "driver_gpio.h"
#include "utils_log.h"
#include "app_fan.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* 堵转检测所需连续无脉冲周期数 避免单次误判 */
#define APP_FAN_STALL_CHECK_COUNT           (3U)

//#define APP_FAN_DEBUG
#ifdef APP_FAN_DEBUG
#define AppFan_Print                       UTILS_LOG_DEBUG
#else
#define AppFan_Print(...)
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    /* 工作状态 */
    eFanJob_e eJob;
    /* 工作结果 */
    eFanJobResult_e eJobResult;
    /* 目标转速百分比 0~100 */
    uint8_t ucTargetSpeed;
    /* 当前转速百分比 */
    uint8_t ucCurrentSpeed;
    /* 堵转检测超时时间 单位：100ms */
    uint8_t ucStallTimeout;
    /* 堵转连续无脉冲计数 */
    uint8_t ucStallCheckCount;
    /* 距上次测速脉冲经过的100ms周期数 */
    uint8_t ucTachIdleCount;
    /* 允许自动重启次数 */
    uint8_t ucRetryTimes;
    /* 已重试次数 */
    uint8_t ucRetryCount;
    /* 重启延迟时间 单位：100ms */
    uint8_t ucRetryDelay;
    /* 重启延迟计数器 */
    uint8_t ucRetryDelayCount;
    /* 测速脉冲触发标志 由中断置位 100ms任务中消费 */
    bool bTachPulseReceived;
} xFanInstance_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static xFanInstance_t s_xFanInstance;

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static void AppFan_MotorControl( uint8_t ucSpeed );
static bool AppFan_IsStallDetected( void );

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : AppFan_MotorControl
Parameters(in)  : ucSpeed: 目标转速百分比 0~100
Parameters(out) : None
Return value    : None
Description     : 风扇电机PWM控制函数 通过GPIO宏控制PWM输出
|******************************************************************************/
static void AppFan_MotorControl( uint8_t ucSpeed )
{
    if( ucSpeed > 0U ) {
        MCAL_GPIO_APP_FAN_PWM_SET( ucSpeed );
        MCAL_GPIO_APP_FAN_ENABLE();
    } else {
        MCAL_GPIO_APP_FAN_DISABLE();
    }
}

/*******************************************************************************
Name            : AppFan_IsStallDetected
Parameters(in)  : None
Parameters(out) : None
Return value    : true-检测到堵转 false-未检测到堵转
Description     : 风扇堵转检测函数 通过测速脉冲超时判断
|******************************************************************************/
static bool AppFan_IsStallDetected( void )
{
    bool bStall = false;

    /*
     * 堵转判定原理（四线风扇）：
     *
     * 四线风扇的Tach（测速）引脚在风扇旋转时输出脉冲信号
     * 每个脉冲表示风扇转过一定角度（通常每转输出2个脉冲）
     * 当风扇正常转动时 Tach引脚会持续产生脉冲
     * 如果风扇堵转 叶片停转 Tach引脚不再输出脉冲
     *
     * 检测方式：
     * 在Tach引脚的GPIO中断中调用AppFan_TachInterruptHandler()
     * 该函数记录脉冲到达并重置ucTachIdleCount
     * 在每个100ms周期中检查ucTachIdleCount是否超过ucStallTimeout
     *
     * 防误判机制：连续多次超过超时 才确认堵转
     */

    /* 检查测速脉冲是否在超时时间内到达 */
    if( false == s_xFanInstance.bTachPulseReceived ) {
        /* 本次100ms周期内无脉冲到来 累计空闲计数 */
        s_xFanInstance.ucTachIdleCount++;

        /*
         * 空闲计数超过超时阈值 说明风扇已停止转动
         * 连续多次超过阈值才确认堵转 避免启动瞬间误判
         */
        if( s_xFanInstance.ucTachIdleCount >= s_xFanInstance.ucStallTimeout ) {
            s_xFanInstance.ucStallCheckCount++;

            if( s_xFanInstance.ucStallCheckCount >= APP_FAN_STALL_CHECK_COUNT ) {
                bStall = true;
                AppFan_Print( "Fan stall detected! idle:%d timeout:%d",
                             s_xFanInstance.ucTachIdleCount,
                             s_xFanInstance.ucStallTimeout );
            }
        }
    } else {
        /* 本周期内有脉冲到达 风扇正常转动 清零所有计数 */
        s_xFanInstance.ucTachIdleCount = 0U;
        s_xFanInstance.ucStallCheckCount = 0U;
    }

    /* 消费脉冲标志 准备下一个周期 */
    s_xFanInstance.bTachPulseReceived = false;

    return bStall;
}

/*******************************************************************************
Name            : AppFan_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 风扇模块初始化函数
|******************************************************************************/
void AppFan_Init( void )
{
    memset( &s_xFanInstance, 0, sizeof( s_xFanInstance ) );
    s_xFanInstance.eJob = eFanJobIdle;
    s_xFanInstance.eJobResult = eFanJobOK;

    /* 初始化关闭风扇输出 */
    AppFan_MotorControl( 0U );

    AppFan_Print( "Fan module initialized" );
}

/*******************************************************************************
Name            : AppFan_100MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 风扇100ms循环处理函数 包含转速控制和堵转保护
|******************************************************************************/
void AppFan_100MSFunction( void )
{
    if( eFanJobOK != s_xFanInstance.eJobResult ) {
        return;
    }

    switch( s_xFanInstance.eJob )
    {
        case eFanJobRunning:
        {
            AppFan_MotorControl( s_xFanInstance.ucTargetSpeed );
            s_xFanInstance.ucCurrentSpeed = s_xFanInstance.ucTargetSpeed;

            if( AppFan_IsStallDetected() ) {
                /* 检测到堵转 关闭风扇输出 */
                AppFan_MotorControl( 0U );
                s_xFanInstance.ucCurrentSpeed = 0U;

                if( s_xFanInstance.ucRetryCount < s_xFanInstance.ucRetryTimes ) {
                    s_xFanInstance.eJob = eFanJobStallRetry;
                    s_xFanInstance.ucRetryDelayCount = 0U;
                    AppFan_Print( "Fan stall! Retry %d/%d",
                                 s_xFanInstance.ucRetryCount + 1U,
                                 s_xFanInstance.ucRetryTimes );
                } else {
                    s_xFanInstance.eJob = eFanJobStallLocked;
                    s_xFanInstance.eJobResult = eFanJobFailed;
                    AppFan_Print( "Fan locked due to stall!" );
                }
            }
            break;
        }

        case eFanJobStallRetry:
        {
            s_xFanInstance.ucRetryDelayCount++;

            if( s_xFanInstance.ucRetryDelayCount >= s_xFanInstance.ucRetryDelay ) {
                /* 重置堵转检测计数 */
                s_xFanInstance.ucTachIdleCount = 0U;
                s_xFanInstance.ucStallCheckCount = 0U;
                s_xFanInstance.bTachPulseReceived = false;
                /* 增加重试计数 */
                s_xFanInstance.ucRetryCount++;
                /* 切换回运行状态 */
                s_xFanInstance.eJob = eFanJobRunning;
                AppFan_Print( "Fan retry start..." );
            }
            break;
        }

        case eFanJobStallLocked:
        {
            AppFan_MotorControl( 0U );
            s_xFanInstance.ucCurrentSpeed = 0U;
            break;
        }

        default:
        {
            /* eFanJobIdle：空闲状态 无操作 */
            break;
        }
    }
}

/*******************************************************************************
Name            : AppFan_SetSpeed
Parameters(in)  : ucSpeed: 目标转速百分比 0~100
Parameters(out) : None
Return value    : eAppFanOK-成功 其它-失败
Description     : 风扇转速设置函数
|******************************************************************************/
eAppFanRet_e AppFan_SetSpeed( uint8_t ucSpeed )
{
    if( ucSpeed > APP_FAN_SPEED_MAX ) {
        return eAppFanSpeedError;
    }

    if( eFanJobRunning != s_xFanInstance.eJob ) {
        return eAppFanRuningError;
    }

    s_xFanInstance.ucTargetSpeed = ucSpeed;

    AppFan_Print( "Fan speed set to %d%%", ucSpeed );

    return eAppFanOK;
}

/*******************************************************************************
Name            : AppFan_Start
Parameters(in)  : pxConfig: 风扇配置参数指针
Parameters(out) : None
Return value    : eAppFanOK-成功 其它-失败
Description     : 风扇启动函数 需传入配置参数
|******************************************************************************/
eAppFanRet_e AppFan_Start( xFanConfig_t *pxConfig )
{
    if( NULL == pxConfig ) {
        return eAppFanDeviceError;
    }

    if( eFanJobIdle != s_xFanInstance.eJob ) {
        return eAppFanRuningError;
    }

    /* 参数合法性校验 */
    if( pxConfig->ucTargetSpeed > APP_FAN_SPEED_MAX ) {
        return eAppFanSpeedError;
    }

    if( ( pxConfig->ucStallTimeout < APP_FAN_STALL_TIMEOUT_MIN ) ||
        ( pxConfig->ucStallTimeout > APP_FAN_STALL_TIMEOUT_MAX ) ) {
        return eAppFanStallTimeoutError;
    }

    if( pxConfig->ucRetryTimes > APP_FAN_RETRY_TIMES_MAX ) {
        return eAppFanRetryTimesError;
    }

    if( ( pxConfig->ucRetryDelay < APP_FAN_RETRY_DELAY_MIN ) ||
        ( pxConfig->ucRetryDelay > APP_FAN_RETRY_DELAY_MAX ) ) {
        return eAppFanRetryDelayError;
    }

    /* 应用配置 */
    s_xFanInstance.ucTargetSpeed = pxConfig->ucTargetSpeed;
    s_xFanInstance.ucCurrentSpeed = 0U;
    s_xFanInstance.ucStallTimeout = pxConfig->ucStallTimeout;
    s_xFanInstance.ucRetryTimes = pxConfig->ucRetryTimes;
    s_xFanInstance.ucRetryDelay = pxConfig->ucRetryDelay;
    s_xFanInstance.ucRetryCount = 0U;
    s_xFanInstance.ucRetryDelayCount = 0U;
    s_xFanInstance.ucTachIdleCount = 0U;
    s_xFanInstance.ucStallCheckCount = 0U;
    s_xFanInstance.bTachPulseReceived = false;

    s_xFanInstance.eJob = eFanJobRunning;
    s_xFanInstance.eJobResult = eFanJobOK;

    AppFan_Print( "Fan started speed:%d%% timeout:%d retry:%d delay:%d",
                  pxConfig->ucTargetSpeed,
                  pxConfig->ucStallTimeout,
                  pxConfig->ucRetryTimes,
                  pxConfig->ucRetryDelay );

    return eAppFanOK;
}

/*******************************************************************************
Name            : AppFan_Stop
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 风扇停止函数
|******************************************************************************/
void AppFan_Stop( void )
{
    AppFan_MotorControl( 0U );

    memset( &s_xFanInstance, 0, sizeof( s_xFanInstance ) );
    s_xFanInstance.eJob = eFanJobIdle;
    s_xFanInstance.eJobResult = eFanJobOK;

    AppFan_Print( "Fan stopped" );
}

/*******************************************************************************
Name            : AppFan_IfRunning
Parameters(in)  : None
Parameters(out) : None
Return value    : true-风扇运行中 false-风扇未运行
Description     : 风扇运行状态查询函数
|******************************************************************************/
bool AppFan_IfRunning( void )
{
    return ( eFanJobRunning == s_xFanInstance.eJob );
}

/*******************************************************************************
Name            : AppFan_GetStatus
Parameters(in)  : pxStatus: 状态信息输出指针
Parameters(out) : pxStatus指向的结构体将被填充
Return value    : None
Description     : 风扇状态获取函数
|******************************************************************************/
void AppFan_GetStatus( xFanStatus_t *pxStatus )
{
    if( NULL != pxStatus ) {
        pxStatus->ucCurrentSpeed = s_xFanInstance.ucCurrentSpeed;
        pxStatus->ucRetryCount = s_xFanInstance.ucRetryCount;
        pxStatus->bIsStall = ( eFanJobStallLocked == s_xFanInstance.eJob );
    }
}

/*******************************************************************************
Name            : AppFan_TachInterruptHandler
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 风扇测速引脚GPIO中断处理函数 由Tach引脚中断触发
                  每检测到一个脉冲 重置空闲计数 表示风扇正在转动
|******************************************************************************/
void AppFan_TachInterruptHandler( void )
{
    /*
     * 四线风扇Tach引脚特性说明：
     * 风扇每转一圈 Tach引脚通常输出2个脉冲
     * 每个脉冲表示风扇仍在转动 用于判断堵转
     *
     * 此函数应在Tach引脚的GPIO边沿中断（上升沿或下降沿）中调用
     * 例如在MCAL层的中断处理中：
     *
     * void EXTI_IRQHandler(void)
     * {
     *     if(RESET != exti_interrupt_flag_get(EXTI_GPIO_TACH_PIN))
     *     {
     *         AppFan_TachInterruptHandler();
     *         exti_interrupt_flag_clear(EXTI_GPIO_TACH_PIN);
     *     }
     * }
     */

    /* 标记本周期内收到了脉冲 供100ms任务消费 */
    s_xFanInstance.bTachPulseReceived = true;

    /* 复位空闲计数 防止超时误判 */
    s_xFanInstance.ucTachIdleCount = 0U;
}