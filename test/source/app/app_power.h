/*******************************************************************************
|  File Name:  app_power.h
|  Description:  Head file of the power management application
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

#ifndef _APP_POWER_H_
#define _APP_POWER_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum ePowerStatus {
    ePowerStart = 0,
    ePowerWorking,
    ePowerWaitDown,
    ePowerEnd,
} ePowerStatus_e;

typedef enum ePowerResetReason {
  ePowerOnReset = 0,
  eOTAEndReset,
  eChargingReset,
} ePowerResetReason_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void AppPower_Init( void );
void AppPower_10MSFunction( void );
void AppPower_ResetReasonCheck( void );
void AppPower_IdleFuntion( void );
void AppPower_IdleClear( void );
ePowerStatus_e AppPower_GetPowerStatus( void );
void AppPower_SetPowerStatus( ePowerStatus_e eNewState );
ePowerResetReason_e AppPower_GetResetReason( void );

#ifdef __cplusplus
}
#endif

#endif /* _APP_POWER_H_ */
