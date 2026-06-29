/*******************************************************************************
|  File Name:  app_motor.h
|  Description:  Head file of the motor application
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

#ifndef _APP_MOTOR_H_
#define _APP_MOTOR_H_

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
    eAppMotorOK = 0,
    eAppMotorDeviceError,
    eAppMotorRuningError,
    eAppMotorTargetError,
    eAppMotorIntervalError,
    eAppMotorRepeatError,
} eAppMotorRet_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void AppMotor_Init( void );
void AppMotor_100MSFunction( void );
bool AppMotor_IfVibrate( void );
eAppMotorRet_e AppMotor_StartVibrate( uint16_t usTargetTime, uint16_t usInterTime, uint16_t usRepeatTimes );

#ifdef __cplusplus
}
#endif

#endif /* _APP_MOTOR_H_ */
