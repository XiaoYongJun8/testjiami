/*******************************************************************************
|  File Name:  fifo.h
|  Description:  Ring buffer FIFO for CAN TP receive queue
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
| 2026-06-24    01.00.00     AI        Port from UDS reference project
|
|******************************************************************************/

#ifndef _FIFO_H_
#define _FIFO_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct
{
    uint32_t head;
    uint32_t tail;
    uint32_t size;
    uint8_t *baseAddr;
} fifo_TypeDef;

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern uint8_t fifo_Init( fifo_TypeDef *pxFifo, uint8_t *pucData, uint32_t ulSize );
extern uint8_t fifo_DeInit( fifo_TypeDef *pxFifo );
extern uint8_t fifo_Reset( fifo_TypeDef *pxFifo );
extern uint32_t fifo_insert( fifo_TypeDef *pxFifo, uint8_t *pucData, uint32_t ulLen );
extern uint32_t fifo_retrieve( fifo_TypeDef *pxFifo, uint8_t *pucData, uint32_t ulLen );
extern uint32_t fifo_GetLen( fifo_TypeDef *pxFifo );
extern uint8_t fifo_NotFull( fifo_TypeDef *pxFifo );
extern uint32_t fifo_GetFreeSpace( fifo_TypeDef *pxFifo );
extern uint32_t Fifo_strchr( fifo_TypeDef *pxFifo, uint8_t ucData );

#ifdef __cplusplus
}
#endif

#endif /* _FIFO_H_ */
