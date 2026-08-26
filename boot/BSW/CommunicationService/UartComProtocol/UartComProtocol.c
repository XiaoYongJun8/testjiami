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
static UART_ComProtocol_Ctrl_t g_xMcu1Uart0BleComCtrl = {0};
static UART_ComProtocol_Ctrl_t g_Mcu1Uart2Mcu2ComCtrl = {0};
static UART_ComProtocol_Ctrl_t g_Mcu2Uart0Mcu1ComCtrl = {0};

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
Description     : mcu1数据发送到mcu2
Call By         : 
|******************************************************************************/
uint32_t UartCom_Mcu1Uart0SendDataFormMcu1ToMcu2(uint8_t cmd,uint8_t* Frame, uint32_t Len)
{
	uint16_t usCrc = 0;
	uint32_t ret = 1;
	uint16_t g_usSendLen = 0;
	/*帧头*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_APP;
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_LOW;
    /*长度*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = Len+1+2; //数据加命令
	
	/*源地址*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_GD_MASTER;
	
	/*目标地址*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_GD_SLAVE;
	
	/*命令*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = cmd;
	/*数据*/
	for(int iterator = 0;iterator < Len;iterator++){
		g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = Frame[iterator];
	}
	/*CRC16校验*/
	usCrc = UartCom_CrcCheck(&g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_SOURCE_ADDR],g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_BYTE_LEN]);
	
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = (usCrc>>8)&0xff;
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = usCrc&0xff;
	
	Mcal1_UartSendData(MCAL1_UART0_BLE_COM1,g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf,g_usSendLen);
	
	return ret;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : mcu1数据发送到ble
Call By         : 
|******************************************************************************/
uint32_t UartCom_Mcu1Uart0SendDataFormMcu1ToBle(uint8_t cmd,uint8_t* Frame, uint32_t Len)
{
	uint16_t usCrc = 0;
	uint32_t ret = 1;
	uint16_t g_usSendLen = 0;
	/*帧头*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_APP;
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_LOW;
    /*长度*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = Len+1+2; //数据加命令
	
	/*源地址*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_GD_MASTER;
	
	/*目标地址*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_BLE;
	
	/*命令*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = cmd;
	/*数据*/
	for(int iterator = 0;iterator < Len;iterator++){
		g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = Frame[iterator];
	}
	/*CRC16校验*/
	usCrc = UartCom_CrcCheck(&g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_SOURCE_ADDR],g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_BYTE_LEN]);
	
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = (usCrc>>8)&0xff;
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = usCrc&0xff;
	
	Mcal1_UartSendData(MCAL1_UART0_BLE_COM1,g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf,g_usSendLen);
	
	return ret;
	
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : mcu1数据发送到Phone
Call By         : 
|******************************************************************************/
uint32_t UartCom_Mcu1Uart0SendDataFormMcu1ToPhone(uint8_t cmd,uint8_t* Frame, uint32_t Len)
{
	uint16_t usCrc = 0;
	uint32_t ret = 1;
	uint16_t g_usSendLen = 0;
	/*帧头*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_APP;
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_LOW;
    /*长度*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = Len+1+2; //数据加命令
	
	/*源地址*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_GD_MASTER;
	
	/*目标地址*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_PHONE;
	
	/*命令*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = cmd;
	/*数据*/
	for(int iterator = 0;iterator < Len;iterator++){
		g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = Frame[iterator];
	}
	/*CRC16校验*/
	usCrc = UartCom_CrcCheck(&g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_SOURCE_ADDR],g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_BYTE_LEN]);
	
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = (usCrc>>8)&0xff;
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = usCrc&0xff;
	
	Mcal1_UartSendData(MCAL1_UART0_BLE_COM1,g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf,g_usSendLen);
	
	return ret;
	
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     :  mcu2的数据到ble
Call By         : 
|******************************************************************************/
uint32_t UartCom_Mcu2Uart0SendDataToBle(uint8_t cmd,uint8_t* Frame, uint32_t Len)
{
	uint16_t usCrc = 0;
	uint32_t ret = 1;
	uint16_t g_usSendLen = 0;
	/*帧头*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_APP;
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_LOW;
    /*长度*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = Len+1+2; //数据加命令
	
	/*源地址*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_GD_SLAVE;
	
	/*目标地址*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_BLE;
	
	/*命令*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = cmd;
	/*数据*/
	for(int iterator = 0;iterator < Len;iterator++){
		g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = Frame[iterator];
	}
	/*CRC16校验*/
	usCrc = UartCom_CrcCheck(&g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_SOURCE_ADDR],g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_BYTE_LEN]);
	
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = (usCrc>>8)&0xff;
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = usCrc&0xff;
	
	Mcal2_UartSendData(MCAL2_UART0_TO_MCU1_COM1,g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf,g_usSendLen);
	
	return ret;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : mcu2的数据到phone
Call By         : 
|******************************************************************************/
uint32_t UartCom_Mcu2Uart0SendDataToPhone(uint8_t cmd,uint8_t* Frame, uint32_t Len)
{
	uint16_t usCrc = 0;
	uint32_t ret = 1;
	uint16_t g_usSendLen = 0;
	/*帧头*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_APP;
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_LOW;
    /*长度*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = Len+1+2; //数据加命令
	
	/*源地址*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_GD_SLAVE;
	
	/*目标地址*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_PHONE;
	
	/*命令*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = cmd;
	/*数据*/
	for(int iterator = 0;iterator < Len;iterator++){
		g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = Frame[iterator];
	}
	/*CRC16校验*/
	usCrc = UartCom_CrcCheck(&g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_SOURCE_ADDR],g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_BYTE_LEN]);
	
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = (usCrc>>8)&0xff;
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = usCrc&0xff;
	
	Mcal2_UartSendData(MCAL2_UART0_TO_MCU1_COM1,g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf,g_usSendLen);
	
	return ret;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : mcu2的数据到mcu1
Call By         : 
|******************************************************************************/
uint32_t UartCom_Mcu2Uart0SendDataToMcu1(uint8_t cmd,uint8_t* Frame, uint32_t Len)
{
	uint16_t usCrc = 0;
	uint32_t ret = 1;
	uint16_t g_usSendLen = 0;
	/*帧头*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_APP;
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_LOW;
    /*长度*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = Len+1+2; //数据加命令
	
	/*源地址*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_GD_SLAVE;
	
	/*目标地址*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = UART_COM_DATA_FORM_ADDR_GD_MASTER;
	
	/*命令*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = cmd;
	/*数据*/
	for(int iterator = 0;iterator < Len;iterator++){
		g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = Frame[iterator];
	}
	/*CRC16校验*/
	usCrc = UartCom_CrcCheck(&g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_SOURCE_ADDR],g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_BYTE_LEN]);
	
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = (usCrc>>8)&0xff;
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = usCrc&0xff;
	
	Mcal2_UartSendData(MCAL2_UART0_TO_MCU1_COM1,g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf,g_usSendLen);
	
	return ret;
	
}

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
	/*帧头*/
	g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_APP;
	g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_LOW;
    /*长度*/
	g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = Len+1+2; //数据加命令
	
	/*源地址*/
	g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = srcaddr;
	
	/*目标地址*/
	g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = taraddr;
	
	/*命令*/
	g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = cmd;
	/*数据*/
	for(int iterator = 0;iterator < Len;iterator++){
		g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = Frame[iterator];
	}
	/*CRC16校验*/
	usCrc = UartCom_CrcCheck(&g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_SOURCE_ADDR],g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_BYTE_LEN]);
	
	g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = (usCrc>>8)&0xff;
	g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = usCrc&0xff;
	
	Mcal1_UartSendData(MCAL1_UART2_MCU2_COM2,g_Mcu1Uart2Mcu2ComCtrl.ucSendBlockingFrameBuf,g_usSendLen);
	
	return ret;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : mcu1的串口0发送数据
Call By         : 
|******************************************************************************/
uint32_t UartCom_Mcu1Uart0SendData(uint8_t srcaddr,uint8_t taraddr,uint8_t cmd,uint8_t* Frame, uint32_t Len)
{
	uint16_t usCrc = 0;
	uint32_t ret = 1;
	uint16_t g_usSendLen = 0;
	/*帧头*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_APP;
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_LOW;
    /*长度*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = Len+1+2; //数据加命令
	
	/*源地址*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = srcaddr;
	
	/*目标地址*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = taraddr;
	
	/*命令*/
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = cmd;
	/*数据*/
	for(int iterator = 0;iterator < Len;iterator++){
		g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = Frame[iterator];
	}
	/*CRC16校验*/
	usCrc = UartCom_CrcCheck(&g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_SOURCE_ADDR],g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_BYTE_LEN]);
	
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = (usCrc>>8)&0xff;
	g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = usCrc&0xff;
	
	Mcal1_UartSendData(MCAL1_UART0_BLE_COM1,g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf,g_usSendLen);
	
	for(int iterator = 0; iterator < g_usSendLen;iterator++){
		//log_info("[%x]",g_xMcu1Uart0BleComCtrl.ucSendBlockingFrameBuf[iterator]);
	}
	
	return ret;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : mcu2的串口0发送数据
Call By         : 
|******************************************************************************/
uint32_t UartCom_Mcu2Uart0SendData(uint8_t srcaddr,uint8_t taraddr,uint8_t cmd,uint8_t* Frame, uint32_t Len)
{
	uint16_t usCrc = 0;
	uint32_t ret = 1;
	uint16_t g_usSendLen = 0;
	/*帧头*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_APP;
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = UART_COM_FRAME_HAND_LOW;
    /*长度*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = Len+1+2; //数据加命令
	
	/*源地址*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = srcaddr;
	
	/*目标地址*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = taraddr;
	
	/*命令*/
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++]  = cmd;
	/*数据*/
	for(int iterator = 0;iterator < Len;iterator++){
		g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = Frame[iterator];
	}
	/*CRC16校验*/
	usCrc = UartCom_CrcCheck(&g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_SOURCE_ADDR],g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[UART_COM_FRAME_BYTE_LEN]);
	
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = (usCrc>>8)&0xff;
	g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf[g_usSendLen++] = usCrc&0xff;
	
	Mcal2_UartSendData(MCAL2_UART0_TO_MCU1_COM1,g_Mcu2Uart0Mcu1ComCtrl.ucSendBlockingFrameBuf,g_usSendLen);
	
	return ret;
	
}

