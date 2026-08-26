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

#if!defined (__PLATFORM_CONFIG_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define __PLATFORM_CONFIG_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include <stdlib.h>

/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */

#define APPUSE_OS     1

/*当使用发布版本的时候要打开该宏定义屏蔽JLINK调试输出信息*/
#define BLE_RELEASE

#define DEV_FLASH_SIZE   (0x40000) /*256K flash*/
#define DEV_FLASH_PAGE_SIZE (0x800)//2K

#define DEV_BOOT_START_ADDR  (0x8000000)
#define DEV_BOOT_SIZE        (0x8000)   /*32K*/

#define DEV_APP_START_ADDR   (0x8008000)
#define DEV_APP_SIZE         (0x19000) /*100K*/


#define DEV_APPBACKUP_START_ADDR   (0x8021000)
#define DEV_APPBACKUP_SIZE         (0x19000) /*100K*/

#define DEV_PARA_SRART_ADDR   (0x803A000)
#define DEV_PARA_SIZE         (0x5000) /*20K*/


#define DEV_APPBOOTJUMP_FLAG_ADDR   (0x803F000) /*用来区分升级过程中给上位机回复跳转结果*/

#define DEV_APPBOOT_FLAG_ADDR      (0x08007800)     /*31K*/


#define DEV_APP_FLAG               {0x22,0x22,0x22,0x22}
#define DEV_BOOT_FLAG              {0xBB,0xBB,0xBB,0xBB}

#define DEV_APP_JUMP_BOOT_FLAG     {0xBB,0xBB,0xBB,0xBB}
#define DEV_BOOT_JUMP_APP_FLAG     {0xAA,0xAA,0xAA,0xAA}         


/*当使用裸机的时候关闭协议栈 使用软件定时器的时候要打开RTC时钟*/
#define USE_BLE_STACK   0
/* 在线升级是否使能 */
#define BLE_OTA_ENABLE						1
#define BLE_OTA_DISABLE						0
#define BLE_OTA_CONFIGUATION				BLE_OTA_ENABLE

/* 版本定义相关 */
#define DEV_MAJOR_VISION		        0x01        // 主版本 0x01-V1.0  0x02-V2.0   0x03-V2.1   0x04-V2.2
#define DEV_MAINOR_VISION		        0x08        // build版本 0-255
#define DEV_BUILD_VISION		        0x00      // build版本 0-255

#define DEV_HARDWARE_VISION		        0x01
#define BOOT_VISION		                0x01

#define DEV_FIRM_MAJOR_MAIN		        0x01        // 主版本 0x01-V1.0  0x02-V2.0   0x03-V2.1   0x04-V2.2
#define DEV_FIRM_MINOR_VER_BUILD		0x02        // 子版本 0-255
#define DEV_FIRM_SECOND_VER_BUILD		0x02        // 次子版本 0-255
#define DEV_HARDWARE_VER		        0x01

/*模块型号*/
#define MODULE_LANTIN_FIRST_GENERATION     0x01
#define MODULE_LANTIN_SECOND_GENERATION    0x02
#define MODULE_LANTIN_THREE_HA_GENERATION  0x03
#define MODULE_LANTIN_THREE_HD_GENERATION  0x04
#define MODULE_CHULAN_SECOND_GENERATION    0x05
#define MODULE_E10_SERIES                  0x06 




/*设备型号*/
#define DEV_TYPE_E10  0x40
#define DEV_TYPE_E11  0x41
#define DEV_TYPE_E12  0x42
#define DEV_TYPE_E13  0x43
#define DEV_TYPE_E14  0x44
#define DEV_TYPE_E15  0x45
#define DEV_TYPE_E16  0x46
#define DEV_TYPE_E17  0x47
#define DEV_TYPE_E18  0x48
#define DEV_TYPE_E19  0x49


#define DEV_TYPE_IS_VALID(type)  (((type) == DEV_TYPE_E10)  ||  ((type) == DEV_TYPE_E11)   || \
                                 ((type) == DEV_TYPE_E12)  ||  ((type) == DEV_TYPE_E13)   || \
                                 ((type) == DEV_TYPE_E14)  ||  ((type) == DEV_TYPE_E15)   || \
                                 ((type) == DEV_TYPE_E16)  ||  ((type) == DEV_TYPE_E17)   || \
                                 ((type) == DEV_TYPE_E18)  ||  ((type) == DEV_TYPE_E19))
								 
								 

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum{
	
	MCU_MASTER = 0,
	MCU_SLAVE,
	
}xMcuDevRole;

typedef enum{
	MCU_NO_RESPONSE = 0,
	MCU_RESPONSE_BOOT_TO_APP ,
	MCU_RESPONSE_APP_TO_BOOT,
	
}xMcuResponseOta;
/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/

#endif
/*EOF*/
