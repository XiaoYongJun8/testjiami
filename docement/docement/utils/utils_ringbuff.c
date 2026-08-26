/*******************************************************************************
|  File Name:  utils_ringbuff.c
|  Description:  Implementation of the ring buffer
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
#include "utils_ringbuff.h"
#include "stdio.h"
#include "string.h"
/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define UTILS_RING_BUFFER_SIZE_MIN    (1)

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
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : UtilsRingBuffer_Init
Parameters(in)  : pxRingBuffer: pointer to ring buffer handle
                  pucBuff: memory address of ring buffer
                  ulBuffSize: memory size of ring buffer
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : Initialization of a ring buffer
|******************************************************************************/
int32_t UtilsRingBuffer_Init( xRingBuffer_t *pxRingBuffer, uint8_t *pucBuff, uint32_t ulBuffSize )
{
    if ( ( NULL == pucBuff ) || ( NULL == pxRingBuffer ) || ( ulBuffSize < UTILS_RING_BUFFER_SIZE_MIN ) ) {
        return -1;
    } else {
        UTILS_RING_BUFFER_LOCK( pxRingBuffer );
        pxRingBuffer->ulBufferSize = ulBuffSize;
        pxRingBuffer->pucBuffer = pucBuff;
        pxRingBuffer->ulWriteIndex = 0;
        pxRingBuffer->ulReadIndex = 0;
        UTILS_RING_BUFFER_UNLOCK( pxRingBuffer );

        return 0;
    }
}

/*******************************************************************************
Name            : UtilsRingBuffer_Write
Parameters(in)  : pxRingBuffer: pointer to ring buffer handle
                  pucWriteData: Memory address of target data to be write
                  ulLength: Length to be write
Parameters(out) : None
Return value    : Length of the successfully written data
Description     : Write data to a ring buffer
|******************************************************************************/
uint32_t UtilsRingBuffer_Write( xRingBuffer_t *pxRingBuffer, uint8_t const *pucWriteData, uint32_t ulLength )
{
    uint32_t ulSurplusSpace = 0;
    uint32_t ulOverFlow = 0;
    uint32_t ulWriteIdx = 0;
    uint32_t ulReadIdx = 0;
    uint32_t ulWriteLen = 0;

    if (( NULL != pxRingBuffer ) && ( NULL != pxRingBuffer->pucBuffer ) && ( NULL != pucWriteData ) ) {
        UTILS_RING_BUFFER_LOCK( pxRingBuffer );

        ulWriteIdx = pxRingBuffer->ulWriteIndex;
        ulReadIdx = pxRingBuffer->ulReadIndex;

        if ( ulReadIdx > ulWriteIdx ) {
            ulSurplusSpace = ulReadIdx - ulWriteIdx - 1;
            ulWriteLen = ( ulLength > ulSurplusSpace ? ulSurplusSpace : ulLength );
        } else {
            ulSurplusSpace = pxRingBuffer->ulBufferSize - ulWriteIdx + ulReadIdx - 1;
            ulWriteLen = ( ulLength > ulSurplusSpace ? ulSurplusSpace : ulLength );

            if ( ulWriteIdx + ulWriteLen >= pxRingBuffer->ulBufferSize ) {
                ulOverFlow = ulWriteIdx + ulWriteLen - pxRingBuffer->ulBufferSize;
            }
        }

        memcpy( pxRingBuffer->pucBuffer + ulWriteIdx, pucWriteData, ulWriteLen - ulOverFlow );
        memcpy( pxRingBuffer->pucBuffer, pucWriteData + ulWriteLen - ulOverFlow, ulOverFlow );
        ulWriteIdx += ulWriteLen;

        if ( ulWriteIdx >= pxRingBuffer->ulBufferSize ) {
            ulWriteIdx -= pxRingBuffer->ulBufferSize;
        }

        pxRingBuffer->ulWriteIndex = ulWriteIdx;
        UTILS_RING_BUFFER_UNLOCK( pxRingBuffer );
    }

    return ulWriteLen;
}

/*******************************************************************************
Name            : UtilsRingBuffer_Read
Parameters(in)  : pxRingBuffer: pointer to ring buffer handle
                  pucReadData: Memory address the target data to be read is stored
                  ulLength: Length to be read
Parameters(out) : None
Return value    : Length of the successfully read data
Description     : Read data from a ring buffer
|******************************************************************************/
uint32_t UtilsRingBuffer_Read( xRingBuffer_t *pxRingBuffer, uint8_t *pucReadData, uint32_t ulLength )
{
    uint32_t ulItemsAvail = 0;
    uint32_t ulOverFlow = 0;
    uint32_t ulWriteIdx = 0;
    uint32_t ulReadIdx = 0;
    uint32_t ulReadLen = 0;

    if ( ( NULL != pxRingBuffer ) && ( NULL != pxRingBuffer->pucBuffer ) && ( NULL != pucReadData ) ) {
        UTILS_RING_BUFFER_LOCK( pxRingBuffer );

        ulWriteIdx = pxRingBuffer->ulWriteIndex;
        ulReadIdx = pxRingBuffer->ulReadIndex;

        if ( ulWriteIdx >= ulReadIdx ) {
            ulItemsAvail = ulWriteIdx - ulReadIdx;
            ulReadLen = ( ulLength > ulItemsAvail ? ulItemsAvail : ulLength );
        } else {
            ulItemsAvail = pxRingBuffer->ulBufferSize - ulReadIdx + ulWriteIdx;
            ulReadLen = ( ulLength > ulItemsAvail ? ulItemsAvail : ulLength );

            if ( ulReadIdx + ulReadLen >= pxRingBuffer->ulBufferSize ) {
                ulOverFlow = ulReadLen + ulReadIdx - pxRingBuffer->ulBufferSize;
            }
        }

        memcpy( pucReadData, pxRingBuffer->pucBuffer + ulReadIdx, ulReadLen - ulOverFlow );
        memcpy( pucReadData + ulReadLen - ulOverFlow, pxRingBuffer->pucBuffer, ulOverFlow );
        ulReadIdx += ulReadLen;

        if ( ulReadIdx >= pxRingBuffer->ulBufferSize && ulReadIdx > ulWriteIdx ) {
            ulReadIdx -= pxRingBuffer->ulBufferSize;
        }

        pxRingBuffer->ulReadIndex = ulReadIdx;

        UTILS_RING_BUFFER_UNLOCK( pxRingBuffer );
    }

    return ulReadLen;
}

/*******************************************************************************
Name            : UtilsRingBuffer_Pick
Parameters(in)  : pxRingBuffer: pointer to ring buffer handle
                  pucPickData: Memory address the target data to be pick is stored
                  ulLength: Length to be pick
Parameters(out) : None
Return value    : Length of the successfully pick data
Description     : Pick data from a ring buffer, ring buffer data will not change
|******************************************************************************/
uint32_t UtilsRingBuffer_Pick( xRingBuffer_t *pxRingBuffer, uint8_t *pucPickData, uint32_t ulLength )
{
    uint32_t ulItemsAvail = 0;
    uint32_t ulOverFlow = 0;
    uint32_t ulWriteIdx = 0;
    uint32_t ulReadIdx = 0;
    uint32_t ulPickLength = 0;

    if ( ( NULL != pxRingBuffer ) && ( NULL != pxRingBuffer->pucBuffer ) && ( NULL != pucPickData ) ) {
        UTILS_RING_BUFFER_LOCK( pxRingBuffer );

        ulWriteIdx = pxRingBuffer->ulWriteIndex;
        ulReadIdx = pxRingBuffer->ulReadIndex;

        if ( ulWriteIdx >= ulReadIdx ) {
            ulItemsAvail = ulWriteIdx - ulReadIdx;
            ulPickLength = ( ulLength > ulItemsAvail ? ulItemsAvail : ulLength );
        } else {
            ulItemsAvail = pxRingBuffer->ulBufferSize - ulReadIdx + ulWriteIdx;
            ulPickLength = ( ulLength > ulItemsAvail ? ulItemsAvail : ulLength );

            if ( ulReadIdx + ulPickLength >= pxRingBuffer->ulBufferSize ) {
                ulOverFlow = ulPickLength + ulReadIdx - pxRingBuffer->ulBufferSize;
            }
        }

        memcpy( pucPickData, pxRingBuffer->pucBuffer + ulReadIdx, ulPickLength - ulOverFlow );
        memcpy( pucPickData + ulPickLength - ulOverFlow, pxRingBuffer->pucBuffer, ulOverFlow );

        UTILS_RING_BUFFER_UNLOCK( pxRingBuffer );
    }

    return ulPickLength;
}

/*******************************************************************************
Name            : UtilsRingBuffer_ItemsCountGet
Parameters(in)  : pxRingBuffer: pointer to ring buffer handle
Parameters(out) : None
Return value    : Length of data in ring buffer
Description     : Get length of data in a ring buffer
|******************************************************************************/
uint32_t UtilsRingBuffer_ItemsCountGet( xRingBuffer_t *pxRingBuffer )
{
    uint32_t ulCount = 0;
    uint32_t ulWriteIdx = 0;
    uint32_t ulReadIdx = 0;

    if ( NULL != pxRingBuffer ) {
        UTILS_RING_BUFFER_LOCK( pxRingBuffer );

        ulWriteIdx = pxRingBuffer->ulWriteIndex;
        ulReadIdx = pxRingBuffer->ulReadIndex;

        if ( ulReadIdx <= ulWriteIdx ) {
            ulCount = ulWriteIdx - ulReadIdx;
        } else {
            ulCount = pxRingBuffer->ulBufferSize - ulReadIdx + ulWriteIdx;
        }

        UTILS_RING_BUFFER_UNLOCK( pxRingBuffer );
    }

    return ulCount;
}

/*******************************************************************************
Name            : UtilsRingBuffer_SurplusSpaceGet
Parameters(in)  : pxRingBuffer: pointer to ring buffer handle
Parameters(out) : None
Return value    : Length of the surplus space in a ring buffer
Description     : Get the length of the surplus space in a ring buffer
|******************************************************************************/
uint32_t UtilsRingBuffer_SurplusSpaceGet( xRingBuffer_t *pxRingBuffer )
{
    uint32_t ulSurplusSpace = 0;
    uint32_t ulWriteIdx = 0;
    uint32_t ulReadIdx = 0;

    if ( NULL != pxRingBuffer ) {
        UTILS_RING_BUFFER_LOCK( pxRingBuffer );

        ulWriteIdx = pxRingBuffer->ulWriteIndex;
        ulReadIdx = pxRingBuffer->ulReadIndex;

        if ( ulReadIdx > ulWriteIdx ) {
            ulSurplusSpace = ulReadIdx - ulWriteIdx - 1;
        } else {
            ulSurplusSpace = pxRingBuffer->ulBufferSize - ulWriteIdx + ulReadIdx - 1;
        }

        UTILS_RING_BUFFER_UNLOCK( pxRingBuffer );
    }

    return ulSurplusSpace;
}

/*******************************************************************************
Name            : UtilsRingBuffer_Clean
Parameters(in)  : pxRingBuffer: pointer to ring buffer handle
                  Length: Length to be clean
Parameters(out) : None
Return value    : None
Description     : From a ring buffer clean data of target length
|******************************************************************************/
void UtilsRingBuffer_Clean( xRingBuffer_t *pxRingBuffer, uint32_t ulLength )
{
    uint32_t ulRemainLen;
    uint32_t ulWriteIdx = 0;
    uint32_t ulReadIdx = 0;

    if ( NULL != pxRingBuffer ) {
        UTILS_RING_BUFFER_LOCK( pxRingBuffer );

        ulWriteIdx = pxRingBuffer->ulWriteIndex;
        ulReadIdx = pxRingBuffer->ulReadIndex;

        if ( ulReadIdx <= ulWriteIdx ) {
            ulRemainLen = ulWriteIdx - ulReadIdx;
        } else {
            ulRemainLen = pxRingBuffer->ulBufferSize - ulReadIdx + ulWriteIdx;
        }

        if ( ulLength >= ulRemainLen ) {
            ulReadIdx = ulWriteIdx;
        } else {
            ulReadIdx += ulLength;

            if ( ulReadIdx >= pxRingBuffer->ulBufferSize && ulReadIdx > ulWriteIdx ) {
                ulReadIdx -= pxRingBuffer->ulBufferSize;
            }
        }

        pxRingBuffer->ulReadIndex  = ulReadIdx;

        UTILS_RING_BUFFER_UNLOCK( pxRingBuffer );
    }
}
