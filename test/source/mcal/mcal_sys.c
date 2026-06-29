/*******************************************************************************
|  File Name:  mcal_sys.c
|  Description:  Implementation of the system management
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
#include "mcal_sys.h"
#include "utils_log.h"

#include "gd32f30x.h"
#include "FreeRTOS.h"
#include "cmsis_os2.h"
#include "SEGGER_RTT.h"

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
/* us延时倍乘数 */
static float s_fUnitOfUs = 0;
/* ms延时倍乘数,在os下,代表每个节拍的ms数 */
static uint16_t s_usUnitOfMs = 0;			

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
Name            : DriverSys_LogWrite
Parameters(in)  : pucData:日志数据指针
                  ulDataLen:日志数据长度
Parameters(out) : None
Return value    : None
Description     : 驱动层系统日志输出接口
|******************************************************************************/
static void McalSys_LogWrite( uint8_t* pucData, uint32_t ulDataLen )
{
    SEGGER_RTT_Write( 0, pucData, ulDataLen );
}

/*******************************************************************************
Name            : McalSys_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 最小系统初始化
|******************************************************************************/
void McalSys_Init( void )
{
    /* 中断到来之前必须正确设置向量表 */
    nvic_vector_table_set ( NVIC_VECTTAB_FLASH, 0 );
    
    s_fUnitOfUs = ( float ) SystemCoreClock / 1000000.0f;
    /* 代表OS可以延时的最少单位 */
    s_usUnitOfMs = 1000 / configTICK_RATE_HZ;					
    SysTick_Config( SystemCoreClock / 1000U );
    NVIC_SetPriority( SysTick_IRQn, 0x00U );
    
    SEGGER_RTT_Init();
    UtilsLog_Init( McalSys_LogWrite );
}

/*******************************************************************************
Name            : McalSys_DelayMs
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 系统软件毫秒延时
|******************************************************************************/
void McalSys_DelayMs( uint16_t usTimeMs )
{
    /* RTOS系统已经运行 */
    if ( osKernelGetState() != osKernelInactive ) {
        /* 延时的时间大于OS的最少时间周期 */
        if ( usTimeMs >= s_usUnitOfMs ) {
            /* RTOS延时 */
            osDelay ( usTimeMs / s_usUnitOfMs );	 				
        }
        /* OS已经无法提供这么小的延时了,采用普通方式延时 */
        usTimeMs %= s_usUnitOfMs;									
    }
    
    /* 普通方式延时 */
    McalSys_DelayUs ( ( uint32_t ) ( usTimeMs * 1000 ) );			
}

/*******************************************************************************
Name            : McalSys_DelayUs
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 系统软件微秒延时
|******************************************************************************/
void McalSys_DelayUs( uint16_t usTimeUs )
{
    uint32_t ulTicksTarget;
    uint32_t ulTicksLast;
    uint32_t ulTicksNow;
    uint32_t ulTicksCnt = 0;
    uint32_t ulTicksReload;
    
    /* LOAD的值 */
    ulTicksReload = SysTick->LOAD;
    /* 需要的节拍数 */
    ulTicksTarget = (uint32_t)( usTimeUs * s_fUnitOfUs * 1.0f );
    /* 刚进入时的计数器值 */
    ulTicksLast = SysTick->VAL;        						
    
    while ( 1 ) {
        ulTicksNow = SysTick->VAL;
        if ( ulTicksNow != ulTicksLast ) {
            if ( ulTicksNow < ulTicksLast ) {
                /* 这里注意一下SYSTICK是一个递减的计数器就可以了 */
                ulTicksCnt += ulTicksLast - ulTicksNow;					
            } else {
                ulTicksCnt += ulTicksReload - ulTicksNow + ulTicksLast;
            }
            ulTicksLast = ulTicksNow;
            if ( ulTicksCnt >= ulTicksTarget ) {
                /* 时间超过/等于要延迟的时间,则退出 */
                break;									
            }
        }
    }
}

/*******************************************************************************
Name            : McalSys_Reset
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 系统复位
|******************************************************************************/
void McalSys_Reset( void )
{
    __disable_irq();
    NVIC_SystemReset();
}

/*******************************************************************************
Name            : McalSys_ResetSource
Parameters(in)  : None
Parameters(out) : None
Return value    : 系统复位源
Description     : 获取系统复位源
|******************************************************************************/
eMcalResetSource_e McalSys_ResetSource( void )
{
    if ( rcu_flag_get( RCU_FLAG_EPRST ) ) {
        return eMcalResetByExternal;
    }
    
    if ( rcu_flag_get( RCU_FLAG_PORRST ) ) {
        return eMcalResetByPOR;
    }
    
    if ( rcu_flag_get( RCU_FLAG_SWRST ) ) {
        return eMcalResetBySoftware;
    }
    
    if ( rcu_flag_get( RCU_FLAG_FWDGTRST ) ) {
        return eMcalResetByWdog;
    }
    
    if ( rcu_flag_get( RCU_FLAG_WWDGTRST ) ) {
        return eMcalResetByWdog;
    }
    
    if ( rcu_flag_get( RCU_FLAG_LPRST ) ) {
        return eMcalResetByBOR;
    } else {
        return eMcalResetUnknow;
    }
}

/*******************************************************************************
Name            : McalSys_IntoPowerLess
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 系统进入低功耗
|******************************************************************************/
void McalSys_IntoPowerLess( void )
{
    __WFI();
}
