/*******************************************************************************
|  File Name:  driver_ble.h
|  Description:  Head file of the the BLE driver interface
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

#ifndef _DRIVER_BLE_H_
#define _DRIVER_BLE_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>

#include "mcal_ble.h"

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

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void DriverBLE_Init( void );
void DriverBLE_SetConnectState( eBLESlaveState_e eNewState );
eBLESlaveState_e DriverBLE_GetConnectState( void );
int32_t DriverBLE_Send( uint8_t* pucData, uint16_t usSendLen );
int32_t DriverBLE_SetAdvertising( uint8_t ucAble, uint16_t usTimeCnt );
int32_t DriverBLE_SetDeviceName( uint8_t* pucName, uint16_t usNameLen );
bool DriverBLE_OTATimeout( void );
eBLEOtaState_e DriverBLE_OTANowState( void );
int32_t DriverBLE_RXCallRegister( BLECallBackRX pxCB );
int32_t DriverBLE_OTAEndCallRegister( BLECallBackEndOta pxCB );

#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_BLE_H_ */
