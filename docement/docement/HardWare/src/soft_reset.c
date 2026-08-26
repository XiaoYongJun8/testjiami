/**
  ==============================================================================
  * @file    soft_reset.c
  * @author  麦豆健康
  * @brief   单片机软复位
  *
  ==============================================================================
*/

#include "soft_reset.h"


/**
 * @brief			单片机软复位
 * @param
 * @retval
 */
void GD_SoftReset( void )
{
    __disable_irq();
    NVIC_SystemReset();
}
