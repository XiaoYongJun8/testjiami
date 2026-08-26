/**
  ==============================================================================
  * @file    vector.c
  * @author  麦豆健康
  * @brief   中断向量表重设，用于IAP功能
  *
  ==============================================================================
*/

#include "vector.h"


/**
 * @brief			重新设置中断向量表地址
 * @param			向量偏移量
 * @retval
 */
void GD_Set_Vector( uint32_t offset )
{
    nvic_vector_table_set ( NVIC_VECTTAB_FLASH, offset );
}
