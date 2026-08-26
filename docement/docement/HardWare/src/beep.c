/**
  ==============================================================================
  * @file    beep.c
  * @author  麦豆健康
  * @brief   蜂鸣器控制(4K方波)
  *
  ==============================================================================
*/

#include "beep.h"


#define BEEP_CLK	RCU_GPIOB			/*蜂鸣器引脚时钟*/
#define BEEP_PORT	GPIOB				/*蜂鸣器引脚端口*/
#define BEEP_PIN	GPIO_PIN_12			/*蜂鸣器引脚号*/


#define	BEEP_TIMER		TIMER5			/*定时器*/
#define BEEP_TIMER_CLK	RCU_TIMER5		/*时钟*/
#define BEEP_TIMER_IRQ	TIMER5_IRQn		/*中断*/


void TIMER5_IRQHandler( void )
{
    if( SET == timer_interrupt_flag_get( BEEP_TIMER, TIMER_INT_FLAG_UP ) )
    {
        timer_interrupt_flag_clear( BEEP_TIMER, TIMER_INT_FLAG_UP );
        gpio_bit_write( BEEP_PORT, BEEP_PIN, ( bit_status )( 1 - gpio_input_bit_get( BEEP_PORT, BEEP_PIN ) ) );
    }
}


/**
 * @brief			初始化无源蜂鸣器定时器参数
 * @param
 * @retval
 */
void Beep_Init( void )
{

    timer_parameter_struct timer_initpara;

    rcu_periph_clock_enable( BEEP_TIMER_CLK );

    timer_deinit( BEEP_TIMER );

    timer_initpara.prescaler         = 1;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 7499;
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init( BEEP_TIMER, &timer_initpara );

    timer_interrupt_flag_clear( BEEP_TIMER, TIMER_INT_UP );			/*初始化时需要清空对应的中断标志位,否则会进一次中断*/

    timer_interrupt_enable( BEEP_TIMER, TIMER_INT_UP );				/*定时器计数溢出中断源TIMER_INT_UP，中断服务函数TIMERx_IRQHandler*/

    nvic_irq_enable( BEEP_TIMER_IRQ, 5, 0 );

    timer_disable( BEEP_TIMER );


    rcu_periph_clock_enable( BEEP_CLK );
    gpio_init( BEEP_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, BEEP_PIN );
    gpio_bit_write( BEEP_PORT, BEEP_PIN, RESET );
}


/**
 * @brief			打开蜂鸣器,高电平有效
 * @param
 * @retval
 */
void Beep_On( void )
{
    timer_enable( BEEP_TIMER );
}


/**
 * @brief			关闭蜂鸣器
 * @param
 * @retval
 */
void Beep_Off( void )
{
    timer_disable( BEEP_TIMER );
    gpio_bit_write( BEEP_PORT, BEEP_PIN, RESET );
}


