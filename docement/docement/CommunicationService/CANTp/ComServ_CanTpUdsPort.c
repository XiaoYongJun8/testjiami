/*******************************************************************************
|  File Name:  ComServ_CanTpUdsPort.c
|  Description:  UDS upper layer stub callbacks for CAN TP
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
#include "CANTp.h"
#include "string.h"
#include "LogUtil.h"

static uint8_t g_ucRxGetBuffer[COMSERV_CANTP_RX_FIFO_SIZE];




/*******************************************************************************
|    Function Source Code
|******************************************************************************/
/*******************************************************************************
Name            : UdsRxGetBuffer
Parameters(in)  : tpChannel    - TP 通道号
                  bufferLength - 请求缓存长度
Parameters(out) : None
Return value    : 接收缓存指针，NULL 表示申请失败
Description     : TP 层向 UDS 层申请接收缓存（当前为桩实现）
Call By         : CANTp 接收状态机
|******************************************************************************/
uint8_t* UdsRxGetBuffer( uint8_t tpChannel, uint16_t bufferLength )
{
    (void)tpChannel;
    //(void)bufferLength;
    //return 0;
	
	return g_ucRxGetBuffer;
}

/*******************************************************************************
Name            : UdsRxReleaseBuffer
Parameters(in)  : tpChannel - TP 通道号
Parameters(out) : None
Return value    : None
Description     : TP 层通知 UDS 层释放接收缓存（当前为桩实现）
Call By         : CANTp 接收状态机
|******************************************************************************/
void UdsRxReleaseBuffer( uint8_t tpChannel )
{
    (void)tpChannel;
	//memset(g_ucRxGetBuffer,0,sizeof(g_ucRxGetBuffer));
}
Comser_CanTpDataDataIndicationCallFun pCallFun;
/*******************************************************************************
Name            : UdsDataIndication
Parameters(in)  : tpChannel - TP 通道号
                  pDataBuf  - 完整 UDS 数据指针
                  length    - UDS 数据长度
Parameters(out) : None
Return value    : None
Description     : TP 层指示 UDS 层收到一包物理寻址完整数据（当前为桩实现）
Call By         : CANTp 接收状态机
|******************************************************************************/
void UdsDataIndication( uint8_t tpChannel, uint8_t *pDataBuf, uint16_t length )
{
    (void)tpChannel;
    (void)pDataBuf;
    (void)length;
	
	for(int i = 0; i< length; i++){
		log_info("UdsDataIndication[%d][%0x]",i,pDataBuf[i]);
	}
	
	if(pCallFun != NULL){
		pCallFun(pDataBuf,length);
	}
	
}
void CanTpDataDataIndicationRegsiter(Comser_CanTpDataDataIndicationCallFun pfun)
{
	pCallFun = pfun;
}
/*******************************************************************************
Name            : UdsFuncDataIndication
Parameters(in)  : tpChannel - TP 通道号
                  pDataBuf  - 完整 UDS 数据指针
                  length    - UDS 数据长度
Parameters(out) : None
Return value    : None
Description     : TP 层指示 UDS 层收到一包功能寻址完整数据（当前为桩实现）
Call By         : CANTp 接收状态机
|******************************************************************************/
void UdsFuncDataIndication( uint8_t tpChannel, uint8_t *pDataBuf, uint16_t length )
{
    (void)tpChannel;
    (void)pDataBuf;
    (void)length;
}

/*******************************************************************************
Name            : UdsTxResultCofirm
Parameters(in)  : tpChannel - TP 通道号
                  N_result  - 发送结果状态码
Parameters(out) : None
Return value    : None
Description     : TP 层通知 UDS 层发送结果（当前为桩实现）
Call By         : CANTp 发送状态机
|******************************************************************************/
void UdsTxResultCofirm( uint8_t tpChannel, uint8_t N_result )
{
    (void)tpChannel;
    (void)N_result;
}

/*******************************************************************************
Name            : UdsRxResultCofirm
Parameters(in)  : tpChannel - TP 通道号
                  N_result  - 接收结果状态码
Parameters(out) : None
Return value    : None
Description     : TP 层通知 UDS 层接收结果（当前为桩实现）
Call By         : CANTp 接收状态机
|******************************************************************************/
void UdsRxResultCofirm( uint8_t tpChannel, uint8_t N_result )
{
    (void)tpChannel;
    (void)N_result;
}
