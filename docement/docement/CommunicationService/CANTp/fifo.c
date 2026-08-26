/*******************************************************************************
|  File Name:  fifo.c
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

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "fifo.h"
#include <string.h>
#include "FreeRTOS.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define minimum( x, y )  ( ( ( x ) < ( y ) ) ? ( x ) : ( y ) )

#define FIFODISABLE_INTERRUPTS()			portDISABLE_INTERRUPTS()	
#define FIFOENABLE_INTERRUPTS()				portENABLE_INTERRUPTS()	

/*******************************************************************************
|    Function Source Code
|******************************************************************************/
/*******************************************************************************
Name            : fifo_Init
Parameters(in)  : pxFifo  - FIFO 结构体指针
                  pucData - FIFO 缓存区指针
                  ulSize  - FIFO 缓存区大小
Parameters(out) : None
Return value    : 0-成功, 1-失败
Description     : 初始化 FIFO 结构体并绑定缓存区
Call By         : ComServ_CanTpIf_Init
|******************************************************************************/
uint8_t fifo_Init( fifo_TypeDef *pxFifo, uint8_t *pucData, uint32_t ulSize )
{
    if ( pxFifo == NULL ) {
        return 1U;
    }

    if ( ulSize == 0U ) {
        memset( (uint8_t *)pxFifo, 0x00, sizeof( fifo_TypeDef ) );
        return 1U;
    }

    pxFifo->baseAddr = pucData;
    if ( pxFifo->baseAddr == NULL ) {
        return 1U;
    }

    memset( pxFifo->baseAddr, 0x00, ulSize );
    pxFifo->head = 0U;
    pxFifo->tail = 0U;
    pxFifo->size = ulSize;

    return 0U;
}

/*******************************************************************************
Name            : fifo_DeInit
Parameters(in)  : pxFifo - FIFO 结构体指针
Parameters(out) : None
Return value    : 0-成功, 1-失败
Description     : 反初始化 FIFO，清空结构体与缓存区
Call By         : 上层模块
|******************************************************************************/
uint8_t fifo_DeInit( fifo_TypeDef *pxFifo )
{
    if ( ( pxFifo == NULL ) || ( pxFifo->baseAddr == NULL ) ) {
        return 1U;
    }

    memset( pxFifo->baseAddr, 0x00, pxFifo->size );
    memset( (uint8_t *)pxFifo, 0x00, sizeof( fifo_TypeDef ) );

    return 0U;
}

/*******************************************************************************
Name            : fifo_Reset
Parameters(in)  : pxFifo - FIFO 结构体指针
Parameters(out) : None
Return value    : 0-成功, 1-失败
Description     : 复位 FIFO 读写指针并清空缓存区
Call By         : 上层模块
|******************************************************************************/
uint8_t fifo_Reset( fifo_TypeDef *pxFifo )
{
    if ( ( pxFifo == NULL ) || ( pxFifo->baseAddr == NULL ) ) {
        return 1U;
    }

    memset( pxFifo->baseAddr, 0x00, pxFifo->size );
    pxFifo->head = 0U;
    pxFifo->tail = 0U;

    return 0U;
}
/*******************************************************************************
Name            : fifo_GetLen
Parameters(in)  : pxFifo - FIFO 结构体指针
Parameters(out) : None
Return value    : FIFO 中已存储数据字节数
Description     : 获取 FIFO 当前数据长度
Call By         : CANTp 接收任务
|******************************************************************************/
uint32_t fifo_GetLen( fifo_TypeDef *pxFifo )
{
    if ( pxFifo == NULL ) {
        return 0U;
    }

    return ( pxFifo->tail - pxFifo->head );
}

/*******************************************************************************
Name            : fifo_GetFreeSpace
Parameters(in)  : pxFifo - FIFO 结构体指针
Parameters(out) : None
Return value    : FIFO 剩余可用空间字节数
Description     : 获取 FIFO 剩余空闲空间
Call By         : 上层模块
|******************************************************************************/
uint32_t fifo_GetFreeSpace( fifo_TypeDef *pxFifo )
{
    if ( pxFifo == NULL ) {
        return 0U;
    }

    return ( pxFifo->size - ( pxFifo->tail - pxFifo->head ) );
}

/*******************************************************************************
Name            : fifo_NotFull
Parameters(in)  : pxFifo - FIFO 结构体指针
Parameters(out) : None
Return value    : 1-未满, 0-已满
Description     : 判断 FIFO 是否未满
Call By         : 上层模块
|******************************************************************************/
uint8_t fifo_NotFull( fifo_TypeDef *pxFifo )
{
    if ( pxFifo == NULL ) {
        return 0U;
    }

    return ( ( pxFifo->tail - pxFifo->head ) != pxFifo->size ) ? 1U : 0U;
}

/*******************************************************************************
Name            : fifo_insert
Parameters(in)  : pxFifo  - FIFO 结构体指针
                  pucData  - 待写入数据指针
                  ulLen    - 待写入数据长度
Parameters(out) : None
Return value    : 实际写入的字节数
Description     : 向 FIFO 尾部写入数据
Call By         : ComServ_CanTpIf_RxIndication
|******************************************************************************/
uint32_t fifo_insert( fifo_TypeDef *pxFifo, uint8_t *pucData, uint32_t ulLen )
{
    uint32_t ulRealLen;
    uint32_t ulOffset;
    uint32_t ulEnd;

    if ( ( pxFifo == NULL ) || ( pucData == NULL ) ) {
        return 0U;
    }
	
	
	FIFODISABLE_INTERRUPTS();	
    ulOffset = pxFifo->size - ( pxFifo->tail - pxFifo->head );
    ulRealLen = minimum( ulLen, ulOffset );
    ulOffset = pxFifo->tail % pxFifo->size;
    ulEnd = minimum( ulRealLen, pxFifo->size - ulOffset );
	FIFOENABLE_INTERRUPTS()	;

    memcpy( pxFifo->baseAddr + ulOffset, pucData, ulEnd );
    memcpy( pxFifo->baseAddr, pucData + ulEnd, ulRealLen - ulEnd );
	
	FIFODISABLE_INTERRUPTS();	
    pxFifo->tail += ulRealLen;
	FIFOENABLE_INTERRUPTS()	;

    return ulRealLen;
}

/*******************************************************************************
Name            : fifo_retrieve
Parameters(in)  : pxFifo - FIFO 结构体指针
                  ulLen  - 期望读取的数据长度
Parameters(out) : pucData - 读取数据输出缓冲区
Return value    : 实际读取的字节数
Description     : 从 FIFO 头部读取数据
Call By         : CANTp 接收任务
|******************************************************************************/
uint32_t fifo_retrieve( fifo_TypeDef *pxFifo, uint8_t *pucData, uint32_t ulLen )
{
    uint32_t ulRealLen;
    uint32_t ulOffset;
    uint32_t ulEnd;

    if ( ( pxFifo == NULL ) || ( pucData == NULL ) ) {
        return 0U;
    }
	FIFODISABLE_INTERRUPTS();
    ulOffset = pxFifo->tail - pxFifo->head;
    ulRealLen = minimum( ulLen, ulOffset );
    ulOffset = pxFifo->head % pxFifo->size;
    ulEnd = minimum( ulRealLen, pxFifo->size - ulOffset );
	FIFOENABLE_INTERRUPTS()	;

    memcpy( pucData, pxFifo->baseAddr + ulOffset, ulEnd );
    memcpy( pucData + ulEnd, pxFifo->baseAddr, ulRealLen - ulEnd );
	
	FIFODISABLE_INTERRUPTS();	
    pxFifo->head += ulRealLen;
	FIFOENABLE_INTERRUPTS()	;
	
    return ulRealLen;
}

/*******************************************************************************
Name            : Fifo_strchr
Parameters(in)  : pxFifo - FIFO 结构体指针
                  ucData - 待查找的字节
Parameters(out) : None
Return value    : 从 FIFO 头部到首次匹配字节的数据长度，0 表示未找到
Description     : 在 FIFO 中查找指定字节的首次出现位置
Call By         : 上层模块
|******************************************************************************/
uint32_t Fifo_strchr( fifo_TypeDef *pxFifo, uint8_t ucData )
{
    uint32_t ulRemaining;
    uint32_t ulLen = 0U;
    uint32_t ulHead;

    if ( pxFifo == NULL ) {
        return 0U;
    }

    ulHead = pxFifo->head;
    ulRemaining = pxFifo->tail - ulHead;
    ulHead = ulHead % pxFifo->size;

    while ( ulRemaining > 0U ) {
        ulLen++;
        if ( ucData == *( pxFifo->baseAddr + ulHead ) ) {
            return ulLen;
        }
        ulHead++;
        ulRemaining--;
        ulHead %= pxFifo->size;
    }

    return 0U;
}
