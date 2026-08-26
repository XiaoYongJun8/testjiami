/**
  ==============================================================================
  * @file    debug.c
  * @author  麦豆健康
  * @brief   利用SEGGER官方的库实现调试信息的打印
  *
  ==============================================================================
*/


#include "debug.h"
#include "SEGGER_RTT.h"

/**
 * @brief			初始化JLINK打印接口
 * @param
 * @retval
 */
void Debug_Init( void )
{
#ifdef DEBUG
    SEGGER_RTT_ConfigUpBuffer( 0, NULL, NULL, 0, SEGGER_RTT_MODE_NO_BLOCK_TRIM );
#endif
}


/**
 * @brief			通过JLINK接口打印调试信息，默认通道0
 * @param			待打印的调试信息	Debug_Printf("this is a example %d \r\n",example)
 * @param			待打印的调试信息
 * @retval
 */
int Debug_Printf( const char * s, ... )
{
#ifdef DEBUG
    int r;
    va_list ParamList;

    va_start( ParamList, s );
    r = SEGGER_RTT_vprintf( 0, s, &ParamList );
    va_end( ParamList );
    return r;

#else
    return 0;
#endif
}





