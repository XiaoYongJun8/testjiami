/*******************************************************************************
|  File Name:  utils_filter.c
|  Description:  Implementation of the digital filter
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

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "utils_filter.h"
#include "CH58x_common.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define NOTCH_FILTER_ORDER              2
#define HIGH_PASS_FILTER_ORDER          2
#define LOW_PASS_FILTER_ORDER           3

#define NOTCH_FILTER_COEFFICIENTS_NUMBER        (NOTCH_FILTER_ORDER + 1)
#define HIGH_PASS_FILTER_COEFFICIENTS_NUMBER    (HIGH_PASS_FILTER_ORDER + 1)
#define LOW_PASS_FILTER_COEFFICIENTS_NUMBER     (LOW_PASS_FILTER_ORDER + 1)

#define NOTCH_FILTER_BUFF_LEN                   (NOTCH_FILTER_ORDER + 1)
#define HIGH_PASS_FILTER_BUFF_LEN               (HIGH_PASS_FILTER_COEFFICIENTS_NUMBER * 2)
#define LOW_PASS_FILTER_BUFF_LEN                (LOW_PASS_FILTER_COEFFICIENTS_NUMBER * 2)

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
/* 50Hz陷波缓冲区 */
static float s_fNotchBuffArrary[UTILS_MAX_NOTCH_CH_NUM][NOTCH_FILTER_BUFF_LEN]= { 0 };
/* 50Hz陷波系数,选择生成参数Q=15 Apass=13 */
/* 前馈系数 */
static const float s_fNotchFFArray[NOTCH_FILTER_COEFFICIENTS_NUMBER] = {
    0.97822413144526665,
    -1.9334748016752483,
    0.97822413144526665
};
/* 反馈系数 */
static const float s_fNotchFBArray[NOTCH_FILTER_COEFFICIENTS_NUMBER] = {
    1,
    -1.9334748016752483,
    0.95644826289053331
};
/* 高通滤波缓冲区 */
static float s_fHighPassBuffArray[UTILS_MAX_HIGH_PASS_CH_NUM][HIGH_PASS_FILTER_BUFF_LEN];
/* 高通滤波器系数,初始化赋初值 */
/* 前馈系数 */
static float s_fHighPassFFArray[UTILS_MAX_HIGH_PASS_CH_NUM][HIGH_PASS_FILTER_COEFFICIENTS_NUMBER];
/* 反馈系数 */
static float s_fHighPassFBArray[UTILS_MAX_HIGH_PASS_CH_NUM][HIGH_PASS_FILTER_COEFFICIENTS_NUMBER];
/* 低通滤波缓冲区 */
static float s_fLowPassBuffArray[UTILS_MAX_LOW_PASS_CH_NUM][LOW_PASS_FILTER_BUFF_LEN];
/* 低通滤波器系数,初始化赋初值 */
/* 前馈系数 */
static float s_fLowPassFFArray[UTILS_MAX_LOW_PASS_CH_NUM][LOW_PASS_FILTER_COEFFICIENTS_NUMBER];
/* 反馈系数 */
static float s_fLowPassFBArray[UTILS_MAX_LOW_PASS_CH_NUM][LOW_PASS_FILTER_COEFFICIENTS_NUMBER];

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : UtilsFilter_NotchCalculate
Parameters(in)  : ucChannel:50Hz陷波通道号
                  fData:待滤波数据
Parameters(out) : None
Return value    : 滤波后数据
Description     : 50Hz滤波计算(直接Ⅱ型)
|******************************************************************************/
__HIGH_CODE
float UtilsFilter_NotchCalculate(uint8_t ucChannel, float fData)
{
    float Filter_Output;

    s_fNotchBuffArrary[ucChannel][0] = s_fNotchFBArray[0] * fData - s_fNotchFBArray[1] * s_fNotchBuffArrary[ucChannel][1] - s_fNotchFBArray[2] * s_fNotchBuffArrary[ucChannel][2];
    Filter_Output = s_fNotchFFArray[0] * s_fNotchBuffArrary[ucChannel][0] + s_fNotchFFArray[1] * s_fNotchBuffArrary[ucChannel][1] + s_fNotchFFArray[2] * s_fNotchBuffArrary[ucChannel][2];

    s_fNotchBuffArrary[ucChannel][2] = s_fNotchBuffArrary[ucChannel][1];
    s_fNotchBuffArrary[ucChannel][1] = s_fNotchBuffArrary[ucChannel][0];

    return Filter_Output;
}

/*******************************************************************************
Name            : UtilsFilter_HighPassInit
Parameters(in)  : ucChannel:高通滤波通道号
                  fFS:采样频率
                  fFC:截止频率
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 高通滤波器通道初始化
|******************************************************************************/
int32_t UtilsFilter_HighPassInit(uint8_t ucChannel, float fFS, float fFC)
{
    float fK = 0;
    float fDenominator = 0;
    float fFCFinal = 0;

    if ( ucChannel >= UTILS_MAX_HIGH_PASS_CH_NUM ) {
        return -1;
    }

    /* 截止频率检测 */
    if (fFC < fFS / 3) {
        fFCFinal = fFC;
    } else {
        fFCFinal = fFS / 3;
    }
    /* 双线性变换 */
    fK = tan( fFCFinal * M_PI / fFS );
    /* 归一化分母 */
    fDenominator = pow( fK, 2 ) + pow( 2, 0.5 ) * fK + 1;
    /* 前馈系数 */
    s_fHighPassFFArray[ucChannel][0] = 1 / fDenominator;
    s_fHighPassFFArray[ucChannel][1] = -2 / fDenominator;
    s_fHighPassFFArray[ucChannel][2] = 1 / fDenominator;
    /* 反馈系数 */
    s_fHighPassFBArray[ucChannel][0] = 1;
    s_fHighPassFBArray[ucChannel][1] = ( 2 * pow( fK, 2 ) - 2 ) / fDenominator;
    s_fHighPassFBArray[ucChannel][2] = ( pow( fK, 2 ) - pow( 2, 0.5 ) * fK + 1) / fDenominator;
    /* 缓冲区初始化 */
    for ( uint8_t i = 0; i < UTILS_MAX_HIGH_PASS_CH_NUM; i++ ) {
        for ( uint8_t j = 0; j < HIGH_PASS_FILTER_BUFF_LEN; j++ ) {
            s_fHighPassBuffArray[i][j] = 0;
        }
    }

    return 0;
}

/*******************************************************************************
Name            : UtilsFilter_HighPassCalculate
Parameters(in)  : ucChannel:高通滤波通道号
                  fData:待滤波数据
Parameters(out) : None
Return value    : 滤波后数据
Description     : 高通滤波计算(直接Ⅰ型)
|******************************************************************************/
__HIGH_CODE
float UtilsFilter_HighPassCalculate(uint8_t ucChannel, float fData)
{
    float fFFSum = 0;
    float fFBSum = 0;

    /* 反馈支路移项 */
    s_fHighPassBuffArray[ucChannel][2] = s_fHighPassBuffArray[ucChannel][1];
    s_fHighPassBuffArray[ucChannel][1] = s_fHighPassBuffArray[ucChannel][0];
    /* 前馈支路移项 */
    s_fHighPassBuffArray[ucChannel][5] = s_fHighPassBuffArray[ucChannel][4];
    s_fHighPassBuffArray[ucChannel][4] = s_fHighPassBuffArray[ucChannel][3];
    s_fHighPassBuffArray[ucChannel][3] = fData;
    /* 计算滤波输出 */
    fFFSum = s_fHighPassBuffArray[ucChannel][3] * s_fHighPassFFArray[ucChannel][0];
    fFFSum += s_fHighPassBuffArray[ucChannel][4] * s_fHighPassFFArray[ucChannel][1];
    fFFSum += s_fHighPassBuffArray[ucChannel][5] * s_fHighPassFFArray[ucChannel][2];

    fFBSum = s_fHighPassBuffArray[ucChannel][1] * s_fHighPassFBArray[ucChannel][1];
    fFBSum += s_fHighPassBuffArray[ucChannel][2] * s_fHighPassFBArray[ucChannel][2];

    s_fHighPassBuffArray[ucChannel][0] = fFFSum - fFBSum;

    return s_fHighPassBuffArray[ucChannel][0];
}

/*******************************************************************************
Name            : UtilsFilter_LowPassInit
Parameters(in)  : ucChannel:高通滤波通道号
                  fFS:采样频率
                  fFC:截止频率
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 低通滤波器通道初始化
|******************************************************************************/
int32_t UtilsFilter_LowPassInit(uint8_t ucChannel, float fFS, float fFC)
{
    float fK = 0;
    float fDenominator = 0;
    float fFCFinal = 0;

    if ( ucChannel >= UTILS_MAX_LOW_PASS_CH_NUM ) {
        return -1;
    }

    /* 截止频率检测 */
    if ( fFC < fFS / 3 ) {
        fFCFinal = fFC;
    } else {
        fFCFinal = fFS / 3;
    }
    /* 双线性变换 */
    fK = tan( fFCFinal * M_PI / fFS );
    /* 归一化分母 */
    fDenominator = pow( fK, 3 ) + 2 * pow( fK, 2 ) + 2 * fK + 1;
    /* 前馈系数 */
    s_fLowPassFFArray[ucChannel][0] = pow( fK, 3 ) / fDenominator;;
    s_fLowPassFFArray[ucChannel][1] = 3 * pow( fK, 3 ) / fDenominator;
    s_fLowPassFFArray[ucChannel][2] = 3 * pow( fK, 3 ) / fDenominator;
    s_fLowPassFFArray[ucChannel][3] = pow( fK, 3 ) / fDenominator;
    /* 反馈系数 */
    s_fLowPassFBArray[ucChannel][0] = 1;
    s_fLowPassFBArray[ucChannel][1] = (3 * pow( fK, 3 ) + 2 * pow( fK, 2 ) - 2 * fK - 3) / fDenominator;
    s_fLowPassFBArray[ucChannel][2] = (3 * pow( fK, 3 ) - 2 * pow( fK, 2 ) - 2 * fK + 3) / fDenominator;
    s_fLowPassFBArray[ucChannel][3] = ( pow( fK, 3 ) - 2 * pow( fK, 2 ) + 2 * fK - 1 ) / fDenominator;

    for( uint8_t i = 0; i < UTILS_MAX_LOW_PASS_CH_NUM; i++ ) {
        for( uint8_t j = 0; j < LOW_PASS_FILTER_BUFF_LEN; j++ ) {
            s_fLowPassBuffArray[i][j] = 0;
        }
    }

    return 0;
}

/*******************************************************************************
Name            : UtilsFilter_LowPassCalculate
Parameters(in)  : ucChannel:高通滤波通道号
                  fData:待滤波数据
Parameters(out) : None
Return value    : 滤波后数据
Description     : 低通滤波计算(直接Ⅰ型)
|******************************************************************************/
__HIGH_CODE
float UtilsFilter_LowPassCalculate(uint8_t ucChannel, float fData)
{
    float fFFSum = 0;
    float fFBSum = 0;

    /* 反馈支路移项 */
    s_fLowPassBuffArray[ucChannel][3] = s_fLowPassBuffArray[ucChannel][2];
    s_fLowPassBuffArray[ucChannel][2] = s_fLowPassBuffArray[ucChannel][1];
    s_fLowPassBuffArray[ucChannel][1] = s_fLowPassBuffArray[ucChannel][0];
    /* 前馈支路移项 */
    s_fLowPassBuffArray[ucChannel][7] = s_fLowPassBuffArray[ucChannel][6];
    s_fLowPassBuffArray[ucChannel][6] = s_fLowPassBuffArray[ucChannel][5];
    s_fLowPassBuffArray[ucChannel][5] = s_fLowPassBuffArray[ucChannel][4];
    s_fLowPassBuffArray[ucChannel][4] = fData;
    /* 计算滤波输出 */
    fFFSum = s_fLowPassBuffArray[ucChannel][4] * s_fLowPassFFArray[ucChannel][0];
    fFFSum += s_fLowPassBuffArray[ucChannel][5] * s_fLowPassFFArray[ucChannel][1];
    fFFSum += s_fLowPassBuffArray[ucChannel][6] * s_fLowPassFFArray[ucChannel][2];
    fFFSum += s_fLowPassBuffArray[ucChannel][7] * s_fLowPassFFArray[ucChannel][3];

    fFBSum = s_fLowPassBuffArray[ucChannel][1] * s_fLowPassFBArray[ucChannel][1];
    fFBSum += s_fLowPassBuffArray[ucChannel][2] * s_fLowPassFBArray[ucChannel][2];
    fFBSum += s_fLowPassBuffArray[ucChannel][3] * s_fLowPassFBArray[ucChannel][3];

    s_fLowPassBuffArray[ucChannel][0] = fFFSum - fFBSum;

    return s_fLowPassBuffArray[ucChannel][0];
}
