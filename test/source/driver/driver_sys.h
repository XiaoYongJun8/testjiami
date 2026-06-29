/*******************************************************************************
|  File Name:  driver_sys.h
|  Description:  Head file of the system driver interface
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

#ifndef _DRIVER_SYS_H_
#define _DRIVER_SYS_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>

#include "mcal_sys.h"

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
    eResetBySoftware = eMcalResetBySoftware,
    eResetByPOR = eMcalResetByPOR,
    eResetByWdog = eMcalResetByWdog,
    eResetByExternal = eMcalResetByExternal,
    eResetByBOR = eMcalResetByBOR,
    eResetUnknow = eMcalResetUnknow
} eSysResetSource_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void DriverSys_Init( void );
void DriverSys_DelayMs( uint16_t usTimeMs );
void DriverSys_DelayUs( uint16_t usTimeUs );
void DriverSys_Reset( void );
eSysResetSource_e DriverSys_GetResetSource( void );
void DriverSys_IntoPowerLess( void );

#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_SYS_H_ */
