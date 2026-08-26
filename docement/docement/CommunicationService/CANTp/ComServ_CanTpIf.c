/*******************************************************************************
|  File Name:  ComServ_CanTpIf.c
|  Description:  CAN TP transport layer hardware interface adapter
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
#include "ComServ_CanTpIf.h"
#include "CANTp.h"
#include "Mcal_Can.h"
#include "std_sysm.h"
#include "LogUtil.h"
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/
uint32_t tpChannelToCanChannel[1] = {
    COMSERV_CANTP_CAN_HANDLE
};

fifo_TypeDef g_canRxFifo;
fifo_TypeDef g_canTxFifo;
fifo_TypeDef g_canRxFuncFifo;

static uint8_t s_aucCanRxBuff[COMSERV_CANTP_RX_FIFO_SIZE];
static uint8_t s_aucCanTxBuff[COMSERV_CANTP_RX_FIFO_SIZE];
//static uint8_t s_aucCanRxFuncBuff[COMSERV_CANTP_RX_FIFO_SIZE];
static volatile uint8_t s_ucTpTxPending = 0U;

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static Mcal_CanStatus_e ComServ_CanTpIf_CanSend( uint16_t usId,  uint8_t *pucData, uint8_t ucLen );
static void ComServ_CanTpIf_RxIndication( Mcal_CanMsg_t *pxMsg );
static void ComServ_CanTpIf_TxConfirm( uint32_t ulCanPeriph );

/*******************************************************************************
|    Function Source Code
|******************************************************************************/
/*******************************************************************************
Name            : ComServ_CanTpIf_CanSend
Parameters(in)  : usId    - 标准帧 CAN ID
                  pucData - 发送数据指针
                  ucLen   - 发送数据长度(0~8)
Parameters(out) : None
Return value    : Mcal_CanStatus_e 发送结果
Description     : 根据主从机角色调用 Mcal 层发送标准 CAN 数据帧
Call By         : TpCanTransmit
|******************************************************************************/
static Mcal_CanStatus_e ComServ_CanTpIf_CanSend( uint16_t usId,  uint8_t *pucData, uint8_t ucLen )
{
 
        return Mcal1_CanSendStd( MCAL1_CAN0, usId, pucData, ucLen );
    
}

/*******************************************************************************
Name            : ComServ_CanTpIf_RxIndication
Parameters(in)  : pxMsg - 接收到的 CAN 报文
Parameters(out) : None
Return value    : None
Description     : CAN 接收回调，按 ID 将 TP 报文写入物理/功能寻址 FIFO
Call By         : Mcal CAN RX 中断回调
|******************************************************************************/
static void ComServ_CanTpIf_RxIndication( Mcal_CanMsg_t *pxMsg )
{
    if ( pxMsg == NULL ) {
        return;
    }

    if ( ( pxMsg->ucIde != 0U ) || ( pxMsg->ucRtr != 0U ) || ( pxMsg->ucDlc < 8U ) ) {
        return;
    }

    if ( pxMsg->ulId == COMSERV_CANTP_NPDU_ID_PHYS ) {
        (void)fifo_insert( &g_canRxFifo, pxMsg->ucData, 8U );
    } 
}

/*******************************************************************************
Name            : ComServ_CanTpIf_TxConfirm
Parameters(in)  : ulCanPeriph - CAN 外设基地址
Parameters(out) : None
Return value    : None
Description     : CAN 发送完成回调，通知 TP 层 SF/CF/FC 帧发送成功
Call By         : Mcal CAN TX 中断回调
|******************************************************************************/
static void ComServ_CanTpIf_TxConfirm( uint32_t ulCanPeriph )
{
    if ( s_ucTpTxPending == 0U ) {
        return;
    }

    s_ucTpTxPending = 0U;
    TpRxDrvTxOKConfirm( ulCanPeriph );
    TpTxDrvTxOKConfirm( ulCanPeriph );
}
/*******************************************************************************
Name            : TpCanTransmit
Parameters(in)  : ucCanChannel - TP 绑定的 CAN 通道索引
                  pucData       - 待发送 8 字节 TP 报文数据
Parameters(out) : None
Return value    : 0-成功入队发送, 1-发送失败
Description     : TP 层底层发送接口，发送诊断响应 ID 的 CAN 帧
Call By         : CANTp 发送状态机
|******************************************************************************/
uint8_t TpCanTransmit( uint8_t ucCanChannel, uint8_t *pucData )
{
    (void)ucCanChannel;

    if ( pucData == NULL ) {
        return 1U;
    }

    if ( MCAL_CAN_OK == ComServ_CanTpIf_CanSend( COMSERV_CANTP_NPDU_ID_PHYS, pucData, 8U ) ) {
        s_ucTpTxPending = 1U;
		for(int i = 0 ; i < 8 ;i++){
			log_info("ComServ_CanTpIf_CanSend[%d][%0x]",i,pucData[i]);
		}
        return 0U;
    }

    return 1U;
}

/*******************************************************************************
Name            : ComServ_CanTpIf_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化 TP RX FIFO 并注册 Mcal 层收发回调
Call By         : ComServ_CanTp_Init
|******************************************************************************/
void ComServ_CanTpIf_Init( void )
{
    (void)fifo_Init( &g_canRxFifo, s_aucCanRxBuff, COMSERV_CANTP_RX_FIFO_SIZE );
	(void)fifo_Init( &g_canTxFifo, s_aucCanTxBuff, COMSERV_CANTP_RX_FIFO_SIZE );
    s_ucTpTxPending = 0U;

  
	Mcal1_CanRegisterRxCallback( ComServ_CanTpIf_RxIndication );
	Mcal1_CanRegisterTxConfirmCallback( ComServ_CanTpIf_TxConfirm );
   
}
