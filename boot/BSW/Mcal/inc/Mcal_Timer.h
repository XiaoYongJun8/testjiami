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

#if!defined (_MCAL_TIMER_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define _MCAL_TIMER_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "stdint.h"

/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/
#include "gd32f30x_libopt.h"
/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */

/*******************************************************************************
|    Enum Definition
|******************************************************************************/


typedef enum xMcal_HardTimerNum{
	MCAL_HARDTIMER_EMG = 0, 
	MCAL_HARDTIMER_STIM ,
	MCAL_HARDTIMER_MAX,
}xMcal_HardTimerNum_e;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct xMcal_HardTimerConfig{
	
	uint32_t ulPort;
	uint16_t usPrescaler;  
	uint32_t ulPeriod; 
	timer_parameter_struct pConfigPara;
	void(*pCallBackFun)(void);

}xMcal_HardTimerConfig_t;
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/



extern void Mcal_HardTimerInit(void);
extern void Mcal_HardTimerSetCallFun(xMcal_HardTimerNum_e time,void(*pcallfun)(void));

extern void Mcal_HardTimerStart(xMcal_HardTimerNum_e timer);
extern void Mcal_HardTimerStop(xMcal_HardTimerNum_e timer);

extern void Mcal_TimerDemo10Mainfunction(void);
#endif
/*EOF*/
