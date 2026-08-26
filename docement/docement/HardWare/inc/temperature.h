#ifndef _TEMPERATURE_H
#define _TEMPERATURE_H


#include "gd32f30x.h"



int16_t GD_Ntc_Temperature_Get(uint16_t ntc_adc);
int16_t NRF_Ntc_Temperature_Get( uint16_t ntc_adc );
int16_t HV_Ntc_Temperature_Get( uint16_t ntc_adc );
#endif



