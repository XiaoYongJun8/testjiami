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

#include "LogUtil.h"

#include "Mcal_adc.h"
#include "Mcal_Gpio.h"
#include "Mcal_timer.h"

#include "UartComProtocol.h"

#include "AppEmg.h"
#include "AppUartCom.h"

#include "std_filter.h"
#include "std_sysm.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* 硬件放大电路参数配置 */
#define APPEMG_HARD_FILTER_3V		1
#define APPEMG_HARD_FILTER_5V		2
#define APPEMG_HARD_FILTER_TYPE	    APPEMG_HARD_FILTER_3V


#if (APPEMG_HARD_FILTER_TYPE == APPEMG_HARD_FILTER_5V)
#define APPEMG_V_REF						(8192)			// 计算有效值减去直流分量 1.5v
#define APPEMG_HARD_GAIN					(1010)
#else

#define APPEMG_HARD_GAIN					330 // (1125)
#endif




#define APPEMG_V_REF						(2047)	


#define APPEMG_SAMP_TIMES                    16

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static void AppEmg_EmgRelayOnStimRelayOff(void);
static void AppEmg_PowerOn(void);
static void AppEmg_PowerOff(void);
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/
AppEmg_Handle_t g_xAppEmgHandle = {0};

__IO float Pelvic_Buf[APPEMG_CHNUM][APPEMG_SAMP_TIMES]; 	    /* 滤波后的输出 */
__IO float LPF_Pelvic_Buf[APPEMG_CHNUM][APPEMG_SAMP_TIMES]; 	/* 滤波后的输出 */
__IO float LPF_Freq_Buf[APPEMG_CHNUM][APPEMG_SAMP_TIMES]; 	    /* 滤波后的输出 用于计算肌电频率 */
__IO float HF_Buf_Calc[APPEMG_CHNUM][APPEMG_SAMP_TIMES] = {0};
__IO float HF_Buf_Calc_Freq[APPEMG_CHNUM][APPEMG_SAMP_TIMES] = {0};
__IO float LPF_Pelvic_Buf_Freq[APPEMG_CHNUM][APPEMG_SAMP_TIMES]; 	/* 滤波后的输出 */

static uint16_t s_FinishCnt[APPEMG_CHNUM]= {0,0};
static uint16_t s_StartCnt[APPEMG_CHNUM]= {0,0};
static uint16_t s_FirstFlag[APPEMG_CHNUM]= {0};
static uint16_t s_TotalCnt[APPEMG_CHNUM]= {0,0};
static uint8_t s_UpFlag[APPEMG_CHNUM]= {0,0};
static uint8_t s_LPF_UpFlag[APPEMG_CHNUM]= {0,0};
static uint16_t s_LPF_FirstFlag[APPEMG_CHNUM]= {0,0};
static uint16_t s_LPF_TotalCnt[APPEMG_CHNUM]= {0,0};
__IO int16_t Limited_Value=0; 	    /* 滤波后的输出 */
__IO float Temp_Pel[APPEMG_CHNUM]= {0.0,0.0};
uint16_t RMS_uv_tmp[APPEMG_CHNUM] = {0,0};
static uint16_t s_LPF_StartCnt[APPEMG_CHNUM]= {0,0}, s_LPF_FinishCnt[APPEMG_CHNUM]= {0,0};


__IO float Temp_Pelvalue[APPEMG_CHNUM][APPEMG_SAMP_TIMES]= {0.0,0.0};

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/


/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/



/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static int16_t AppEmg_CalcConvertedAdcValue(uint16_t u16ADC)
{
    __IO int16_t s16Buf1, s16Buf2, s16ADC_Val;

    /* 使用Nrf52832内部adc */
    s16ADC_Val = (((int16_t)u16ADC)-APPEMG_V_REF);

    return(s16ADC_Val);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void AppEmg_RelayHandle(void)
{
    /* 打开固态继电器，延时400ms模式后，采集真实的肌电数值 */
    
    if (g_xAppEmgHandle.usRealyCnt[APPEMG_CHANNEL1] < APPEMG_RELAY_TIME)
    {
		AppEmg_EmgRelayOnStimRelayOff();
        g_xAppEmgHandle.usRealyCnt[APPEMG_CHANNEL1]++;
        g_xAppEmgHandle.usRealyCnt[APPEMG_CHANNEL2] = g_xAppEmgHandle.usRealyCnt[APPEMG_CHANNEL1];
    }
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/

static void AppEmg_Rms488usCalcHandleCh1()
{
    /* 每采集16个数据后 */
    if (g_xAppEmgHandle.ucConvertFinish == 1)
    {
		g_xAppEmgHandle.ucConvertFinish = 0;

        /* 肌电幅值计算 */
        for (uint8_t u8Index = 0; u8Index < APPEMG_SAMP_TIMES; u8Index++)
        {
            /* ---------------------------------通道1 数字信号处理------------------------ */
            /*50Hz陷波 */
            Pelvic_Buf[APPEMG_CHANNEL1][u8Index] = IIR_NOTCH_Filter(0, g_xAppEmgHandle.dPelvic[APPEMG_CHANNEL1][u8Index]);
			/*800HZ低通*/
			LPF_Freq_Buf[APPEMG_CHANNEL1][u8Index] = Low_Filter_Cal(0,Pelvic_Buf[APPEMG_CHANNEL1][u8Index]);
			/*5HZ高通*/
            HF_Buf_Calc[APPEMG_CHANNEL1][u8Index] = High_Filter_Cal(0, LPF_Freq_Buf[APPEMG_CHANNEL1][u8Index]);
			
            Limited_Value = APPEMG_V_REF;
            /* 通道1限幅值 */
           if (HF_Buf_Calc[APPEMG_CHANNEL1][u8Index] > Limited_Value)
            {
                HF_Buf_Calc[APPEMG_CHANNEL1][u8Index] = Limited_Value;
            }
            else if (HF_Buf_Calc[APPEMG_CHANNEL1][u8Index] < -Limited_Value)
            {
                HF_Buf_Calc[APPEMG_CHANNEL1][u8Index] = -Limited_Value;
            }
            Temp_Pel[APPEMG_CHANNEL1] += pow(HF_Buf_Calc[APPEMG_CHANNEL1][u8Index], 2);
			
        }
		

         Temp_Pel[APPEMG_CHANNEL1] /= APPEMG_SAMP_TIMES;
         RMS_uv_tmp[APPEMG_CHANNEL1] = pow(Temp_Pel[APPEMG_CHANNEL1], 0.5);
		
         g_xAppEmgHandle.usRMSuv[APPEMG_CHANNEL1] = RMS_uv_tmp[APPEMG_CHANNEL1];
         g_xAppEmgHandle.usRMSuv[APPEMG_CHANNEL1] = g_xAppEmgHandle.usRMSuv[APPEMG_CHANNEL1]*3000000.0/4095.0/APPEMG_HARD_GAIN; // AD


        /* 肌电频率计算 */
        for (uint8_t u8Index=0; u8Index < APPEMG_SAMP_TIMES; u8Index++)
        {
            /* 增加一级低通，用于计算低频段实际频率，消除高频的干扰 */
         
			/*低通80*/
			LPF_Pelvic_Buf[APPEMG_CHANNEL1][u8Index] = Low_Filter_Cal(1, Pelvic_Buf[APPEMG_CHANNEL1][u8Index]);
			/*高通1*/
			HF_Buf_Calc_Freq[APPEMG_CHANNEL1][u8Index] = High_Filter_Cal(1, LPF_Pelvic_Buf[APPEMG_CHANNEL1][u8Index]);
        
            for (uint8_t u8Chan=0; u8Chan<1; u8Chan++)
            {
                if (g_xAppEmgHandle.usRealyCnt[u8Chan] >= APPEMG_RELAY_TIME)
                {
                    if (g_xAppEmgHandle.usLPFSampleCnt[u8Chan] < 2048)
                    {
                        g_xAppEmgHandle.usLPFSampleCnt[u8Chan]++;
                        /* 上升沿测试 */
                        if ((HF_Buf_Calc_Freq[u8Chan][u8Index]>0.0001f)&&(g_xAppEmgHandle.dLPFSampleBuf[u8Chan]<-0.0001f))
                        {
                            s_LPF_UpFlag[u8Chan] = 1;

                            /* 第一次的采集上升沿 */
                            if (s_LPF_FirstFlag[u8Chan] == 0)		// 第一次的采集值为负，开始计数
                            {
                                s_LPF_TotalCnt[u8Chan] = 0;
                                s_LPF_StartCnt[u8Chan] = g_xAppEmgHandle.usLPFSampleCnt[u8Chan];
                            }
                        }
                        /* 下降沿测试 */
                        else if ((HF_Buf_Calc_Freq[u8Chan][u8Index]<-0.0001f)&&(g_xAppEmgHandle.dLPFSampleBuf[u8Chan]>0.0001f))
                        {
                            if (s_LPF_UpFlag[u8Chan] == 1)
                            {
                                s_LPF_UpFlag[u8Chan] = 0;

                                s_LPF_FinishCnt[u8Chan] = g_xAppEmgHandle.usLPFSampleCnt[u8Chan];
                                s_LPF_TotalCnt[u8Chan]++;

                                s_LPF_FirstFlag[u8Chan] = 1;
                            }
                        }

                        g_xAppEmgHandle.dLPFSampleBuf[u8Chan] = HF_Buf_Calc_Freq[u8Chan][u8Index];
                    }
                    else
                    {
                        s_LPF_FirstFlag[u8Chan] = 0;
                        s_LPF_UpFlag[u8Chan] = 0;
                        g_xAppEmgHandle.usLPFSampleCnt[u8Chan] = 0;

                        g_xAppEmgHandle.usLPFFreqRMS[u8Chan] = (2048/2)*10*(s_LPF_TotalCnt[u8Chan]*2-1)/(s_LPF_FinishCnt[u8Chan]-s_LPF_StartCnt[u8Chan]);
                    }
                }
                else
                {
                    g_xAppEmgHandle.usLPFSampleCnt[u8Chan] = 0;
                }


                if (g_xAppEmgHandle.usRealyCnt[u8Chan] >= APPEMG_RELAY_TIME)
                {
                    if (g_xAppEmgHandle.usSampleCnt[u8Chan] < 2048)
                    {
                        g_xAppEmgHandle.usSampleCnt[u8Chan]++;
                        /* 上升沿测试 */
                        if ((HF_Buf_Calc[u8Chan][u8Index]>0.0001f)&&(g_xAppEmgHandle.dSampleBuf[u8Chan]<-0.0001f))
                        {
                            s_UpFlag[u8Chan] = 1;

                            /* 第一次的采集上升沿 */
                            if (s_FirstFlag[u8Chan] == 0)		// 第一次的采集值为负，开始计数
                            {
                                s_TotalCnt[u8Chan] = 0;
                                s_StartCnt[u8Chan] = g_xAppEmgHandle.usSampleCnt[u8Chan];
                            }
                        }
                        /* 下降沿测试 */
                        else if ((HF_Buf_Calc[u8Chan][u8Index]<-0.0001f)&&(g_xAppEmgHandle.dSampleBuf[u8Chan]>0.0001f))
                        {
                            if (s_UpFlag[u8Chan] == 1)
                            {
                                s_UpFlag[u8Chan] = 0;

                                s_FinishCnt[u8Chan] = g_xAppEmgHandle.usSampleCnt[u8Chan];
                                s_TotalCnt[u8Chan]++;

                                s_FirstFlag[u8Chan] = 1;
                            }
                        }

                        g_xAppEmgHandle.dSampleBuf[u8Chan] = HF_Buf_Calc[u8Chan][u8Index];
                    }
                    else
                    {
                        s_FirstFlag[u8Chan] = 0;
                        s_UpFlag[u8Chan] = 0;
                        g_xAppEmgHandle.usSampleCnt[u8Chan] = 0;

                        g_xAppEmgHandle.usFreqRMS[u8Chan] = (2048/2)*10*(s_TotalCnt[u8Chan]*2-1)/(s_FinishCnt[u8Chan]-s_StartCnt[u8Chan]);
                    }
                }
                else
                {
                    g_xAppEmgHandle.usSampleCnt[u8Chan] = 0;
                }
            }
			
            /* 通道1频率值选择 */
            if (g_xAppEmgHandle.usFreqRMS[APPEMG_CHANNEL1] < 2000)	// 分界线110Hz
            {
                g_xAppEmgHandle.usFreqRMS[APPEMG_CHANNEL1] = g_xAppEmgHandle.usLPFFreqRMS[APPEMG_CHANNEL1];
            }

        }
	
        if (g_xAppEmgHandle.usRealyCnt[APPEMG_CHANNEL1] >= APPEMG_RELAY_TIME)
        {
            /* 阴道肌电信息 Buf[0]~Buf[7] */
            g_xAppEmgHandle.ucUartTxRMSBuf[g_xAppEmgHandle.ucHFCnt*2+0] = g_xAppEmgHandle.usRMSuv[APPEMG_CHANNEL1] /256;
            g_xAppEmgHandle.ucUartTxRMSBuf[g_xAppEmgHandle.ucHFCnt*2+1] = g_xAppEmgHandle.usRMSuv[APPEMG_CHANNEL1] % 256;
        }
       else
        {
            g_xAppEmgHandle.ucUartTxRMSBuf[g_xAppEmgHandle.ucHFCnt*2+0] = 0;
            g_xAppEmgHandle.ucUartTxRMSBuf[g_xAppEmgHandle.ucHFCnt*2+1] = 0;
        }
        g_xAppEmgHandle.ucHFCnt++;
        if (g_xAppEmgHandle.ucHFCnt >= 4)	// 肌电采集数据每4个点上传一次
        {
            g_xAppEmgHandle.ucHFCnt = 0;
			

            for (uint8_t u8Index=0; u8Index<8; u8Index++)
            {
                g_xAppEmgHandle.ucUartTxRMS[u8Index] = g_xAppEmgHandle.ucUartTxRMSBuf[u8Index];
            }
			g_xAppEmgHandle.ucReportFlag = 1;
        } 
    }

		
				
		
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint16_t AppEmg_GetRmsFreqValue(uint8_t chan)
{
	return g_xAppEmgHandle.usFreqRMS[chan];
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppEmg_5MsReportMcu1RmsValue(void)
{	
	if(g_xAppEmgHandle.ucReportFlag == 1){
		g_xAppEmgHandle.ucUartTxRMS[8] = (g_xAppEmgHandle.usFreqRMS[0]>>8)&0xff;
		g_xAppEmgHandle.ucUartTxRMS[9] = (g_xAppEmgHandle.usFreqRMS[0])&0xff;
//		g_xAppEmgHandle.ucUartTxRMS[11] = 0xff;
//		g_xAppEmgHandle.ucUartTxRMS[12] = 0xff;
		UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,\
		APP_UART_EMG_RMS_RESPONSE_CMD,(uint8_t*)&g_xAppEmgHandle.ucUartTxRMS[0],10);
		//UartCom_SendRMSFrame((uint8_t*)&g_xAppEmgHandle.ucUartTxRMS[0],16);
		g_xAppEmgHandle.ucReportFlag = 0;

	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 上报MCU2肌电采集值
Call By         : 
|******************************************************************************/
void AppEmg_5MsReportMcu2RmsValue(void)
{	
	if(g_xAppEmgHandle.ucReportFlag == 1){
		g_xAppEmgHandle.ucUartTxRMS[8] = (g_xAppEmgHandle.usFreqRMS[0]>>8)&0xff;
		g_xAppEmgHandle.ucUartTxRMS[9] = (g_xAppEmgHandle.usFreqRMS[0])&0xff;
//		g_xAppEmgHandle.ucUartTxRMS[11] = 0xff;
//		g_xAppEmgHandle.ucUartTxRMS[12] = 0xff;
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,\
		APP_UART_EMG_RMS_RESPONSE_CMD,(uint8_t*)&g_xAppEmgHandle.ucUartTxRMS[0],10);
		//UartCom_SendRMSFrame((uint8_t*)&g_xAppEmgHandle.ucUartTxRMS[0],16);
		g_xAppEmgHandle.ucReportFlag = 0;
		log_info("AppEmg_5MsReportMcu2RmsValue");

	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppEmg_GetAdcValue(void)
{
    static int count =  0;
    __IO uint16_t u16ADCBuf;
    __IO uint16_t u16ADCBuf1;
	




    /* 肌电采集开始判断 */
    if (g_xAppEmgHandle.xWorkCmd == APPEMG_EMG_CMD_START)
    {
	
			if(SYSM_GetDevRole()== MCU_MASTER ){
			if(++count>=2050){
		log_info("mcu1EmgADC:%d",Mcal1_GetAdcChValue(MCAL1_EMG_VOL));
				//log_info("%d",g_xAppEmgHandle.usFreqRMS[0]);
		count = 0;
				
			}
		} else {
			
				if(++count>=2050){
		log_info("mcu2EmgADC:%d",Mcal2_GetAdcChValue(MCAL2_EMG_VOL));
				//log_info("%d",g_xAppEmgHandle.usFreqRMS[0]);
		count = 0;
				
			}
			
		}
        /********************************肌电采集——读取ADC数据********************************/
        /* 通道1肌电数据采集 */
        if (g_xAppEmgHandle.usRealyCnt[APPEMG_CHANNEL1] >= APPEMG_RELAY_TIME)
        {
            /* 读取ADC转换结果 */
			
			if(SYSM_GetDevRole() == MCU_MASTER){
				u16ADCBuf = Mcal1_GetAdcChValue(MCAL1_EMG_VOL);
			} else {
				u16ADCBuf = Mcal2_GetAdcChValue(MCAL2_EMG_VOL);
			}
			//u16ADCBuf = Mcal_AdcGetValue(MCAL_ADC_EMG_CH_7PIN);
            //u16ADCBuf1 = Mcal_AdcGetValue(MCAL_ADC_EMG_CH_4PIN);
		

            /* 根据datasheet转换成真实数据 */
            g_xAppEmgHandle.dPelvicBuf[0][g_xAppEmgHandle.ucElecCnt] = AppEmg_CalcConvertedAdcValue(u16ADCBuf);
      
        }
        else
        {
            g_xAppEmgHandle.dPelvicBuf[0][g_xAppEmgHandle.ucElecCnt] = 0;
       
        }
        /********************************肌电数据赋值********************************/
        /* 采集数据每16个计算一次RMS数值 */
        g_xAppEmgHandle.ucElecCnt++;
        if (g_xAppEmgHandle.ucElecCnt >= APPEMG_SAMP_TIMES)
        {

            for (uint8_t i=0; i<APPEMG_SAMP_TIMES; i++)
            {
                g_xAppEmgHandle.dPelvic[0][i] = g_xAppEmgHandle.dPelvicBuf[0][i];
				g_xAppEmgHandle.dPelvic[0][i] = g_xAppEmgHandle.dPelvicBuf[0][i];
				
                g_xAppEmgHandle.dPelvic[1][i] = g_xAppEmgHandle.dPelvicBuf[1][i];
                g_xAppEmgHandle.dPelvic[1][i] = g_xAppEmgHandle.dPelvicBuf[1][i];
            }
			
            g_xAppEmgHandle.ucElecCnt = 0;
            g_xAppEmgHandle.ucConvertFinish = 1;	// 16个数据为一组采集完成
			g_xAppEmgHandle.ucConvertFinishch2 = 1;
        }
    }
    else
    {
        g_xAppEmgHandle.usRealyCnt[0] = 0;
        g_xAppEmgHandle.usRealyCnt[1] = 0;
        g_xAppEmgHandle.ucHFCnt = 0;
        g_xAppEmgHandle.ucElecCnt = 0;
        g_xAppEmgHandle.ucConvertFinish = 0;
		g_xAppEmgHandle.ucConvertFinishch2 = 0;
		
    }
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppEmg_1MsMainFunction(void)
{
	if(APPEMG_EMG_CMD_START == g_xAppEmgHandle.xWorkCmd ){
		AppEmg_RelayHandle();
	} else {
		
	}
    					// EMG肌电采集继电器控值
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppEmg_Init(void)
{

    Low_Filter_Init(0, APPEMG_SAMPLE_FREQ, 800);             // 低通滤波初始化800——用于反馈阈值
    High_Filter_Init(0, APPEMG_SAMPLE_FREQ, 5);	            // 不能太大，影响通频带

    Low_Filter_Init(1, APPEMG_SAMPLE_FREQ, 80);            // 低通滤波初始化80——用于计算肌电频率 
    High_Filter_Init(1, APPEMG_SAMPLE_FREQ, 5);	             // 不能太大，影响通频带
	
	Mcal_HardTimerSetCallFun(MCAL_HARDTIMER_EMG,AppEmg_GetAdcValue);

	memset(&g_xAppEmgHandle,0,sizeof(g_xAppEmgHandle));
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t AppEmg_SetWorkCmd(AppEmg_WorkCmd_e Cmd)
{
    switch(Cmd)
    {
    /* 肌电采集开始 */
    case APPEMG_EMG_CMD_START:
        g_xAppEmgHandle.xWorkCmd = APPEMG_EMG_CMD_START;
		AppEmg_PowerOn();
		AppEmg_EmgRelayOnStimRelayOff();
     
        break;
    /* 肌电采集停止 */
    case APPEMG_EMG_CMD_STOP:
        g_xAppEmgHandle.xWorkCmd = APPEMG_EMG_CMD_STOP;
		AppEmg_PowerOff();
        break;
    default:
        return 0;
    }
    return 1;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void AppEmg_PowerOn(void)
{
	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_SetGpioPin(MCAL1_GPIO_EMG_POWER_EN_OP);
	} else {
		Mcal2_SetGpioPin(MCAL2_GPIO_EMG_POWER_EN_OP);
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void AppEmg_PowerOff(void)
{
	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_ResetGpioPin(MCAL1_GPIO_EMG_POWER_EN_OP);
	} else {
		Mcal2_ResetGpioPin(MCAL2_GPIO_EMG_POWER_EN_OP);
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void AppEmg_EmgRelayOnStimRelayOff(void)
{
	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_SetGpioPin(MCAL1_GPIO_STIM_EMG_ISO_OP); /*连接耐压隔离继电器*/
		Mcal1_ResetGpioPin(MCAL1_GPIO_STIM_OR_EMG_OP);/*选择采集功能*/
		Mcal1_SetGpioPin(MCAL1_GPIO_EMG_EN_OP);       /*选择右腿驱动*/
	} else {
		Mcal2_SetGpioPin(MCAL2_GPIO_STIM_EMG_ISO_OP);/*连接耐压隔离继电器*/
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_OR_EMG_OP);/*选择采集功能*/
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_EMG_EN_OP);
	}
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppEmg_WorkCmd_e AppEmg_GetWorkCmd(void)
{
    return g_xAppEmgHandle.xWorkCmd;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppEmg_Rms488usCalHandleTask(void)
{
	AppEmg_Rms488usCalcHandleCh1();
}
