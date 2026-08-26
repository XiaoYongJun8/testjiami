#ifndef _FAN_H
#define _FAN_H

#include "gd32f30x.h"

#define FAN_SCR_A		0
#define FAN_SCR_B		1
#define FAN_COIL_A		2
#define FAN_COIL_B		3
#define FAN_HV_POWER	4


void Fan_Init( void );
void Fan_On( uint8_t fan_index );
void Fan_Off( uint8_t fan_index );



#endif



