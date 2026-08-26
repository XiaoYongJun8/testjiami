#ifndef _LED_H
#define _LED_H


#include "gd32f30x.h"


#define LED_GREEN	0
#define LED_YELLOW	1

void Led_Init(void);
void Led_On(uint8_t led_index);
void Led_Off(uint8_t led_index);
void Led_Toggle(uint8_t led_index);


#endif



