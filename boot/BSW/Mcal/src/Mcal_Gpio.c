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
#include "Mcal_Gpio.h"
#include "logutil.h"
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
|    Static local variables Declaration
|******************************************************************************/
static Mcal_GpioPinConfig_t  g_xMcal1_GpioConfigTable[MCAL1_GPIO_MAX_NUM] = 
{
	/*端口、引脚、模式、速度、默认输出电平、是否复用*/
	{GPIOC,GPIO_PIN_14,GPIO_MODE_OUT_PP,GPIO_OSPEED_50MHZ,1,0},/*电刺激的时候黄灯亮*/
	{GPIOB,GPIO_PIN_6,GPIO_MODE_AF_PP,GPIO_OSPEED_50MHZ,1,GPIO_USART0_REMAP}, /*串口0-TX引脚和蓝牙通信*/
	{GPIOB,GPIO_PIN_7,GPIO_MODE_IN_FLOATING,GPIO_OSPEED_50MHZ,1,0}, 	/*串口0-RX引脚和蓝牙通信*/
	{GPIOB,GPIO_PIN_10,GPIO_MODE_AF_PP,GPIO_OSPEED_50MHZ,1,0},          /*串口2-TX引脚和MCU2通信*/
	{GPIOB,GPIO_PIN_11,GPIO_MODE_IN_FLOATING,GPIO_OSPEED_50MHZ,1,0}, 	/*串口2-RX引脚和MCU2通信*/
};


static Mcal_GpioPinConfig_t  g_xMcal2_GpioConfigTable[MCAL2_GPIO_MAX_NUM] = 
{
	/*端口、引脚、模式、速度、默认输出电平、是否复用*/

	{GPIOB,GPIO_PIN_6,GPIO_MODE_AF_PP,GPIO_OSPEED_50MHZ,1,GPIO_USART0_REMAP}, /*串口0-TX引脚和MCU1的串口2通信*/
	{GPIOB,GPIO_PIN_7,GPIO_MODE_IN_FLOATING,GPIO_OSPEED_50MHZ,1,0}, 	/*串口0-RX引脚和mcu1的串口2通信*/
	
};


static Mcal_GpioExtiPinConfig_t g_xMcal1_InputEveGpioConfigTable[MCAL1_GPIO_EXTI_MAX_NUM] = 
{
	{GPIO_PORT_SOURCE_GPIOA,GPIO_PIN_SOURCE_3,EXTI_3,EXTI_INTERRUPT,EXTI_TRIG_RISING,NULL},/*PA3*/
	
};

static Mcal_GpioExtiPinConfig_t g_xMcal2_InputEveGpioConfigTable[MCAL2_GPIO_EXTI_MAX_NUM] = 
{
	{GPIO_PORT_SOURCE_GPIOA,GPIO_PIN_SOURCE_12,EXTI_12,EXTI_INTERRUPT,EXTI_TRIG_RISING,NULL},/*PA3*/
	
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
Description     : 配置gpio
Call By         : 
|******************************************************************************/
void Mcal_GpioConfigPin(Mcal_GpioPinConfig_t* pconfig)
{
	
	/*复用为其他功能*/
	if(pconfig->ulRemap != 0){
		gpio_pin_remap_config( pconfig->ulRemap, ENABLE ); 
	 }
	/*初始化GPIO*/		
	gpio_init(pconfig->ulPort,pconfig->ucMode,pconfig->ucSpeed,pconfig->ulPin);
	
	 /*设置输出默认电平*/
	if((pconfig->ucMode == GPIO_MODE_OUT_PP) || (pconfig->ucMode == GPIO_MODE_OUT_OD)){
		if(pconfig->defaultele == 1){
			gpio_bit_set(pconfig->ulPort,pconfig->ulPin);
		} else {
			gpio_bit_reset(pconfig->ulPort,pconfig->ulPin);
		}
	}
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 配置外部中断
Call By         : 
|******************************************************************************/
void Mcal_GpioConfigExtiPin(Mcal_GpioExtiPinConfig_t* pconfig)
{
	gpio_exti_source_select(pconfig->ucPort,pconfig->ucPin);
	exti_init(pconfig->xLinex,pconfig->xMode,pconfig->xTrigType);
	exti_interrupt_flag_clear(pconfig->xLinex);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal1_GpioInit(void)
{
	for(int iterator = 0; iterator <  MCAL1_GPIO_MAX_NUM; iterator++){
		Mcal_GpioConfigPin(&g_xMcal1_GpioConfigTable[iterator]);
	}
	
//	for(int iterator = 0; iterator <  MCAL1_GPIO_EXTI_MAX_NUM; iterator++){
//		Mcal_GpioConfigExtiPin(&g_xMcal1_InputEveGpioConfigTable[iterator]);
//	}
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal2_GpioInit(void)
{
	for(int iterator = 0; iterator <  MCAL2_GPIO_MAX_NUM; iterator++){
		Mcal_GpioConfigPin(&g_xMcal2_GpioConfigTable[iterator]);
	}
	
//	for(int iterator = 0; iterator <  MCAL2_GPIO_EXTI_MAX_NUM; iterator++){
//		Mcal_GpioConfigExtiPin(&g_xMcal2_InputEveGpioConfigTable[iterator]);
//	}
	
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal1_SetGpioPin(McalMcu1_GpioPinEnum_t indx)
{
	Mcal_GpioPinConfig_t* pconfig = &g_xMcal1_GpioConfigTable[indx];
	gpio_bit_set(pconfig->ulPort,pconfig->ulPin);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal1_ResetGpioPin(McalMcu1_GpioPinEnum_t indx)
{
	Mcal_GpioPinConfig_t* pconfig = &g_xMcal1_GpioConfigTable[indx];
	gpio_bit_reset(pconfig->ulPort,pconfig->ulPin);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t  Mcal1_GetGpioPinStatus(McalMcu1_GpioPinEnum_t indx)
{
	Mcal_GpioPinConfig_t* pconfig = &g_xMcal1_GpioConfigTable[indx];
	return gpio_input_bit_get(pconfig->ulPort,pconfig->ulPin);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal1_SetGpioExtiPinCallFun(McalMcu1_GpioPinEnum_t indx,void(*pfun)())
{
	Mcal_GpioExtiPinConfig_t* pconfig = &g_xMcal1_InputEveGpioConfigTable[indx];
	pconfig->pCallFun =   pfun;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal2_SetGpioPin(McalMcu2_GpioPinEnum_t indx)
{
	Mcal_GpioPinConfig_t* pconfig = &g_xMcal2_GpioConfigTable[indx];
	gpio_bit_set(pconfig->ulPort,pconfig->ulPin);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal2_ResetGpioPin(McalMcu2_GpioPinEnum_t indx)
{
	Mcal_GpioPinConfig_t* pconfig = &g_xMcal2_GpioConfigTable[indx];
	gpio_bit_reset(pconfig->ulPort,pconfig->ulPin);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t  Mcal2_GetGpioPinStatus(McalMcu2_GpioPinEnum_t indx)
{
	Mcal_GpioPinConfig_t* pconfig = &g_xMcal2_GpioConfigTable[indx];
	return gpio_input_bit_get(pconfig->ulPort,pconfig->ulPin);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal2_SetGpioExtiPinCallFun(McalMcu2_GpioPinEnum_t indx,void(*pfun)())
{
	Mcal_GpioExtiPinConfig_t* pconfig = &g_xMcal2_InputEveGpioConfigTable[indx];
	pconfig->pCallFun =   pfun;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
Mcal_GpioPinConfig_t* Mcal1_GetGpioCfgTable(McalMcu1_GpioPinEnum_t indx)
{
	Mcal_GpioPinConfig_t* pconfig = &g_xMcal1_GpioConfigTable[indx];
	return pconfig;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
Mcal_GpioPinConfig_t* Mcal2_GetGpioCfgTable(McalMcu2_GpioPinEnum_t indx)
{
	Mcal_GpioPinConfig_t* pconfig = &g_xMcal2_GpioConfigTable[indx];
	return pconfig;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
Mcal_GpioExtiPinConfig_t* Mcal1_GetExtiGpioCfgTable(McalMcu1_GpioPinEnum_t indx)
{
	Mcal_GpioExtiPinConfig_t* pconfig = &g_xMcal1_InputEveGpioConfigTable[indx];
	return pconfig;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
Mcal_GpioExtiPinConfig_t* Mcal2_GetExtiGpioCfgTable(McalMcu2_GpioPinEnum_t indx)
{
	Mcal_GpioExtiPinConfig_t* pconfig = &g_xMcal1_InputEveGpioConfigTable[indx];
	return pconfig;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal1_DeInitExti(void)
{
	exti_deinit();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal2_DeInitExti(void)
{
	exti_deinit();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void EXTI3_IRQHandler( void )
{
    if( RESET != exti_interrupt_flag_get( g_xMcal1_InputEveGpioConfigTable[0].xLinex ))
    {
        exti_interrupt_flag_clear( g_xMcal1_InputEveGpioConfigTable[0].xLinex );
        if( gpio_input_bit_get ( g_xMcal1_InputEveGpioConfigTable[0].ucPort, g_xMcal1_InputEveGpioConfigTable[0].ucPin ) != SET )
        {
			if(g_xMcal1_InputEveGpioConfigTable[0].pCallFun != NULL){
				g_xMcal1_InputEveGpioConfigTable[0].pCallFun();
			}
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
//void EXTI10_15_IRQHandler( void )
//{
//    if( RESET != exti_interrupt_flag_get( g_xMcal2_InputEveGpioConfigTable[0].xLinex ))
//    {
//        exti_interrupt_flag_clear( g_xMcal2_InputEveGpioConfigTable[0].xLinex );
//        if( gpio_input_bit_get ( g_xMcal2_InputEveGpioConfigTable[0].ucPort, g_xMcal1_InputEveGpioConfigTable[0].ucPin ) != SET )
//        {
//			if(g_xMcal2_InputEveGpioConfigTable[0].pCallFun != NULL){
//				g_xMcal2_InputEveGpioConfigTable[0].pCallFun();
//			}
//        }
//    }
//}


