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

#if!defined (__APPEMG_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define __APPEMG_H_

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
#define APPEMG_CHNUM			        2
#define APPEMG_RELAY_TIME		        0
#define APPEMG_CHANNEL1				0		// 通道1
#define APPEMG_CHANNEL2				1		// 通道2
#define APPEMG_CHANNEL1_1			2		// 通道1
#define APPEMG_CHANNEL2_2			3		// 通道2
				 
#define APPEMG_SAMPLE_FREQ	                2048								 

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum
{
    APPEMG_EMG_CMD_INIT=0,					// 肌电采集指令初始化
    APPEMG_EMG_CMD_START,					// 肌电采集开始
    APPEMG_EMG_CMD_STOP					    // 肌电采集停止
} AppEmg_WorkCmd_e;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct
{
	AppEmg_WorkCmd_e xWorkCmd;
	volatile uint8_t  ucReportFlag;
	volatile uint8_t  ucCalMutexFlag;
    volatile uint8_t  ucSampleFlag;			// 采集标志位
    volatile uint8_t  ucConvertFinish;		// 采集完成
	volatile uint8_t  ucConvertFinishch2;   // 采集完成
    volatile uint8_t  ucRMSCalcFinish;		// 肌电采集计算完成
    volatile uint8_t  ucRMSFreqFlag;		// 肌电采集计算完成
    volatile uint8_t  ucRMSFreqFlag2;		// 肌电采集计算完成
    volatile uint8_t  ucElecCnt;				// 采集16次计数器
    volatile uint8_t  ucHFCnt;
	volatile uint8_t  ucHFCntch2;
    volatile uint8_t  ucUartTxRMS[16];		// 肌电采集数值
    volatile uint8_t  ucUartTxRMSBuf[16];	// 肌电采集数值缓存
    volatile uint32_t ulTimeStamp;	        // 肌电采集数值时间戳
    volatile float   dSampleBuf[2];		    // 采样缓存值
//	__IO double   SampleBuf;		    // 采样缓存值
    volatile float   dampleBuf2;		    // 采样缓存值
//	__IO double   LPF_SampleBuf;		// LPF采样缓存值
    volatile float   dLPFSampleBuf[2];		// LPF两通道的采样缓存值
    volatile float   dLPFSampleBuf2;		// LPF采样缓存值 通道2
//	__IO uint16_t SampleCnt;			// 采样计数值
    volatile uint16_t usSampleCnt2;			// 采样计数值
    volatile uint16_t usSampleCnt[2];			// 两通道的采样计数值
    volatile uint16_t usLPFSampleCnt[2];		// LPF两通道的采样计数值
//	__IO uint16_t LPF_SampleCnt;		// LPF采样计数值
    volatile uint16_t usLPFSampleCnt2;		// LPF采样计数值  通道2
    volatile uint16_t usFreqRMS[2];
//	__IO uint16_t Freq_RMS;
    volatile uint16_t usFreqRMS2;
    volatile uint16_t usLPFFreqRMS[2];
//	__IO uint16_t LPF_Freq_RMS;
    volatile uint16_t usLPFFreqRMS2;

//	__IO uint16_t RealyCnt;	            // 100ms定时器缓存
    volatile uint16_t usRealyCnt2;            // 100ms定时器缓存 通道2
    volatile uint16_t usRealyCnt[APPEMG_CHNUM];	// 100ms定时器缓存
    volatile uint16_t usRMSuv[2];	        // 100ms定时器缓存
//	__IO uint16_t RMS_uv;		        // 100ms定时器缓存
    volatile uint16_t usRMS_uv2;		        // 100ms定时器缓存 通道2
    volatile float 	  fHFValue;	            // 高通滤波器后的值

    volatile float   dPelvic[APPEMG_CHNUM][16];	           // 盆底肌ADC采样值
    volatile float   dPelvicBuf[APPEMG_CHNUM][16];           // 盆底肌ADC采样值缓存

} AppEmg_Handle_t;
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern void AppEmg_Init(void);
extern void AppEmg_1MsMainFunction(void);
extern void AppEmg_5MsReportMcu1RmsValue(void);
extern void AppEmg_5MsReportMcu2RmsValue(void);

extern AppEmg_WorkCmd_e AppEmg_GetWorkCmd(void);
extern uint8_t AppEmg_SetWorkCmd(AppEmg_WorkCmd_e Cmd);

extern void AppEmg_1000MsReportEmgValue(void);

extern  void AppEmg_GetAdcValue(void);
extern  void AppEmg_100MsGetAdcValue(void);

extern uint16_t AppEmg_GetRmsFreqValue(uint8_t chan);
extern void AppEmg_Rms488usCalHandleTask(void);
#endif
/*EOF*/
