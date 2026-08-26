/**
  ==============================================================================
  * @file    watchdog.c
  * @author  麦豆健康
  * @brief   独立看门狗
  *
  ==============================================================================
*/

#include "watchdog.h"


/**
 * @brief			独立看门狗初始化，当重载值设为2500，分频系数设为FWDGT_PSC_DIV16，看门狗超时时间为1秒
 * @param			看门狗重载值
 * @param			看门狗时钟分频系数
 * @retval
 */
void WatchDog_Init( uint16_t reload_value, uint8_t prescaler_div )
{
    rcu_osci_on( RCU_IRC40K );									/*使能内部IRC40K时钟 */
    while( SUCCESS != rcu_osci_stab_wait( RCU_IRC40K ) );   		/*等待40K时钟稳定*/
    fwdgt_write_enable();										/*使能寄存器写入*/
    fwdgt_config( reload_value, prescaler_div );            		/* 40K/64 = 625Hz,t = 1/625 *2500 = 4s; 4S超时 */
    fwdgt_write_disable();
    fwdgt_enable();
}



/**
 * @brief			独立看门狗喂狗
 * @param
 * @retval
 */
void WatchDog_Feed( void )
{
    fwdgt_write_enable();				/*使能写入*/
    fwdgt_counter_reload();				/*喂狗*/
}

