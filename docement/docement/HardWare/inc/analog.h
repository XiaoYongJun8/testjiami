#ifndef _ANALOG_H
#define _ANALOG_H

#include "gd32f30x.h"



#define ADC_CHANNEL_NUM		(7+2)	/*使用的ADC通道数*/

typedef enum
{
	ADC_CHANNEL_VCAP=0,			/*ADC的转换序列号*/
	ADC_CHANNEL_VO,
	ADC_CHANNEL_ID,
	ADC_CHANNEL_MOS_TEMP,
	ADC_CHANNEL_VPFC,
	ADC_CHANNEL_COIL_A,
	ADC_CHANNEL_COIL_B,
	ADC_CHANNEL_MCU_TEMP,
	ADC_CHANNEL_MCU_VREF,
}adc_channel_enum;


void GD_ADC_Init(void);
uint16_t Get_Adc_Value(uint8_t channel);

#endif

