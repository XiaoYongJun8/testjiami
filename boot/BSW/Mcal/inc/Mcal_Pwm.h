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

#if!defined (_MCAL_PWM_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define _MCAL_PWM_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "stdint.h"
#include "stdbool.h"

#include "gd32f30x_libopt.h"
/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum Mcal_PwmIndx{
	MCAL_PWM_PUMP = 0,
    MCAL_PWM_CH_MAX
}Mcal_PwmIndx_e;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct xMcal_Pwm{
	uint32_t ultimerport;
	uint16_t uschannel;
	uint16_t usprescaler;
	uint16_t usperiod;
	timer_parameter_struct  xtimerpara;
	timer_oc_parameter_struct xtimerocintpara;
}xMcal_Pwm_t;
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern void Mcal_PwmInit(void);
extern void Mcal_PwmCtrlRun(Mcal_PwmIndx_e pwmch,uint8_t stoporstart);
extern void Mcal_PwmSetDuty(Mcal_PwmIndx_e pwmch,uint32_t duty);
#endif
/*EOF*/
