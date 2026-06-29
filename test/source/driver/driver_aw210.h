/*******************************************************************************
|  File Name:  driver_aw210.h
|  Description:  Head file of the aw210 management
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

#ifndef _DRIVER_AW210_H_
#define _DRIVER_AW210_H_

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
#define DRIVER_AW210_REG_GCR    0x00
#define DRIVER_AW210_REG_BR0    0x01
#define DRIVER_AW210_REG_BR1    0x02
#define DRIVER_AW210_REG_BR2    0x03
#define DRIVER_AW210_REG_BR3    0x04
#define DRIVER_AW210_REG_BR4    0x05
#define DRIVER_AW210_REG_BR5    0x06
#define DRIVER_AW210_REG_BR6    0x07
#define DRIVER_AW210_REG_BR7    0x08
#define DRIVER_AW210_REG_BR8    0x09
#define DRIVER_AW210_REG_BR9    0x0A
#define DRIVER_AW210_REG_BR10   0x0B
#define DRIVER_AW210_REG_BR11   0x0C
#define DRIVER_AW210_REG_BR12   0x0D
#define DRIVER_AW210_REG_BR13   0x0E
#define DRIVER_AW210_REG_BR14   0x0F
#define DRIVER_AW210_REG_BR15   0x10
#define DRIVER_AW210_REG_BR16   0x11
#define DRIVER_AW210_REG_BR17   0x12
#define DRIVER_AW210_REG_BR18   0x13
#define DRIVER_AW210_REG_BR19   0x14
#define DRIVER_AW210_REG_BR20   0x15
#define DRIVER_AW210_REG_BR21   0x16
#define DRIVER_AW210_REG_BR22   0x17
#define DRIVER_AW210_REG_BR23   0x18
#define DRIVER_AW210_REG_BR24   0x19
#define DRIVER_AW210_REG_BR25   0x1A
#define DRIVER_AW210_REG_BR26   0x1B
#define DRIVER_AW210_REG_BR27   0x1C
#define DRIVER_AW210_REG_BR28   0x1D
#define DRIVER_AW210_REG_BR29   0x1E
#define DRIVER_AW210_REG_BR30   0x1F
#define DRIVER_AW210_REG_BR31   0x20
#define DRIVER_AW210_REG_BR32   0x21
#define DRIVER_AW210_REG_BR33   0x22
#define DRIVER_AW210_REG_BR34   0x23
#define DRIVER_AW210_REG_BR35   0x24
#define DRIVER_AW210_REG_UPDATE 0x49
#define DRIVER_AW210_REG_COL0   0x4a
#define DRIVER_AW210_REG_COL1   0x4b
#define DRIVER_AW210_REG_COL2   0x4c
#define DRIVER_AW210_REG_COL3   0x4d
#define DRIVER_AW210_REG_COL4   0x4e
#define DRIVER_AW210_REG_COL5   0x4f
#define DRIVER_AW210_REG_COL6   0x50
#define DRIVER_AW210_REG_COL7   0x51
#define DRIVER_AW210_REG_COL8   0x52
#define DRIVER_AW210_REG_COL9   0x53
#define DRIVER_AW210_REG_COL10  0x54
#define DRIVER_AW210_REG_COL11  0x55
#define DRIVER_AW210_REG_COL12  0x56
#define DRIVER_AW210_REG_COL13  0x57
#define DRIVER_AW210_REG_COL14  0x58
#define DRIVER_AW210_REG_COL15  0x59
#define DRIVER_AW210_REG_COL16  0x5a
#define DRIVER_AW210_REG_COL17  0x5b
#define DRIVER_AW210_REG_COL18  0x5c
#define DRIVER_AW210_REG_COL19  0x5d
#define DRIVER_AW210_REG_COL20  0x5e
#define DRIVER_AW210_REG_COL21  0x5f
#define DRIVER_AW210_REG_COL22  0x60
#define DRIVER_AW210_REG_COL23  0x61
#define DRIVER_AW210_REG_COL24  0x62
#define DRIVER_AW210_REG_COL25  0x63
#define DRIVER_AW210_REG_COL26  0x64
#define DRIVER_AW210_REG_COL27  0x65
#define DRIVER_AW210_REG_COL28  0x66
#define DRIVER_AW210_REG_COL29  0x67
#define DRIVER_AW210_REG_COL30  0x68
#define DRIVER_AW210_REG_COL31  0x69
#define DRIVER_AW210_REG_COL32  0x6a
#define DRIVER_AW210_REG_COL33  0x6b
#define DRIVER_AW210_REG_COL34  0x6c
#define DRIVER_AW210_REG_COL35  0x6d
#define DRIVER_AW210_REG_GCCR   0x6e
#define DRIVER_AW210_REG_PHCR   0x70
#define DRIVER_AW210_REG_OSDCR  0x71
#define DRIVER_AW210_REG_OSST0  0x72
#define DRIVER_AW210_REG_OSST1  0x73
#define DRIVER_AW210_REG_OSST2  0x74
#define DRIVER_AW210_REG_0SST3  0x75
#define DRIVER_AW210_REG_OSST4  0x76
#define DRIVER_AW210_REG_OTCR   0x77
#define DRIVER_AW210_REG_SSCR   0x78
#define DRIVER_AW210_REG_UVCR   0x79
#define DRIVER_AW210_REG_GCR2   0x7A
#define DRIVER_AW210_REG_GCR4   0x7C
#define DRIVER_AW210_REG_VER    0x7E
#define DRIVER_AW210_REG_RESET  0x7F
#define DRIVER_AW210_REG_WBR    0x90
#define DRIVER_AW210_REG_WBG    0x91
#define DRIVER_AW210_REG_WBB    0x92
#define DRIVER_AW210_REG_PATCFG 0xA0
#define DRIVER_AW210_REG_PATGO  0xA1
#define DRIVER_AW210_REG_PATCT0 0xA2
#define DRIVER_AW210_REG_PATCT1 0xA3
#define DRIVER_AW210_REG_PATCT2 0xA4
#define DRIVER_AW210_REG_PATCT3 0xA5
#define DRIVER_AW210_REG_FADEH  0xA6
#define DRIVER_AW210_REG_FADEL  0xA7
#define DRIVER_AW210_REG_GCOLR  0xA8
#define DRIVER_AW210_REG_GCOLG  0xA9
#define DRIVER_AW210_REG_GCOLB  0xAA
#define DRIVER_AW210_REG_GCFG0  0xAB
#define DRIVER_AW210_REG_GCFG1  0xAC

#define DRIVER_AW210_MAX_BRIGHTNESS    0xFF
#define DRIVER_AW210_MAX_COLOR         0x57

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eAWLedClose = 0,
    eAWLedOpen,
} eAW210LedStatus_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
int32_t DriverAW210_Init( void );
void DriverAW210_OperatorOneLed( uint8_t ucIndx, eAW210LedStatus_e eStatus, uint8_t ucBrightness );

#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_AW210_H_ */
