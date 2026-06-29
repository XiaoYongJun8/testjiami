/*******************************************************************************
|  File Name:  mcal_ble.h
|  Description:  Head file of the ble management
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

#ifndef _MCAL_BLE_H_
#define _MCAL_BLE_H_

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
    eBLESlaveUnconnect = 0,
    eBLESlaveConnecting,
    eBLESlaveConnected,
    eBLESlaveDisconnect,
    eBLESlaveUnuse,
} eBLESlaveState_e;

typedef enum {
    eBLEOtaIinit = 0,
    eBLEOtaRunning,
    eBLEOtaTimeout,
    eBLEOtaError,
} eBLEOtaState_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void (*BLECallBackEndOta)( void );
typedef uint16_t (*BLECallBackRX)( uint8_t* pucData, uint16_t usDataLen );

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void McalBLE_Init( void );
void McalBLE_SetConnectState( eBLESlaveState_e eNewState );
eBLESlaveState_e McalBLE_GetConnectState( void );
int32_t McalBLE_Send( uint8_t* pucData, uint16_t usSendLen );
int32_t McalBLE_SetAdvertising( uint8_t ucAble, uint16_t usTimeCnt );
int32_t McalBLE_SetDeviceName( uint8_t* pucName, uint16_t usNameLen );
bool McalBLE_OTATimeout( void );
eBLEOtaState_e McalBLE_OTANowState( void );
int32_t McalBLE_RXCallRegister( BLECallBackRX pxCB );
int32_t McalBLE_OTAEndCallRegister( BLECallBackEndOta pxCB );

#ifdef __cplusplus
}
#endif

#endif /* _MCAL_BLE_H_ */
