/*******************************************************************************
|  File Name:  main.c
|  Description:  Implementation of the Os Task Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|	  All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun         MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/


/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "LogUtil.h"
#include "stdbool.h"
#include "platform_config.h"
#include "UartComProtocol.h"
#include "CANTp.h"
#include "Mcal_Uart.h"
/*******************************************************************************
|    Macro Definition
|******************************************************************************/


/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/


/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
int UartCom_Mcu1Init(void)
{

	/*获取硬件uart接收帧缓存队列ID*/
	
	return 1;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint16_t UartCom_CrcCheck( uint8_t * data,uint16_t length)	//data为数据 length为数据长度
{
    __IO uint16_t i, crc_reg, CrcData;

    crc_reg=0xFFFF;

    while(length--)
    {
        CrcData = *data++;
        crc_reg ^= CrcData;

        for(i=0; i<8; i++)
        {
            if(crc_reg & 0x01)
            {
                crc_reg=(crc_reg>>1)^0xA001;
            }
            else
            {
                crc_reg=(crc_reg>>1);
            }
        }
    }
    return crc_reg;		//返回校验和
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : mcu1的串口2发送数据
Call By         : 
|******************************************************************************/
uint32_t UartCom_Mcu1Uart2SendData(uint8_t srcaddr,uint8_t taraddr,uint8_t cmd,uint8_t* Frame, uint32_t Len)
{
	uint16_t usCrc = 0;
	uint32_t ret = 1;
	uint16_t g_usSendLen = 0;
	uint8_t ucSendBlockingFrameBuf[188] = {0};
	/*帧头*/
	ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_APP;
	ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_LOW;
    /*长度*/
	ucSendBlockingFrameBuf[g_usSendLen++]  = Len+1+2; //数据加命令
	
	/*源地址*/
	ucSendBlockingFrameBuf[g_usSendLen++]  = srcaddr;
	
	/*目标地址*/
	ucSendBlockingFrameBuf[g_usSendLen++]  = taraddr;
	
	/*命令*/
	ucSendBlockingFrameBuf[g_usSendLen++]  = cmd;
	/*数据*/
	for(int iterator = 0;iterator < Len;iterator++){
		ucSendBlockingFrameBuf[g_usSendLen++] = Frame[iterator];
	}
	/*CRC16校验*/
	usCrc = UartCom_CrcCheck(&ucSendBlockingFrameBuf[UART_COM_FRAME_SOURCE_ADDR],ucSendBlockingFrameBuf[UART_COM_FRAME_BYTE_LEN]);
	
	ucSendBlockingFrameBuf[g_usSendLen++] = (usCrc>>8)&0xff;
	ucSendBlockingFrameBuf[g_usSendLen++] = usCrc&0xff;
	
	Mcal1_UartSendData(MCAL1_UART2_BLE_COM,ucSendBlockingFrameBuf,g_usSendLen);
	
	return ret;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : mcu1的can发送数据
Call By         : 
|******************************************************************************/
uint32_t UartCom_Mcu1Can0SendData(uint8_t srcaddr,uint8_t taraddr,uint8_t cmd,uint8_t* Frame, uint32_t Len)
{
	uint16_t usCrc = 0;
	uint32_t ret = 1;
	uint16_t g_usSendLen = 0;
	uint8_t ucSendBlockingFrameBuf[188] = {0};
	/*帧头*/
	ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_APP;
	ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_LOW;
    /*长度*/
	ucSendBlockingFrameBuf[g_usSendLen++]  = Len+1+2; //数据加命令
	
	/*源地址*/
	ucSendBlockingFrameBuf[g_usSendLen++]  = srcaddr;
	
	/*目标地址*/
	ucSendBlockingFrameBuf[g_usSendLen++]  = taraddr;
	
	/*命令*/
	ucSendBlockingFrameBuf[g_usSendLen++]  = cmd;
	/*数据*/
	for(int iterator = 0;iterator < Len;iterator++){
		ucSendBlockingFrameBuf[g_usSendLen++] = Frame[iterator];
	}
	/*CRC16校验*/
	usCrc = UartCom_CrcCheck(&ucSendBlockingFrameBuf[UART_COM_FRAME_SOURCE_ADDR],ucSendBlockingFrameBuf[UART_COM_FRAME_BYTE_LEN]);
	
	ucSendBlockingFrameBuf[g_usSendLen++] = (usCrc>>8)&0xff;
	ucSendBlockingFrameBuf[g_usSendLen++] = usCrc&0xff;
	
	TpTransmitWithFifo(0,ucSendBlockingFrameBuf,g_usSendLen);
	return ret;
	
}



