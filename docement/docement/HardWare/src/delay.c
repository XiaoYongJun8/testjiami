/**
  ==============================================================================
  * @file    delay.c
  * @author  麦豆健康
  * @brief   延迟功能
  *
  ==============================================================================
*/



#include "delay.h"
#include "FreeRTOSConfig.h"
#include "FreeRTOS.h"
#include "cmsis_os2.h"

static float fac_us = 0;			/*us延时倍乘数*/
static uint16_t fac_ms = 0;			/*ms延时倍乘数,在os下,代表每个节拍的ms数*/


/**
 * @brief			初始化延迟函数
 * @param
 * @retval
 */
void Delay_Init ( void )
{
    fac_us = ( float ) SystemCoreClock / 1000000.0f;
    fac_ms = 1000 / configTICK_RATE_HZ;					/*代表OS可以延时的最少单位*/
    SysTick_Config( SystemCoreClock / 1000U );
    NVIC_SetPriority( SysTick_IRQn, 0x00U );
}


/**
 * @brief			延时nus
 * @param			要延时的us数,nus:0~190887435(最大值即2^32/fac_us@fac_us=22.5)
 * @retval
 */
void Delay_Us ( uint32_t nus )
{
    uint32_t ticks;
    uint32_t told, tnow, tcnt = 0;
    uint32_t reload = SysTick->LOAD;					/*LOAD的值*/
    ticks = ( uint32_t ) ( nus * fac_us * 1.0f ); 		/*需要的节拍数*/
    told = SysTick->VAL;        						/*刚进入时的计数器值*/
    while ( 1 )
    {
        tnow = SysTick->VAL;
        if ( tnow != told )
        {
            if ( tnow < told )
            {
                tcnt += told - tnow;					/*这里注意一下SYSTICK是一个递减的计数器就可以了*/
            }
            else
            {
                tcnt += reload - tnow + told;
            }
            told = tnow;
            if ( tcnt >= ticks )
            {
                break;									/*时间超过/等于要延迟的时间,则退出*/
            }
        }
    };
}


/**
 * @brief			延时nms,会引起任务调度
 * @param			要延时的ms数
 *					nms:0~65535
 * @retval
 */
void Delay_Ms ( uint32_t nms )
{
    if ( osKernelGetState() != osKernelInactive ) 		/*系统已经运行*/
    {
        if ( nms >= fac_ms )							/*延时的时间大于OS的最少时间周期*/
        {
            osDelay ( nms / fac_ms );	 				/*FreeRTOS延时*/
        }
        nms %= fac_ms;									/*OS已经无法提供这么小的延时了,采用普通方式延时*/
    }
    Delay_Us ( ( uint32_t ) ( nms * 1000 ) );			/*普通方式延时*/
}


/**
 * @brief			延时nms,不会引起任务调度
 * @param			nms:要延时的ms数
 * @retval
 */
void Delay_Xms ( uint32_t nms )
{
    uint32_t i;
    for ( i = 0; i < nms; i++ )
    {
        Delay_Us ( 1000 );
    }
}

