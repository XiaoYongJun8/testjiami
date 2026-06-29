/*******************************************************************************
|  File Name:  mcal_uart.h
|  Description:  Head file of the serial uart management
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

#ifndef _MCAL_UART_H_
#define _MCAL_UART_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define MACL_UART0_AVAILABLE    1
#define MACL_UART1_AVAILABLE    0
#define MACL_UART2_AVAILABLE    0
#define MACL_UART3_AVAILABLE    0

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eUartNum0 = 0,
    eUartNum1,
    eUartNum2,
    eUartNum3,
    eUartNumMax
} eUartIndex_e;

typedef enum {
    eUartLog0 = eUartNum0,
    eUartTypeMax,
} eUartType_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef uint32_t (*UartRXCallBack)( uint8_t* pucData, uint32_t ulDataLen );

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void McalUart_Init( void );
uint16_t McalUart_Send( eUartType_e eType, uint8_t* pucData, uint16_t usDataLen );
int32_t McalUart_RXCallbackRegistered( eUartType_e eType, UartRXCallBack CB );

#ifdef __cplusplus
}
#endif

#endif /* _MCAL_UART_H_ */
