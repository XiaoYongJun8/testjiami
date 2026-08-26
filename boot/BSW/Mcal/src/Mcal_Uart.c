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
#include "Mcal_Uart.h"
#include "LogUtil.h"
#include "Mcal_CycleBuffer.h"
#include "std_sysm.h"
#include "ring_buffer.h"
#include "platform_config.h"


#include "AppOs.h"
/*******************************************************************************
|    Macro Definition
|******************************************************************************/



#define MCAL1_UART0_BLE_RXFIFO_SIZE   1
#define MCAL1_UART2_MCU2_RXFIFO_SIZE   1

#define MCAL2_UART2_MCU1_RXFIFO_SIZE   1
/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

static uint8_t g_ucUart0BleRecvBuf[MCAL1_UART0_BLE_RXFIFO_SIZE] = {0};
static uint8_t g_ucUart2Mcu2RecvBuf[MCAL1_UART2_MCU2_RXFIFO_SIZE] = {0};

static uint8_t g_ucUart2Mcu1RecvBuf[MCAL2_UART2_MCU1_RXFIFO_SIZE] = {0};


static  ring_buffer g_xMcal1Uart0RingBuffer;
static  ring_buffer g_xMcal1Uart2RingBuffer;

static  ring_buffer g_xMcal2Uart0RingBuffer;

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

Mcal_UartConfig_t g_xMcal1_UartConfig_Table[MCAL1_UART_COM_MAX] = 
{
	/*端口号-波特率-数据位-停止位-校验位-接收超时时间-中断类型-中断接收缓存地址-接收缓存区大小-队列的id*/
	{USART0,115200,USART_WL_8BIT,USART_STB_1BIT,USART_PM_NONE,0,USART_INT_RBNE,g_ucUart0BleRecvBuf,MCAL1_UART0_BLE_RXFIFO_SIZE,0},/*和蓝牙通信的串口*/
	{USART2,115200,USART_WL_8BIT,USART_STB_1BIT,USART_PM_NONE,0,USART_INT_RBNE,g_ucUart2Mcu2RecvBuf,MCAL1_UART2_MCU2_RXFIFO_SIZE,0},/*和MCU2通信的串口*/
};

Mcal_UartConfig_t g_xMcal2_UartConfig_Table[MCAL2_UART_COM_MAX] = 
{
	/*端口号-波特率-数据位-停止位-校验位-接收超时时间-中断类型-中断接收缓存地址-接收缓存区大小-队列的id*/
	{USART0,115200,USART_WL_8BIT,USART_STB_1BIT,USART_PM_NONE,0,USART_INT_RBNE,g_ucUart2Mcu1RecvBuf,MCAL2_UART2_MCU1_RXFIFO_SIZE,0},/*和MCU1的串口2通信的串口*/
};
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static void Mcal_UartConfig(Mcal_UartConfig_t* pconfig);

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
static void Mcal_UartConfig(Mcal_UartConfig_t* pconfig)
{
	usart_baudrate_set(pconfig->ulUsart,pconfig->ulBaudRate);
	
	usart_word_length_set(pconfig->ulUsart,pconfig->ulDataBits);
	
	usart_stop_bit_set(pconfig->ulUsart,pconfig->ulStopBits);
	
	usart_parity_config(pconfig->ulUsart,pconfig->ulParity);
	
	
	usart_receive_config(pconfig->ulUsart, USART_RECEIVE_ENABLE);
    usart_transmit_config(pconfig->ulUsart, USART_TRANSMIT_ENABLE);
	
	if(pconfig->ulRecvTimeOut != 0){
		usart_receiver_timeout_enable(pconfig->ulUsart);
		usart_receiver_timeout_threshold_config(pconfig->ulUsart,pconfig->ulRecvTimeOut);
	}
	
	
	#if APPUSE_OS == 0
	CycBuf_Open(&pconfig->ucBufId,pconfig->ucPrecvBuff,pconfig->usRecvBuffSize);
	#endif
	
	usart_enable(pconfig->ulUsart);
	
	
	usart_interrupt_enable(pconfig->ulUsart,pconfig->xInterrupt);
	
	
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal1_UartInit(void)
{
	/*初始化RingBuffer*/
	
	ring_buffer_init(&g_xMcal1Uart0RingBuffer);
	ring_buffer_init(&g_xMcal1Uart2RingBuffer);
	for(int iterator = 0; iterator < MCAL1_UART_COM_MAX; iterator++){
		Mcal_UartConfig(&g_xMcal1_UartConfig_Table[iterator]);
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal2_UartInit(void)
{
		/*初始化RingBuffer*/
	ring_buffer_init(&g_xMcal2Uart0RingBuffer);
	for(int iterator = 0; iterator < MCAL2_UART_COM_MAX; iterator++){
		Mcal_UartConfig(&g_xMcal2_UartConfig_Table[iterator]);
	}
}


/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t Mcal1_UartGetFifoId(Mcal1_UartCom_t com)
{
	Mcal_UartConfig_t* pconfig = &g_xMcal1_UartConfig_Table[com];
	return pconfig->ucBufId;

}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t Mcal2_UartGetFifoId(Mcal2_UartCom_t com)
{
	Mcal_UartConfig_t* pconfig = &g_xMcal2_UartConfig_Table[com];
	return pconfig->ucBufId;

}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal1_UartSendData(Mcal1_UartCom_t com,uint8_t *p_data, uint16_t data_len)
{
	Mcal_UartConfig_t* pconfig = &g_xMcal1_UartConfig_Table[com];
	for(int iterator = 0; iterator < data_len; iterator++){
		   usart_data_transmit(pconfig->ulUsart, p_data[iterator]);
           while(RESET == usart_flag_get(pconfig->ulUsart, USART_FLAG_TBE));
	}
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal2_UartSendData(Mcal2_UartCom_t com,uint8_t *p_data, uint16_t data_len)
{
	Mcal_UartConfig_t* pconfig = &g_xMcal2_UartConfig_Table[com];
	for(int iterator = 0; iterator < data_len; iterator++){
		   usart_data_transmit(pconfig->ulUsart, p_data[iterator]);
           while(RESET == usart_flag_get(pconfig->ulUsart, USART_FLAG_TBE));
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void USART0_IRQHandler(void)
{
	  uint8_t rdata = 0;
//	  Mcal_UartConfig_t* pconfig  = NULL;
//	  if(SYSM_GetDevRole() == MCU_MASTER){
//		  pconfig = &g_xMcal1_UartConfig_Table[MCAL1_UART0_BLE_COM1];  
//	  } else{
//		  pconfig = &g_xMcal2_UartConfig_Table[MCAL2_UART0_TO_MCU1_COM1];  
//	  }
	  
	  if(RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_RBNE)){
		  

        /* read one byte from the receive data register */
        rdata = (uint8_t)usart_data_receive(USART0);
		//log_info("%0x",rdata);
		#if APPUSE_OS == 0  
		CycBuf_Write(pconfig->ucBufId,&rdata,1);
		  
		#else 
		  if(SYSM_GetDevRole() == MCU_MASTER){
			if(AppOs_GetSemListHandle(APPOS_MCU1_UART0_SEM)!=NULL){
				ring_buffer_write(rdata, &g_xMcal1Uart0RingBuffer);
			    AppOs_ReleaseSem(AppOs_GetSemListHandle(APPOS_MCU1_UART0_SEM),1);
			}
			
		  } else{
			  if(AppOs_GetSemListHandle(APPOS_MCU2_UART0_SEM)!=NULL){
					ring_buffer_write(rdata, &g_xMcal2Uart0RingBuffer);
					AppOs_ReleaseSem(AppOs_GetSemListHandle(APPOS_MCU2_UART0_SEM),1);
			  }				  
			
		  }
		
		  
	    #endif

    } 
	  
	if(RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_IDLE)){
		
		rdata = (uint8_t)usart_data_receive(USART0);
		usart_interrupt_flag_clear(USART0,USART_INT_FLAG_IDLE);
		//log_info("%0x",rdata);
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void USART2_IRQHandler(void)
{
		uint8_t rdata = 0;
		//Mcal_UartConfig_t* pconfig  = NULL;

		//pconfig = &g_xMcal1_UartConfig_Table[MCAL1_UART2_MCU2_COM2];  

	  if(RESET != usart_interrupt_flag_get(USART2, USART_INT_FLAG_RBNE)){
        /* read one byte from the receive data register */
        rdata = (uint8_t)usart_data_receive(USART2);
		 //log_info("%0x",rdata);
		#if APPUSE_OS == 0  
		CycBuf_Write(pconfig->ucBufId,&rdata,1);
		  
		#else
		  if(AppOs_GetSemListHandle(APPOS_MCU1_UART2_SEM)!=NULL){
			  ring_buffer_write(rdata, &g_xMcal1Uart2RingBuffer);
		      AppOs_ReleaseSem(AppOs_GetSemListHandle(APPOS_MCU1_UART2_SEM),1);  
		  }
		  
		  
		#endif
    } 
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 0:在time时间内没有获取到信号量;1:获取到了信号量  2:获取到了串口数据
Call By         : 
|******************************************************************************/
int Mcal1_Uart0ReadChar(unsigned char *c, uint32_t timeout)
{
	int ret  = 0;
	while (1)
	{
		/*获取到数据*/
	    if (0 == ring_buffer_read((unsigned char *)c, &g_xMcal1Uart0RingBuffer)){
				return 2;
		} else {
			/*没有数据*/
			#if APPUSE_OS == 1
			ret  = AppOs_TakeSem(AppOs_GetSemListHandle(APPOS_MCU1_UART0_SEM),timeout,0);
			return ret;
			
			#endif
		}
	}		
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 0:在time时间内没有获取到信号量;1:获取到了信号量  2:获取到了串口数据
Call By         : 
|******************************************************************************/
int Mcal1_Uart2ReadChar(unsigned char *c, uint32_t timeout)
{
	int ret  = 0;
	while (1)
	{
		/*获取到数据*/
	    if (0 == ring_buffer_read((unsigned char *)c, &g_xMcal1Uart2RingBuffer)){
				return 2;
		} else {
			/*没有数据*/
			#if APPUSE_OS == 1
			ret  = AppOs_TakeSem(AppOs_GetSemListHandle(APPOS_MCU1_UART2_SEM),timeout,0);
			return ret;
			
			#endif
		}
	}		
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 0:在time时间内没有获取到信号量;1:获取到了信号量  2:获取到了串口数据
Call By         : 
|******************************************************************************/
int Mcal2_Uart0ReadChar(unsigned char *c, uint32_t timeout)
{
	int ret  = 0;
	while (1)
	{
		/*获取到数据*/
	    if (0 == ring_buffer_read((unsigned char *)c, &g_xMcal2Uart0RingBuffer)){
				return 2;
		} else {
			/*没有数据*/
			#if APPUSE_OS == 1
			ret  = AppOs_TakeSem(AppOs_GetSemListHandle(APPOS_MCU2_UART0_SEM),timeout,0);
			return ret;
			
			#endif
		}
	}		
}
