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
#include "Mcal_Dma.h"
#include "std_sysm.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/


/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/





typedef void(*pADCCallBack)(void);

pADCCallBack Mcal_AdcCb = NULL;
/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

static uint8_t g_ucMcal1AdcChanBuffer[MCAL1_ADC_CH_MAX_NUM] = {ADC_CHANNEL_0,\
ADC_CHANNEL_7,ADC_CHANNEL_8,ADC_CHANNEL_6,ADC_CHANNEL_9, ADC_CHANNEL_1,ADC_CHANNEL_16,ADC_CHANNEL_17 \
};

static uint8_t g_ucMcal2AdcChanBuffer[MCAL2_ADC_CH_MAX_NUM] = {ADC_CHANNEL_0,\
ADC_CHANNEL_3,ADC_CHANNEL_7,ADC_CHANNEL_6,ADC_CHANNEL_1, ADC_CHANNEL_2,ADC_CHANNEL_9,ADC_CHANNEL_16,ADC_CHANNEL_17 \
};
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

static xMcal_AdcParaConfig_t g_xMcal1_AdcParaConfigTable[1] = 
{
	{
		.ulAdcPort = ADC0,
		.ulMode = ADC_MODE_FREE,
		.ulResoluTion = ADC_RESOLUTION_12B,
		.ulCalibraMode = ADC_SCAN_MODE | ADC_CONTINUOUS_MODE,
		.ulDataAlign = ADC_DATAALIGN_RIGHT,
		.ulChanLen  = MCAL1_ADC_CH_MAX_NUM,
		.ucpAdcChanConfig = g_ucMcal1AdcChanBuffer,
		
	},
	
};

static xMcal_AdcParaConfig_t g_xMcal2_AdcParaConfigTable[1] = 
{
	{
		.ulAdcPort = ADC0,
		.ulMode = ADC_MODE_FREE,
		.ulResoluTion = ADC_RESOLUTION_12B,
		.ulCalibraMode = ADC_SCAN_MODE | ADC_CONTINUOUS_MODE,
		.ulDataAlign = ADC_DATAALIGN_RIGHT,
		.ulChanLen  = MCAL2_ADC_CH_MAX_NUM,
		.ucpAdcChanConfig = g_ucMcal2AdcChanBuffer,
		
	},
	
};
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
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void Mcal_AdcParaConfig(xMcal_AdcParaConfig_t* pxConfig)
{
	/* configure the ADC sync mode */
    adc_mode_config(pxConfig->ulAdcPort);
	
	/* configure the ADC  resolution */
	adc_resolution_config(pxConfig->ulAdcPort,pxConfig->ulResoluTion);
	
	 /* ADC data alignment config */
    adc_data_alignment_config(pxConfig->ulAdcPort, pxConfig->ulDataAlign);
	
	 /* ADC scan mode function enable */
    adc_special_function_config(pxConfig->ulAdcPort, pxConfig->ulCalibraMode, ENABLE);
	
	 /* ADC channel length config */
    adc_channel_length_config(pxConfig->ulAdcPort, ADC_REGULAR_CHANNEL,pxConfig->ulChanLen);
	
	
	/* ADC regular channel config */
	for(int iterator = 0; iterator < pxConfig->ulChanLen ;iterator++){
		adc_regular_channel_config(pxConfig->ulAdcPort, iterator, pxConfig->ucpAdcChanConfig[iterator], ADC_SAMPLETIME_13POINT5);
	}
	
	/* ADC trigger config */
	adc_external_trigger_source_config(pxConfig->ulAdcPort, ADC_REGULAR_CHANNEL, ADC0_1_2_EXTTRIG_REGULAR_NONE );
	

	/* ADC external trigger enable */
    adc_external_trigger_config(pxConfig->ulAdcPort, ADC_REGULAR_CHANNEL, ENABLE);
	
	/* ADC temperature and Vrefint enable */
    adc_tempsensor_vrefint_enable();
	
	/* enable ADC interface */
    adc_enable(pxConfig->ulAdcPort);
//	SYSM_DelayUS(1000);
	 /* ADC calibration and reset calibration */
    adc_calibration_enable(pxConfig->ulAdcPort);
	
	 /* ADC DMA function enable */
    adc_dma_mode_enable(pxConfig->ulAdcPort);

	
	/* ADC software trigger enable */
	adc_software_trigger_enable( pxConfig->ulAdcPort, ADC_REGULAR_CHANNEL );
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void  Mcal1_AdcInit(void)
{
	for(int iterator = 0; iterator < 1 ;iterator++){
		
		Mcal_AdcParaConfig(&g_xMcal1_AdcParaConfigTable[iterator]);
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
void  Mcal2_AdcInit(void)
{
	for(int iterator = 0; iterator < 1 ;iterator++){
		
		Mcal_AdcParaConfig(&g_xMcal2_AdcParaConfigTable[iterator]);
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
uint16_t  Mcal1_GetAdcChValue(xMcal1_AdcPyhChannel_e indx)
{
	uint16_t retdata = 0;
	uint16_t* pbufffer = Mcal1_GetDmaAddr();
	retdata = pbufffer[indx];
	return retdata;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint16_t  Mcal2_GetAdcChValue(xMcal2_AdcPyhChannel_e indx)
{
	uint16_t retdata = 0;
	uint16_t* pbufffer = Mcal2_GetDmaAddr();
	retdata = pbufffer[indx];
	return retdata;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void  Mcal1_AdcDeInit(void)
{
	/*关闭肌电采集定时*/
	
	/*adc初始化失效*/
	xMcal_AdcParaConfig_t*pcg =  g_xMcal1_AdcParaConfigTable;
	adc_disable( pcg->ulAdcPort );
    adc_deinit( pcg->ulAdcPort  );
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/

void Mcal_AdcSetCallFun(void(*pADCCallBack)())
{
	Mcal_AdcCb = pADCCallBack;
}

