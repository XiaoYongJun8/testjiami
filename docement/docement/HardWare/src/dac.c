/**
  ==============================================================================
  * @file    dac.c
  * @author  麦豆健康
  * @brief   DAC输出,数字量转化为模拟量
  *
  ==============================================================================
*/

#include "dac.h"


/**
 * @brief			GD32芯片片上DAC通道初始化
 * @param
 * @retval
 */
void Dac_Init( void )
{

    rcu_periph_clock_enable( RCU_GPIOA );												/*使能时钟*/
    rcu_periph_clock_enable( RCU_DAC );
    /*************************************************/
    gpio_init( GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_5 );					/*配置引脚*/
    /*************************************************/
    dac_deinit( DAC0 );																	/*失能DAC*/
    /*************************************************/
    dac_trigger_disable( DAC0, DAC_OUT1 );												/*失能触发*/
    /*************************************************/
    dac_concurrent_disable( DAC0 );														/*DAC非并发模式*/
    /*************************************************/
    dac_output_buffer_enable( DAC0, DAC_OUT1 );											/*使能DAC缓冲*/
    /*************************************************/
    dac_enable( DAC0, DAC_OUT1 );														/*使能DAC通道*/
    Dac_Ch1_Output( 0 );
}


/**
 * @brief			GD32芯片片上DAC通道1数据输出
 * @param
 * @retval
 */
void Dac_Ch1_Output( uint16_t data )
{
    dac_data_set( DAC0, DAC_OUT1, DAC_ALIGN_12B_R, data );
}
