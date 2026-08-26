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

#include "Mcal_Timer.h"
#include "LogUtil.h"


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
|    Static Local Functions Declaration
|******************************************************************************/
static void Mcal_HardTimerConfig(xMcal_HardTimerConfig_t* pxconfig);

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/
xMcal_HardTimerConfig_t xMcal_HardTimerTable[MCAL_HARDTIMER_MAX] = 
{
	/*96000000/(2+1)/(15624+1)=2048HZ*/
	{
		.ulPort  = TIMER5,
		.usPrescaler = 2,
		.ulPeriod = 15624,
		.pConfigPara = 
		{
			.prescaler = 0,
			.alignedmode = TIMER_COUNTER_EDGE,
			.counterdirection = TIMER_COUNTER_UP,
			.clockdivision = TIMER_CKDIV_DIV1,
			.period = 0,
			.repetitioncounter = 0,
		},
		.pCallBackFun = NULL,
		
	},
	
	/*96000000/((0+1)*(959+1)))=100KHZ*/
	{
		.ulPort  = TIMER2,
		.usPrescaler = 0,
		.ulPeriod = 959,
		.pConfigPara = 
		{
			.prescaler = 0,
			.alignedmode = TIMER_COUNTER_EDGE,
			.counterdirection = TIMER_COUNTER_UP,
			.clockdivision = TIMER_CKDIV_DIV1,
			.period = 0,
			.repetitioncounter = 0,
		},
		.pCallBackFun = NULL,
		
	},

};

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
static void Mcal_HardTimerConfig(xMcal_HardTimerConfig_t* pxconfig)
{
	timer_deinit( pxconfig->ulPort ); 	
	/* TIMER configuration */
	
	pxconfig->pConfigPara.prescaler = pxconfig->usPrescaler;
	pxconfig->pConfigPara.period = pxconfig->ulPeriod;
	
	timer_init(pxconfig->ulPort,&pxconfig->pConfigPara);
	
	/* TIMER enable timerintup */
    timer_interrupt_flag_clear( pxconfig->ulPort, TIMER_INT_FLAG_UP ); 			
    timer_interrupt_enable( pxconfig->ulPort, TIMER_INT_FLAG_UP );	
	
	
	timer_enable( pxconfig->ulPort ); 								
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal_HardTimerInit(void)
{
	for(int iterator = 0; iterator < MCAL_HARDTIMER_MAX; iterator++){
		Mcal_HardTimerConfig(&xMcal_HardTimerTable[iterator]);
	}
	
	
	Mcal_HardTimerStop(MCAL_HARDTIMER_STIM);
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal_HardTimerStop(xMcal_HardTimerNum_e timer)
{
	xMcal_HardTimerConfig_t* pxconfig = &xMcal_HardTimerTable[timer];
	timer_counter_value_config(pxconfig->ulPort,0);
	timer_disable(pxconfig->ulPort);

}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal_HardTimerStart(xMcal_HardTimerNum_e timer)
{
	xMcal_HardTimerConfig_t* pxconfig = &xMcal_HardTimerTable[timer];
	timer_counter_value_config(pxconfig->ulPort,0);
	timer_enable(pxconfig->ulPort);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal_HardTimerSetCallFun(xMcal_HardTimerNum_e time,void(*pcallfun)(void))
{
	xMcal_HardTimerConfig_t* pxconfig = &xMcal_HardTimerTable[time];
	pxconfig->pCallBackFun = pcallfun;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/

void TIMER5_IRQHandler()
{
	static uint16_t count = 0;
	xMcal_HardTimerConfig_t* pxconfig = &xMcal_HardTimerTable[MCAL_HARDTIMER_EMG];

	if( RESET != timer_interrupt_flag_get( TIMER5, TIMER_INT_FLAG_UP ) ) 		
    {
		//
        timer_interrupt_flag_clear( TIMER5, TIMER_INT_FLAG_UP ); 			
		if(pxconfig->pCallBackFun != NULL){
			
			pxconfig->pCallBackFun();

		} else {
			//log_info("pCallBackFun not set");
		}
			
			if(++count >= 2050){
				count = 0;
				//log_info("TIMER5_IRQHandler run");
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
void TIMER2_IRQHandler()
{
	static uint32_t count = 0;
	xMcal_HardTimerConfig_t* pxconfig = &xMcal_HardTimerTable[MCAL_HARDTIMER_STIM];
	if( SET == timer_interrupt_flag_get( TIMER2, TIMER_INT_FLAG_UP ) ) 		
    {
        timer_interrupt_flag_clear( TIMER2, TIMER_INT_FLAG_UP ); 			
		if(pxconfig->pCallBackFun != NULL){
			pxconfig->pCallBackFun();
		}
			
			if(++count >= 100000){
				count = 0;
				//log_info("TIMER2_IRQHandler run");
			}
    }
		
}
void Mcal_testStim(void)
{
	static uint32_t count = 0;
	if(++count >= 100000){
		count = 0;
		log_info("Mcal_testStim run");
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
void Mcal_TimerDemo10Mainfunction(void)
{
	
	static uint32_t count = 0;
	static uint8_t  mode = 0;
	
	if(mode == 1){
		if(count++>=(5000/10)){
			mode = 0;
			count = 0;
			Mcal_HardTimerStop(MCAL_HARDTIMER_STIM);
			
		}
	} else {
		if(count++>=(5000/10)){
			Mcal_HardTimerSetCallFun(MCAL_HARDTIMER_STIM,Mcal_testStim);
			Mcal_HardTimerStart(MCAL_HARDTIMER_STIM);
			mode = 1;
			count = 0;
		}
	}
	
}
