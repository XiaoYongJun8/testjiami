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
#include "Mcal_Dma.h"
#include "LogUtil.h"
#include "Mcal_adc.h"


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

static uint16_t g_usMcu1DmaAdcBuffer[MCAL1_ADC_CH_MAX_NUM] = {0};
static uint16_t g_usMcu2DmaAdcBuffer[MCAL2_ADC_CH_MAX_NUM] = {0};

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/
static Mcal_DmaConfig_t g_xMcal1_DmaConfig_Table[MCAL_DMA_MAX] = 
{
	{
	 .ulDmaPort = DMA0,
	 .xChan = DMA_CH0,
	 .xDmaConfigPara = 
	 {
		//.periph_addr = (uint32_t)(&ADC_RDATA(ADC0)),
		.periph_width = DMA_PERIPHERAL_WIDTH_16BIT,
		//.memory_addr = (uint32_t)g_usDmaAdcBuffer,
		.memory_width = DMA_MEMORY_WIDTH_16BIT,
		.number = MCAL1_ADC_CH_MAX_NUM,
		.priority = DMA_PRIORITY_HIGH,
		.periph_inc = DMA_PERIPH_INCREASE_DISABLE,
		.memory_inc = DMA_MEMORY_INCREASE_ENABLE,
		.direction = DMA_PERIPHERAL_TO_MEMORY,	
	  },
	},
		
};

static Mcal_DmaConfig_t g_xMcal2_DmaConfig_Table[MCAL_DMA_MAX] = 
{
	{
	 .ulDmaPort = DMA0,
	 .xChan = DMA_CH0,
	 .xDmaConfigPara = 
	 {
		//.periph_addr = (uint32_t)(&ADC_RDATA(ADC0)),
		.periph_width = DMA_PERIPHERAL_WIDTH_16BIT,
		//.memory_addr = (uint32_t)g_usDmaAdcBuffer,
		.memory_width = DMA_MEMORY_WIDTH_16BIT,
		.number = MCAL2_ADC_CH_MAX_NUM,
		.priority = DMA_PRIORITY_HIGH,
		.periph_inc = DMA_PERIPH_INCREASE_DISABLE,
		.memory_inc = DMA_MEMORY_INCREASE_ENABLE,
		.direction = DMA_PERIPHERAL_TO_MEMORY,	
	  },
	},
		
};
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static void Mcal_DmaConfig(Mcal_DmaConfig_t* pconfig);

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
static void Mcal_DmaConfig(Mcal_DmaConfig_t* pconfig)
{
	dma_deinit(pconfig->ulDmaPort,pconfig->xChan);
	
	dma_init(pconfig->ulDmaPort,pconfig->xChan,&pconfig->xDmaConfigPara);
	
	dma_circulation_enable(pconfig->ulDmaPort,pconfig->xChan);
	
	dma_channel_enable(pconfig->ulDmaPort,pconfig->xChan);
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal1_DmaInit(void)
{
	for(int iterator = 0; iterator < MCAL_DMA_MAX; iterator++){
		if(iterator == 0){
			g_xMcal1_DmaConfig_Table[iterator].xDmaConfigPara.memory_addr = (uint32_t)g_usMcu1DmaAdcBuffer;
			g_xMcal1_DmaConfig_Table[iterator].xDmaConfigPara.periph_addr = (uint32_t)0x4001244C;
		}
		Mcal_DmaConfig(&g_xMcal1_DmaConfig_Table[iterator]);	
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
void Mcal2_DmaInit(void)
{
	for(int iterator = 0; iterator < MCAL_DMA_MAX; iterator++){
		if(iterator == 0){
			g_xMcal2_DmaConfig_Table[iterator].xDmaConfigPara.memory_addr = (uint32_t)g_usMcu2DmaAdcBuffer;
			g_xMcal2_DmaConfig_Table[iterator].xDmaConfigPara.periph_addr = (uint32_t)0x4001244C;
		}
		Mcal_DmaConfig(&g_xMcal2_DmaConfig_Table[iterator]);	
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
uint16_t* Mcal2_GetDmaAddr(void)
{
	return g_usMcu2DmaAdcBuffer;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint16_t* Mcal1_GetDmaAddr(void)
{
	return g_usMcu1DmaAdcBuffer;
}


