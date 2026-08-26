/*******************************************************************************
|  File Name:  platform_config.h
|  Description:  Implementation of the Lib Config Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD
|     All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun              MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/

#if!defined (_MCAL_FLASH_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define _MCAL_FLASH_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "stdint.h"

#include "gd32f30x_libopt.h"
/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */

#define MCAL_FLASH_START_ADDR    (0x8000000)
#define MCAL_FLASH_PAGE_SIZE     (0x800)
#define MCAL_FLASH_END_ADDR      (MCAL_FLASH_START_ADDR+7*MCAL_FLASH_PAGE_SIZE- 1)


#define MCAL_FLASH_BOOT_START_ADDR (0x08000000)/*0K*/

#define MCAL_FLASH_BOOT_SIZE       (0x8000) /*32K*/

#define MCAL_FLASH_BOOT_STOP_ADDR  (MCAL_FLASH_BOOT_START_ADDR+MCAL_FLASH_BOOT_SIZE-1)   (0x08007FFF) /*32K*/

#define MCAL_FLASH_APP_START_ADDR  (0x08008000) /*32K*/
#define MCAL_FLASH_APP_SIZE        (0x16000)            /*88K*/
#define MCAL_FLASH_APP_STOP_ADDR   (0x0801DFFF)         /*120K*/

#define MCAL_FLASH_APP_START_BACKUP_ADDR  (0x0801E000)  /*120K*/
#define MCAL_FLASH_APP_BACKUP_SIZE        (0x16000)     /*88K*/
#define MCAL_FLASH_APP_STOP_BACKUP_ADDR   (0x08033FFF)  /*208K*/

#define MCAL_FLASH_APP_FLAG_ADDR                        (0x08007800)     /*210K*/

#define MCAL_FLASH_CONTEXT_START_ADDR              (0x08035000)     /*212K*/


#define    MCAL_FLASH_APP_FLAG              {0x22,0x022,0x22,0x22}
/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void  Mcal_FlashInit(void);
int  Mcal_FlashErase(uint32_t erasestartaddr,uint32_t erasestopaddr);
int Mcal_FlashWrite(uint32_t wraddr,uint8_t* pwdata,uint32_t wrlen);
void Mcal_FlashRead(uint32_t readdr,uint8_t* prdata,uint32_t relen);

extern void Mcal_FlashProgramWord(uint32_t Address, uint32_t Data);
extern void Mcal_FlashUnlock(void);
extern void Mcal_FlashLock(void);
#endif
/*EOF*/
