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
#include "platform_config.h"

#include "std_sysm.h"
#include "LogUtil.h"
#include "freertos.h"

#include "Mcal_Gpio.h"
#include "Mcal_Uart.h"
#include "Mcal_Flash.h"

#include "AppBoot.h"
/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace:begin<MISRA-C3:2.5:Not a defect:Justified> Normal. */


/*******************************************************************************
|    Enum Definition
|******************************************************************************/
xMcuDevRole g_xMcuDevRole = MCU_MASTER;
xMcuResponseOta g_xMcuResponseOta = MCU_NO_RESPONSE;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef  void (*pFunction)(void);

/*******************************************************************************
|    Static local KAM variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/
SysM_NvicConfig_t  g_Mcu1NvicConfigTable[SYSM_MCU1_IRQ_MAX_NUM] = 
{
	/*中断使能-中断号-抢占优先级-响应优先级*/
	{1,USART0_IRQn,7,0},
	{1,USART2_IRQn,7,0},
};

SysM_NvicConfig_t  g_Mcu2NvicConfigTable[SYSM_MCU2_IRQ_MAX_NUM] = 
{
	{1,USART0_IRQn,7,0},
};

/*******************************************************************************
|    Table Const Definition
|******************************************************************************/
static uint8_t g_ucInitDone = 0;
/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static void SYSM_InitNvic(void);
static void SYSM_InitPeriphClock(void);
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
static void SYSM_InitNvic(void)
{
	nvic_priority_group_set(NVIC_PRIGROUP_PRE4_SUB0);
	
	if(g_xMcuDevRole == MCU_MASTER){
		
		for(int iterator = 0;iterator < SYSM_MCU1_IRQ_MAX_NUM;iterator++){

			SYSM_ConfigNvic(&g_Mcu1NvicConfigTable[iterator]);
		}	
	} else {
		
		for(int iterator = 0;iterator < SYSM_MCU2_IRQ_MAX_NUM;iterator++){
		
			SYSM_ConfigNvic(&g_Mcu2NvicConfigTable[iterator]);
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
void SYSM_ConfigNvic(SysM_NvicConfig_t* pcfg)
{
	if(pcfg->en){
		nvic_irq_enable(pcfg->ucIrq,pcfg->ucPrePriority,pcfg->ucSubPriority);
	} else {
		nvic_irq_disable(pcfg->ucIrq);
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
SysM_NvicConfig_t* SYSM_GetMcu1ConfigNvic(SysM_Mcu1NvicType_t idx)
{
	return &g_Mcu1NvicConfigTable[idx];
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
SysM_NvicConfig_t* SYSM_GetMcu2ConfigNvic(SysM_Mcu2NvicType_t idx)
{
	return &g_Mcu1NvicConfigTable[idx];
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void SYSM_InitPeriphClock(void)
{
	rcu_periph_clock_enable(RCU_GPIOA);
	rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_TIMER1);
	rcu_periph_clock_enable(RCU_TIMER2);
	rcu_periph_clock_enable(RCU_TIMER3);
	rcu_periph_clock_enable(RCU_TIMER5);
	rcu_periph_clock_enable(RCU_USART0);
	rcu_periph_clock_enable(RCU_USART1);
	rcu_periph_clock_enable(RCU_USART2);
	rcu_periph_clock_enable(RCU_AF);
	rcu_periph_clock_enable(RCU_ADC0);
	rcu_periph_clock_enable(RCU_DMA0);
	rcu_periph_clock_enable(RCU_DAC);
	rcu_periph_clock_enable(RCU_WWDGT);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void SYSM_JudgeMcuRole(void)
{
	__disable_irq();
	
	
//	log_info( "sysclock is %ld\r\n", rcu_clock_freq_get( CK_SYS ) );
 //   log_info( "ahb_clock is %ld\r\n", rcu_clock_freq_get( CK_AHB ) );
//  log_info( "ahb1_cclock is %ld\r\n", rcu_clock_freq_get( CK_APB1 ) );
//    log_info( "ahb2_clock is %ld\r\n", rcu_clock_freq_get( CK_APB2 ) );
	
	rcu_periph_clock_enable(RCU_GPIOB);
    gpio_init(GPIOB, GPIO_MODE_IPU, GPIO_OSPEED_MAX, GPIO_PIN_13);
	


   if( gpio_input_bit_get( GPIOB, GPIO_PIN_13 ) == 0 ){ /*主机引脚接地,从机引脚拉高*/
	   g_xMcuDevRole = MCU_MASTER;
	   log_info("GD32 is Master");
    } else {
      g_xMcuDevRole = MCU_SLAVE;
	  log_info("GD32 is Slave");
    }
	__enable_irq();
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void SYSM_InitZero( void )
{
    /*初始化log*/
	LogUtil_Init();
	
	/*获取MCU是主机还是从机*/
	SYSM_JudgeMcuRole();
	
	/*配置NVIC*/
	SYSM_InitNvic();
	
	/*开启外设时钟*/
	SYSM_InitPeriphClock();
	
   /*配置系统时间为1ms*/
	#if APPUSE_OS == 1
	
	#else 
	SysTick_Config(SystemCoreClock / 1000);
	
	#endif

}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void SYSM_InitOne( void )
{

	
	if(SYSM_GetDevRole()== MCU_MASTER ){
		Mcal1_GpioInit();
		Mcal1_UartInit();
		
	} else {
		Mcal2_GpioInit();
		Mcal2_UartInit();
	}
	
	Mcal_FlashInit();
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void SYSM_InitTwo( void )
{
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void SYSM_InitThree( void )
{
	AppOta_Init();
	g_ucInitDone = 1;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void SYSM_AllInit(void)
{

	SYSM_InitZero();
	SYSM_InitOne();
	SYSM_InitTwo();
	SYSM_InitThree();
	
	SYSM_ReadPara();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void SYSM_ReadPara(void)
{
	__disable_irq();
	 if(SYSM_GetProgramRunPos()==1){
		 __enable_irq();
		 SYSM_BootJumpToApplication(DEV_APP_START_ADDR);
	 } else {
		
	 }
	 __enable_irq(); 
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 0:当前程序在boot中运行，1：当前程序需要跳转到APP
Call By         : 
|******************************************************************************/
int SYSM_GetProgramRunPos(void)
{
	uint8_t rbuff[4];
	Mcal_FlashRead(DEV_APPBOOT_FLAG_ADDR,rbuff,4);
	log_info("rbuff[%x][%x]][%x][%x]",rbuff[0],rbuff[1],rbuff[2],rbuff[3]);
	if((rbuff[0]==0x22)&&(rbuff[1]==0x22)&&(rbuff[2]==0x22)&&(rbuff[3]==0x22)){
		/*跳转到APP*/
		return 1;
	} else{
		/**/
		
		return 0;
	}		
	

}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 在boot程序中更新app程序成功、在boot程序中设置app运行标志
Call By         : 
|******************************************************************************/
int SYSM_SetAppRunFlag(void)
{
	uint8_t wbuff[4] = {0x22,0x022,0x22,0x22};
	
	__disable_irq();
	
	int ret = Mcal_FlashErase(MCAL_FLASH_APP_FLAG_ADDR,MCAL_FLASH_APP_FLAG_ADDR+0x800-1);
	
	if(ret ==0){
		ret =  -1;
	}
	
	ret = Mcal_FlashWrite(MCAL_FLASH_APP_FLAG_ADDR,wbuff,4);
	if(ret ==0){
		ret = -2;
	}
	__enable_irq();
	
	return ret;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 在app程序中，接收到程序升级命令、在app中清除运行标志
Call By         : 
|******************************************************************************/
int SYSM_ClearAppRunFlag(void)
{
	__disable_irq();
	
	int ret = Mcal_FlashErase(MCAL_FLASH_APP_FLAG_ADDR,MCAL_FLASH_APP_FLAG_ADDR+0x800-1);
	
	if(ret ==0){
		ret = -1;
	}
	
	__enable_irq();
	
	
	return ret;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void SYSM_DelayUS(uint32_t n)
{
    uint32_t ticks;
    uint32_t told;
    uint32_t tnow;
    uint32_t tcnt = 0;
    uint32_t reload;
       
	reload = SysTick->LOAD;                
    ticks = n * (SystemCoreClock / 1000000);	 /* 需要的节拍数 */  
    
    tcnt = 0;
    told = SysTick->VAL;             /* 刚进入时的计数器值 */

    while (1)
    {
        tnow = SysTick->VAL;    
        if (tnow != told)
        {    
            /* SYSTICK是一个递减的计数器 */    
            if (tnow < told)
            {
                tcnt += told - tnow;    
            }
            /* 重新装载递减 */
            else
            {
                tcnt += reload - tnow + told;    
            }        
            told = tnow;

            /* 时间超过/等于要延迟的时间,则退出 */
            if (tcnt >= ticks)
            {
            	break;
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
xMcuDevRole SYSM_GetDevRole(void)
{
	return g_xMcuDevRole;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
xMcuResponseOta SYSM_GetOtaResponse(void)
{
	return g_xMcuResponseOta;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t SYSM_GetInitRes(void)
{
	return g_ucInitDone;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void SYSM_BootJumpToApplication(__IO uint32_t Addr)
{
    pFunction Jump_To_Application;
    __IO uint32_t JumpAddress;
    __IO uint32_t addrcontext = *(__IO uint32_t*)Addr;
	
	nvic_vector_table_set(NVIC_VECTTAB_FLASH, Addr-NVIC_VECTTAB_FLASH);
    /* Test if user code is programmed starting from address "ApplicationAddress" */
    if (((*(__IO uint32_t*)Addr) & 0x2FFE0000 ) == 0x20000000)
    {
        /* 设置跳转到APP的地址 */
        JumpAddress = *(__IO uint32_t*) (Addr + 4);
        Jump_To_Application = (pFunction) JumpAddress;
		
		/*关闭所有中断*/
        __set_PRIMASK(1);
		
		/* 初始化用户栈指针 注意一定要先初始化主堆栈指针在切回到特权模式*/
         __set_MSP(*(__IO uint32_t*)Addr);
		
		/*切换回MSP + 特权模式*/
		__set_CONTROL(0);
		
		/*执行跳转*/
        Jump_To_Application();

		
		//NVIC_SystemReset();
    }

}

/*EOF*/
