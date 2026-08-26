/**
  ==============================================================================
  * @file    led.c
  * @author  麦豆健康
  * @brief   发光二极管控制
  *
  ==============================================================================
*/


#include "led.h"


#define LED_GREEN_CLK		RCU_GPIOA			/*绿色LED引脚时钟*/
#define LED_GREEN_PORT		GPIOA				/*绿色LED引脚端口*/
#define LED_GREEN_PIN		GPIO_PIN_8			/*绿色LED引脚号*/

#define LED_YELLOW_CLK		RCU_GPIOB			/*黄色LED引脚时钟*/
#define LED_YELLOW_PORT		GPIOB				/*黄色LED引脚端口*/
#define LED_YELLOW_PIN		GPIO_PIN_15			/*黄色LED引脚号*/



/**
 * @brief			LED引脚初始化
 * @param
 * @retval
 */
void Led_Init( void )
{
    rcu_periph_clock_enable( LED_GREEN_CLK );
    rcu_periph_clock_enable( LED_YELLOW_CLK );

    gpio_init( LED_GREEN_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LED_GREEN_PIN );
    gpio_init( LED_YELLOW_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LED_YELLOW_PIN );

    gpio_bit_write( LED_GREEN_PORT, LED_GREEN_PIN, SET );
    gpio_bit_write( LED_YELLOW_PORT, LED_YELLOW_PIN, SET );
}



/**
 * @brief			打开LED,低电平有效
 * @param			LED索引
 * @retval
 */
void Led_On( uint8_t led_index )
{
    switch( led_index )
    {
        case LED_GREEN:
            gpio_bit_write( LED_GREEN_PORT, LED_GREEN_PIN, RESET );
            break;

        case LED_YELLOW:
            gpio_bit_write( LED_YELLOW_PORT, LED_YELLOW_PIN, RESET );
            break;

        default:
            break;
    }
}

/**
 * @brief			关闭LED
 * @param			LED索引
 * @retval
 */
void Led_Off( uint8_t led_index )
{
    switch( led_index )
    {
        case LED_GREEN:
            gpio_bit_write( LED_GREEN_PORT, LED_GREEN_PIN, SET );
            break;

        case LED_YELLOW:
            gpio_bit_write( LED_YELLOW_PORT, LED_YELLOW_PIN, SET );
            break;

        default:
            break;
    }
}


/**
 * @brief			翻转LED
 * @param			LED索引
 * @retval
 */
void Led_Toggle( uint8_t led_index )
{
    switch( led_index )
    {
        case LED_GREEN:
            gpio_bit_write( LED_GREEN_PORT, LED_GREEN_PIN, ( bit_status )( 1 - gpio_input_bit_get( LED_GREEN_PORT, LED_GREEN_PIN ) ) );
            break;

        case LED_YELLOW:
            gpio_bit_write( LED_YELLOW_PORT, LED_YELLOW_PIN, ( bit_status )( 1 - gpio_input_bit_get( LED_YELLOW_PORT, LED_YELLOW_PIN ) ) );
            break;

        default:
            break;
    }
}





