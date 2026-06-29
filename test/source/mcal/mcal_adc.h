/*******************************************************************************
|  File Name:  mcal_adc.h
|  Description:  Head file of the analog to digital converter management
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

#ifndef _MCAL_ADC_H_
#define _MCAL_ADC_H_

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
#define MCAL_ADC_CRITICAL_ENTRY()   //todo

#define MCAL_ADC_CRITICAL_EXIT()    //todo

#define MCAL_ADC_CODE_TO_VOLTAGE( code ) ( ( ( (int)( code ) * 3300 / 4095 ) - g_siADCCalibValue ) )

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eMcalChannel0 = 0,
    eMcalChannel1,
    eMcalChannel2,
    eMcalChannel3,
    eMcalChannel4,
    eMcalChannelMax,
} eMcalAdcChannel_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void (*McalAdcCallBack)( void* );

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern volatile int32_t g_siADCCalibValue;
extern volatile int32_t g_siADCCalibValue1;

void McalAdc_Init( void );
void McalAdc_Start( void );
void McalAdc_Stop( void );
int32_t McalAdc_GetCode( eMcalAdcChannel_e eChannel, uint16_t* pusData );
uint16_t McalAdc_GetTemperatureCode( void );
int16_t McalAdc_GetVDDValue( void );
int32_t McalAdc_CallbackRegistered( McalAdcCallBack CB );

#ifdef __cplusplus
}
#endif

#endif /* _MCAL_ADC_H_ */
