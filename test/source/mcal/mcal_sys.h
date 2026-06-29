/*******************************************************************************
|  File Name:  mcal_sys.h
|  Description:  Head file of the system management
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

#ifndef _MCAL_SYS_H_
#define _MCAL_SYS_H_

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
    eMcalResetBySoftware = 0,
    eMcalResetByPOR,
    eMcalResetByWdog,
    eMcalResetByExternal,
    eMcalResetByBOR,
    eMcalResetUnknow
} eMcalResetSource_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void McalSys_Init( void );
void McalSys_DelayMs( uint16_t usTimeMs );
void McalSys_DelayUs( uint16_t usTimeUs );
void McalSys_Reset( void );
eMcalResetSource_e McalSys_ResetSource( void );
void McalSys_IntoPowerLess( void );
    
#ifdef __cplusplus
}
#endif

#endif /* _MCAL_SYS_H_ */
