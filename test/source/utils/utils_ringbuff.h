/*******************************************************************************
|  File Name:  utils_ringbuff.h
|  Description:  Head file of the ring buffer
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

#ifndef _UTILS_RING_BUFF_H_
#define _UTILS_RING_BUFF_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#ifndef UTILS_RING_BUFFER_THREAD_SAFE
#define UTILS_RING_BUFFER_THREAD_SAFE 0U
#endif

#if UTILS_RING_BUFFER_THREAD_SAFE == 1U
    #ifndef UTILS_RING_BUFFER_LOCK
    #error "UTILS_RING_BUFFER_THREAD_SAFE enabled but UTILS_RING_BUFFER_LOCK not defined!"
    #define UTILS_RING_BUFFER_LOCK( pxRingBuffer )
    #endif

    #ifndef UTILS_RING_BUFFER_UNLOCK
    #error "UTILS_RING_BUFFER_THREAD_SAFE enabled but UTILS_RING_BUFFER_UNLOCK not defined!"
    #define UTILS_RING_BUFFER_UNLOCK( pxRingBuffer )
    #endif
#else
    #define UTILS_RING_BUFFER_LOCK( pxRingBuffer )    ( (void)0 )
    #define UTILS_RING_BUFFER_UNLOCK( pxRingBuffer )  ( (void)0 )
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    /* Size of ring buffer */
    uint32_t ulBufferSize;
    /* Index of write */
    uint32_t ulWriteIndex;
    /* Index of read */
    uint32_t ulReadIndex;
    /* Pointer to buffer saved data */
    uint8_t *pucBuffer;

#if UTILS_RING_BUFFER_THREAD_SAFE == 1U
    /* Mutex lock for multithreading */
    void* pMutex;
#endif
} xRingBuffer_t;

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
int32_t UtilsRingBuffer_Init( xRingBuffer_t *pxRingBuffer, uint8_t *pucBuff, uint32_t ulBuffSize );
uint32_t UtilsRingBuffer_Write( xRingBuffer_t *pxRingBuffer, uint8_t const *pucWriteData, uint32_t ulLength );
uint32_t UtilsRingBuffer_Read( xRingBuffer_t *pxRingBuffer, uint8_t *pucReadData, uint32_t ulLength );
uint32_t UtilsRingBuffer_Pick( xRingBuffer_t *pxRingBuffer, uint8_t *pucPickData, uint32_t ulLength );
uint32_t UtilsRingBuffer_ItemsCountGet( xRingBuffer_t *pxRingBuffer );
uint32_t UtilsRingBuffer_SurplusSpaceGet( xRingBuffer_t *pxRingBuffer );
void UtilsRingBuffer_Clean( xRingBuffer_t *pxRingBuffer, uint32_t ulLength );

#ifdef __cplusplus
}
#endif

#endif /* _UTILS_RING_BUFF_H_ */
