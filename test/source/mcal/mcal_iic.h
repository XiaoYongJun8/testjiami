/*******************************************************************************
|  File Name:  mcal_iic.h
|  Description:  Head file of the iic management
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

#ifndef _MCAL_IIC_H_
#define _MCAL_IIC_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include "CH58x_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void (*IICSlaveTransmit)( uint8_t* pucData, uint8_t* pucDataLen );
typedef void (*IICSlaveReceive)( uint8_t* pucData, uint8_t ucDataLen );

typedef struct {
    IICSlaveTransmit xSend;
    IICSlaveTransmit xRecv;
} xIICSlaveCallback_t;

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void McalIIC_Init( void );
int32_t McalIIC_SlaveCallbackRegistered( xIICSlaveCallback_t *xpCallBack );
int32_t McalIIC_MasterWrite( uint8_t ucAddr7Bit, uint8_t* pucData, uint8_t ucDataLen, bool ucSendStop, bool ucWaitEnd );
int32_t McalIIC_MasterRead( uint8_t ucAddr7Bit, uint8_t* pucData, uint8_t ucDataLen, bool ucSendStop, int32_t TimeoutMS );

#ifdef __cplusplus
}
#endif

#endif /* _MCAL_IIC_H_ */
