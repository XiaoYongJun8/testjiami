/*******************************************************************************
|  File Name:  driver_eeprom.h
|  Description:  Head file of the EEPROM driver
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

#ifndef _DRIVER_EEPROM_H_
#define _DRIVER_EEPROM_H_

/*******************************************************************************
|    Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define DRIVER_EEPROM_SIZE             40
#define DRIVER_EEPROM_BLOCK_NUMBER     5

#define DRIVER_EEPROM_RW_RETRY_MAX     20
#define DRIVER_EEPROM_CHECK_SAME       3

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void DriverEEPROM_Init( void );
void DriverEEPROM_50MSFuntion( void );
int32_t DriverEEPROM_ReadCommit( uint16_t usBlockId );
int32_t DriverEEPROM_ReadData( uint16_t usBlockId, uint8_t* pucData );
int32_t DriverEEPROM_WriteCommit( uint16_t usBlockId, uint8_t* pucData );
int32_t DriverEEPROM_WriteResult( uint16_t usBlockId );

#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_EEPROM_H_ */
