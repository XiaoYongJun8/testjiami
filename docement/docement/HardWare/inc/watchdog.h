#ifndef _WATCHDOG_H
#define _WATCHDOG_H

#include "gd32f30x.h"

void WatchDog_Init(uint16_t reload_value,uint8_t prescaler_div);
void WatchDog_Feed(void);

#endif


