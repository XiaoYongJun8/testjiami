/*******************************************************************************
|  File Name:  mcal_flash.h
|  Description:  Head file of the on-chip flash management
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

#ifndef _MCAL_FLASH_H_
#define _MCAL_FLASH_H_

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
/* FLASH 一页的大小 2K */
#define MCAL_FLASH_PAGE_SIZE        0x800
/* 芯片起始地址 */
#define MCAL_FLASH_BASE_ADDRESS		0x8000000		

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void McalFlash_Init( void );
int32_t McalFlash_Write( uint32_t ulStartAddr, const uint8_t* pucData, uint32_t ulDataLen );
int32_t McalFlash_Read( uint32_t ulStartAddr, uint8_t* pucData, uint32_t ulDataLen );
int32_t McalFlash_Erase( uint32_t ulStartAddr, uint32_t ulEraseLen );
int32_t McalFlash_Verify( uint32_t ulStartAddr, const uint8_t* pucData, uint32_t ulDataLen );

#ifdef __cplusplus
}
#endif

#endif /* _MCAL_FLASH_H_ */
