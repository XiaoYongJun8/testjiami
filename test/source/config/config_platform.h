/*******************************************************************************
|  File Name:  config_platform.h
|  Description:  Head file of the platform configure
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|          All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| CM            ChenMin                MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   -----------------------------------------
| 2026-01-16    01.00.00     CM        Creation
|
|******************************************************************************/

#ifndef _CONFIG_PLATFORM_H_
#define _CONFIG_PLATFORM_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* 版本定义相关 */
/* 设备版本定义: x.x.x.x */
/* 主版本 0x01-V1.0  0x02-V2.0   0x03-V2.1   0x04-V2.2 */
#define CFG_DEV_MAJOR_VISION                0x01
/* 子版本 0-255 */
#define CFG_DEV_MAINOR_VISION               0x00
/* build版本 0-255  */
#define CFG_DEV_BUILD_VISION                0x00
/* 硬件版本(未使用) */
#define CFG_DEV_HARDWARE_VISION             0x00
/* bootloader版本(未使用)  */
#define CFG_BOOT_VISION                     0x01

/* 充电盒版本定义  */
/* 主版本 0x01-V1.0  0x02-V2.0   0x03-V2.1   0x04-V2.2 */
#define CFG_DEV_FIRM_MAJOR_MAIN             0x01
/* 子版本 0-255 */
#define CFG_DEV_FIRM_MINOR_VER_BUILD        0x03
/* build版本 0-255  */
#define CFG_DEV_FIRM_SECOND_VER_BUILD       0x00
/* 硬件版本(未使用) */
#define CFG_DEV_HARDWARE_VER                0x01

/* 模块型号定义 */
/* 澜渟1代 */
#define CFG_MODULE_LANTIN_FIRST_GENERATION      0x01
/* 澜渟2代 */
#define CFG_MODULE_LANTIN_SECOND_GENERATION     0x02
/* 澜渟3代HA */
#define CFG_MODULE_LANTIN_THREE_HA_GENERATION   0x03
/* 澜渟3代HD */
#define CFG_MODULE_LANTIN_THREE_HD_GENERATION   0x04
/* T2系列/初澜二代/T3系列 */
#define CFG_MODULE_CHULAN_SECOND_GENERATION     0x05
/* E10系列 */
#define CFG_MODULE_E10_SERIES                   0x06
/* H3系列 */
#define CFG_MODULE_H30_SERIES                   0x07
/* HE2系列 */
#define CFG_MODULE_HE_SERIES                    0x08

/* 设备型号定义 */
/* H30系列 */
#define CFG_DEV_TYPE_H31                0x50
#define CFG_DEV_TYPE_H32                0x51
#define CFG_DEV_TYPE_H33                0x52
#define CFG_DEV_TYPE_H39                0x53

/* HE2系列 */
#define CFG_DEV_TYPE_HE21               0x54
#define CFG_DEV_TYPE_HE22               0x55
#define CFG_DEV_TYPE_HE23               0x56
#define CFG_DEV_TYPE_HE29               0x57

/* T20系列 */
#define CFG_DEV_TYPE_T20                0x20
#define CFG_DEV_TYPE_T21                0x21
#define CFG_DEV_TYPE_T22                0x22
#define CFG_DEV_TYPE_T23                0x23
#define CFG_DEV_TYPE_T26                0x26
#define CFG_DEV_TYPE_T27                0x27
#define CFG_DEV_TYPE_T28                0x28
#define CFG_DEV_TYPE_T29                0x29
#define CFG_DEV_TYPE_T200               0x2A
#define CFG_DEV_TYPE_T260               0x2B
#define CFG_DEV_TYPE_T270               0x2C
#define CFG_DEV_TYPE_T280               0x2D
#define CFG_DEV_TYPE_T290               0x2E

/* T30系列 */
#define CFG_DEV_TYPE_T30                0x30
#define CFG_DEV_TYPE_T31                0x31
#define CFG_DEV_TYPE_T32                0x32
#define CFG_DEV_TYPE_T33                0x33
#define CFG_DEV_TYPE_T35                0x35
#define CFG_DEV_TYPE_T36                0x36
#define CFG_DEV_TYPE_T37                0x37
#define CFG_DEV_TYPE_T39                0x39

/* E10系列 */
#define CFG_DEV_TYPE_E10                0x40
#define CFG_DEV_TYPE_E11                0x41
#define CFG_DEV_TYPE_E12                0x42
#define CFG_DEV_TYPE_E13                0x43
#define CFG_DEV_TYPE_E14                0x44
#define CFG_DEV_TYPE_E15                0x45
#define CFG_DEV_TYPE_E16                0x46
#define CFG_DEV_TYPE_E17                0x47
#define CFG_DEV_TYPE_E18                0x48
#define CFG_DEV_TYPE_E19                0x49
#define CFG_DEV_TYPE_E110               0x4A
#define CFG_DEV_TYPE_E120               0x4B
#define CFG_DEV_TYPE_E130               0x4C
#define CFG_DEV_TYPE_E140               0x4D

/* deviceID 电压判断点   <1.5v为主机    >1.5V为无线电极 */
#define CFG_DEV_TYPE_VOL    150         //0.01v

/* 型号合法判断 */
#define CFG_DEV_TYPE_IS_VALID(type) (((type) == CFG_DEV_TYPE_H31)  || \
                                    ((type) == CFG_DEV_TYPE_H32)   || \
                                    ((type) == CFG_DEV_TYPE_H33)   || \
                                    ((type) == CFG_DEV_TYPE_H39)   || \
                                    ((type) == CFG_DEV_TYPE_HE21)  || \
                                    ((type) == CFG_DEV_TYPE_HE22)  || \
                                    ((type) == CFG_DEV_TYPE_HE23)  || \
                                    ((type) == CFG_DEV_TYPE_HE29)  || \
                                    ((type) == CFG_DEV_TYPE_T20)   || \
                                    ((type) == CFG_DEV_TYPE_T21)   || \
                                    ((type) == CFG_DEV_TYPE_T22)   || \
                                    ((type) == CFG_DEV_TYPE_T23)   || \
                                    ((type) == CFG_DEV_TYPE_T26)   || \
                                    ((type) == CFG_DEV_TYPE_T27)   || \
                                    ((type) == CFG_DEV_TYPE_T28)   || \
                                    ((type) == CFG_DEV_TYPE_T29)   || \
                                    ((type) == CFG_DEV_TYPE_T200)  || \
                                    ((type) == CFG_DEV_TYPE_T260)  || \
                                    ((type) == CFG_DEV_TYPE_T270)  || \
                                    ((type) == CFG_DEV_TYPE_T280)  || \
                                    ((type) == CFG_DEV_TYPE_T290)  || \
                                    ((type) == CFG_DEV_TYPE_T30)   || \
                                    ((type) == CFG_DEV_TYPE_T31)   || \
                                    ((type) == CFG_DEV_TYPE_T32)   || \
                                    ((type) == CFG_DEV_TYPE_T33)   || \
                                    ((type) == CFG_DEV_TYPE_T35)   || \
                                    ((type) == CFG_DEV_TYPE_T36)   || \
                                    ((type) == CFG_DEV_TYPE_T37)   || \
                                    ((type) == CFG_DEV_TYPE_T39))

/* 设备蓝牙UUID */
#define CFG_DEVICE_BLE_UART_SERVICE_UUID 0x40,0xE3,0x4A,0x1D,0xC2,0x5F,0xB0,0x9C,0xB7,0x47,0xE6,0x43,0x12,0xFF,0x53,0x86
#define CFG_DEVICE_BLE_UART_TX_UUID      0x40,0xE3,0x4A,0x1D,0xC2,0x5F,0xB0,0x9C,0xB7,0x47,0xE6,0x43,0x02,0xFF,0x53,0x86
#define CFG_DEVICE_BLE_UART_RX_UUID      0x40,0xE3,0x4A,0x1D,0xC2,0x5F,0xB0,0x9C,0xB7,0x47,0xE6,0x43,0x01,0xFF,0x53,0x86

/* 用户信息存储地址（FLASH）*/
#define CFG_FLASH_BLOCK_SIZE        256
/* 这是个相对地址经过映射表后实际地址为0x00077000 */
#define CFG_INFO_ADDRESS            (0x00007000 + CFG_FLASH_BLOCK_SIZE)
#define CFG_BLOCK0_INFO_ADDRESS    (CFG_INFO_ADDRESS)
#define CFG_BLOCK1_INFO_ADDRESS    (CFG_BLOCK0_INFO_ADDRESS + CFG_FLASH_BLOCK_SIZE)
#define CFG_BLOCK2_INFO_ADDRESS    (CFG_BLOCK1_INFO_ADDRESS + CFG_FLASH_BLOCK_SIZE)
#define CFG_BLOCK3_INFO_ADDRESS    (CFG_BLOCK2_INFO_ADDRESS + CFG_FLASH_BLOCK_SIZE)
#define CFG_BLOCK4_INFO_ADDRESS    (CFG_BLOCK3_INFO_ADDRESS + CFG_FLASH_BLOCK_SIZE)
#define CFG_BLOCK5_INFO_ADDRESS    (CFG_BLOCK4_INFO_ADDRESS + CFG_FLASH_BLOCK_SIZE)
#define CFG_BLOCK6_INFO_ADDRESS    (CFG_BLOCK5_INFO_ADDRESS + CFG_FLASH_BLOCK_SIZE)
#define CFG_BLOCK7_INFO_ADDRESS    (CFG_BLOCK6_INFO_ADDRESS + CFG_FLASH_BLOCK_SIZE)

#define CFG_OTA_DATAFLASH_ADDRESS       0
#define CFG_OTA_IMAGE_B_START_ADDRESS   0

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
/* 设备类型定义 */
typedef enum {
    /* 无效类型 */
    eDevicNone = 0,
    /* 主机 */
    eDevicMain,
    /* 无线电极: 无电刺激功能 */
    eDevicElectrode,
} eDeviceType_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/

#ifdef __cplusplus
}
#endif

#endif /* _CONFIG_PLATFORM_H_ */
