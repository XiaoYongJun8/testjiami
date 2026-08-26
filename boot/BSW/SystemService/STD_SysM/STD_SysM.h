/*******************************************************************************
|  File Name:  SysM.h
|  Description:  Implementation of the System Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of NingBo Joyson New Energy(JOYSON).
|     All rights are reserved by JOYSON.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           xiayajun               JOYSON
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2019-08-6    01.00.00     XYJ       Creation
|
|******************************************************************************/

#if !defined (_STD_SYSM_H)
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
#define _STD_SYSM_H

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "STD_SysM_Cfg.h"
#include "gd32f30x_misc.h"
#include "platform_config.h"

/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/*******************************************************************************
|    LOWER LAYER CONFIGURATION PARAMETERS
|******************************************************************************/

/*******************************************************************************
|    UPPER LAYER CONFIGURATION PARAMETERS
|******************************************************************************/

/*******************************************************************************
|    Callback Notification
|******************************************************************************/

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum{
	
	SYSM_MCU1_UART0_RXTI,
	SYSM_MCU2_UART2_RXTI,
    SYSM_MCU1_IRQ_MAX_NUM
}SysM_Mcu1NvicType_t;

typedef enum{
	
	SYSM_MCU2_UART0_RXTI,
    SYSM_MCU2_IRQ_MAX_NUM
}SysM_Mcu2NvicType_t;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct{
	
	uint8_t en;
	uint8_t ucIrq; 
	uint8_t ucPrePriority;
    uint8_t ucSubPriority;
	
}SysM_NvicConfig_t;
/*******************************************************************************
|    Table Const Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/

extern void SYSM_ConfigNvic(SysM_NvicConfig_t* pcfg);
extern SysM_NvicConfig_t* SYSM_GetMcu1ConfigNvic(SysM_Mcu1NvicType_t idx);
extern SysM_NvicConfig_t* SYSM_GetMcu2ConfigNvic(SysM_Mcu2NvicType_t idx);
extern xMcuDevRole SYSM_GetDevRole(void);


extern void SYSM_InitZero(void);
extern void SYSM_InitOne(void);
extern void SYSM_InitTwo(void);
extern void SYSM_InitThree(void);
extern void SYSM_AllInit(void);

extern void SYSM_ReadPara(void);
extern void SYSM_BootJumpToApplication(__IO uint32_t Addr);
extern int SYSM_SetAppRunFlag(void);
extern int SYSM_ClearAppRunFlag(void);
extern int SYSM_GetProgramRunPos(void);
extern void SYSM_DelayUS(uint32_t n);

extern uint8_t SYSM_GetInitRes(void);

#endif
/*EOF*/
