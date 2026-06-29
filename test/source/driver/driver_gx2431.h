/*******************************************************************************
|  File Name:  driver_gx2431.h
|  Description:  Head file of the gx2431 management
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

#ifndef _DRIVER_GX2431_H_
#define _DRIVER_GX2431_H_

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

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eErrNone = 0,
    eErrReset = -1,
    eErrNoexit = -2,
    eErrData = -3,
    eErrAddr = -4,
    eErrBlock = -5,
    eErrCopy = -6,
    eErrPermit = -7,
} eErrGX2431_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void (*GX2431_RemoveCallBack)(void);
typedef void (*GX2431_InsertCallBack)(void);

typedef struct {
    GX2431_RemoveCallBack Remove;
    GX2431_InsertCallBack Insert;
} xGX2431_CB_t;

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void DriverGX2431_Init( void );
int32_t DriverGX2431_Register( xGX2431_CB_t *pxCB );
int32_t DriverGX2431_WriteMemory( uint8_t ucAddr, uint8_t* pucBuff );
int32_t DriverGX2431_ReadMemory( uint8_t ucAddr, uint8_t ucLen, uint8_t* pucBuff );
bool DriverGX2431_IsExist( void );
void DriverGX2431_100MSFunction( void );

#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_GX2431_H_ */
