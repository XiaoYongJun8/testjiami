#ifndef _AT24C02_H
#define _AT24C02_H


#include "gd32f30x.h"

#define AT24C01     127
#define AT24C02     255
#define AT24C04     511
#define AT24C08     1023
#define AT24C16     2047
#define AT24C32     4095
#define AT24C64     8191
#define AT24C128    16383
#define AT24C256    32767

#define EE_TYPE     AT24C02

void AT24C02_Init(void);        
uint8_t AT24C02_Check(void);    
uint8_t AT24C02_Read_One_Byte(uint16_t addr);                       
void AT24C02_Write_One_Byte(uint16_t addr,uint8_t data);            
void AT24C02_Write(uint16_t addr, uint8_t *pbuf, uint16_t datalen); 
void AT24C02_Read(uint16_t addr, uint8_t *pbuf, uint16_t datalen);  
						  
#endif

