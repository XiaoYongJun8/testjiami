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

#include "mytask.h"
#include "LogUtil.h"
#include "std_sysm.h"


#include "gd32f30x.h"
#include "FreeRTOS.h"
#include "task.h"

#include "Mcal_Gpio.h"
#include "Mcal_adc.h"

#include "Appemg.h"
#include "AppStim.h"
#include "AppUartCom.h"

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
#if APPUSE_OS == 0

static void Task_1ms(void);
static void Task_5ms(void);
static void Task_10ms(void);
static void Task_50ms(void);
static void Task_100ms(void);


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
static uint8_t g_uc1MsFlag = 0;
static uint8_t g_uc5MsFlag = 0;
static uint8_t g_uc10MsFlag = 0;
static uint8_t g_uc50MsFlag = 0;
static uint8_t g_uc100MsFlag = 0;

static uint8_t g_us5MsCount = 0;
static uint8_t g_us10MsCount = 0;
static uint8_t g_us50MsCount = 0;
static uint8_t g_us100MsCount = 0;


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
static void Task_1ms(void)
{
	g_uc1MsFlag = 1;
	
	if(++g_us5MsCount >= 5){
		g_us5MsCount = 0;
		g_uc5MsFlag = 1;
		
	}
	
	if(++g_us10MsCount >= 10){
		g_us10MsCount = 0;
		g_uc10MsFlag = 1;
		
	}
	
	if(++g_us50MsCount >= 50){
		g_us50MsCount = 0;
		g_uc50MsFlag = 1;
		
	}
	
	if(++g_us100MsCount >= 100){
		g_us100MsCount = 0;
		g_uc100MsFlag = 1;
		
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
static void Task_5ms(void)
{
	if(++g_us5MsCount >= 5){
		g_us5MsCount = 0;
		g_uc5MsFlag = 1;
		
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

static void Task_10ms(void)
{
	if(++g_us10MsCount >= 10){
		g_us10MsCount = 0;
		g_uc10MsFlag = 1;
		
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
static void Task_50ms(void)
{
	if(++g_us50MsCount >= 50){
		g_us50MsCount = 0;
		g_uc50MsFlag = 1;
		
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
static void Task_100ms(void)
{
	if(++g_us100MsCount >= 100){
		g_us100MsCount = 0;
		g_uc100MsFlag = 1;
		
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

void SysTick_Handler(void)
{
	Task_1ms();
//	Task_5ms();
//	Task_10ms();
//	Task_50ms();
//	Task_100ms();
}
#else 
void SysTick_Handler( void )
{
#if (INCLUDE_xTaskGetSchedulerState == 1 )
    if ( xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED )
    {
#endif
        xPortSysTickHandler();
#if (INCLUDE_xTaskGetSchedulerState == 1 )
    }
#endif

}
#endif
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Task_IdleHandler(void)
{

		
}


