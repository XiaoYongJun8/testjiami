#ifndef _COMM_H
#define _COMM_H


#include "gd32f30x.h"


#define BUFFER_CNT		200					/*串口缓冲区长度*/
#define COMM_BAUDRATE	115200				/*通信接口波特率*/

extern uint8_t comm_tx_buf[BUFFER_CNT];		/*串口发收区*/


void Comm_Init(void);
void Usart0_Tx_Data( uint8_t *buf, uint16_t  length  );
void Usart1_Tx_Data( uint8_t *buf, uint16_t  length  );

#endif


