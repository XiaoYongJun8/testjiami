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
#include "std_sysm.h"
#include "UartComProtocol.h"

#include "Mcal_Pwm.h"
#include "Mcal_Gpio.h"
#include "Mcal_adc.h"

#include "AppPump.h"
#include "AppUartCom.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define  APPPUMP_VALVE_CLOSE()    Mcal1_ResetGpioPin(MCAL1_GPIO_EXHAUST_VALUE_EN_OP) //关闭气阀
#define  APPPUMP_VALVE_OPEN()     Mcal1_SetGpioPin(MCAL1_GPIO_EXHAUST_VALUE_EN_OP)   //打开气阀


#define APPPUMP_POWER_OFF()   Mcal1_ResetGpioPin(MCAL1_GPIO_VSENSOR_EN_OP)
#define APPPUMP_POWER_ON()    Mcal1_SetGpioPin(MCAL1_GPIO_VSENSOR_EN_OP)


#define APPPUMP_BRUSHLESS     1  //1:表示无刷泵，0：表示有刷泵

#define APPPUMP_KEEP_PRESSVAL_OFFSET    2

#define APPPUMP_MAINFUNCTION_RUNTIME     10 


/*******************************************************************************
|    Enum Definition
|******************************************************************************/
#define  APPPUMP_PRESS_GATHER_TIMER   7
#define	 APPPUMP_PRESSURE_COMPENSATION_VALUE	0	/*传感器测得的气压值与仪器之间的补偿值*/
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
static xAppPumpHandle_t  g_xAppPumpHanle = {0};
/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/


static float AppPump_CalculatePress( void );
static uint16_t AppPump_CalculateSpeedPulse(void);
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
void AppPump_Init(void)
{
	memset(&g_xAppPumpHanle,0,sizeof(g_xAppPumpHanle));
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 通过50命令设置充气速度
Call By         : 
|******************************************************************************/
int AppPump_SetBounSpeed(uint8_t speed)
{
	g_xAppPumpHanle.xPumpConfigPara.ucBounSpeed = speed;

	return 1;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 通过51命令设置压力模式、目标压力值、充气时间
Call By         : 
|******************************************************************************/
int AppPump_SetRunPara(uint8_t mode,uint16_t pressval,uint16_t bountime)
{
	g_xAppPumpHanle.xPumpConfigPara.ucPressMode = mode;
	g_xAppPumpHanle.xPumpConfigPara.usTargetPressmmhg = pressval;
	g_xAppPumpHanle.xPumpConfigPara.usBounTime = bountime;
	return 1;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 通过52命令设置充气或者放气
Call By         : 
|******************************************************************************/
int AppPump_SetCtrlCmd(uint8_t mode)
{
	g_xAppPumpHanle.xPumpConfigPara.ucPressAdjustMode = mode;
	
	APPPUMP_POWER_ON();
	
	return 1;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 通过53命令设置压力采集与否
Call By         : 
|******************************************************************************/
int AppPump_SetPressGatherCmd(uint8_t gather)
{
	g_xAppPumpHanle.xPumpConfigPara.ucPressGather = gather;
	
	return 1;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 计算压力值
Call By         : 
|******************************************************************************/
   float pressvol = 0.0f;
static float AppPump_CalculatePress( void )
{
    float pressmmhg = 0.0f;
 

    pressvol = Mcal1_GetAdcChValue(MCAL1_PRESS_VOL) / 4095.0f * 3.0f;
	
		static uint16_t timecnt = 0;
	
	if(timecnt++>=(1000)/APPPUMP_MAINFUNCTION_RUNTIME){
		timecnt = 0;
		//log_info("air pressvol[%.2f]",pressvol);
	}

    pressmmhg =  ( pressvol - 0.2f ) / 0.0625f * 7.50061682704f  + APPPUMP_PRESSURE_COMPENSATION_VALUE;

    if( pressmmhg < 0.0f )
    {
        pressmmhg = 0.0f;
    }
    return pressmmhg;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 通过充气速度得到PWM占空比
Call By         : 
|******************************************************************************/
static uint16_t AppPump_CalculateSpeedPulse(void)
{
	uint16_t duty = 0;
	#if APPPUMP_BRUSHLESS == 1
		duty = (uint16_t)(((4799- 960)/99.f*g_xAppPumpHanle.xPumpConfigPara.ucBounSpeed)+((100*960-4799)/99.f));
	#else 
	    duty = (uint16_t)((4799)-(g_xAppPumpHanle.xPumpConfigPara.ucBounSpeed-1)*(4799-960)/99.f);
	#endif
	
	return duty;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 通过54 命令上报采集到的压力值
Call By         : 
|******************************************************************************/
void AppPump_10MsReportMcu1PressValue(void)
{
	uint16_t  pressmmhg = 0;
	static uint16_t timecnt = 0;
	
	/*获取气压值*/
	g_xAppPumpHanle.fGatherPress = AppPump_CalculatePress();
	//g_xAppPumpHanle.fGatherPress = 100;
	if(timecnt++>=(1000)/APPPUMP_MAINFUNCTION_RUNTIME){
		timecnt = 0;
		//log_info("air press[%.2f]",g_xAppPumpHanle.fGatherPress);
	}
	
	/*压力采集上报开始*/
	if(g_xAppPumpHanle.xPumpConfigPara.ucPressGather == 1){
		
		//pressmmhg = g_xAppPumpHanle.fGatherPress*10;
		pressmmhg = pressvol*10;
		/*气压值打包*/
		g_xAppPumpHanle.ucReportPressBuff[g_xAppPumpHanle.ucGatherPressCount++] = (pressmmhg>>8)&0xff;
		g_xAppPumpHanle.ucReportPressBuff[g_xAppPumpHanle.ucGatherPressCount++] = (pressmmhg)&0xff;
		/*超过目标上报次数*/
		if(g_xAppPumpHanle.ucGatherPressCount >= APPPUMP_PRESS_GATHER_TIMER){
			UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,\
	        APP_UART_SET_AIRPRESS_RESPONSE_CMD,g_xAppPumpHanle.ucReportPressBuff,8);
			g_xAppPumpHanle.ucGatherPressCount = 0;
		}
		
	}else {
		g_xAppPumpHanle.ucGatherPressCount = 0;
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
void AppPump_Mcu110MsMainFunction(void)
{
	
	switch(g_xAppPumpHanle.xPumpConfigPara.ucPressAdjustMode){
		
		case APPPUMP_INIT:memset(&g_xAppPumpHanle.xFilter,0,sizeof(g_xAppPumpHanle.xFilter));
							APPPUMP_VALVE_CLOSE();break;
							
			
		case APPPUMP_OPEN_TO_TARGET_VAL:
			 /*没有到达目标值*/
			APPPUMP_POWER_ON();
		     if(g_xAppPumpHanle.xFilter.ucValidStatus == 0){
					 APPPUMP_VALVE_CLOSE();
					 uint16_t duty = AppPump_CalculateSpeedPulse();
					 Mcal_PwmSetDuty(MCAL_PWM_PUMP,duty);	
					if(g_xAppPumpHanle.fGatherPress < g_xAppPumpHanle.xPumpConfigPara.usTargetPressmmhg){
					 /*打开气泵*/
					 g_xAppPumpHanle.xFilter.ucStatus = 0;
					 } else {
						 /*充气高于目标值*/
						g_xAppPumpHanle.xFilter.ucStatus = 1;
					 }
				     /*气压维持5S*/
					 if(LIB_StatusFilter(&g_xAppPumpHanle.xFilter,100/10)==1){
						 
					 } else {
	 
					 } 
				 } else{
					 /*达到目标值关闭PWM*/
					log_info("arrive target press[%d]",g_xAppPumpHanle.xPumpConfigPara.usTargetPressmmhg);
					Mcal_PwmSetDuty(MCAL_PWM_PUMP,0);
					if(g_xAppPumpHanle.xPumpConfigPara.ucPressMode == APPPUMP_HOLDPRESS){
						/*保压模式*/
						g_xAppPumpHanle.xPumpConfigPara.ucPressAdjustMode = APPPUMP_KEEP_TARGET_VAL;
						memset(&g_xAppPumpHanle.xFilter,0,sizeof(g_xAppPumpHanle.xFilter));
					} else if(g_xAppPumpHanle.xPumpConfigPara.ucPressMode == APPPUMP_HOLDPRESS){
						/*非保压模式*/
						g_xAppPumpHanle.xPumpConfigPara.ucPressAdjustMode = APPPUMP_INIT;
						memset(&g_xAppPumpHanle.xFilter,0,sizeof(g_xAppPumpHanle.xFilter));
					} else {
						
					}
					 	
				 } break;
			
		
		case APPPUMP_KEEP_TARGET_VAL:
			   
			  if(g_xAppPumpHanle.fGatherPress < g_xAppPumpHanle.xPumpConfigPara.usTargetPressmmhg-APPPUMP_KEEP_PRESSVAL_OFFSET){
				  g_xAppPumpHanle.xFilter.ucStatus = 1;
			  } else {
				  g_xAppPumpHanle.xFilter.ucStatus = 0;
			  }
			  
			   /*低于目标气压维持2S*/
			 if(LIB_StatusFilter(&g_xAppPumpHanle.xFilter,1000/10)==1){
				 /*跳转到充气阶段*/
				 g_xAppPumpHanle.xPumpConfigPara.ucPressAdjustMode = APPPUMP_OPEN_TO_TARGET_VAL;
				 memset(&g_xAppPumpHanle.xFilter,0,sizeof(g_xAppPumpHanle.xFilter));
			 } else {

			 }
			 break; 
			       
		case APPPUMP_STOP_NO_DEFLATE:Mcal_PwmSetDuty(MCAL_PWM_PUMP,0);g_xAppPumpHanle.xPumpConfigPara.ucPressAdjustMode = APPPUMP_INIT;break;
			
			
		case APPPUMP_STOP_AND_DEFLATE:Mcal_PwmSetDuty(MCAL_PWM_PUMP,0);APPPUMP_VALVE_OPEN();
			 
			 if(g_xAppPumpHanle.fGatherPress < 0.01f){
				 g_xAppPumpHanle.xFilter.ucStatus = 1;
			 } else {
				 g_xAppPumpHanle.xFilter.ucStatus = 0;
			 }
			 /*低于放气的气压维持5S表示放气完成*/
			 if(LIB_StatusFilter(&g_xAppPumpHanle.xFilter,5000/10)==1){
				 //关闭放气
				 APPPUMP_VALVE_CLOSE();
				 g_xAppPumpHanle.xPumpConfigPara.ucPressAdjustMode = APPPUMP_INIT;
			 } else {
				 
			 }
			 
			 break;
			
			
		default:APPPUMP_VALVE_CLOSE();Mcal_PwmSetDuty(MCAL_PWM_PUMP,0);break;
			
		
		
		
	}
	
	
}
