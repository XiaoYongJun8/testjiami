/*******************************************************************************
|  File Name:  main.c
|  Description:  Implementation of the Os Task Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|	  All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun         MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/


/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "Std_filter.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/


/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/


/***************************全局变量定义区*************************/




/***************************局部变量定义区*************************/
/* 50Hz陷波变量定义 */
static float w0[NOTCH_CH_NUM][3]= {0};

/* 高通滤波变量定义 */
static float   HFA0[HF_CH_NUM], HFA1[HF_CH_NUM],
       HFA2[HF_CH_NUM], HFB1[HF_CH_NUM],
       HFB2[HF_CH_NUM], HFBuf[HF_CH_NUM][8];

/* 低通滤波变量定义 */
static float   LFA0[LF_CH_NUM], LFA1[LF_CH_NUM],
       LFA2[LF_CH_NUM], LFA3[LF_CH_NUM],
       LFB1[LF_CH_NUM], LFB2[LF_CH_NUM],
       LFB3[LF_CH_NUM], LFBuf[LF_CH_NUM][8];


/******************************常量定义区*****************************/
/* 50Hz陷波参数
 * 选择生成参数Q=15 Apass=13
 */
const float IIR_50Notch_B[3] = {
    0.97822413144526665,
    -1.9334748016752483,
    0.97822413144526665
};
const float IIR_50Notch_A[3] = {
    1,
    -1.9334748016752483,
    0.95644826289053331
};


/***************************静态函数声明区*************************/



/***********************************************************************************************
* 函 数 名：float IIR_NOTCH_Filter(uint8_t Chan, float Data)
* 功能描述：50Hz陷波滤波
* 输入参数：1.Chan--通道
*			2.Data--滤波输入数据
* 输出参数：Filter_Output--滤波输出数据
* 返回类型：float
* 作    者：HardWare_Department@Medlander
* 日    期：2021.04.28
***********************************************************************************************/
float IIR_NOTCH_Filter(uint8_t Chan, float Data)
{
    float Filter_Output;

    w0[Chan][0] = IIR_50Notch_A[0]*Data-IIR_50Notch_A[1]*w0[Chan][1]-IIR_50Notch_A[2]*w0[Chan][2];
    Filter_Output = IIR_50Notch_B[0]*w0[Chan][0]+IIR_50Notch_B[1]*w0[Chan][1]+IIR_50Notch_B[2]*w0[Chan][2];


    w0[Chan][2]=w0[Chan][1];
    w0[Chan][1]=w0[Chan][0];

    return Filter_Output;
}




/***********************************************************************************************
* 函 数 名：void High_Filter_Init(uint8_t Chan, uint32_t Sample_Fq, double FQ)
* 功能描述：高通滤波器初始化
* 输入参数：1.Chan--通道
*          2.Sample_Fq--采样频率 Hz
*          3.FQ--截止频率 Hz
* 输出参数：无
* 返回类型：void
* 作    者：HardWare_Department@Medlander
* 日    期：2021.04.28
***********************************************************************************************/
void High_Filter_Init(uint8_t Chan, float Sample_Fq, float FQ)
{
    float Wp, fenmu, m_HFParam;

    if (FQ < Sample_Fq / 3) {
        m_HFParam = FQ;
    } else
        m_HFParam = Sample_Fq / 3;

    Wp = tan(m_HFParam * 3.1415926f / Sample_Fq);
    fenmu = pow(Wp, 2) + pow(2, 0.5) * Wp + 1;
    HFA0[Chan] = 1 / fenmu;
    HFA1[Chan] = -2 / fenmu;
    HFA2[Chan] = 1 / fenmu;
    HFB1[Chan] = (2 * pow(Wp, 2) - 2) / fenmu;
    HFB2[Chan] = (pow(Wp, 2) - pow(2, 0.5) * Wp + 1) / fenmu;

    for (int i = 0; i < HF_CH_NUM; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            HFBuf[i][j] = 0;
        }
    }
}


/***********************************************************************************************
* 函 数 名：double High_Filter_Cal(double data)
* 功能描述：高通滤波处理
* 输入参数：1.Chan--通道
*          2.data--滤波输入数据
* 输出参数：temp--滤波输出数据
* 返回类型：double
* 作    者：HardWare_Department@Medlander
* 日    期：2021.04.28
***********************************************************************************************/
float High_Filter_Cal(uint8_t Chan, float data)
{
    HFBuf[Chan][2] = HFBuf[Chan][1];
    HFBuf[Chan][1] = HFBuf[Chan][0];

    HFBuf[Chan][5] = HFBuf[Chan][4];
    HFBuf[Chan][4] = HFBuf[Chan][3];
    HFBuf[Chan][3] = data;
    HFBuf[Chan][0] = HFBuf[Chan][3] * HFA0[Chan] + HFBuf[Chan][4] * HFA1[Chan] + HFBuf[Chan][5] * HFA2[Chan]
                     - HFBuf[Chan][1] * HFB1[Chan] - HFBuf[Chan][2] * HFB2[Chan];

    return HFBuf[Chan][0];
}


/***********************************************************************************************
* 函 数 名：void Low_Filter_Init(uint8_t Chan, uint32_t Sample_Fq, double FQ)
* 功能描述：低通滤波器初始化
* 输入参数：1.Chan--通道
*          2.Sample_Fq--采样频率 Hz
*          3.FQ--截止频率 Hz
* 输出参数：无
* 返回类型：void
* 作    者：HardWare_Department@Medlander
* 日    期：2021.04.28
***********************************************************************************************/
void Low_Filter_Init(uint8_t Chan, float Sample_Fq, float FQ)
{
    /* Wp 截止频率 */
    /* m_LFParam 是低通滤波器的参数 */
    /* Sample_Fq 是采样频率 */
    double Wp, fenmu, m_LFParam;


    if (FQ<Sample_Fq/3)
    {
        m_LFParam=FQ;
    }
    else
        m_LFParam=Sample_Fq/3;

    Wp=tan(m_LFParam*3.1415926/Sample_Fq);
    fenmu=pow(Wp,3)+2*pow(Wp,2)+2*Wp+1;
    LFA0[Chan]=pow(Wp,3)/fenmu;;
    LFA1[Chan]=3*pow(Wp,3)/fenmu;
    LFA2[Chan]=3*pow(Wp,3)/fenmu;
    LFA3[Chan]=pow(Wp,3)/fenmu;
    LFB3[Chan]=(pow(Wp,3)-2*pow(Wp,2)+2*Wp-1)/fenmu;
    LFB1[Chan]=(3*pow(Wp,3)+2*pow(Wp,2)-2*Wp-3)/fenmu;
    LFB2[Chan]=(3*pow(Wp,3)-2*pow(Wp,2)-2*Wp+3)/fenmu;

    for(uint8_t i=0; i<LF_CH_NUM; i++)
    {
        for(uint8_t j=0; j<8; j++)
        {
            LFBuf[i][j]=0;
        }
    }
}

/***********************************************************************************************
* 函 数 名：double Low_Filter_Cal(double data)
* 功能描述：低通滤波处理
* 输入参数：1.Chan--通道
*          2.data--滤波输入数据
* 输出参数：temp--滤波输出数据
* 返回类型：double
* 作    者：HardWare_Department@Medlander
* 日    期：2021.04.28
***********************************************************************************************/
float Low_Filter_Cal(uint8_t Chan, float data)
{
    LFBuf[Chan][3]=LFBuf[Chan][2];
    LFBuf[Chan][2]=LFBuf[Chan][1];
    LFBuf[Chan][1]=LFBuf[Chan][0];

    LFBuf[Chan][7]=LFBuf[Chan][6];
    LFBuf[Chan][6]=LFBuf[Chan][5];
    LFBuf[Chan][5]=LFBuf[Chan][4];
    LFBuf[Chan][4]=data;
    LFBuf[Chan][0]=LFBuf[Chan][4]*LFA0[Chan]+LFBuf[Chan][5]*LFA1[Chan]+LFBuf[Chan][6]*LFA2[Chan]+LFBuf[Chan][7]*LFA3[Chan]
                   -LFBuf[Chan][1]*LFB1[Chan]-LFBuf[Chan][2]*LFB2[Chan]-LFBuf[Chan][3]*LFB3[Chan];

    return LFBuf[Chan][0];
}

/*************************************************************************************************
*									END OF FILE
*************************************************************************************************/
