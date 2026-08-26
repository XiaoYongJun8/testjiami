/**
  ==============================================================================
  * @file    lcd.c
  * @author  麦豆健康
  * @brief   LCD显示
  *
  ==============================================================================
*/


#include "lcd.h"
#include "delay.h"
#include "lcd_font.h"

#define LCD_BACKLIGHT_CLK		RCU_GPIOA			/*LCD背光引脚时钟*/
#define LCD_BACKLIGHT_PORT		GPIOA				/*LCD背光引脚端口*/
#define LCD_BACKLIGHT_PIN		GPIO_PIN_15			/*LCD背光引脚号*/

/************************************************************************************************************/

#define LCD_CS_CLK				RCU_GPIOB			/*LCD-CS引脚时钟*/
#define LCD_CS_PORT				GPIOB				/*LCD-CS引脚端口*/
#define LCD_CS_PIN				GPIO_PIN_4			/*LCD-CS引脚号*/

#define LCD_RESET_CLK			RCU_GPIOB			/*LCD-RESET引脚时钟*/
#define LCD_RESET_PORT			GPIOB				/*LCD-RESET引脚端口*/
#define LCD_RESET_PIN			GPIO_PIN_7			/*LCD-RESET引脚号*/

#define LCD_RS_CLK				RCU_GPIOB			/*LCD-RS引脚时钟*/
#define LCD_RS_PORT				GPIOB				/*LCD-RS引脚端口*/
#define LCD_RS_PIN				GPIO_PIN_6			/*LCD-RS引脚号*/

/************************************************************************************************************/

#define LCD_SCL_CLK				RCU_GPIOB			/*LCD-SCL引脚时钟*/
#define LCD_SCL_PORT			GPIOB				/*LCD-SCL引脚端口*/
#define LCD_SCL_PIN				GPIO_PIN_3			/*LCD-SCL引脚号*/

#define LCD_SDA_CLK				RCU_GPIOB			/*LCD-SDA引脚时钟*/
#define LCD_SDA_PORT			GPIOB				/*LCD-SDA引脚端口*/
#define LCD_SDA_PIN				GPIO_PIN_5			/*LCD-SDA引脚号*/

#define LCD_SPI_CLK				RCU_SPI2			/*LCD硬件SPI时钟*/
#define LCD_SPI_PORT			SPI2				/*LCD的硬件SPI号*/

/************************************************************************************************************/

#define LCD_CS_CLEAR()			gpio_bit_reset( LCD_CS_PORT, LCD_CS_PIN )
#define LCD_CS_SET()			gpio_bit_set( LCD_CS_PORT, LCD_CS_PIN )

#define LCD_RST_CLEAR()			gpio_bit_reset( LCD_RESET_PORT, LCD_RESET_PIN )
#define LCD_RST_SET()			gpio_bit_set( LCD_RESET_PORT, LCD_RESET_PIN )

#define LCD_RS_CLEAR()			gpio_bit_reset( LCD_RS_PORT, LCD_RS_PIN )
#define LCD_RS_SET()			gpio_bit_set( LCD_RS_PORT, LCD_RS_PIN )

/************************************************************************************************************/
void Lcd_Init( void )
{
    spi_parameter_struct  spi_init_struct;

    rcu_periph_clock_enable( RCU_AF );
    gpio_pin_remap_config( GPIO_SWJ_SWDPENABLE_REMAP, ENABLE );		/*JTAG口SWD设置*/

    rcu_periph_clock_enable( LCD_BACKLIGHT_CLK );
    rcu_periph_clock_enable( LCD_CS_CLK );
    rcu_periph_clock_enable( LCD_RESET_CLK );
    rcu_periph_clock_enable( LCD_RS_CLK );
    rcu_periph_clock_enable( LCD_SCL_CLK );
    rcu_periph_clock_enable( LCD_SDA_CLK );
    rcu_periph_clock_enable( LCD_SPI_CLK );

    gpio_init( LCD_BACKLIGHT_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LCD_BACKLIGHT_PIN );
    gpio_init( LCD_CS_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LCD_CS_PIN );
    gpio_init( LCD_RESET_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LCD_RESET_PIN );
    gpio_init( LCD_RS_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LCD_RS_PIN );

    gpio_init( LCD_SCL_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, LCD_SCL_PIN );
    gpio_init( LCD_SDA_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, LCD_SDA_PIN );

    /****************************************************************************************************************/
    spi_i2s_deinit( LCD_SPI_PORT );
    spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;                   /*双线全双工*/
    spi_init_struct.device_mode          = SPI_MASTER;                                 /* SPI工作在主机模式*/
    spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;                         /* 数据帧大小是为 8 位*/
    spi_init_struct.clock_polarity_phase = SPI_CK_PL_HIGH_PH_1EDGE;                    /* 相位极性 SPI时钟极性为低电平，相位为第一边缘 也就是mode1*/
    spi_init_struct.nss                  = SPI_NSS_SOFT;                               /* 软件模式*/
    spi_init_struct.prescale             = SPI_PSC_2;                                  /* 波特率分频因子*/
    spi_init_struct.endian               = SPI_ENDIAN_MSB;                             /* 高位数据在前*/
    spi_init( LCD_SPI_PORT, &spi_init_struct );
    spi_enable( LCD_SPI_PORT );
    /****************************************************************************************************************/
    LCD_RST_SET();		/*硬件复位*/
    Delay_Ms( 100 );
    LCD_RST_CLEAR();
    Delay_Ms( 100 );
    LCD_RST_SET();
    //------------------------------display and color format setting--------------------------------//
    Lcd_Write_Cmd( 0x36 );
    Lcd_Write_Data8( 0x00 );
    Lcd_Write_Data8( 0x48 );

    Lcd_Write_Cmd( 0xB6 );
    Lcd_Write_Data8( 0x0A );
    Lcd_Write_Data8( 0x82 );

    Lcd_Write_Cmd( 0x3a );
    Lcd_Write_Data8( 0x05 );
    //--------------------------------ST7789V Frame rate setting----------------------------------//
    Lcd_Write_Cmd( 0xb2 );
    Lcd_Write_Data8( 0x0c );
    Lcd_Write_Data8( 0x0c );
    Lcd_Write_Data8( 0x00 );
    Lcd_Write_Data8( 0x33 );
    Lcd_Write_Data8( 0x33 );
    Lcd_Write_Cmd( 0xb7 );
    Lcd_Write_Data8( 0x35 );
    //---------------------------------ST7789V Power setting--------------------------------------//
    Lcd_Write_Cmd( 0xbb );
    Lcd_Write_Data8( 0x28 );
    Lcd_Write_Cmd( 0xc0 );
    Lcd_Write_Data8( 0x2c );
    Lcd_Write_Cmd( 0xc2 );
    Lcd_Write_Data8( 0x01 );
    Lcd_Write_Cmd( 0xc3 );
    Lcd_Write_Data8( 0x10 );
    Lcd_Write_Cmd( 0xc4 );
    Lcd_Write_Data8( 0x20 );
    Lcd_Write_Cmd( 0xc6 );
    Lcd_Write_Data8( 0x0f );
    Lcd_Write_Cmd( 0xd0 );
    Lcd_Write_Data8( 0xa4 );
    Lcd_Write_Data8( 0xa1 );
    //--------------------------------ST7789V gamma setting---------------------------------------//
    Lcd_Write_Cmd( 0xe0 );
    Lcd_Write_Data8( 0xd0 );
    Lcd_Write_Data8( 0x00 );
    Lcd_Write_Data8( 0x02 );
    Lcd_Write_Data8( 0x07 );
    Lcd_Write_Data8( 0x0a );
    Lcd_Write_Data8( 0x28 );
    Lcd_Write_Data8( 0x32 );
    Lcd_Write_Data8( 0x44 );
    Lcd_Write_Data8( 0x42 );
    Lcd_Write_Data8( 0x06 );
    Lcd_Write_Data8( 0x0e );
    Lcd_Write_Data8( 0x12 );
    Lcd_Write_Data8( 0x14 );
    Lcd_Write_Data8( 0x17 );

    Lcd_Write_Cmd( 0Xe1 );  // 设置GAMMA值，由玻璃及IC原厂设置
    Lcd_Write_Data8( 0xd0 );
    Lcd_Write_Data8( 0x00 );
    Lcd_Write_Data8( 0x02 );
    Lcd_Write_Data8( 0x07 );
    Lcd_Write_Data8( 0x0a );
    Lcd_Write_Data8( 0x28 );
    Lcd_Write_Data8( 0x31 );
    Lcd_Write_Data8( 0x54 );
    Lcd_Write_Data8( 0x47 );
    Lcd_Write_Data8( 0x0e );
    Lcd_Write_Data8( 0x1c );
    Lcd_Write_Data8( 0x17 );
    Lcd_Write_Data8( 0x1b );
    Lcd_Write_Data8( 0x1e );

    Lcd_Write_Cmd( 0x11 );  											/*退出睡眠*/
    Lcd_Write_Cmd( 0x2c );	 											/*写数据开始*/
    LCD_Fill( 0, 0, 240, 320, GREEN );
    Lcd_Write_Cmd( 0x29 );  											/*先刷屏,再打开显示,避免开机花屏显示*/


}




void SPI2_Send_Byte( uint8_t dat )
{
    while( RESET == spi_i2s_flag_get( LCD_SPI_PORT, SPI_FLAG_TBE ) );
    spi_i2s_data_transmit( LCD_SPI_PORT, dat );
    while( SET == spi_i2s_flag_get( LCD_SPI_PORT, SPI_FLAG_TRANS ) );
}


void Lcd_Write_Cmd( uint8_t cmd )
{
    LCD_CS_CLEAR();
    LCD_RS_CLEAR();
    SPI2_Send_Byte( cmd );
    LCD_CS_SET();
}

void Lcd_Write_Data8( uint8_t data )
{
    LCD_CS_CLEAR();
    LCD_RS_SET();
    SPI2_Send_Byte( data );
    LCD_CS_SET();
}

void Lcd_Write_Data16( uint16_t data )
{
    LCD_CS_CLEAR();
    LCD_RS_SET();
    SPI2_Send_Byte( ( uint8_t )( data >> 8 ) );
    SPI2_Send_Byte( ( uint8_t )( data ) );
    LCD_CS_SET();
}

void LCD_Address_Set( uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2 )
{
    Lcd_Write_Cmd( 0x2a ); /*列地址设置*/
    Lcd_Write_Data16( x1 );
    Lcd_Write_Data16( x2 );
    Lcd_Write_Cmd( 0x2b ); /*行地址设置*/
    Lcd_Write_Data16( y1 );
    Lcd_Write_Data16( y2 );
    Lcd_Write_Cmd( 0x2c ); /*储存器写*/
}

void LCD_Fill( uint16_t xsta, uint16_t ysta, uint16_t xend, uint16_t yend, uint16_t color )
{
    uint16_t i, j;

    LCD_Address_Set( xsta, ysta, xend - 1, yend - 1 );/*设置显示范围*/

    for ( i = ysta; i < yend; i++ )
    {
        for ( j = xsta; j < xend; j++ )
        {
            Lcd_Write_Data16( color );
        }
    }
}

void LCD_DrawPoint( uint16_t x, uint16_t y, uint16_t color )
{
    LCD_Address_Set( x, y, x, y ); // 设置光标位置
    Lcd_Write_Data16( color );
}

void LCD_ShowChar( uint16_t x, uint16_t y, uint8_t num, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode )
{
    uint8_t temp, sizex, t, m = 0;
    uint16_t i, TypefaceNum; // 一个字符所占字节大小
    uint16_t x0 = x;
    sizex = sizey / 2;
    TypefaceNum = ( sizex / 8 + ( ( sizex % 8 ) ? 1 : 0 ) ) * sizey;
    num = num - ' ';									 // 得到偏移后的值
    LCD_Address_Set( x, y, x + sizex - 1, y + sizey - 1 ); // 设置光标位置
    for ( i = 0; i < TypefaceNum; i++ )
    {
        if ( sizey == 12 )
            temp = ascii_1206[num][i]; // 调用6x12字体
        else if ( sizey == 16 )
            temp = ascii_1608[num][i]; // 调用8x16字体
        else if ( sizey == 24 )
            temp = ascii_2412[num][i]; // 调用12x24字体
        else if ( sizey == 32 )
            temp = ascii_3216[num][i]; // 调用16x32字体
        else
            return;
        for ( t = 0; t < 8; t++ )
        {
            if ( !mode ) // 非叠加模式
            {
                if ( temp & ( 0x01 << t ) )
                    Lcd_Write_Data16( fc );
                else
                    Lcd_Write_Data16( bc );
                m++;
                if ( m % sizex == 0 )
                {
                    m = 0;
                    break;
                }
            }
            else // 叠加模式
            {
                if ( temp & ( 0x01 << t ) )
                    LCD_DrawPoint( x, y, fc ); // 画一个点
                x++;
                if ( ( x - x0 ) == sizex )
                {
                    x = x0;
                    y++;
                    break;
                }
            }
        }
    }
}

void LCD_ShowString( uint16_t x, uint16_t y, const uint8_t *p, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode )
{
    while ( *p != '\0' )
    {
        LCD_ShowChar( x, y, *p, fc, bc, sizey, mode );
        x += sizey / 2;
        p++;
    }
}



