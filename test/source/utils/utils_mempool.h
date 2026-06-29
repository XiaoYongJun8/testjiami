/*******************************************************************************
|  File Name:  utils_mempool.h
|  Description:  Head file of the memory pool management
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

#ifndef _UTILS_MEM_POOL_H_
#define _UTILS_MEM_POOL_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#ifndef UTILS_MEM_POOL_THREAD_SAFE
#define UTILS_MEM_POOL_THREAD_SAFE 0U
#endif

#if UTILS_MEM_POOL_THREAD_SAFE == 1U
    #ifndef UTILS_MEM_POOL_LOCK
    #error "UTILS_MEM_POOL_THREAD_SAFE enabled but UTILS_MEM_POOL_LOCK not defined!"
    #define UTILS_MEM_POOL_LOCK( pxPool )
    #endif

    #ifndef UTILS_MEM_POOL_UNLOCK
    #error "UTILS_MEM_POOL_THREAD_SAFE enabled but UTILS_MEM_POOL_UNLOCK not defined!"
    #define UTILS_MEM_POOL_UNLOCK( pxPool )
    #endif
#else
    #define UTILS_MEM_POOL_LOCK( pxPool )    ( (void)0 )
    #define UTILS_MEM_POOL_UNLOCK( pxPool )  ( (void)0 )
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    ePoolNormal = 0, // Standard dynamic allocation memory pool,low speed
    ePoolFixedLen,   // Pre-allocated fixed-length memory pool,high speed
    ePoolMax,
} ePoolType_e;

typedef enum {
    eMemAllocFirstFit,  // First fit(default,high speed)
    eMemAllocBestFit    // Optimal fit(with few flaws)
} eAllocStrategy_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct xMemBlock {
    /* Magic number for verifying validity */
    uint32_t ulMagic;
    /* Boundary character for out-of-bounds detecting */
    uint32_t ulGuard;
    /* Size of data area excluding header */
    uint32_t ulSize;
    /* Previous block node */
    struct xMemBlock *pxPrev;
    /* Next block node */
    struct xMemBlock *pxNext;
} xMemBlock_t;

typedef struct xMemPool {
    /* RAM start address of pool */
    uint8_t* pucPoolBase;
    /* Size of pool */
    uint32_t ulPoolTotalSize;
    /* Size of pool block,only for fixed-length pool */
    uint32_t ulPoolBlockSize;
    /* Empty linked list head */
    xMemBlock_t* pxFreeList;
    /* Type of pool */
    ePoolType_e eType;

#if MEM_POOL_THREAD_SAFE == 1U
    /* Mutex lock for multithreading */
    void* pMutex;
#endif

    /* Statistical information (for debug) */
    /* Name of pool */
    const int8_t *pscName;
    /* The number of allocated blocks in pool */
    uint32_t ulAllocCount;
    /* The number of free blocks in pool */
    uint32_t ulFreeCount;
    /* The total allocated size in pool */
    uint32_t ulTotalAllocSize;
} xMemPool_t;

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
int32_t UtilsMemPool_Init( xMemPool_t *pxPool, uint32_t ulBlockSize );
void *UtilsMemPool_Alloc( xMemPool_t *pxPool, uint32_t ulSize, eAllocStrategy_e eStrategy );
int32_t UtilsMemPool_Free( xMemPool_t *pxPool, void *pPtr );
int32_t UtilsMemPool_Reset( xMemPool_t *pxPool );
bool UtilsMemPool_Check( xMemPool_t *pxPool );

#ifdef __cplusplus
}
#endif

#endif /* _UTILS_MEM_POOL_H_ */
