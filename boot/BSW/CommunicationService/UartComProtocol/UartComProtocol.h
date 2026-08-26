/*******************************************************************************
|  File Name:  platform_config.h
|  Description:  Implementation of the Lib Config Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD
|     All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun              MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/

#if!defined (_UART_COMPROTOCOL_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define _UART_COMPROTOCOL_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/

#include "Mcal_CycleBuffer.h"

/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */

#define UART_COM_MAX_SENDFRAME_LEN   		(32)
#define UART_COM_BLOCKING_SENDFRAME_QUEUE_CYCBUF_LEN   		(UART_COM_MAX_SENDFRAME_LEN * 4)

#define UART_COM_MAX_REVFRAME_LEN   		(32)
#define UART_COM_BLOCKING_REVFRAME_QUEUE_CYCBUF_LEN   		(UART_COM_MAX_REVFRAME_LEN * 4)

#define UART_COM_FRAME_HAND_APP          0xA5
#define UART_COM_FRAME_HAND_MCU          0xBB
#define UART_COM_FRAME_HAND_LOW          0x5A

#define UART_COM_FRAME_HEAD_CTRL_CRC_LEN (8) 	 /* Head(2 Bytes) + Length(1 Byte) + sourceaddr(1 Byte) + targeaddr(1 Byte)+ Cmd(1 Byte) + Crc(2 Byte) */
#define UART_COM_FRAME_HEAD_CTRL_LEN  	 (4)     /* Head(2 Bytes) + Length(1 Byte) + Cmd(1 Byte) */


#define UART_COM_DATA_FORM_ADDR_PHONE              0       //手机
#define UART_COM_DATA_FORM_ADDR_BLE                1       //蓝牙
#define UART_COM_DATA_FORM_ADDR_GD_MASTER          2       //GD主控
#define UART_COM_DATA_FORM_ADDR_GD_SLAVE           3       //GD从控
/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
	UART_COM_FRAME_BYTE_HEAD_0 	= 0,
	UART_COM_FRAME_BYTE_HEAD_1,	
	UART_COM_FRAME_BYTE_LEN	,
   	UART_COM_FRAME_SOURCE_ADDR,
	UART_COM_FRAME_TARGET_ADDR,
	UART_COM_FRAME_BYTE_CMD	,	
	UART_COM_FRAME_BYTE_DATA0,	
	UART_COM_FRAME_BYTE_DATA1,	
	UART_COM_FRAME_BYTE_DATA2,	
	UART_COM_FRAME_BYTE_DATA3,	
	UART_COM_FRAME_BYTE_DATA4,	
	UART_COM_FRAME_BYTE_DATA5,
	UART_COM_FRAME_BYTE_DATA6,	
	UART_COM_FRAME_BYTE_DATA7,	
}UART_PwrCom_Frame_Byte_Idx_t;


typedef enum {
	UART_COM_RET_OK = 0,
	UART_COM_RET_HEAD_ERR, 
	UART_COM_RET_CMD_ERR,
    UART_COM_RET_LEN_ERR, 
	UART_COM_RET_CRC_ERR, 
	UART_COM_RET_FAILED,
	UART_COM_RET_CYCBUF_ERR, 
	UART_COM_RET_CRC_OK, 
	UART_COM_RET_CONFIRM_FRAME_OK, 
	UART_COM_RET_CONFIRM_FRAME_ERR,
	UART_COM_RET_CYCBUF_NO_ENOUGH_BUF, 
	UART_COM_RET_NO_DATA,
	UART_COM_RET_FRAME_INCOMPLETE,
	UART_COM_RET_FRAME_PROCESSED,
	UART_COM_RET_UNEXPECTED_ERR,
}UART_Com_Ret_Value_t;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

typedef void (*UART_PwrCom_RcvFrame_Proc)(uint8_t* Frame, uint32_t* Len);

typedef struct {
	uint8_t  ucSendBlockingFrameQueueID;			/* 阻塞帧发送缓存ID */
	uint8_t  ucRcvFrameQueueID;					/* 帧接收缓存ID */
	uint8_t  ucSendAckStatus;						/* 阻塞帧发送应答确认状态。0x40:接收正确; 0x60:接收错误; 其它表示未收到应答确认。 */
	uint8_t  ucSendBlockingFrameResendCnt;		/* 阻塞帧重传计数单元 */
	uint8_t  ucSendBlockingFrameSMStatus;			/* 阻塞帧发送状态机状态 */
	uint8_t  ucRcvFrameSMStatus;					/* 帧接收状态机状态 */
	UART_PwrCom_RcvFrame_Proc pxRcvFrameProcess;
	uint32_t ulSendBlockingFrameOvertime;	/* 阻塞帧发送超时 */
	uint32_t ulRcvFrameOvertime;			/* 帧接收超时 */
	uint8_t  ucSendBlockingFrameBuf[UART_COM_MAX_SENDFRAME_LEN];  /* 阻塞帧发送暂存缓存 */
	uint8_t  ucRcvProcessFrameBuf[UART_COM_MAX_REVFRAME_LEN];	/* 接收帧处理缓存 */
	uint8_t  ucSendBlockingFrameQueueCycBuf[UART_COM_BLOCKING_SENDFRAME_QUEUE_CYCBUF_LEN]; /* 阻塞帧发送队列缓存 */
}UART_ComProtocol_Ctrl_t;
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/



extern uint32_t UartCom_SendFrame(uint8_t cmd,uint8_t* Frame, uint32_t Len);

extern uint16_t UartCom_CrcCheck( uint8_t * data,uint16_t length);

uint32_t UartCom_SendRMSFrame(uint8_t* Frame, uint32_t Len);




extern int UartCom_Init(void);


extern UART_Com_Ret_Value_t UartCom_GetRcvFrameFormMcu1Uart0(uint8_t** Frame, uint32_t* Len);
extern UART_Com_Ret_Value_t UartCom_GetRcvFrameFormMcu1Uart2(uint8_t** Frame, uint32_t* Len);
extern UART_Com_Ret_Value_t UartCom_GetRcvFrameFormMcu2Uart0(uint8_t** Frame, uint32_t* Len);




extern uint32_t UartCom_Mcu1Uart2SendData(uint8_t srcaddr,uint8_t taraddr,uint8_t cmd,uint8_t* Frame, uint32_t Len);
extern uint32_t UartCom_Mcu1Uart0SendData(uint8_t srcaddr,uint8_t taraddr,uint8_t cmd,uint8_t* Frame, uint32_t Len);
extern uint32_t UartCom_Mcu2Uart0SendData(uint8_t srcaddr,uint8_t taraddr,uint8_t cmd,uint8_t* Frame, uint32_t Len);





#endif
/*EOF*/
