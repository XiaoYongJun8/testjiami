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

#if!defined (__MCAL_UART_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define __MCAL_UART_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include <stdlib.h>

#include "gd32f30x_libopt.h"

/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */

/*当使用发布版本的时候要打开该宏定义屏蔽JLINK调试输出信息*/
//#define BLE_RELEASE


								 
								 

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
	MCAL_UART_COM1 = 0,
	MCAL_UART_COM_MAX
	
}Mcal_UartCom_t;

typedef enum {
	MCAL1_UART0_BLE_COM1 = 0,
	MCAL1_UART2_MCU2_COM2,
	MCAL1_UART_COM_MAX,
	
}Mcal1_UartCom_t;

typedef enum {
	MCAL2_UART0_TO_MCU1_COM1 = 0,
	MCAL2_UART_COM_MAX,
	
}Mcal2_UartCom_t;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
	uint32_t ulUsart;
	uint32_t ulBaudRate;
	uint32_t ulDataBits;
	uint32_t ulStopBits;
	uint32_t ulParity;
	uint32_t ulRecvTimeOut;
	usart_interrupt_enum  xInterrupt;
	uint8_t* ucPrecvBuff;
	uint16_t usRecvBuffSize;
	uint8_t ucBufId;
	
}Mcal_UartConfig_t;
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern void Mcal1_UartInit(void);
extern void Mcal2_UartInit(void);
extern uint8_t Mcal1_UartGetFifoId(Mcal1_UartCom_t com);
extern uint8_t Mcal2_UartGetFifoId(Mcal2_UartCom_t com);
extern void Mcal1_UartSendData(Mcal1_UartCom_t com,uint8_t *p_data, uint16_t data_len);
extern void Mcal2_UartSendData(Mcal2_UartCom_t com,uint8_t *p_data, uint16_t data_len);

extern int Mcal1_Uart0ReadChar(unsigned char *c, uint32_t timeout);
extern int Mcal1_Uart2ReadChar(unsigned char *c, uint32_t timeout);

extern int Mcal2_Uart0ReadChar(unsigned char *c, uint32_t timeout);

#endif
/*EOF*/
