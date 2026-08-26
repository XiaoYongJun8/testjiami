/**
  ==============================================================================
  * @file    crc.c
  * @author  麦豆健康
  * @brief   软件产生随机数
  *
  ==============================================================================
*/

#include "random.h"
#include "stdlib.h"


/*随机数种子，在滴答定时器里，每一个滴答周期，增加1*/
static uint32_t srand_seed = 0;

/**
 * @brief			随机数种子加1
 * @param
 * @retval
 */
void Srand_Seed_Inc( void )
{
    srand_seed++;
}

/**
 * @brief			获取随机数种子
 * @param
 * @retval			随机数
 */
uint32_t Get_Seed( void )
{
    srand( srand_seed );
    return rand();
}

