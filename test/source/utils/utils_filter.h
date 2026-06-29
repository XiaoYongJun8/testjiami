/*******************************************************************************
|  File Name:  utils_filter.h
|  Description:  Head file of the digital filter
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

#ifndef _UTILS_FILTER_H_
#define _UTILS_FILTER_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* 滤波器通道数定义 */
#define UTILS_MAX_NOTCH_CH_NUM                      2
#define UTILS_MAX_HIGH_PASS_CH_NUM                  6
#define UTILS_MAX_LOW_PASS_CH_NUM                   6

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
float UtilsFilter_NotchCalculate(uint8_t ucChannel, float fData);
int32_t UtilsFilter_HighPassInit(uint8_t ucChannel, float fFS, float fFC);
float UtilsFilter_HighPassCalculate(uint8_t ucChannel, float fData);
int32_t UtilsFilter_LowPassInit(uint8_t ucChannel, float fFS, float fFC);
float UtilsFilter_LowPassCalculate(uint8_t ucChannel, float fData);

#ifdef __cplusplus
}
#endif

#endif /* _UTILS_FILTER_H_ */
