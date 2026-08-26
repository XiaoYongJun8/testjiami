/**
  ==============================================================================
  * @file    device.c
  * @author  麦豆健康
  * @brief   设备初始化及参数管理
  *
  ==============================================================================
*/


#include "device.h"
#include "delay.h"
#include "debug.h"
#include "comm.h"
#include "at24c02.h"
#include "dac.h"
#include "analog.h"
#include "magnetism.h"
#include "led.h"
#include "temperature.h"
#include "clock.h"
#include "vector.h"
#include "flash.h"
#include "watchdog.h"
#include "iap.h"
#include "cryption.h"
#include "iap.h"
#include "fan.h"
#include "beep.h"
#include "lcd.h"

__align( 4 )	bootloader_iap_s bootloader_iap;			/*BOOTLOADER中IAP升级参数*/
__align( 4 )	device_s device_p;							/*设备参数*/

/**
 * @brief			设备驱动初始化
 * @param
 * @retval
 */
void Device_Driver_Init( void )
{
    uint8_t state = 0;
    /************************************************************************************************************/
    GD_Set_Vector( IAP_BOOTLOADER_SIZE + IAP_PARA_SIZE	);														/*设定向量表偏移*/
    nvic_priority_group_set( NVIC_PRIGROUP_PRE4_SUB0 );															/*设定中断优先级分组为4位抢占,0位次优先级*/
    __enable_irq();																								/*在BootLoader里关闭了中断，需要使能*/
    Get_SysClock();																								/*获取当前系统时钟*/
    /************************************************************************************************************/
#ifdef DEBUG
    Debug_Init();																								/*初始化RTT*/
    Debug_Printf( "mcu system start...\r\n" );																	/*开机打印*/
#endif
    Delay_Init();																								/*延迟函数初始化*/
    Magnetism_Driver_Init();																					/*磁驱动初始化,电源引脚及可控硅引脚*/
    IAP_Init();
    GD_FLASH_Init();																							/*FLASH初始化*/
    Comm_Init();																								/*串口初始化*/
    /************************************************************************************************************/
    GD_FLASH_ReadByteBuf( IAP_PARA_ADDRESS, ( uint8_t* )&bootloader_iap, sizeof( bootloader_iap ) );
    if( IAP_COPY_END == bootloader_iap.iap_flag )																/*IAP升级完跳过来的流程，回写无需升级标志*/
    {
        bootloader_iap.iap_flag = IAP_NONEED_UPDATE;															/*重新赋值为拷贝完毕*/

        GD_FLASH_Erase_Pages( IAP_PARA_ADDRESS, IAP_APP_EXCUTE_ADDRESS - 1 );									/*擦除参数区*/
        state = GD_FLASH_Write( IAP_PARA_ADDRESS, ( uint8_t* )&bootloader_iap, sizeof( bootloader_iap ) );		/*把新的参数写入到片上FLASH*/
        if( FMC_READY == state )
        {
            Debug_Printf( "board update sucess write noneed update\r\n" );
            Report_Iap_Sucess();
        }
    }
    /************************************************************************************************************/
    Led_Init();																						/*LED控制引脚初始化*/
    Lcd_Init();																						/*LCD液晶初始化*/
    Fan_Init();																						/*风扇控制引脚初始化*/
    Beep_Init();																					/*蜂鸣器定时器及引脚初始化*/

    AT24C02_Init();																					/*EEPROM初始化*/
    AT24C02_Check();																				/*EEPROM检查是否正常*/
    Dac_Init();																						/*DAC初始化*/
    GD_ADC_Init();																					/*ADC初始化*/

#ifndef DEBUG
    WatchDog_Init( 2500, FWDGT_PSC_DIV64 );														/*初始化看门狗并启动*/
#endif
    /************************************************************************************************************/
    Magnetism_Para_Read();																			/*读取存储的磁疗参数*/
//    Magnetism_Driver_Init();																		/*磁驱动初始化,电源引脚及可控硅引脚*/
//    Mag_BaseTimer_Init();
//    Magnetism_Start();
}

/**
 * @brief			设备参数初始化
 * @param
 * @retval
 */
void Device_Para_Init( void )
{

}

