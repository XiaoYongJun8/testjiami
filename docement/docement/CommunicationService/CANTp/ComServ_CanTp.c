/*******************************************************************************
|  File Name:  ComServ_CanTp.c
|  Description:  CAN TP transport layer service interface
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|     All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| AI            Cursor Agent           MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2026-06-24    01.00.00     AI        Creation
|
|******************************************************************************/

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "ComServ_CanTp.h"
#include "ComServ_CanTpIf.h"
#include "CANTp.h"



/* 定义CANTP 时间参数 */
#define tTpTimerCycle    (1)
#define tTpArTimer   (1000/tTpTimerCycle)  ///<接收端确认发送FC报文超时
#define tTpBrTimer   (100/tTpTimerCycle)   ///<接收端等待发送FC报文超时
#define tTpCrTimer   (1000/tTpTimerCycle)   ///<接收端等待CF帧超时
#define tTpAsTimer   (1000/tTpTimerCycle)        ///<发送端确认发送CF，SF，FF报文超时
#define tTpBsTimer   (1000/tTpTimerCycle)       ///<发送端等待FC报文超时
#define tTpCsTimer   (1000/tTpTimerCycle)       ///<发送端发送CF帧超时
#define tBs         (0)     
#define tSTmin      (0)   ///<连续帧间隔


static TpParamSTypeDef s_tpParamInit=
{
    tTpArTimer,  
    tTpBrTimer, 
    tTpCrTimer,  
    tTpAsTimer,  
    tTpBsTimer,  
    tTpCsTimer,   
    tBs,     
    tSTmin     
};


/*******************************************************************************
|    Function Source Code
|******************************************************************************/
/*******************************************************************************
Name            : ComServ_CanTp_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化 CAN TP 接口层及 TP 协议状态机
Call By         : SYSM_InitThree
|******************************************************************************/
void ComServ_CanTp_Init( void )
{
    ComServ_CanTpIf_Init();
    TpInit( 0U, &s_tpParamInit );
}

/*******************************************************************************
Name            : ComServ_CanTp_1msTask
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : CAN TP 1ms 周期任务，处理定时器、发送与接收状态机
Call By         : APPOS_1msMainFunction
|******************************************************************************/
void ComServ_CanTp_1msTask( void )
{
    TpTimerTask();
    TpTxTask();
    TpRxTask();
	TpTxFifoTask();
}
