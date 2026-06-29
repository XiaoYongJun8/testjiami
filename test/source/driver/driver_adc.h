/*******************************************************************************
|  File Name:  driver_adc.h
|  Description:  Head file of the the ADC driver interface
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

#ifndef _DRIVER_ADC_H_
#define _DRIVER_ADC_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>

#include "mcal_adc.h"

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define DRIVER_ADC_CRITICAL_ENTRY()     MCAL_ADC_CRITICAL_ENTRY()
#define DRIVER_ADC_CRITICAL_EXIT()      MCAL_ADC_CRITICAL_EXIT()

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eDriverAdcDevice = eMcalChannel0,
    eDriverAdcBattery = eMcalChannel1,
    eDriverAdcNTC = eMcalChannel2,
    eDriverAdcEMG1 = eMcalChannel4,
    eDriverAdcMax,
} eDriverAdcChannel_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void (*DriverAdcCallBack)( void* );

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/

static inline int16_t DriverADC_CodeToVoltage( uint16_t usADCCode )
{
    return MCAL_ADC_CODE_TO_VOLTAGE( usADCCode );
}

void DriverAdc_Init( void );
void DriverAdc_Start( void );
void DriverAdc_Stop( void );
int32_t DriverAdc_GetCode( eDriverAdcChannel_e eChannel, uint16_t* pusData );
uint16_t DriverAdc_GetTemperatureCode( void );
int16_t DriverAdc_GetVDDValue( void );
int32_t DriverAdc_CallbackRegistered( DriverAdcCallBack CB );

#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_ADC_H_ */
