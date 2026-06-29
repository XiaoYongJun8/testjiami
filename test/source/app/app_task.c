/*******************************************************************************
|  File Name:  app_task.c
|  Description:  Implementation of the task schedule application
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|          All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| CM            ChenMin                MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   -----------------------------------------
| 2026-01-16    01.00.00     CM        Creation
|
|******************************************************************************/

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "config_platform.h"
#include "utils_log.h"
#include "driver_button.h"
#include "driver_ntc.h"
#include "driver_adc.h"
#include "driver_ble.h"
#include "driver_gpio.h"
#include "driver_uart.h"
#include "driver_timer.h"
#include "driver_wdog.h"
#include "driver_sys.h"
#include "driver_stimpwm.h"

#include "app_task.h"
#include "app_com.h"
#include "app_led.h"
#include "app_online.h"
#include "app_power.h"
#include "app_ota.h"
#include "app_fan.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define APP_TASK_TICK_HANDLE( TimeTick )    do {                                                        \
                                                TimeTick.usTickNowMS++;                                 \
                                                if( TimeTick.usTickNowMS >= TimeTick.usTickCfgMS ) {    \
                                                    TimeTick.usTickNowMS = 0;                           \
                                                    TimeTick.ucTaskRunFlag++;                           \
                                                }                                                       \
                                            } while( 0 )

//#define APP_TASK_DEBUG
#ifdef APP_TASK_DEBUG
#define AppTask_Print    UTILS_LOG_DEBUG
#else
#define AppTask_Print(...)
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct __attribute__((packed)) {
    uint16_t usTickCfgMS;
    uint16_t usTickNowMS;
    uint8_t ucTaskRunFlag;
} xTaskTick_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static volatile xTaskTick_t s_xTaskTick1MS = {.usTickCfgMS = 1};
static volatile xTaskTick_t s_xTaskTick5MS = {.usTickCfgMS = 5};
static volatile xTaskTick_t s_xTaskTick10MS = {.usTickCfgMS = 10};
static volatile xTaskTick_t s_xTaskTick50MS = {.usTickCfgMS = 50};
static volatile xTaskTick_t s_xTaskTick100MS = {.usTickCfgMS = 100};
static volatile xTaskTick_t s_xTaskTick1000MS = {.usTickCfgMS = 1000};
static xShell_t s_xTaskShell;

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static void AppTask_ShellSend( uint8_t* pucData, uint32_t ulDataLen );
static uint32_t AppTask_ShellRecv( uint8_t* pucData, uint32_t ulDataLen );
static void AppTask_HelpFun( xShell_t* pxShell, int ArgNum, char** pArg );
static void AppTask_CleanFun( xShell_t* pxShell, int ArgNum, char** pArg );
static void AppTask_VersionFun( xShell_t* pxShell, int ArgNum, char** pArg );

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : AppTask_IRQ1msHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 任务中断回调处理函数，时间片处理
|******************************************************************************/
static void AppTask_IRQ1msHandle( void* Arg )
{
    APP_TASK_TICK_HANDLE( s_xTaskTick1MS );
    APP_TASK_TICK_HANDLE( s_xTaskTick5MS );
    APP_TASK_TICK_HANDLE( s_xTaskTick10MS );
    APP_TASK_TICK_HANDLE( s_xTaskTick50MS );
    APP_TASK_TICK_HANDLE( s_xTaskTick100MS );
    APP_TASK_TICK_HANDLE( s_xTaskTick1000MS );
}

/*******************************************************************************
Name            : AppTask_DriverInit
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 任务调度驱动层初始化函数
|******************************************************************************/
static void AppTask_DriverInit( void )
{
    uint8_t ucFirstVersion = CFG_DEV_MAJOR_VISION > 2 ? CFG_DEV_MAJOR_VISION - 1 : CFG_DEV_MAJOR_VISION;
    uint8_t ucSecondVersion = CFG_DEV_MAJOR_VISION > 2 ? CFG_DEV_MAJOR_VISION - 2 : 0;

    /* 最小系统初始化 */
    DriverSys_Init();
    DriverUart_Init();
    UTILS_LOG_INFO( "M10 application version %d.%d.%d.%d build at:%s %s", ucFirstVersion, ucSecondVersion, CFG_DEV_MAINOR_VISION, CFG_DEV_BUILD_VISION, __DATE__, __TIME__ );

    /* 看门狗初始化 */
    DriverWdog_Init();
    DriverWdog_SetTimeout( 400 );
    DriverGpio_Init();

    AppPower_ResetReasonCheck();

    DriverAdc_Init();
    DriverTimer_Init();
    DriverTimer_CallbackRegistered( eTimerID1, AppTask_IRQ1msHandle, 0 );
    DriverTimer_Start( (eDriverTimerID_e)eTimerIndex0 );
    DriverTimer_Start( (eDriverTimerID_e)eTimerIndex1 );
    DriverTimer_Start( (eDriverTimerID_e)eTimerIndex2 );
    DriverTimer_Start( (eDriverTimerID_e)eTimerIndex3 );
    DriverStimPwm_Init();

    DriverButton_Init();
    DriverNTC_Init();
}

/*******************************************************************************
Name            : AppTask_AppInit
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 任务调度应用层初始化函数
|******************************************************************************/
static void AppTask_AppInit( void )
{
    /* 控制台初始化 */
    UtilsShell_Init( &s_xTaskShell, AppTask_ShellSend , "M10 Shell" );
    DriverUart_RXCallbackRegistered( eUartLog0, AppTask_ShellRecv );
    /* 命令注册 */
    xCmdCfg_t xTaskCmd = { 0 };
    xTaskCmd.Fun = AppTask_HelpFun;
    xTaskCmd.pucName = "help";
    AppTask_ShellCmdRegister( &xTaskCmd );
    xTaskCmd.Fun = AppTask_CleanFun;
    xTaskCmd.pucName = "clean";
    AppTask_ShellCmdRegister( &xTaskCmd );
    xTaskCmd.Fun = AppTask_VersionFun;
    xTaskCmd.pucName = "version";
    AppTask_ShellCmdRegister( &xTaskCmd );

    AppPower_Init();
    AppLed_Init();
    AppOnline_Init();
    AppOta_Init();
    AppFan_Init();
    AppCom_Init();
}

/*******************************************************************************
Name            : AppTask_ShellSend
Parameters(in)  : pucData:发送数据指针
                  ulDataLen:发送数据长度
Parameters(out) : None
Return value    : None
Description     : 任务调度命令行发送函数
|******************************************************************************/
static void AppTask_ShellSend( uint8_t* pucData, uint32_t ulDataLen )
{
    DriverUart_Send( eUartLog0, pucData, ulDataLen );
}

/*******************************************************************************
Name            : AppTask_ShellRecv
Parameters(in)  : pucData:接收数据指针
                  ulDataLen:接收数据长度
Parameters(out) : None
Return value    : None
Description     : 任务调度命令行接收函数
|******************************************************************************/
static uint32_t AppTask_ShellRecv( uint8_t* pucData, uint32_t ulDataLen )
{
    UtilsShell_Recv( &s_xTaskShell, pucData, ulDataLen );

    return ulDataLen;
}

/*******************************************************************************
Name            : AppTask_HelpFun
Parameters(in)  : pxShell:命令行句柄指针
                  ArgNum:命令参数数量
                  pArg:命令参数二级指针
Parameters(out) : None
Return value    : None
Description     : 任务调度Help命令处理函数
|******************************************************************************/
static void AppTask_HelpFun( xShell_t* pxShell, int ArgNum, char** pArg )
{
    if ( ArgNum == 1 ) {
        for ( int i = 0; i < pxShell->ucCmdCount; i++ ) {
            pxShell->xShellPrintf( pxShell, true, "%s", pxShell->xCmdTable[i].pucName );
        }
        pxShell->xShellPrintf( pxShell, true, "Use 'help <command>' for more details." );
        return;
    }

    /* 查看指定命令帮助 */
    for ( int i = 0; i < pxShell->ucCmdCount; i++ ) {
        if ( strcmp( pArg[1], (char*)pxShell->xCmdTable[i].pucName ) == 0 ) {
            if ( pxShell->xCmdTable[i].Usage ) {
                pxShell->xCmdTable[i].Usage( pxShell );
            }
            break;
        }
    }
    pxShell->xShellPrintf( pxShell, true, "No help for %s", pArg[1] );
}

/*******************************************************************************
Name            : AppTask_CleanFun
Parameters(in)  : pxShell:命令行句柄指针
                  ArgNum:命令参数数量
                  pArg:命令参数二级指针
Parameters(out) : None
Return value    : None
Description     : 任务调度Clean命令处理函数
|******************************************************************************/
static void AppTask_CleanFun( xShell_t* pxShell, int ArgNum, char** pArg )
{
    pxShell->xShellPrintf( pxShell, false, "\033[2J\033[H" );
}

/*******************************************************************************
Name            : AppTask_VersionFun
Parameters(in)  : pxShell:命令行句柄指针
                  ArgNum:命令参数数量
                  pArg:命令参数二级指针
Parameters(out) : None
Return value    : None
Description     : 任务调度Version命令处理函数
|******************************************************************************/
static void AppTask_VersionFun( xShell_t* pxShell, int ArgNum, char** pArg )
{
    uint8_t ucFirstVersion = CFG_DEV_MAJOR_VISION > 2 ? CFG_DEV_MAJOR_VISION - 1 : CFG_DEV_MAJOR_VISION;
    uint8_t ucSecondVersion = CFG_DEV_MAJOR_VISION > 2 ? CFG_DEV_MAJOR_VISION - 2 : 0;

    pxShell->xShellPrintf( pxShell, true, "version %d.%d.%d.%d build at:%s %s", ucFirstVersion, ucSecondVersion, CFG_DEV_MAINOR_VISION, CFG_DEV_BUILD_VISION, __DATE__, __TIME__ );
}

/*******************************************************************************
Name            : AppTask_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 任务调度初始化函数
|******************************************************************************/
void AppTask_Init( void )
{
    AppTask_DriverInit();
    AppTask_AppInit();

    s_xTaskTick1MS.ucTaskRunFlag = 0;
    s_xTaskTick5MS.ucTaskRunFlag = 0;
    s_xTaskTick10MS.ucTaskRunFlag = 0;
    s_xTaskTick50MS.ucTaskRunFlag = 0;
    s_xTaskTick100MS.ucTaskRunFlag = 0;
    s_xTaskTick1000MS.ucTaskRunFlag = 0;
}

/*******************************************************************************
Name            : AppTask_IdleLoop
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 任务时间片调度处理函数
|******************************************************************************/
void AppTask_IdleLoop( void )
{
    AppPower_IdleFuntion();

    if( s_xTaskTick1MS.ucTaskRunFlag ) {
        UtilsShell_Process( &s_xTaskShell );
        s_xTaskTick1MS.ucTaskRunFlag--;
    }
    if( s_xTaskTick5MS.ucTaskRunFlag ) {
        AppCom_5MSFunction();
        AppLed_5MSunction();
        s_xTaskTick5MS.ucTaskRunFlag--;
    }
    if( s_xTaskTick10MS.ucTaskRunFlag ) {
        DriverButton_10MSFuntion();
        AppPower_10MSFunction();
        s_xTaskTick10MS.ucTaskRunFlag--;
    }
    if( s_xTaskTick50MS.ucTaskRunFlag ) {
        AppLed_50MSFunction();
        s_xTaskTick50MS.ucTaskRunFlag--;
    }
    if( s_xTaskTick100MS.ucTaskRunFlag ) {
        AppOta_100MSFunction();
        AppFan_100MSFunction();
        AppOnline_100MSFunction();
        s_xTaskTick100MS.ucTaskRunFlag--;
    }
    if( s_xTaskTick1000MS.ucTaskRunFlag ) {
        DriverNTC_1000MSFunction();
        s_xTaskTick1000MS.ucTaskRunFlag--;
    }
}

/*******************************************************************************
Name            : AppTask_ShellCmdRegister
Parameters(in)  : xCmdShell:命令指针
Parameters(out) : None
Return value    : None
Description     : 任务调度命令注册函数
|******************************************************************************/
int32_t AppTask_ShellCmdRegister( xCmdCfg_t* pxCmdShell )
{
    return UtilsShell_CmdRegister( &s_xTaskShell, pxCmdShell );
}
