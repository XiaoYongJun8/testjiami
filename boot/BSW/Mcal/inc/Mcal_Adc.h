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

#if!defined (MCAL_ADC_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define MCAL_ADC_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "stdint.h"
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
typedef enum xMcal_AdcChannel{
	
	MCAL_ADC_CH_0 = 0,
	MCAL_ADC_CH_1 = 1,
	MCAL_ADC_CH_2 = 2,
	MCAL_ADC_CH_3 = 3,
	MCAL_ADC_CH_4 = 4,
	MCAL_ADC_CH_5 = 5,
	MCAL_ADC_CH_6 = 6,
	MCAL_ADC_CH_MAX
}xMcal_AdcChannel_e;

typedef enum xMcal_AdcPyhChannel{
	
	MCAL_ADC_VDD = 0,
	MCAL_ADC_DEV_VERSION,
	MCAL_ADC_EMG_CH_7PIN,
	MCAL_ADC_EMG_CH_4PIN,
	MCAL_ADC_BATTERY,
	MCAL_ADC_NTC,
	MCAL_ADC_EC,

}xMcal_AdcPyhChannel_e;

typedef enum {
	MCAL1_STIM_CURRENT = 0,	
	MCAL1_STIM_VOL,
	MCAL1_STIM_BOOST_VOL,
	MCAL1_EMG_VOL,
	MCAL1_PRESS_VOL,
	MCAL1_EC_VOL,
	MCAL1_MCU_TEMP_VOL,
	MCAL1_MCU_INTERNAL_VOL,	
	MCAL1_ADC_CH_MAX_NUM,
}xMcal1_AdcPyhChannel_e;

typedef enum {
	MCAL2_STIM_CURRENT = 0,	
	MCAL2_STIM_BOOST_VOL,	
	MCAL2_STIM_VOL,
	MCAL2_EMG_VOL,
	MCAL2_MCU1_MOSTEMP_VOL,
	MCAL2_MCU2_MOSTEMP_VOL,
	MCAL2_BOARD_VOL,
	MCAL2_MCU_TEMP_VOL,
	MCAL2_MCU_INTERNAL_VOL,	
	MCAL2_ADC_CH_MAX_NUM,	
}xMcal2_AdcPyhChannel_e;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/



typedef struct xMcal_AdcParaConfig{
	uint32_t ulAdcPort;
	uint32_t ulMode;
	uint32_t ulResoluTion;
	uint32_t ulCalibraMode;
	uint32_t ulDataAlign;
	uint32_t ulChanLen;
	uint8_t* ucpAdcChanConfig;
	
}xMcal_AdcParaConfig_t;
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern void  Mcal1_AdcInit(void);
extern void  Mcal2_AdcInit(void);


extern void  Mcal1_AdcDeInit(void);

extern uint16_t  Mcal1_GetAdcChValue(xMcal1_AdcPyhChannel_e indx);
extern uint16_t  Mcal2_GetAdcChValue(xMcal2_AdcPyhChannel_e indx);

extern void Mcal_AdcSetCallFun(void(*pADCCallBack)());


#endif
/*EOF*/
