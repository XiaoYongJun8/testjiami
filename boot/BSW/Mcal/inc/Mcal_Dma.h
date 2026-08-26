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

#if !defined (__MCAL_DMA_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define __MCAL_DMA_H_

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
	MCAL_DMA_ADC = 0,
	MCAL_DMA_MAX
}Mcal_DmaCom_t;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
	
    uint32_t ulDmaPort; 
	dma_channel_enum  xChan;
	dma_parameter_struct xDmaConfigPara;

}Mcal_DmaConfig_t;
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern void Mcal1_DmaInit(void);
extern void Mcal2_DmaInit(void);
extern uint16_t* Mcal1_GetDmaAddr(void);
extern uint16_t* Mcal2_GetDmaAddr(void);

#endif
/*EOF*/
