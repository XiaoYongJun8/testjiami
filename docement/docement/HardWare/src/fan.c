/**
  ==============================================================================
  * @file    fan.c
  * @author  麦豆健康
  * @brief   风扇控制
  *
  ==============================================================================
*/


#include "fan.h"

#define FAN_SCR_A_CLK		RCU_GPIOC			/*可控硅风扇A引脚时钟*/
#define FAN_SCR_A_PORT		GPIOC				/*可控硅风扇A引脚端口*/
#define FAN_SCR_A_PIN		GPIO_PIN_15			/*可控硅风扇A引脚号*/

#define FAN_SCR_B_CLK		RCU_GPIOC			/*可控硅风扇B引脚时钟*/
#define FAN_SCR_B_PORT		GPIOC				/*可控硅风扇B引脚端口*/
#define FAN_SCR_B_PIN		GPIO_PIN_14			/*可控硅风扇B引脚号*/

#define FAN_COIL_A_CLK		RCU_GPIOA			/*线圈风扇A引脚时钟*/
#define FAN_COIL_A_PORT		GPIOA				/*线圈风扇A引脚端口*/
#define FAN_COIL_A_PIN		GPIO_PIN_12			/*线圈风扇A引脚号*/

#define FAN_COIL_B_CLK		RCU_GPIOA			/*线圈风扇B引脚时钟*/
#define FAN_COIL_B_PORT		GPIOA				/*线圈风扇B引脚端口*/
#define FAN_COIL_B_PIN		GPIO_PIN_11			/*线圈风扇B引脚号*/

#define FAN_HV_POWER_CLK	RCU_GPIOB			/*高压电源风扇引脚时钟*/
#define FAN_HV_POWER_PORT	GPIOB				/*高压电源风扇引脚端口*/
#define FAN_HV_POWER_PIN	GPIO_PIN_13			/*高压电源风扇引脚号*/



/**
 * @brief			风扇控制引脚初始化
 * @param
 * @retval
 */
void Fan_Init( void )
{
    rcu_periph_clock_enable( FAN_SCR_A_CLK );
    rcu_periph_clock_enable( FAN_SCR_B_CLK );
    rcu_periph_clock_enable( FAN_COIL_A_CLK );
    rcu_periph_clock_enable( FAN_COIL_B_CLK );
    rcu_periph_clock_enable( FAN_HV_POWER_CLK );

    gpio_init( FAN_SCR_A_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, FAN_SCR_A_PIN );
    gpio_init( FAN_SCR_B_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, FAN_SCR_B_PIN );
    gpio_init( FAN_COIL_A_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, FAN_COIL_A_PIN );
    gpio_init( FAN_COIL_B_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, FAN_COIL_B_PIN );
    gpio_init( FAN_HV_POWER_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, FAN_HV_POWER_PIN );


    gpio_bit_write( FAN_SCR_A_PORT, FAN_SCR_A_PIN, RESET );
    gpio_bit_write( FAN_SCR_B_PORT, FAN_SCR_B_PIN, RESET );
    gpio_bit_write( FAN_COIL_A_PORT, FAN_COIL_A_PIN, RESET );
    gpio_bit_write( FAN_COIL_B_PORT, FAN_COIL_B_PIN, RESET );
    gpio_bit_write( FAN_HV_POWER_PORT, FAN_HV_POWER_PIN, RESET );
}

/**
 * @brief			打开风扇,高电平有效
 * @param			风扇索引
 * @retval
 */
void Fan_On( uint8_t fan_index )
{
    switch( fan_index )
    {
        case FAN_SCR_A:
            gpio_bit_write( FAN_SCR_A_PORT, FAN_SCR_A_PIN, SET );
            break;

        case FAN_SCR_B:
            gpio_bit_write( FAN_SCR_B_PORT, FAN_SCR_B_PIN, SET );
            break;

        case FAN_COIL_A:
            gpio_bit_write( FAN_COIL_A_PORT, FAN_COIL_A_PIN, SET );
            break;

        case FAN_COIL_B:
            gpio_bit_write( FAN_COIL_B_PORT, FAN_COIL_B_PIN, SET );
            break;

        case FAN_HV_POWER:
            gpio_bit_write( FAN_HV_POWER_PORT, FAN_HV_POWER_PIN, SET );
            break;

        default:
            break;
    }
}

/**
 * @brief			关闭风扇
 * @param			风扇索引
 * @retval
 */
void Fan_Off( uint8_t fan_index )
{
    switch( fan_index )
    {
        case FAN_SCR_A:
            gpio_bit_write( FAN_SCR_A_PORT, FAN_SCR_A_PIN, RESET );
            break;

        case FAN_SCR_B:
            gpio_bit_write( FAN_SCR_B_PORT, FAN_SCR_B_PIN, RESET );
            break;

        case FAN_COIL_A:
            gpio_bit_write( FAN_COIL_A_PORT, FAN_COIL_A_PIN, RESET );
            break;

        case FAN_COIL_B:
            gpio_bit_write( FAN_COIL_B_PORT, FAN_COIL_B_PIN, RESET );
            break;

        case FAN_HV_POWER:
            gpio_bit_write( FAN_HV_POWER_PORT, FAN_HV_POWER_PIN, RESET );
            break;

        default:
            break;
    }
}




