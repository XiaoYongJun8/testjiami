/**
  ==============================================================================
  * @file    clock.c
  * @author  麦豆健康
  * @brief   系统时钟相关函数
  *
  ==============================================================================
*/

#include "clock.h"
#include "debug.h"



/**
 * @brief			读取系统相关时钟(计算值,非真实值)
 * @param
 * @retval
 */
void Get_SysClock( void )
{
#ifdef DEBUG
    Debug_Printf( "sysclock is %ld\r\n", rcu_clock_freq_get( CK_SYS ) );
    Debug_Printf( "ahbclock is %ld\r\n", rcu_clock_freq_get( CK_AHB ) );
    Debug_Printf( "ahb1clock is %ld\r\n", rcu_clock_freq_get( CK_APB1 ) );
    Debug_Printf( "ahb2lock is %ld\r\n", rcu_clock_freq_get( CK_APB2 ) );
#endif
}
