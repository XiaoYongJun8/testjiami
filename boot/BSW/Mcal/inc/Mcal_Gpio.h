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

#if!defined (Mcal_GPIO_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define Mcal_GPIO_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/

#include <stdint.h>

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

//#define    Mcal1_SetGpioPin();


typedef enum {


	MCAL1_GPIO_STIM_YLED_OP,           /*电刺激黄灯亮-PC14*/

	
	MCAL1_GPIO_USART0_TX_AFPP,         /*串口0发送到蓝牙串口PB6 reamp到 GPIO_USART0_REMAP 与蓝牙串口通信*/
	MCAL1_GPIO_USART0_RX_FOAT,         /*串口0接送从蓝牙PB7*/
	

	
	MCAL1_GPIO_USART2_TX_AFPP,         /*串口2发送到MCU2：PB10*/
	MCAL1_GPIO_USART2_RX_IFOT,	       /*串口2接收从MCU2：PB11*/



	
	MCAL1_GPIO_MAX_NUM,
}McalMcu1_GpioPinEnum_t;




typedef enum {

	MCAL2_GPIO_USART0_TX_AFPP,         /*串口0发送到蓝牙串口PB6 reamp到 GPIO_USART0_REMAP 与蓝牙串口通信*/
	MCAL2_GPIO_USART0_RX_FOAT,         /*串口0接送从蓝牙PB7*/ 
	MCAL2_GPIO_MAX_NUM,
}McalMcu2_GpioPinEnum_t;



typedef enum {

	MCAL1_GPIO_EXTI_STIM = 0,
	MCAL1_GPIO_EXTI_MAX_NUM
}McalMcu1_GpioExtiPinEnum_t;

typedef enum {

	MCAL2_GPIO_EXTI_STIM = 0,
	MCAL2_GPIO_EXTI_MAX_NUM
}McalMcu2_GpioExtiPinEnum_t;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {

	uint32_t ulPort;
	uint32_t ulPin;
	uint8_t  ucMode;
	uint8_t  ucSpeed;
	uint8_t  defaultele;/*输出模式下默认电平0：低电平 1：高电平*/
    uint32_t ulRemap;

}Mcal_GpioPinConfig_t;

typedef struct {

	uint8_t ucPort;
	uint8_t ucPin;	
	exti_line_enum  xLinex;
	exti_mode_enum  xMode; 
	exti_trig_type_enum xTrigType;
	void(*pCallFun)();

}Mcal_GpioExtiPinConfig_t;
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern void Mcal1_GpioInit(void);
extern void Mcal2_GpioInit(void);

extern void Mcal1_DeInitExti(void);
extern void Mcal2_DeInitExti(void);

extern void Mcal1_SetGpioPin(McalMcu1_GpioPinEnum_t indx);
extern void Mcal1_ResetGpioPin(McalMcu1_GpioPinEnum_t indx);
extern uint8_t  Mcal1_GetGpioPinStatus(McalMcu1_GpioPinEnum_t indx);
extern void Mcal1_SetGpioExtiPinCallFun(McalMcu1_GpioPinEnum_t indx,void(*pfun)());

extern void Mcal2_SetGpioPin(McalMcu2_GpioPinEnum_t indx);
extern void Mcal2_ResetGpioPin(McalMcu2_GpioPinEnum_t indx);
extern uint8_t  Mcal2_GetGpioPinStatus(McalMcu2_GpioPinEnum_t indx);
extern void Mcal2_SetGpioExtiPinCallFun(McalMcu2_GpioPinEnum_t indx,void(*pfun)());


extern void Mcal_GpioConfigPin(Mcal_GpioPinConfig_t* pconfig);
extern void Mcal_GpioConfigExtiPin(Mcal_GpioExtiPinConfig_t* pconfig);
extern Mcal_GpioPinConfig_t* Mcal1_GetGpioCfgTable(McalMcu1_GpioPinEnum_t indx);
extern Mcal_GpioPinConfig_t* Mcal2_GetGpioCfgTable(McalMcu2_GpioPinEnum_t indx);
extern Mcal_GpioExtiPinConfig_t* Mcal1_GetExtiGpioCfgTable(McalMcu1_GpioPinEnum_t indx);
extern Mcal_GpioExtiPinConfig_t* Mcal2_GetExtiGpioCfgTable(McalMcu2_GpioPinEnum_t indx);

#endif
/*EOF*/
