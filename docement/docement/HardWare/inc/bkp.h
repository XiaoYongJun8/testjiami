#ifndef _BKP_H
#define _BKP_H


#include "gd32f30x.h"

void BKP_Write_Data(bkp_data_register_enum register_number, uint16_t data);
uint16_t BKP_Read_Data(bkp_data_register_enum register_number);


#endif

