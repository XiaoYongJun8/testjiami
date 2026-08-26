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
#include "Mcal_Dac.h"
#include "LogUtil.h"



/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define MCAL_DAC_MAX 1
/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

static uint8_t g_ucMcu1DacOutChanBuffer[MCAL1_DAC0CH_MAX] = {DAC_OUT0,DAC_OUT1};
static uint8_t g_ucMcu2DacOutChanBuffer[MCAL2_DAC0CH_MAX] = {DAC_OUT0,DAC_OUT1};
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

static Mcal_DacConfig_t g_Mcal1_DacConfig_Table[MCAL_DAC_MAX] = 
{
	{
		.ulPort = DAC0,
		.ucDacOutNum = MCAL1_DAC0CH_MAX,
		.ucPDacOut = g_ucMcu1DacOutChanBuffer,
		.ulDataAlign = DAC_ALIGN_12B_R,
		.usDataValue = 0,
	},
		
};

static Mcal_DacConfig_t g_Mcal2_DacConfig_Table[MCAL_DAC_MAX] = 
{
	{
		.ulPort = DAC0,
		.ucDacOutNum = MCAL2_DAC0CH_MAX,
		.ucPDacOut = g_ucMcu2DacOutChanBuffer,
		.ulDataAlign = DAC_ALIGN_12B_R,
		.usDataValue = 0,
	},
		
};
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static void Mcal_DacConfig(Mcal_DacConfig_t* pconfig);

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
static void Mcal_DacConfig(Mcal_DacConfig_t* pconfig)
{
	 /* initialize DAC */
	dac_deinit( pconfig->ulPort );	
	
	for(int iterator = 0; iterator < pconfig->ucDacOutNum; iterator++){
		dac_trigger_disable( pconfig->ulPort, pconfig->ucPDacOut[iterator] );
	}
		
	dac_concurrent_disable( pconfig->ulPort );	
	
	for(int iterator = 0; iterator < pconfig->ucDacOutNum; iterator++){
		dac_output_buffer_enable( pconfig->ulPort, pconfig->ucPDacOut[iterator] );
		dac_enable( pconfig->ulPort, pconfig->ucPDacOut[iterator] );
		dac_data_set(pconfig->ulPort, pconfig->ucPDacOut[iterator],pconfig->ulDataAlign,pconfig->usDataValue);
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
void Mcal1_DacInit(void)
{
	for(int iterator = 0; iterator < MCAL_DAC_MAX; iterator++){
		Mcal_DacConfig(&g_Mcal1_DacConfig_Table[iterator]);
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
void Mcal2_DacInit(void)
{
	for(int iterator = 0; iterator < MCAL_DAC_MAX; iterator++){
		Mcal_DacConfig(&g_Mcal2_DacConfig_Table[iterator]);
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
void Mcal1_DacSetOutValue(Mcal1_DacCom_t daccom,Mcal1_DacUseFunc_t dacch,uint16_t data)
{
	Mcal_DacConfig_t* pconfig = &g_Mcal1_DacConfig_Table[daccom];
	dac_data_set(pconfig->ulPort, pconfig->ucPDacOut[dacch],pconfig->ulDataAlign,data);
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal2_DacSetOutValue(Mcal2_DacCom_t daccom,Mcal2_DacUseFunc_t dacch,uint16_t data)
{
	Mcal_DacConfig_t* pconfig = &g_Mcal2_DacConfig_Table[daccom];
	dac_data_set(pconfig->ulPort, pconfig->ucPDacOut[dacch],pconfig->ulDataAlign,data);
	
}

