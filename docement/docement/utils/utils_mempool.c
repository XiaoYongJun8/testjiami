/*******************************************************************************
|  File Name:  utils_mempool.c
|  Description:  Implementation of the memory pool management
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
#include "utils_mempool.h"
#include "CH58x_common.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#ifndef MEM_ALIGNMENT
#define MEM_ALIGNMENT        4U
#endif

#ifndef MEM_BLOCK_MAGIC
#define MEM_BLOCK_MAGIC      0x87654321U
#endif

#ifndef MEM_GUARD_WORD
#define MEM_GUARD_WORD       0xDEADBEEFU
#endif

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
Name            : UtilsMemPool_Align
Parameters(in)  : ulAddr:Address of pool to be aligned
                  ulAlign:Alignment length
Parameters(out) : None
Return value    : Address after aligned
Description     : Memory pool address aligned upwards
|******************************************************************************/
static inline uint32_t UtilsMemPool_Align( uint32_t ulAddr, uint32_t ulAlign )
{
    return (ulAddr + ulAlign - 1) & ~(ulAlign - 1);
}

/*******************************************************************************
Name            : UtilsMemPool_IsInside
Parameters(in)  : pxPool:Pointer handle of memory pool
                  pPtr:Pointer to the address which to be checked
Parameters(out) : None
Return value    : true-address belongs to the memory pool,
                  false-address don't belongs to the memory pool
Description     : Check whether the address belongs to the memory pool
|******************************************************************************/
static inline bool UtilsMemPool_IsInside( xMemPool_t *pxPool, void *pPtr )
{
    if( (uint32_t)pPtr < (uint32_t)pxPool->pucPoolBase ) {
        return false;
    }

    if ( (uint32_t)pPtr >= (uint32_t)(pxPool->pucPoolBase + pxPool->ulPoolTotalSize) ) {
        return false;
    }

    return true;
}

/*******************************************************************************
Name            : UtilsMemPool_PtrToBlock
Parameters(in)  : pPtr:Pointer to the address which want to find header
Parameters(out) : None
Return value    : Pointer to the header of the memory block
Description     : Obtain the header of the memory block corresponding to the address
|******************************************************************************/
static inline xMemBlock_t *UtilsMemPool_PtrToBlock( void *pPtr )
{
    return (xMemBlock_t *)((uint8_t *)pPtr - sizeof(xMemBlock_t));
}

/*******************************************************************************
Name            : UtilsMemPool_BlockToPtr
Parameters(in)  : pxBlock:Pointer to the memory block header
Parameters(out) : None
Return value    : Pointer to the usable memory address of the block
Description     : Obtain the address corresponding the header of the memory block
|******************************************************************************/
static inline void *UtilsMemPool_BlockToPtr( xMemBlock_t *pxBlock )
{
    return (uint8_t *)pxBlock + sizeof(xMemBlock_t);
}

/*******************************************************************************
Name            : UtilsMemPool_Init
Parameters(in)  : pxPool:Pointer handle of memory pool
                  ulBlockSize:Memory block size,only used in Fixed-length memory pool
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : Initialize the memory pool
|******************************************************************************/
int32_t UtilsMemPool_Init( xMemPool_t *pxPool, uint32_t ulBlockSize )
{
    uint32_t ulHeadAlign = 0;
    xMemBlock_t* pxNewBlock = NULL;
    xMemBlock_t* pxTempBlock = NULL;
    uint8_t* pxNewBlockPtr = NULL;
    uint8_t* pxPoolTopPtr = NULL;

    if ( pxPool == NULL ){
        return -1;
    }

    if ( ( pxPool->eType != ePoolNormal ) && ( pxPool->eType != ePoolFixedLen ) ) {
        return -1;
    }

    UTILS_MEM_POOL_LOCK( pxPool );

    pxPool->pxFreeList = NULL;
    pxPool->ulFreeCount = 0;
    pxPool->ulAllocCount = 0;
    pxPool->ulTotalAllocSize = 0;
    pxPoolTopPtr = pxPool->pucPoolBase + pxPool->ulPoolTotalSize;

    /* Block header alignment: Ensure that the starting address
     * of the block header meets the alignment requirements */
    ulHeadAlign = UtilsMemPool_Align( (uint32_t)pxPool->pucPoolBase, MEM_ALIGNMENT );
    pxNewBlock = (xMemBlock_t *)ulHeadAlign;

    if ( pxPool->eType == ePoolNormal ) {
        /* Initialize the first free block */
        pxNewBlock->ulMagic = MEM_BLOCK_MAGIC;
        pxNewBlock->ulGuard = MEM_GUARD_WORD;
        pxNewBlock->ulSize = pxPool->ulPoolTotalSize - ( ulHeadAlign - (uint32_t)pxPool->pucPoolBase ) - sizeof( xMemBlock_t );
        pxNewBlock->pxPrev = NULL;
        pxNewBlock->pxNext = NULL;
        /* Attach to the idle list */
        pxPool->pxFreeList = pxNewBlock;
        /* Initialize the free block count */
        pxPool->ulFreeCount = 1;
    } else if ( pxPool->eType == ePoolFixedLen ) {
        pxPool->ulPoolBlockSize = ulBlockSize;
        if ( ( ulHeadAlign + ulBlockSize + sizeof( xMemBlock_t ) ) >= (uint32_t)pxPoolTopPtr ){
            UTILS_MEM_POOL_UNLOCK( pxPool );
            return -1;
        }

        /* Allocate all the memory and mount it all onto the free list */
        pxNewBlock->ulMagic = MEM_BLOCK_MAGIC;
        pxNewBlock->ulGuard = MEM_GUARD_WORD;
        pxNewBlock->ulSize = ulBlockSize;
        pxNewBlock->pxPrev = NULL;
        pxNewBlock->pxNext = NULL;

        pxPool->pxFreeList = pxNewBlock;
        pxPool->ulFreeCount = 1;

        pxTempBlock = pxPool->pxFreeList;

        while( 1 ) {
            /* Calculate the address of the new block */
            pxNewBlockPtr = (uint8_t *)pxNewBlock + sizeof( xMemBlock_t ) + ulBlockSize;
            pxNewBlockPtr = (uint8_t *)UtilsMemPool_Align( (uint32_t)pxNewBlockPtr, MEM_ALIGNMENT );
            if ( ( pxNewBlockPtr + sizeof( xMemBlock_t ) + ulBlockSize ) >= pxPoolTopPtr ) {
                /* The size of the remaining block is insufficient
                 * to meet the required size */
                break;
            }

            /* Initialize the new block */
            pxNewBlock = (xMemBlock_t *)pxNewBlockPtr;
            pxNewBlock->ulMagic = MEM_BLOCK_MAGIC;
            pxNewBlock->ulGuard = MEM_GUARD_WORD;
            pxNewBlock->ulSize = ulBlockSize;
            pxNewBlock->pxNext = NULL;
            /* Add the new block */
            pxTempBlock->pxNext = pxNewBlock;
            pxNewBlock->pxPrev = pxTempBlock;
            pxTempBlock = pxNewBlock;
            pxPool->ulFreeCount++;
        }
    }

    UTILS_MEM_POOL_UNLOCK( pxPool );

    return 0;
}

/*******************************************************************************
Name            : UtilsMemPool_Alloc
Parameters(in)  : pxPool:Pointer handle of memory pool
                  ulSize:Expected allocate memory size in bytes
                  eStrategy:Allocation strategy
Parameters(out) : None
Return value    : Not NULL-Pointer to start address of memory which has been allocated
                  NULL-fail
Description     : Allocate memory dynamically from the memory pool
|******************************************************************************/
void *UtilsMemPool_Alloc(xMemPool_t *pxPool, uint32_t ulSize, eAllocStrategy_e eStrategy)
{
    /* Minimum free block size(header + 1 byte of data) */
    uint32_t ulMinBlockSize = sizeof( xMemBlock_t ) + 1;
    uint32_t ulBestSize = UINT32_MAX;
    uint32_t ulReqSize = 0;
    uint8_t* pucTempBlockPtr = NULL;
    xMemBlock_t* pxTarget = NULL;
    xMemBlock_t* pxNewBlock = NULL;
    xMemPool_t* pxPoolPtr = NULL;
    xMemBlock_t* pxCurr = NULL;
    void* pRet = NULL;

    if ( ( ulSize == 0 ) || ( pxPool == NULL ) ) {
        return NULL;
    }

    UTILS_MEM_POOL_LOCK( pxPool );

    if ( pxPool->pxFreeList == NULL ) {
        UTILS_MEM_POOL_UNLOCK( pxPool );
        return NULL;
    }

    pxPoolPtr = pxPool;
    pxCurr = pxPoolPtr->pxFreeList;
    /* Calculate the actual required size(alignment + minimum block limit) */
    ulReqSize = UtilsMemPool_Align( ulSize, MEM_ALIGNMENT );

    if ( pxPoolPtr->eType == ePoolNormal ) {
        /* Select allocation strategy */
        if ( eStrategy == eMemAllocFirstFit ) {
            /* First Fit:find the first sufficiently large block */
            while ( pxCurr != NULL ) {
                if ( pxCurr->ulSize >= ulReqSize ) {
                    pxTarget = pxCurr;
                    break;
                }
                pxCurr = pxCurr->pxNext;
            }
        } else {
            /* Best Fit:find the smallest sufficiently large block,
             * that can reduce fragmentation */
            while ( pxCurr != NULL ) {
                if ( ( pxCurr->ulSize >= ulReqSize ) && ( pxCurr->ulSize < ulBestSize ) ) {
                    ulBestSize = pxCurr->ulSize;
                    pxTarget = pxCurr;
                }
                pxCurr = pxCurr->pxNext;
            }
        }
    } else if ( pxPoolPtr->eType == ePoolFixedLen ) {
        if ( ulSize > pxPoolPtr->ulPoolBlockSize ) {
            UTILS_MEM_POOL_UNLOCK( pxPool );
            return NULL;
        } else if ( pxCurr != NULL ) {
            pxTarget = pxCurr;
            ulReqSize = pxTarget->ulSize;
        }
    }

    if ( pxTarget == NULL ) {
        UTILS_MEM_POOL_UNLOCK( pxPool );
        return NULL;
    }

    if ( pxPoolPtr->eType == ePoolNormal ) {
        /* Split the free blocks (split if there is sufficient remaining space) */
        if ( pxTarget->ulSize - ulReqSize >= ulMinBlockSize ) {
            /* Calculate the address of the new block */
            pucTempBlockPtr = (uint8_t *)pxTarget + sizeof( xMemBlock_t ) + ulReqSize;
            pxNewBlock = (xMemBlock_t *)pucTempBlockPtr;

            /* Initialize the new block */
            pxNewBlock->ulMagic = MEM_BLOCK_MAGIC;
            pxNewBlock->ulGuard = MEM_GUARD_WORD;
            pxNewBlock->ulSize = pxTarget->ulSize - ulReqSize - sizeof( xMemBlock_t );
            pxNewBlock->ulSize = UtilsMemPool_Align( pxNewBlock->ulSize, MEM_ALIGNMENT );
            pxNewBlock->pxPrev = pxTarget;
            pxNewBlock->pxNext = pxTarget->pxNext;

            /* Update the free list */
            if ( pxTarget->pxNext != NULL ) {
                pxTarget->pxNext->pxPrev = pxNewBlock;
            }
            pxTarget->pxNext = pxNewBlock;
            pxTarget->ulSize = ulReqSize;
            /* Update the free block count,
             * the number of free blocks add one after splitting */
            pxPoolPtr->ulFreeCount++;
        }
    }

    /* Remove the target block from the free list */
    if ( pxTarget->pxPrev != NULL ) {
        pxTarget->pxPrev->pxNext = pxTarget->pxNext;
    } else {
        pxPoolPtr->pxFreeList = pxTarget->pxNext;
    }

    if ( pxTarget->pxNext != NULL ) {
        pxTarget->pxNext->pxPrev = pxTarget->pxPrev;
    }

    /* Marked as allocated block(clear the list pointers and reset the guard) */
    pxTarget->pxPrev = NULL;
    pxTarget->pxNext = NULL;
    pxTarget->ulGuard = MEM_GUARD_WORD;

    /* Update statistical information */
    pxPoolPtr->ulAllocCount++;
    pxPoolPtr->ulTotalAllocSize += ulReqSize;
    pxPoolPtr->ulFreeCount--;

    pRet = UtilsMemPool_BlockToPtr( pxTarget );

    UTILS_MEM_POOL_UNLOCK( pxPool );

    return pRet;
}

/*******************************************************************************
Name            : UtilsMemPool_Free
Parameters(in)  : pxPool:Pointer handle of memory pool
                  pPtr:Pointer to start address of memory to be release
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : Release the memory that has been allocated in pool
|******************************************************************************/
int32_t UtilsMemPool_Free(xMemPool_t *pxPool, void *pPtr)
{
    uint32_t ulFreeSize = 0;
    uint32_t ulMergeSize = 0;
    bool bMerged = false;
    uint8_t* pucTempPtr = NULL;
    xMemBlock_t* pxBlock = NULL;
    xMemBlock_t* pxCurr = NULL;
    xMemBlock_t* pxTempBlock = NULL;
    xMemPool_t* pxPoolPtr = NULL;

    if ( ( pPtr == NULL ) || ( pxPool == NULL ) ) {
        return -1;
    }

    UTILS_MEM_POOL_LOCK( pxPool );

    pxPoolPtr = pxPool;
    if ( !UtilsMemPool_IsInside( pxPoolPtr, pPtr ) ) {
        UTILS_MEM_POOL_UNLOCK( pxPool );
        return -1;
    }

    pxBlock = UtilsMemPool_PtrToBlock( pPtr );
    if ( ( pxBlock->ulMagic != MEM_BLOCK_MAGIC ) || ( pxBlock->ulGuard != MEM_GUARD_WORD ) ) {
        UTILS_MEM_POOL_UNLOCK( pxPool );
        return -1;
    }

    /* Check for duplicate releases */
    if ( pxPoolPtr->eType == ePoolFixedLen ) {
        if( ( pxBlock == pxPoolPtr->pxFreeList ) || pxBlock->pxNext || pxBlock->pxPrev ) {
            UTILS_MEM_POOL_UNLOCK( pxPool );
            return -1;
        }
    } else {
        if ( pxPoolPtr->eType == ePoolNormal ) {
            pxTempBlock = pxPoolPtr->pxFreeList;
            while ( pxTempBlock != NULL ) {
                if ( pxTempBlock == pxBlock ) {
                    UTILS_MEM_POOL_UNLOCK( pxPool );
                    return -1;
                }
                pxTempBlock = pxTempBlock->pxNext;
            }
        }
    }

    /* Insert the block into the free list(in ascending order by address) */
    pxCurr = pxPoolPtr->pxFreeList;
    while ( pxCurr != NULL && pxCurr < pxBlock ) {
        pxCurr = pxCurr->pxNext;
    }

    /* Insert into the predecessor position of curr */
    pxBlock->pxNext = pxCurr;
    pxBlock->pxPrev = ( pxCurr == NULL ) ? NULL : pxCurr->pxPrev;
    if ( pxBlock->pxPrev != NULL ) {
        pxBlock->pxPrev->pxNext = pxBlock;
    } else {
        pxPoolPtr->pxFreeList = pxBlock; // Insert at the head of the linked list
    }
    if ( pxBlock->pxNext != NULL ) {
        pxBlock->pxNext->pxPrev = pxBlock;
    }

    if ( pxPoolPtr->eType == ePoolNormal ) {
        /* Merge adjacent free blocks(accelerated by doubly linked list) */
        ulMergeSize = pxBlock->ulSize;

        /* Merge Previous Block */
        if ( pxBlock->pxPrev != NULL ) {
            pxTempBlock = pxBlock->pxPrev;
            pucTempPtr = (uint8_t *)pxTempBlock + sizeof( xMemBlock_t ) + pxTempBlock->ulSize;
            if ( pucTempPtr == (uint8_t *)pxBlock ) {
                /* The previous block is adjacent to the current block and will be merged */
                pxTempBlock->ulSize += sizeof( xMemBlock_t ) + pxBlock->ulSize;
                pxTempBlock->pxNext = pxBlock->pxNext;
                if ( pxBlock->pxNext != NULL ) {
                    pxBlock->pxNext->pxPrev = pxTempBlock;
                }
                pxBlock = pxTempBlock;
                ulMergeSize = pxBlock->ulSize;
                pxPoolPtr->ulFreeCount--;
                bMerged = true;
            }
        }

        /* Merge latter Block */
        if ( pxBlock->pxNext != NULL ) {
            pxTempBlock = pxBlock->pxNext;
            pucTempPtr = (uint8_t *)pxBlock + sizeof( xMemBlock_t ) + pxBlock->ulSize;
            if ( pucTempPtr == (uint8_t *)pxTempBlock ) {
                /* The current block is adjacent to the subsequent block and will be merged */
                pxBlock->ulSize += sizeof(xMemBlock_t) + pxTempBlock->ulSize;
                pxBlock->pxNext = pxTempBlock->pxNext;
                if ( pxTempBlock->pxNext != NULL ) {
                    pxTempBlock->pxNext->pxPrev = pxBlock;
                }
                ulMergeSize = pxBlock->ulSize;
                pxPoolPtr->ulFreeCount--;
                bMerged = true;
            }
        }
        ulFreeSize = ( ulMergeSize - ( bMerged ? ( sizeof( xMemBlock_t ) + ( bMerged ? pxBlock->ulSize - ulMergeSize : 0 ) ) : 0 ) );
    } else {
        ulFreeSize = pxBlock->ulSize;
    }

    /* Mark the block as free block(reset the magic number/guard) */
    pxBlock->ulMagic = MEM_BLOCK_MAGIC;
    pxBlock->ulGuard = MEM_GUARD_WORD;

    /* Update statistical information */
    pxPoolPtr->ulAllocCount--;
    pxPoolPtr->ulTotalAllocSize -= ulFreeSize;
    pxPoolPtr->ulFreeCount++;

    UTILS_MEM_POOL_UNLOCK( pxPool );

    return 0;
}

/*******************************************************************************
Name            : UtilsMemPool_Reset
Parameters(in)  : pxPool:Pointer handle of memory pool
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : Reset memory pool
|******************************************************************************/
int32_t UtilsMemPool_Reset( xMemPool_t *pxPool )
{
    int32_t siRet = -1;

    if ( pxPool == NULL ) {
        return -1;
    }

    siRet = UtilsMemPool_Init( pxPool, pxPool->ulPoolBlockSize );

    return siRet;
}

/*******************************************************************************
Name            : UtilsMemPool_Check
Parameters(in)  : pxPool:Pointer handle of memory pool
Parameters(out) : None
Return value    : true-memory pool is intact
                  false-memory pool has been damaged
Description     : Check the integrity of the memory pool(detect out-of-bounds/alteration)
|******************************************************************************/
bool UtilsMemPool_Check( xMemPool_t *pxPool )
{
    xMemPool_t* pxPoolPtr = NULL;
    xMemBlock_t* pxCurr = NULL;
    bool bRet = false;

    if ( pxPool == NULL ) {
        return false;
    }

    UTILS_MEM_POOL_LOCK(pxPool);

    pxPoolPtr = pxPool;
    pxCurr = pxPoolPtr->pxFreeList;
    bRet = true;
    while ( pxCurr != NULL ) {
        if ( pxCurr->ulMagic != MEM_BLOCK_MAGIC || pxCurr->ulGuard != MEM_GUARD_WORD ) {
            bRet = false;
            break;
        }
        if ( !UtilsMemPool_IsInside( pxPoolPtr, pxCurr ) ) {
            bRet = false;
            break;
        }
        pxCurr = pxCurr->pxNext;
    }

    UTILS_MEM_POOL_UNLOCK( pxPool );

    return bRet;
}
