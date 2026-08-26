#ifndef _LCD_H
#define _LCD_H


#include "gd32f30x.h"

/*颜色*/
#define WHITE		0xFFFF
#define BLACK		0x0000
#define BLUE		0x001F
#define BRED		0XF81F
#define GRED		0XFFE0
#define GBLUE		0X07FF
#define RED			0xF800
#define MAGENTA		0xF81F
#define GREEN		0x07E0
#define CYAN		0x7FFF
#define YELLOW		0xFFE0
#define BROWN		0XBC40      /*棕色*/
#define BRRED		0XFC07      /* 棕红色*/
#define GRAY		0X8430      /* 灰色*/
#define DARKBLUE	0X01CF   	/* 深蓝色*/
#define LIGHTBLUE	0X7D7C  	/* 浅蓝色*/
#define GRAYBLUE	0X5458   	/* 灰蓝色*/
#define LIGHTGREEN	0X841F 		/* 浅绿色*/
#define LGRAY		0XC618      /* 浅灰色(PANNEL),窗体背景色*/
#define LGRAYBLUE	0XA651  	/*浅灰蓝色(中间层颜色)*/
#define LBBLUE		0X2B12     	/* 浅棕蓝色(选择条目的反色)*/


void Lcd_Init( void );
void SPI2_Send_Byte( uint8_t dat );

void Lcd_Write_Cmd( uint8_t cmd );
void Lcd_Write_Data8( uint8_t data );
void Lcd_Write_Data16( uint16_t data );
void LCD_Fill( uint16_t xsta, uint16_t ysta, uint16_t xend, uint16_t yend, uint16_t color );

void LCD_ShowString( uint16_t x, uint16_t y, const uint8_t *p, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode );
#endif


