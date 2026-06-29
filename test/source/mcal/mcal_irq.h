/*******************************************************************************
|  File Name:  mcal_irq.h
|  Description:  Head file of the interrupt management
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

#ifndef _MCAL_IRQ_H_
#define _MCAL_IRQ_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eMcalADCIrq = 0,
    eMcalTimer0Irq,
    eMcalTimer1Irq,
    eMcalTimer2Irq,
    eMcalTimer3Irq,
    eMcalPwmIrq,
    eMcalI2cIrq,
    eMcalUart0Irq,
    eMcalUart1Irq,
    eMcalUart2Irq,
    eMcalUart3Irq,
    eMcalGpioAIrq,
    eMcalGpioBIrq,
    eMcalMaxIrq
} eMcalIrqtype_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void (*McalIrqCallBack)( void );

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void McalIrq_Init( void );
int32_t McalIrq_Config( eMcalIrqtype_e eIrqIndex, bool bEnable );
int32_t McalIrq_CallbackRegistered( eMcalIrqtype_e eIrqIndex, McalIrqCallBack CB );

#ifdef __cplusplus
}
#endif

#endif /* _MCAL_IRQ_H_ */
