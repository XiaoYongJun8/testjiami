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

#if !defined (__MCAL_DAC_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define __MCAL_DAC_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include <stdlib.h>

#include "gd32f30x_libopt.h"

/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */

/*当使用发布版本的时候要打开该宏定义屏蔽JLINK调试输出信息*/
//#define BLE_RELEASE


								 
								 

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

typedef enum {
	MCAL1_DAC0_STIM = 0,
	MCAL1_DAC_MAX
}Mcal1_DacCom_t;

typedef enum {
	MCAL2_DAC0_STIM = 0,
	MCAL2_DAC_MAX
}Mcal2_DacCom_t;

typedef enum {
	MCAL1_DAC0CH0_STIMCUR = 0,
	MCAL1_DAC0CH1_STIMBOOST,
	MCAL1_DAC0CH_MAX
}Mcal1_DacUseFunc_t;

typedef enum {
	MCAL2_DAC0CH0_STIMCUR = 0,
	MCAL2_DAC0CH1_STIMBOOST,
	MCAL2_DAC0CH_MAX
}Mcal2_DacUseFunc_t;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
	
	uint32_t ulPort;
	uint8_t ucDacOutNum;
	uint8_t* ucPDacOut;
	uint32_t ulDataAlign;
	uint16_t usDataValue;
	
}Mcal_DacConfig_t;
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern void Mcal1_DacInit(void);
extern void Mcal2_DacInit(void);
extern void Mcal1_DacSetOutValue(Mcal1_DacCom_t daccom,Mcal1_DacUseFunc_t dacch,uint16_t data);
extern void Mcal2_DacSetOutValue(Mcal2_DacCom_t daccom,Mcal2_DacUseFunc_t dacch,uint16_t data);



#endif
/*EOF*/
