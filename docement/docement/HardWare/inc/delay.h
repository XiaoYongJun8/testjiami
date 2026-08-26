#ifndef _DELAY_H
#define _DELAY_H

#include "main.h"
#include "gd32f30x.h"

void Delay_Init(void);
void Delay_Us(uint32_t nus);
void Delay_Ms(uint32_t nms);
void Delay_Xms(uint32_t nms);

#endif
