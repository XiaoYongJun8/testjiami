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
#include "platform_config.h"
#include "LogUtil.h"
#include "string.h"
#include "stdbool.h"
#include "std_wave.h"
#include "std_sysm.h"
#include "UartComProtocol.h"


#include "AppEmg.h"
#include "AppPump.h"
#include "AppStim.h"
#include "AppUartCom.h"

#include "AppBoot.h"



#include "Mcal_Uart.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/


/*******************************************************************************
|    Enum Definition
|******************************************************************************/
#define  MCU1UART0_PARSER_BUFFER_LEN  256
#define  MCU1UART2_PARSER_BUFFER_LEN  256

#define  MCU2UART0_PARSER_BUFFER_LEN  256
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/


static uint8_t  g_ucMcu1Uart0ParseBuffer[MCU1UART0_PARSER_BUFFER_LEN] = {0};
static uint16_t g_usMcu1Uart0ParseBufferLen = 0;

static uint8_t  g_ucMcu1Uart2ParseBuffer[MCU1UART2_PARSER_BUFFER_LEN] = {0};
static uint16_t g_usMcu1Uart2ParseBufferLen = 0;

static uint8_t  g_ucMcu2Uart0ParseBuffer[MCU2UART0_PARSER_BUFFER_LEN] = {0};
static uint16_t g_usMcu2Uart0ParseBufferLen = 0;

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/
static char* AppUartCom_PrintfDevName(uint8_t name);
static void AppUartCom_PrintfDevDataDire(uint8_t srcaddr,uint8_t taraddr,uint8_t cmd);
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
static char* AppUartCom_PrintfDevName(uint8_t name)
{
	if(name == 0){
		return "PHONE";
	} else if(name == 1){
		return "BLE";
	}else if(name == 2){
		return "GDMASTER";
	}else if(name == 3){
		return "GDSLAVE";
	}
	return NULL;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void AppUartCom_PrintfDevDataDire(uint8_t srcaddr,uint8_t taraddr,uint8_t cmd)
{
	log_info("[%s] send[%x]cmd to [%s]",AppUartCom_PrintfDevName(srcaddr),cmd,\
	AppUartCom_PrintfDevName(taraddr));
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 解析mcu1串口0接收的数据
Call By         : 
|******************************************************************************/
void AppUartCom_ParserMcu1Uart0DataTask(uint32_t timeout)
{
	int ret = 0;
//	int count = 0;
	ret = Mcal1_Uart0ReadChar(&g_ucMcu1Uart0ParseBuffer[g_usMcu1Uart0ParseBufferLen],timeout);
	/*读取到数据*/
	if(ret == 2){
		/*取出帧头*/
		if((g_usMcu1Uart0ParseBufferLen) && (g_ucMcu1Uart0ParseBuffer[g_usMcu1Uart0ParseBufferLen-1] == UART_COM_FRAME_HAND_APP )\
			&&(g_ucMcu1Uart0ParseBuffer[g_usMcu1Uart0ParseBufferLen] == UART_COM_FRAME_HAND_LOW)){
			    /*清空数据缓存区*/
				memset(g_ucMcu1Uart0ParseBuffer,0,sizeof(g_ucMcu1Uart0ParseBuffer));
				g_usMcu1Uart0ParseBufferLen = 0;
			while(1){
				/*开始解析数据*/
				ret = Mcal1_Uart0ReadChar(&g_ucMcu1Uart0ParseBuffer[g_usMcu1Uart0ParseBufferLen],timeout);
				
				if(ret == 2){
					/*长度等于=源地址+目的地址+命令+有效长度*/
					int len = g_ucMcu1Uart0ParseBuffer[g_usMcu1Uart0ParseBufferLen];
					if(len > 128+6){
						/*超过协议规定的长度 重新来解析*/
						log_error("len [%d] over protol",len);
						g_usMcu1Uart0ParseBufferLen = 0;
						return ;
					} else {
						/*开始读取数据*/
						/*索引偏移到长度的字段 3*/
						//log_info("will read len :%d",len);
						//g_usMcu1Uart0ParseBufferLen =1;
						/*读取一帧数据源地址+目的地址+命令+有效数据+2字节crc*/
						while(1){
							ret = Mcal1_Uart0ReadChar(&g_ucMcu1Uart0ParseBuffer[g_usMcu1Uart0ParseBufferLen],timeout);
							if(ret == 2){
								g_usMcu1Uart0ParseBufferLen++;
								/*提取到一包完整的数据 源地址+目标地址+命令+有效数据长度+2BYTE CRC*/
								if(g_usMcu1Uart0ParseBufferLen>= len+2){
									/*开始校验*/
									uint16_t usCrc = UartCom_CrcCheck(&g_ucMcu1Uart0ParseBuffer[0],len);
									if(usCrc == (g_ucMcu1Uart0ParseBuffer[g_usMcu1Uart0ParseBufferLen-2]<<8 | g_ucMcu1Uart0ParseBuffer[g_usMcu1Uart0ParseBufferLen-1])){
										//log_info("crc check ok");
										/*目标地址是主机自己本身调用其他模块接口赋值*/
										if(g_ucMcu1Uart0ParseBuffer[1] == UART_COM_DATA_FORM_ADDR_GD_MASTER){
											if(g_ucMcu1Uart0ParseBuffer[2]!= 0xD0){
												AppUartCom_PrintfDevDataDire(g_ucMcu1Uart0ParseBuffer[0],g_ucMcu1Uart0ParseBuffer[1],g_ucMcu1Uart0ParseBuffer[2]);
											}
											
											
											switch(g_ucMcu1Uart0ParseBuffer[2]){
												
												
											   case APP_UART_BLEANDGD_FINDBOOT_CMD:
													AppOta_JumpBecauseFailed();
												break;
								
								
												case APP_UART_OTA_HANDSHAKE_CMD: 
					
												//AppOta_ResponseHandShake(&g_ucMcu1Uart0ParseBuffer[3],len-3);
												
												break;
												
												case APP_UART_OTA_APPTOBOOT_CMD: 
												AppOta_ResponseAppToBoot(&g_ucMcu1Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_SEED_CMD:
												AppOta_ResponseGetSeed(&g_ucMcu1Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_CAL_KEY_CMD:
												AppOta_ResponseCalKey(&g_ucMcu1Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_START_ADDR:
												AppOta_ResponseStartAddr(&g_ucMcu1Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_TOTAL_SIZE:
												AppOta_ResponseTotalSize(&g_ucMcu1Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_EARSE_FLASH_CMD:
												AppOta_ResponseEarseFlash(&g_ucMcu1Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_WRITE_DATA_CMD:
												AppOta_ResponseWriteData(&g_ucMcu1Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_CHECK_DATASUM_CMD:
													AppOta_ResponseCheckSumData(&g_ucMcu1Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_BOOTTOAPP_CMD:
												AppOta_ResponseBootJumpApp(&g_ucMcu1Uart0ParseBuffer[3],len-3);
												break;
												
												default:break;
												
											}
										
											/*目标地址是从机通过MCU1串口2发送数据*/
										} else if(g_ucMcu1Uart0ParseBuffer[1] == UART_COM_DATA_FORM_ADDR_GD_SLAVE){
											UartCom_Mcu1Uart2SendData(g_ucMcu1Uart0ParseBuffer[0],g_ucMcu1Uart0ParseBuffer[1],\
											g_ucMcu1Uart0ParseBuffer[2],&g_ucMcu1Uart0ParseBuffer[3],len-3);
											AppUartCom_PrintfDevDataDire(g_ucMcu1Uart0ParseBuffer[0],g_ucMcu1Uart0ParseBuffer[1],g_ucMcu1Uart0ParseBuffer[2]);
											//log_info("UartCom_Mcu1Uart2SendDataok[%x]",g_ucMcu1Uart0ParseBuffer[2]);
										} else {
											
										}
										return;
									} else {
										log_error("crc check failed");
									}
									/*取出一包完整数据-从新来解析*/
									g_usMcu1Uart0ParseBufferLen = 0;
									return;
								} else {
									
								}
								
							} else if (ret == 1){
								/*接收到信号量 无任何操作*/
							}else {
								/*接收超时丢弃这包*/
								log_error("read vailed data timeout");
								g_usMcu1Uart0ParseBufferLen = 0;
								return;
							}
							
						}
						
					}
					
				}else if(ret == 1){
					/*接收到信号量 无任何操作*/
					
				}else{
					/*接收超时丢弃这包*/
					log_error("parse data time timeout");
					g_usMcu1Uart0ParseBufferLen = 0;
					return;
				}
				
				
			}
				
		 } else{
			 g_usMcu1Uart0ParseBufferLen++;
			 if(g_usMcu1Uart0ParseBufferLen >= MCU1UART0_PARSER_BUFFER_LEN){
				 log_error("read %d byte not find frame head",MCU1UART0_PARSER_BUFFER_LEN);
				 g_usMcu1Uart0ParseBufferLen = 0;
			 }
		  }
		
	} else if (ret == 1){
		/*接收到信号量 无任何操作*/
	}else {
		/*接收超时,重新来解析*/
		g_usMcu1Uart0ParseBufferLen = 0;
		//log_error("recv data time out");
	}
	
}


/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 解析mcu1串口2接收的数据
Call By         : 
|******************************************************************************/
void AppUartCom_ParserMcu1Uart2DataTask(uint32_t timeout)
{
	int ret = 0;
//	int count = 0;
	ret = Mcal1_Uart2ReadChar(&g_ucMcu1Uart2ParseBuffer[g_usMcu1Uart2ParseBufferLen],timeout);
	/*读取到数据*/
	if(ret == 2){
		/*取出帧头*/
		if((g_usMcu1Uart2ParseBufferLen) && (g_ucMcu1Uart2ParseBuffer[g_usMcu1Uart2ParseBufferLen-1] == UART_COM_FRAME_HAND_APP )\
			&&(g_ucMcu1Uart2ParseBuffer[g_usMcu1Uart2ParseBufferLen] == UART_COM_FRAME_HAND_LOW)){
			    /*清空数据缓存区*/
				memset(g_ucMcu1Uart2ParseBuffer,0,sizeof(g_ucMcu1Uart2ParseBuffer));
				g_usMcu1Uart2ParseBufferLen = 0;
			while(1){
				/*开始解析数据*/
				ret = Mcal1_Uart2ReadChar(&g_ucMcu1Uart2ParseBuffer[g_usMcu1Uart2ParseBufferLen],timeout);
				
				if(ret == 2){
					/*长度等于=源地址+目的地址+命令+有效长度*/
					int len = g_ucMcu1Uart2ParseBuffer[g_usMcu1Uart2ParseBufferLen];
					if(len > 128+6){
						/*超过协议规定的长度 重新来解析*/
						log_error("len [%d] over protol",len);
						g_usMcu1Uart2ParseBufferLen = 0;
						return ;
					} else {
						/*开始读取数据*/
						/*索引偏移到长度的字段 3*/
						//log_info("will read len :%d",len);
						//g_usMcu1Uart2ParseBufferLen =1;
						/*读取一帧数据源地址+目的地址+命令+有效数据+2字节crc*/
						while(1){
							ret = Mcal1_Uart2ReadChar(&g_ucMcu1Uart2ParseBuffer[g_usMcu1Uart2ParseBufferLen],timeout);
							if(ret == 2){
								g_usMcu1Uart2ParseBufferLen++;
								/*提取到一包完整的数据 源地址+目标地址+命令+有效数据长度+2BYTE CRC*/
								if(g_usMcu1Uart2ParseBufferLen>= len+2){
									/*开始校验*/
									uint16_t usCrc = UartCom_CrcCheck(&g_ucMcu1Uart2ParseBuffer[0],len);
									if(usCrc == (g_ucMcu1Uart2ParseBuffer[g_usMcu1Uart2ParseBufferLen-2]<<8 | g_ucMcu1Uart2ParseBuffer[g_usMcu1Uart2ParseBufferLen-1])){
										//log_info("crc check ok");
										/*目标地址是手机则通过MCU1串口0转发数据*/
										AppUartCom_PrintfDevDataDire(g_ucMcu1Uart2ParseBuffer[0],g_ucMcu1Uart2ParseBuffer[1],g_ucMcu1Uart2ParseBuffer[2]);
										//log_info("[%s] send [%x] cmd to [%s]",AppUartCom_PrintfDevName(g_ucMcu1Uart2ParseBuffer[0]),g_ucMcu1Uart2ParseBuffer[2],AppUartCom_PrintfDevName(g_ucMcu1Uart2ParseBuffer[1]));
										
										if(g_ucMcu1Uart2ParseBuffer[1] == UART_COM_DATA_FORM_ADDR_PHONE){
											
											UartCom_Mcu1Uart0SendData(g_ucMcu1Uart2ParseBuffer[0],g_ucMcu1Uart2ParseBuffer[1],\
											g_ucMcu1Uart2ParseBuffer[2],&g_ucMcu1Uart2ParseBuffer[3],len-3);
											//log_info("UartCom_Mcu1Uart0SendData[%x]",g_ucMcu1Uart0ParseBuffer[2]);
											
										}
										
									} else {
										log_error("crc check failed");
									}
									/*取出一包完整数据-从新来解析*/
									g_usMcu1Uart2ParseBufferLen = 0;
									return;
								} else {
									
								}
					
							} else if (ret == 1){
								/*接收到信号量 无任何操作*/
							}else {
								/*接收超时丢弃这包*/
								log_error("read vailed data timeout");
								g_usMcu1Uart2ParseBufferLen = 0;
								return;
							}
							
						}
						
					}
					
				}else if(ret == 1){
					/*接收到信号量 无任何操作*/
					
				}else{
					/*接收超时丢弃这包*/
					log_error("parse data time timeout");
					g_usMcu1Uart2ParseBufferLen = 0;
					return;
				}
				
				
			}
				
		 } else{
			 g_usMcu1Uart2ParseBufferLen++;
			 if(g_usMcu1Uart2ParseBufferLen >= MCU1UART2_PARSER_BUFFER_LEN){
				 log_error("read %d byte not find frame head",MCU1UART2_PARSER_BUFFER_LEN);
				 g_usMcu1Uart2ParseBufferLen = 0;
			 }
		  }
		
	} else if (ret == 1){
		/*接收到信号量 无任何操作*/
	}else {
		/*接收超时,重新来解析*/
		g_usMcu1Uart2ParseBufferLen = 0;
		//log_error("recv data time out");
	}
	
}


/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 解析mcu2串口0接收的数据
Call By         : 
|******************************************************************************/
void AppUartCom_ParserMcu2Uart0DataTask(uint32_t timeout)
{
	int ret = 0;
	ret = Mcal2_Uart0ReadChar(&g_ucMcu2Uart0ParseBuffer[g_usMcu2Uart0ParseBufferLen],timeout);
	/*读取到数据*/
	if(ret == 2){
		/*取出帧头*/
		if((g_usMcu2Uart0ParseBufferLen) && (g_ucMcu2Uart0ParseBuffer[g_usMcu2Uart0ParseBufferLen-1] == UART_COM_FRAME_HAND_APP )\
			&&(g_ucMcu2Uart0ParseBuffer[g_usMcu2Uart0ParseBufferLen] == UART_COM_FRAME_HAND_LOW)){
			    /*清空数据缓存区*/
				memset(g_ucMcu2Uart0ParseBuffer,0,sizeof(g_ucMcu2Uart0ParseBuffer));
				g_usMcu2Uart0ParseBufferLen = 0;
			while(1){
				/*开始解析数据*/
				ret = Mcal2_Uart0ReadChar(&g_ucMcu2Uart0ParseBuffer[g_usMcu2Uart0ParseBufferLen],timeout);
				
				if(ret == 2){
					/*长度等于=源地址+目的地址+命令+有效长度*/
					int len = g_ucMcu2Uart0ParseBuffer[g_usMcu2Uart0ParseBufferLen];
					if(len > 128+6){
						/*超过协议规定的长度 重新来解析*/
						log_error("len [%d] over protol",len);
						g_usMcu2Uart0ParseBufferLen = 0;
						return ;
					} else {
						/*开始读取数据*/
						/*索引偏移到长度的字段 3*/
						//log_info("will read len :%d",len);
						//g_usMcu2Uart0ParseBufferLen =1;
						/*读取一帧数据源地址+目的地址+命令+有效数据+2字节crc*/
						while(1){
							ret = Mcal2_Uart0ReadChar(&g_ucMcu2Uart0ParseBuffer[g_usMcu2Uart0ParseBufferLen],timeout);
							if(ret == 2){
								g_usMcu2Uart0ParseBufferLen++;
								/*提取到一包完整的数据 源地址+目标地址+命令+有效数据长度+2BYTE CRC*/
								if(g_usMcu2Uart0ParseBufferLen>= len+2){
									/*开始校验*/
									uint16_t usCrc = UartCom_CrcCheck(&g_ucMcu2Uart0ParseBuffer[0],len);
									if(usCrc == (g_ucMcu2Uart0ParseBuffer[g_usMcu2Uart0ParseBufferLen-2]<<8 | g_ucMcu2Uart0ParseBuffer[g_usMcu2Uart0ParseBufferLen-1])){
										//log_info("crc check ok");
										/*从机本身解析数据*/
										if(g_ucMcu2Uart0ParseBuffer[1] == UART_COM_DATA_FORM_ADDR_GD_SLAVE){
											
												switch(g_ucMcu2Uart0ParseBuffer[2]){
													
													
												   case APP_UART_BLEANDGD_FINDBOOT_CMD:
														AppOta_JumpBecauseFailed();
													break;
								
												case APP_UART_OTA_HANDSHAKE_CMD: 
													
												//AppOta_ResponseHandShake(&g_ucMcu2Uart0ParseBuffer[3],len-3);
												
												case APP_UART_OTA_APPTOBOOT_CMD: 
												AppOta_ResponseAppToBoot(&g_ucMcu2Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_SEED_CMD:
												AppOta_ResponseGetSeed(&g_ucMcu2Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_CAL_KEY_CMD:
												AppOta_ResponseCalKey(&g_ucMcu2Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_START_ADDR:
												AppOta_ResponseStartAddr(&g_ucMcu2Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_TOTAL_SIZE:
												AppOta_ResponseTotalSize(&g_ucMcu2Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_EARSE_FLASH_CMD:
												AppOta_ResponseEarseFlash(&g_ucMcu2Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_WRITE_DATA_CMD:
												AppOta_ResponseWriteData(&g_ucMcu2Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_CHECK_DATASUM_CMD:
													AppOta_ResponseCheckSumData(&g_ucMcu2Uart0ParseBuffer[3],len-3);
												break;
												
												case APP_UART_OTA_GET_BOOTTOAPP_CMD:
												AppOta_ResponseBootJumpApp(&g_ucMcu2Uart0ParseBuffer[3],len-3);
												break;
												
												default:break;
												
											}
											
										}
										
									} else {
										log_error("crc check failed");
									}
									/*取出一包完整数据-从新来解析*/
									g_usMcu2Uart0ParseBufferLen = 0;
									return;
								} else {
									
								}
								
							} else if (ret == 1){
								/*接收到信号量 无任何操作*/
							}else {
								/*接收超时丢弃这包*/
								log_error("read vailed data timeout");
								g_usMcu2Uart0ParseBufferLen = 0;
								return;
							}
							
						}
						
					}
					
				}else if(ret == 1){
					/*接收到信号量 无任何操作*/
					
				}else{
					/*接收超时丢弃这包*/
					log_error("parse data time timeout");
					g_usMcu2Uart0ParseBufferLen = 0;
					return;
				}
				
				
			}
				
		 } else{
			 g_usMcu2Uart0ParseBufferLen++;
			 if(g_usMcu2Uart0ParseBufferLen >= MCU2UART0_PARSER_BUFFER_LEN){
				 log_error("read %d byte not find frame head",MCU2UART0_PARSER_BUFFER_LEN);
				 g_usMcu2Uart0ParseBufferLen = 0;
			 }
		  }
		
	} else if (ret == 1){
		/*接收到信号量 无任何操作*/
	}else {
		/*接收超时,重新来解析*/
		g_usMcu2Uart0ParseBufferLen = 0;
		//log_error("recv data time out");
	}
	
	
}
