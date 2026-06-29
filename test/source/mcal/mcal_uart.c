/*******************************************************************************
|  File Name:  mcal_uart.c
|  Description:  Implementation of the serial uart management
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

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "mcal_uart.h"
#include "mcal_irq.h"

#include "utils_ringbuff.h"

#include "gd32f30x.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define MCAL_UART0_LOST_DATA     0x01
#define MCAL_UART1_LOST_DATA     0x02
#define MCAL_UART2_LOST_DATA     0x04
#define MCAL_UART3_LOST_DATA     0x08
#define MCAL_UART0_RX_BUFF_FULL  0x10
#define MCAL_UART1_RX_BUFF_FULL  0x20
#define MCAL_UART2_RX_BUFF_FULL  0x40
#define MCAL_UART3_RX_BUFF_FULL  0x80
#define MCAL_UART0_TX_BUFF_FULL  0x100
#define MCAL_UART1_TX_BUFF_FULL  0x200
#define MCAL_UART2_TX_BUFF_FULL  0x400
#define MCAL_UART3_TX_BUFF_FULL  0x800

#define MCAL_UART_TX_BUFF_LEN    256

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    uint8_t ucUart0BusyFlag:1;
    uint8_t ucUart1BusyFlag:1;
    uint8_t ucUart2BusyFlag:1;
    uint8_t ucUart3BusyFlag:1;
} xUartState_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
#if ( MACL_UART0_AVAILABLE )
static xRingBuffer_t s_xUartTXBuffCtrl0;
static uint8_t s_ucUart0TXBuffArray[MCAL_UART_TX_BUFF_LEN];
static UartRXCallBack s_Uart0RXCallBackFun;
#endif
#if ( MACL_UART1_AVAILABLE )
static xRingBuffer_t s_xUartTXBuffCtrl1;
static uint8_t s_ucUart1TXBuffArray[MCAL_UART_TX_BUFF_LEN];
static UartRXCallBack s_Uart1RXCallBackFun;
#endif
#if ( MACL_UART2_AVAILABLE )
static xRingBuffer_t s_xUartTXBuffCtrl2;
static uint8_t s_ucUart2TXBuffArray[MCAL_UART_TX_BUFF_LEN];
static UartRXCallBack s_Uart2RXCallBackFun;
#endif
#if ( MACL_UART3_AVAILABLE )
static xRingBuffer_t s_xUartTXBuffCtrl3;
static uint8_t s_ucUart3TXBuffArray[MCAL_UART_TX_BUFF_LEN];
static UartRXCallBack s_Uart3RXCallBackFun;
#endif

static volatile uint32_t s_ulUartError = 0;
static volatile xUartState_t s_xUartRunstate = { 0 };

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

#if ( MACL_UART0_AVAILABLE )
/*******************************************************************************
Name            : McalUart_Uart0IRQHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 串口0中断处理
|******************************************************************************/
static void McalUart_Uart0IRQHandle( void )
{
//    uint8_t ucIrqFlag = UART0_GetITFlag();
//    uint8_t ucTempBuffArray[16];
//    uint8_t ucWriteLen = 0;
//    uint8_t ucTempLen = 0;

//    if ( ( ucIrqFlag == UART_II_RECV_RDY ) || ( ucIrqFlag == UART_II_RECV_TOUT ) ) {
//        while( R8_UART0_RFC && ( ucTempLen < sizeof( ucTempBuffArray ) ) ) {
//            ucTempBuffArray[ucTempLen++] = R8_UART0_RBR;
//        }
//        if ( s_Uart0RXCallBackFun ) {
//            ucWriteLen = s_Uart0RXCallBackFun( ucTempBuffArray, ucTempLen );
//            if ( ucWriteLen != ucTempLen ) {
//                s_ulUartError |= MCAL_UART0_RX_BUFF_FULL;
//            }
//        }
//    } else if ( ucIrqFlag == UART_II_THR_EMPTY ) {
//        ucTempLen = UtilsRingBuffer_Read( &s_xUartTXBuffCtrl0, ucTempBuffArray, UART_FIFO_SIZE );
//        for (uint8_t i = 0; i < ucTempLen; i++) {
//            R8_UART0_THR = ucTempBuffArray[i];
//        }
//        if ( ucTempLen < UART_FIFO_SIZE ) {
//            s_xUartRunstate.ucUart0BusyFlag = false;
//        }
//    }
}
#endif

#if ( MACL_UART1_AVAILABLE )
/*******************************************************************************
Name            : McalUart_Uart1IRQHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 串口1中断处理
|******************************************************************************/
void McalUart_Uart1IRQHandle( void )
{
    uint8_t ucIrqFlag = UART1_GetITFlag();
    uint8_t ucTempBuffArray[16];
    uint8_t ucWriteLen = 0;
    uint8_t ucTempLen = 0;

    if ( ( ucIrqFlag == UART_II_RECV_RDY ) || ( ucIrqFlag == UART_II_RECV_TOUT ) ) {
        while( R8_UART1_RFC && ( ucTempLen < sizeof( ucTempBuffArray ) ) ) {
            ucTempBuffArray[ucTempLen++] = R8_UART1_RBR;
        }
        if ( s_Uart1RXCallBackFun ) {
            ucWriteLen = s_Uart1RXCallBackFun( ucTempBuffArray, ucTempLen );
            if ( ucWriteLen != ucTempLen ) {
                s_ulUartError |= MCAL_UART1_RX_BUFF_FULL;
            }
        }
    } else if ( ucIrqFlag == UART_II_THR_EMPTY ) {
        ucTempLen = UtilsRingBuffer_Read( &s_xUartTXBuffCtrl1, ucTempBuffArray, UART_FIFO_SIZE );
        for (uint8_t i = 0; i < ucTempLen; i++) {
            R8_UART1_THR = ucTempBuffArray[i];
        }
        if ( ucTempLen < UART_FIFO_SIZE ) {
            s_xUartRunstate.ucUart1BusyFlag = false;
        }
    }
}
#endif

#if ( MACL_UART2_AVAILABLE )
/*******************************************************************************
Name            : McalUart_Uart2IRQHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 串口2中断处理
|******************************************************************************/
static void McalUart_Uart2IRQHandle( void )
{
    uint8_t ucIrqFlag = UART2_GetITFlag();
    uint8_t ucTempBuffArray[16];
    uint8_t ucWriteLen = 0;
    uint8_t ucTempLen = 0;

    if ( ( ucIrqFlag == UART_II_RECV_RDY ) || ( ucIrqFlag == UART_II_RECV_TOUT ) ) {
        while( R8_UART2_RFC && ( ucTempLen < sizeof( ucTempBuffArray ) ) ) {
            ucTempBuffArray[ucTempLen++] = R8_UART2_RBR;
        }
        if ( s_Uart2RXCallBackFun ) {
            ucWriteLen = s_Uart2RXCallBackFun( ucTempBuffArray, ucTempLen );
            if ( ucWriteLen != ucTempLen ) {
                s_ulUartError |= MCAL_UART2_RX_BUFF_FULL;
            }
        }
    } else if ( ucIrqFlag == UART_II_THR_EMPTY ) {
        ucTempLen = UtilsRingBuffer_Read( &s_xUartTXBuffCtrl2, ucTempBuffArray, UART_FIFO_SIZE );
        for (uint8_t i = 0; i < ucTempLen; i++) {
            R8_UART2_THR = ucTempBuffArray[i];
        }
        if ( ucTempLen < UART_FIFO_SIZE ) {
            s_xUartRunstate.ucUart2BusyFlag = false;
        }
    }
}
#endif

#if ( MACL_UART3_AVAILABLE )
/*******************************************************************************
Name            : McalUart_Uart3IRQHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 串口3中断处理
|******************************************************************************/
static void McalUart_Uart3IRQHandle( void )
{
    uint8_t ucIrqFlag = UART3_GetITFlag();
    uint8_t ucTempBuffArray[16];
    uint8_t ucWriteLen = 0;
    uint8_t ucTempLen = 0;

    if ( ( ucIrqFlag == UART_II_RECV_RDY ) || ( ucIrqFlag == UART_II_RECV_TOUT ) ) {
        while( R8_UART3_RFC && ( ucTempLen < sizeof( ucTempBuffArray ) ) ) {
            ucTempBuffArray[ucTempLen++] = R8_UART3_RBR;
        }
        if ( s_Uart3RXCallBackFun ) {
            ucWriteLen = s_Uart3RXCallBackFun( ucTempBuffArray, ucTempLen );
            if ( ucWriteLen != ucTempLen ) {
                s_ulUartError |= MCAL_UART3_RX_BUFF_FULL;
            }
        }
    } else if ( ucIrqFlag == UART_II_THR_EMPTY ) {
        ucTempLen = UtilsRingBuffer_Read( &s_xUartTXBuffCtrl3, ucTempBuffArray, UART_FIFO_SIZE );
        for (uint8_t i = 0; i < ucTempLen; i++) {
            R8_UART3_THR = ucTempBuffArray[i];
        }
        if ( ucTempLen < UART_FIFO_SIZE ) {
            s_xUartRunstate.ucUart3BusyFlag = false;
        }
    }
}
#endif

/*******************************************************************************
Name            : McalUart_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 串口0，1，2，3初始化
|******************************************************************************/
void McalUart_Init( void )
{
//    /* deinitialize DMA channel3(USART0 tx) */
//    dma_deinit(DMA0, DMA_CH3);
//    dma_struct_para_init(&dma_init_struct);

//    dma_init_struct.direction = DMA_MEMORY_TO_PERIPHERAL;
//    dma_init_struct.memory_addr = (uint32_t)txbuffer;
//    dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
//    dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
//    dma_init_struct.number = ARRAYNUM(txbuffer);
//    dma_init_struct.periph_addr = USART0_DATA_ADDRESS;
//    dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
//    dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
//    dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
//    dma_init(DMA0, DMA_CH3, &dma_init_struct);

//    /* deinitialize DMA channel4 (USART0 rx) */
//    dma_deinit(DMA0, DMA_CH4);
//    dma_struct_para_init(&dma_init_struct);

//    dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;
//    dma_init_struct.memory_addr = (uint32_t)rxbuffer;
//    dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
//    dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
//    dma_init_struct.number = 10;
//    dma_init_struct.periph_addr = USART0_DATA_ADDRESS;
//    dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
//    dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
//    dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
//    dma_init(DMA0, DMA_CH4, &dma_init_struct);

//    /* configure DMA mode */
//    dma_circulation_disable(DMA0, DMA_CH3);
//    dma_memory_to_memory_disable(DMA0, DMA_CH3);
//    dma_circulation_disable(DMA0, DMA_CH4);
//    dma_memory_to_memory_disable(DMA0, DMA_CH4);
//    
//    /* enable USART DMA for reception */
//    usart_dma_receive_config(USART0, USART_RECEIVE_DMA_ENABLE);
//    /* enable DMA0 channel4 transfer complete interrupt */
//    dma_interrupt_enable(DMA0, DMA_CH4, DMA_INT_FTF);
//    /* enable DMA0 channel4 */
//    dma_channel_enable(DMA0, DMA_CH4);
//    /* enable USART DMA for transmission */
//    usart_dma_transmit_config(USART0, USART_TRANSMIT_DMA_ENABLE);
//    /* enable DMA0 channel3 transfer complete interrupt */
//    dma_interrupt_enable(DMA0, DMA_CH3, DMA_INT_FTF);
//    /* enable DMA0 channel3 */
//    dma_channel_enable(DMA0, DMA_CH3);
#if ( MACL_UART0_AVAILABLE )
    UtilsRingBuffer_Init( &s_xUartTXBuffCtrl0, s_ucUart0TXBuffArray, sizeof( s_ucUart0TXBuffArray ) );
    McalIrq_CallbackRegistered( eMcalUart0Irq, McalUart_Uart0IRQHandle );
    McalIrq_Config( eMcalUart0Irq, true );
#endif
#if ( MACL_UART1_AVAILABLE )
    UtilsRingBuffer_Init( &s_xUartTXBuffCtrl1, s_ucUart1TXBuffArray, sizeof( s_ucUart1TXBuffArray ) );
    UART1_Reset();
    UART1_DefInit();
    UART1_ByteTrigCfg( UART_4BYTE_TRIG );
    UART1_INTCfg( ENABLE, RB_IER_RECV_RDY | RB_IER_THR_EMPTY );
    McalIrq_CallbackRegistered( eMcalUart1Irq, McalUart_Uart1IRQHandle );
    McalIrq_Config( eMcalUart1Irq, true );
#endif
#if ( MACL_UART2_AVAILABLE )
    UtilsRingBuffer_Init( &s_xUartTXBuffCtrl2, s_ucUart2TXBuffArray, sizeof( s_ucUart2TXBuffArray ) );
    UART2_Reset();
    UART2_DefInit();
    UART2_ByteTrigCfg( UART_4BYTE_TRIG );
    UART2_INTCfg( ENABLE, RB_IER_RECV_RDY | RB_IER_THR_EMPTY );
    McalIrq_CallbackRegistered( eMcalUart2Irq, McalUart_Uart2IRQHandle );
    McalIrq_Config( eMcalUart2Irq, true );
#endif
#if ( MACL_UART3_AVAILABLE )
    UtilsRingBuffer_Init( &s_xUartTXBuffCtrl3, s_ucUart3TXBuffArray, sizeof( s_ucUart3TXBuffArray ) );
    UART3_Reset();
    UART3_DefInit();
    UART3_ByteTrigCfg( UART_4BYTE_TRIG );
    UART3_INTCfg( ENABLE, RB_IER_RECV_RDY | RB_IER_THR_EMPTY );
    McalIrq_CallbackRegistered( eMcalUart3Irq, McalUart_Uart3IRQHandle );
    McalIrq_Config( eMcalUart3Irq, true );
#endif
}

/*******************************************************************************
Name            : McalUart_Send
Parameters(in)  : eType:串口类型/序号
                  pucData:待发送数据指针
                  usDataLen:带发送数据长度
Parameters(out) : None
Return value    : 成功发送数据长度
Description     : 串口数据发送
|******************************************************************************/
uint16_t McalUart_Send( eUartType_e eType, uint8_t* pucData, uint16_t usDataLen )
{
    uint16_t usSendLen = 0;
    uint16_t usTempLen = usDataLen;

    if ( eType >= eUartTypeMax ) {
        return 0;
    }

    if ( s_ulUartError ) {
        s_ulUartError = 0;
        // todo
    }

    if ( eType == eUartNum0 ) {
#if ( MACL_UART0_AVAILABLE )
        if ( s_xUartRunstate.ucUart0BusyFlag == true ) {
            usSendLen = UtilsRingBuffer_Write( &s_xUartTXBuffCtrl0, pucData, usTempLen );
        } else {
            if ( usTempLen > 0 ) {
                s_xUartRunstate.ucUart0BusyFlag = true;
                usSendLen += UtilsRingBuffer_Write( &s_xUartTXBuffCtrl0, pucData, usTempLen );
            }
        }
        if( usDataLen != usSendLen ) {
            s_ulUartError |= MCAL_UART0_TX_BUFF_FULL;
        }
#endif
    } else if ( eType == eUartNum1 ) {
#if ( MACL_UART1_AVAILABLE )
        if ( s_xUartRunstate.ucUart1BusyFlag == true ) {
            usSendLen = UtilsRingBuffer_Write( &s_xUartTXBuffCtrl1, pucData, usTempLen );
        } else {
            while( ( R8_UART1_TFC != UART_FIFO_SIZE ) && usTempLen ) {
                R8_UART1_THR = *pucData++;
                usTempLen--;
                usSendLen++;
            }
            if ( usTempLen > 0 ) {
                s_xUartRunstate.ucUart1BusyFlag = true;
                usSendLen += UtilsRingBuffer_Write( &s_xUartTXBuffCtrl1, pucData, usTempLen );
            }
        }
        if( usDataLen != usSendLen ) {
            s_ulUartError |= MCAL_UART1_TX_BUFF_FULL;
        }
#endif
    } else if ( eType == eUartNum2 ) {
#if ( MACL_UART2_AVAILABLE )
        if ( s_xUartRunstate.ucUart2BusyFlag == true ) {
            usSendLen = UtilsRingBuffer_Write( &s_xUartTXBuffCtrl2, pucData, usTempLen );
        } else {
            while( ( R8_UART2_TFC != UART_FIFO_SIZE ) && usTempLen ) {
                R8_UART2_THR = *pucData++;
                usTempLen--;
                usSendLen++;
            }
            if ( usTempLen > 0 ) {
                s_xUartRunstate.ucUart2BusyFlag = true;
                usSendLen += UtilsRingBuffer_Write( &s_xUartTXBuffCtrl2, pucData, usTempLen );
            }
        }
        if( usDataLen != usSendLen ) {
            s_ulUartError |= MCAL_UART2_TX_BUFF_FULL;
        }
#endif
    } else if ( eType == eUartNum3 ) {
#if ( MACL_UART3_AVAILABLE )
        if ( s_xUartRunstate.ucUart3BusyFlag == true ) {
            usSendLen = UtilsRingBuffer_Write( &s_xUartTXBuffCtrl3, pucData, usTempLen );
        } else {
            while( ( R8_UART3_TFC != UART_FIFO_SIZE ) && usTempLen ) {
                R8_UART3_THR = *pucData++;
                usTempLen--;
                usSendLen++;
            }
            if ( usTempLen > 0 ) {
                s_xUartRunstate.ucUart3BusyFlag = true;
                usSendLen += UtilsRingBuffer_Write( &s_xUartTXBuffCtrl3, pucData, usTempLen );
            }
        }
        if( usDataLen != usSendLen ) {
            s_ulUartError |= MCAL_UART3_TX_BUFF_FULL;
        }
#endif
    }

    return usSendLen;
}

/*******************************************************************************
Name            : McalUart_RXCallbackRegistered
Parameters(in)  : eType:串口类型/序号
                  CB:串口接收回调函数
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 串口数据接收回调注册
|******************************************************************************/
int32_t McalUart_RXCallbackRegistered( eUartType_e eType, UartRXCallBack CB)
{
    if ( eType >= eUartTypeMax ) {
        return -1;
    }

    if ( eType == eUartNum0 ) {
#if ( MACL_UART0_AVAILABLE )
        s_Uart0RXCallBackFun = CB;
#endif
    } else if ( eType == eUartNum1 ) {
#if ( MACL_UART1_AVAILABLE )
        s_Uart1RXCallBackFun = CB;
#endif
    } else if ( eType == eUartNum2 ) {
#if ( MACL_UART2_AVAILABLE )
        s_Uart2RXCallBackFun = CB;
#endif
    } else if ( eType == eUartNum3 ) {
#if ( MACL_UART3_AVAILABLE )
        s_Uart3RXCallBackFun = CB;
#endif
    }

    return 0;
}
