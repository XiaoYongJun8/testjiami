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

#if!defined (__STDC_FILTER_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define __STDC_FILTER_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <math.h>
#include <stdint.h>
/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */

/* 滤波器通道数定义 */
#define NOTCH_CH_NUM                       2
#define HF_CH_NUM                          6
#define LF_CH_NUM                          6

/* 通道定义 */
#define EMG_RMS_CH                         0
#define EMG_FREQ_CH                        1				 
								 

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
extern float IIR_NOTCH_Filter(uint8_t Chan, float Data);                  // 50Hz陷波滤波处理
extern void High_Filter_Init(uint8_t Chan, float Sample_Fq, float FQ);  // 高通滤波初始化
extern float High_Filter_Cal(uint8_t Chan, float data);                 // 高通滤波处理
extern void Low_Filter_Init(uint8_t Chan, float Sample_Fq, float FQ);   // 低通滤波初始化
extern float Low_Filter_Cal(uint8_t Chan, float data);                  // 低通滤波处理
#endif
/*EOF*/
