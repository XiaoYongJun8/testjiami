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
#include "string.h"
#include "Mcal_pwm.h"
#include "Mcal_Gpio.h"



/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/*申请PWM句柄*/
#define MCAL_PWM2_TOP_VALUE    625
#define MCAL_PWM1_TOP_VALUE    400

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
static xMcal_Pwm_t Mcal_PwmConfigTable[MCAL_PWM_CH_MAX] = 
{
	{
		.ultimerport = TIMER3,
		.uschannel = TIMER_CH_3,
		.usprescaler = 0,
		.usperiod = 4799, /*20K*/
		.xtimerpara = 
			{
				.prescaler= 0,										
				.alignedmode       = TIMER_COUNTER_EDGE,											
				.counterdirection  = TIMER_COUNTER_UP,										
				.period            = 0,										
				.clockdivision     = TIMER_CKDIV_DIV1,											
				.repetitioncounter = 0,	
			},
		.xtimerocintpara = 
			{
				.outputstate  = TIMER_CCX_ENABLE,												
				.outputnstate = TIMER_CCXN_DISABLE,											
				.ocpolarity   = TIMER_OC_POLARITY_HIGH,											
				.ocnpolarity  = TIMER_OCN_POLARITY_HIGH,										
				.ocidlestate  = TIMER_OC_IDLE_STATE_LOW,										
				.ocnidlestate = TIMER_OCN_IDLE_STATE_LOW,	
			}
		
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
static void Mcal_PwmConfig(xMcal_Pwm_t* pconfig)
{
	
	pconfig->xtimerpara.prescaler = pconfig->usprescaler;
	pconfig->xtimerpara.period = pconfig->usperiod;
	
	timer_deinit(pconfig->ultimerport);
	
	timer_init(pconfig->ultimerport,&pconfig->xtimerpara);
	
	timer_channel_output_config( pconfig->ultimerport, pconfig->uschannel, &pconfig->xtimerocintpara );				/*配置初始化通道*/

	timer_channel_output_pulse_value_config( pconfig->ultimerport, pconfig->uschannel, 0 );					/*配置PWM比较值，默认为0*/
	timer_channel_output_mode_config( pconfig->ultimerport, pconfig->uschannel, TIMER_OC_MODE_PWM0 );			/*配置输出模式为PWM0*/
	timer_channel_output_shadow_config( pconfig->ultimerport, pconfig->uschannel, TIMER_OC_SHADOW_DISABLE );	/*不使能影子寄存器*/

	timer_auto_reload_shadow_disable( pconfig->ultimerport );													/*不使能影子寄存器*/
	timer_enable( pconfig->ultimerport );
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal_PwmInit(void)
{
	for(int iterator = 0; iterator < MCAL_PWM_CH_MAX;iterator++){
		Mcal_PwmConfig(&Mcal_PwmConfigTable[iterator]);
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
void Mcal_PwmCtrlRun(Mcal_PwmIndx_e pwmch,uint8_t stoporstart)
{
	xMcal_Pwm_t* pconfig = &Mcal_PwmConfigTable[pwmch];
	if(stoporstart == 1){
		timer_enable( pconfig->ultimerport );
	} else if(stoporstart == 0) {
		timer_disable( pconfig->ultimerport );
	} else {
		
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
void Mcal_PwmSetDuty(Mcal_PwmIndx_e pwmch,uint32_t duty)
{
	xMcal_Pwm_t* pconfig = &Mcal_PwmConfigTable[pwmch];
	timer_channel_output_pulse_value_config(pconfig->ultimerport,pconfig->uschannel,duty);
}