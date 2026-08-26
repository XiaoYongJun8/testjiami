/**
  ==============================================================================
  * @file    at24c02.c
  * @author  麦豆健康
  * @brief   EEPROM读写,模拟IO方式
  *
  ==============================================================================
*/


#include "at24c02.h"
#include "delay.h"
#include "debug.h"


#define AT24C02_WP_CLK		RCU_GPIOC	/*AT24C02写保护引脚时钟*/
#define AT24C02_WP_PORT		GPIOC		/*AT24C02写保护引脚端口*/
#define AT24C02_WP_PIN		GPIO_PIN_13	/*AT24C02写保护引脚号*/

#define AT24C02_SCL_CLK		RCU_GPIOB	/*AT24C02 SCL引脚时钟*/
#define AT24C02_SCL_PORT	GPIOB		/*AT24C02 SCL引脚端口*/
#define AT24C02_SCL_PIN		GPIO_PIN_10	/*AT24C02 SCL引脚号*/

#define AT24C02_SDA_CLK		RCU_GPIOB	/*AT24C02 SDA引脚时钟*/
#define AT24C02_SDA_PORT	GPIOB		/*AT24C02 SDA引脚端口*/
#define AT24C02_SDA_PIN		GPIO_PIN_11	/*AT24C02 SDA引脚号*/


/* IO操作 */
#define IIC_SCL(x)        do{ x ? \
                              gpio_bit_set(AT24C02_SCL_PORT, AT24C02_SCL_PIN) : \
                              gpio_bit_reset(AT24C02_SCL_PORT, AT24C02_SCL_PIN); \
                          }while(0)       /* SCL */

#define IIC_SDA(x)        do{ x ? \
                              gpio_bit_set(AT24C02_SDA_PORT, AT24C02_SDA_PIN) : \
                              gpio_bit_reset(AT24C02_SDA_PORT, AT24C02_SDA_PIN); \
                          }while(0)       /* SDA */

#define IIC_READ_SDA     gpio_input_bit_get(AT24C02_SDA_PORT, AT24C02_SDA_PIN)




/**
 * @brief       IIC延时函数,用于控制IIC读写速度
 * @param       无
 * @retval      无
 */
static void IIC_Delay( void )
{
    Delay_Us( 2 );  /* 2us的延时, 读写速度在250Khz以内 */
}


/**
 * @brief       切换SDA为浮空输入模式
 * @param       无
 * @retval      无
 */
void SDA_IN( void )
{
    //gpio_init( AT24C02_SDA_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, AT24C02_SDA_PIN );
}


/**
 * @brief       切换SDA为浮空输出模式
 * @param       无
 * @retval      无
 */
void SDA_OUT( void )
{
    //gpio_init( AT24C02_SDA_PORT, GPIO_MODE_OUT_OD, GPIO_OSPEED_50MHZ, AT24C02_SDA_PIN );
}


/**
 * @brief       产生IIC起始信号
 * @param       无
 * @retval      无
 */
void IIC_Start( void )
{
    SDA_OUT();
    IIC_SDA( 1 );
    IIC_SCL( 1 );
    IIC_Delay();
    IIC_SDA( 0 );   /* START信号: 当SCL为高时, SDA从高变成低, 表示起始信号 */
    IIC_Delay();
    IIC_SCL( 0 );   /* 钳住I2C总线，准备发送或接收数据 */
    IIC_Delay();
}

/**
 * @brief       产生IIC停止信号
 * @param       无
 * @retval      无
 */
void IIC_Stop( void )
{
    SDA_OUT();
    IIC_SDA( 0 );   /* STOP信号: 当SCL为高时, SDA从低变成高, 表示停止信号 */
    IIC_Delay();
    IIC_SCL( 1 );
    IIC_Delay();
    IIC_SDA( 1 );   /* 发送I2C总线结束信号 */
    IIC_Delay();
}

/**
 * @brief       初始化IIC
 * @param       无
 * @retval      无
 */
void IIC_Init( void )
{
    rcu_periph_clock_enable( AT24C02_WP_CLK );
    rcu_periph_clock_enable( AT24C02_SCL_CLK );
    rcu_periph_clock_enable( AT24C02_SDA_CLK );

    gpio_init( AT24C02_WP_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, AT24C02_WP_PIN );

    gpio_init( AT24C02_SCL_PORT, GPIO_MODE_OUT_OD, GPIO_OSPEED_50MHZ, AT24C02_SCL_PIN );
    gpio_init( AT24C02_SDA_PORT, GPIO_MODE_OUT_OD, GPIO_OSPEED_50MHZ, AT24C02_SDA_PIN );

    gpio_bit_write( AT24C02_WP_PORT, AT24C02_WP_PIN, RESET );	/*默认可写*/

    IIC_Stop();     /* 停止总线上所有设备 */
}


/**
 * @brief       等待应答信号到来
 * @param       无
 * @retval      1，接收应答失败
 *              0，接收应答成功
 */
uint8_t IIC_Wait_Ack( void )
{
    uint8_t waittime = 0;
    uint8_t rack = 0;
    SDA_OUT();
    IIC_SDA( 1 );   /* 主机释放SDA线(此时外部器件可以拉低SDA线) */
    IIC_Delay();
    SDA_IN();
    IIC_SCL( 1 );   /* SCL=1, 此时从机可以返回ACK */
    IIC_Delay();

    while ( IIC_READ_SDA )  /* 等待应答 */
    {
        waittime++;

        if ( waittime > 250 )
        {
            IIC_Stop();
            rack = 1;
            break;
        }
    }

    IIC_SCL( 0 );   /* SCL=0, 结束ACK检查 */
    IIC_Delay();
    return rack;
}

/**
 * @brief       产生ACK应答
 * @param       无
 * @retval      无
 */
void IIC_Ack( void )
{
    SDA_OUT();
    IIC_SDA( 0 );   /* SCL 0 -> 1  时 SDA = 0,表示应答 */
    IIC_Delay();
    IIC_SCL( 1 );   /* 产生一个时钟 */
    IIC_Delay();
    IIC_SCL( 0 );
    IIC_Delay();
    IIC_SDA( 1 );   /* 主机释放SDA线 */
    IIC_Delay();
}

/**
 * @brief       不产生ACK应答
 * @param       无
 * @retval      无
 */
void IIC_Nack( void )
{
    SDA_OUT();
    IIC_SDA( 1 );   /* SCL 0 -> 1  时 SDA = 1,表示不应答 */
    IIC_Delay();
    IIC_SCL( 1 );   /* 产生一个时钟 */
    IIC_Delay();
    IIC_SCL( 0 );
    IIC_Delay();
}

/**
 * @brief       IIC发送一个字节
 * @param       data: 要发送的数据
 * @retval      无
 */
void IIC_Send_Byte( uint8_t data )
{
    uint8_t t;
    SDA_OUT();
    for ( t = 0; t < 8; t++ )
    {
        IIC_SDA( ( data & 0x80 ) >> 7 );		/* 高位先发送 */
        IIC_Delay();
        IIC_SCL( 1 );
        IIC_Delay();
        IIC_SCL( 0 );
        data <<= 1;							/* 左移1位,用于下一次发送 */
    }
    IIC_SDA( 1 );								/* 发送完成, 主机释放SDA线 */
}

/**
 * @brief       IIC读取一个字节
 * @param       ack:  ack=1时，发送ack; ack=0时，发送nack
 * @retval      接收到的数据
 */
uint8_t IIC_Read_Byte( uint8_t ack )
{
    uint8_t i, receive = 0;

    SDA_IN();
    for ( i = 0; i < 8; i++ )				/* 接收1个字节数据 */
    {
        receive <<= 1;						/* 高位先输出,所以先收到的数据位要左移 */
        IIC_SCL( 1 );
        IIC_Delay();

        if ( IIC_READ_SDA )
        {
            receive++;
        }

        IIC_SCL( 0 );
        IIC_Delay();
    }

    if ( !ack )
    {
        IIC_Nack();							/* 发送nACK */
    }
    else
    {
        IIC_Ack();							/* 发送ACK */
    }

    return receive;
}

/*******************************************************************************************************************************************/
/*******************************************************************************************************************************************/
/*******************************************************************************************************************************************/

/**
 * @brief			AT24C02初始化
 * @param
 * @retval
 */
void AT24C02_Init( void )
{
    IIC_Init();
}

/**
 * @brief       在AT24CXX指定地址读出一个数据
 * @param       readaddr: 开始读数的地址
 * @retval      读到的数据
 */
uint8_t AT24C02_Read_One_Byte( uint16_t addr )
{
    uint8_t temp = 0;
    IIC_Start();                /* 发送起始信号 */

    /* 根据不同的24CXX型号, 发送高位地址
     * 1, 24C16以上的型号, 分2个字节发送地址
     * 2, 24C16及以下的型号, 分1个低字节地址 + 占用器件地址的bit1~bit3位 用于表示高位地址, 最多11位地址
     *    对于24C01/02, 其器件地址格式(8bit)为: 1  0  1  0  A2  A1  A0  R/W
     *    对于24C04,    其器件地址格式(8bit)为: 1  0  1  0  A2  A1  a8  R/W
     *    对于24C08,    其器件地址格式(8bit)为: 1  0  1  0  A2  a9  a8  R/W
     *    对于24C16,    其器件地址格式(8bit)为: 1  0  1  0  a10 a9  a8  R/W
     *    R/W      : 读/写控制位 0,表示写; 1,表示读;
     *    A0/A1/A2 : 对应器件的1,2,3引脚(只有24C01/02/04/8有这些脚)
     *    a8/a9/a10: 对应存储整列的高位地址, 11bit地址最多可以表示2048个位置,可以寻址24C16及以内的型号
     */
    if ( EE_TYPE > AT24C16 )    /* 24C16以上的型号, 分2个字节发送地址 */
    {
        IIC_Send_Byte( 0XA0 );  /* 发送写命令, IIC规定最低位是0, 表示写入 */
        IIC_Wait_Ack();         /* 每次发送完一个字节,都要等待ACK */
        IIC_Send_Byte( addr >> 8 ); /* 发送高字节地址 */
    }
    else
    {
        IIC_Send_Byte( 0XA0 + ( ( addr >> 8 ) << 1 ) ); /* 发送器件 0XA0 + 高位a8/a9/a10地址,写数据 */
    }

    IIC_Wait_Ack();             /* 每次发送完一个字节,都要等待ACK */
    IIC_Send_Byte( addr % 256 ); /* 发送低位地址 */
    IIC_Wait_Ack();             /* 等待ACK, 此时地址发送完成了 */

    IIC_Start();                /* 重新发送起始信号 */
    IIC_Send_Byte( 0XA1 );      /* 进入接收模式, IIC规定最低位是0, 表示读取 */
    IIC_Wait_Ack();             /* 每次发送完一个字节,都要等待ACK */
    temp = IIC_Read_Byte( 0 );  /* 接收一个字节数据 */
    IIC_Stop();                 /* 产生一个停止条件 */
    return temp;
}

/**
 * @brief       在AT24CXX指定地址写入一个数据
 * @param       addr: 写入数据的目的地址
 * @param       data: 要写入的数据
 * @retval      无
 */
void AT24C02_Write_One_Byte( uint16_t addr, uint8_t data )
{
    /* 原理说明见:AT24C02_Read_One_Byte函数, 本函数完全类似 */
    IIC_Start();                /* 发送起始信号 */

    if ( EE_TYPE > AT24C16 )    /* 24C16以上的型号, 分2个字节发送地址 */
    {
        IIC_Send_Byte( 0XA0 );  /* 发送写命令, IIC规定最低位是0, 表示写入 */
        IIC_Wait_Ack();         /* 每次发送完一个字节,都要等待ACK */
        IIC_Send_Byte( addr >> 8 ); /* 发送高字节地址 */
    }
    else
    {
        IIC_Send_Byte( 0XA0 + ( ( addr >> 8 ) << 1 ) ); /* 发送器件 0XA0 + 高位a8/a9/a10地址,写数据 */
    }

    IIC_Wait_Ack();             /* 每次发送完一个字节,都要等待ACK */
    IIC_Send_Byte( addr % 256 ); /* 发送低位地址 */
    IIC_Wait_Ack();             /* 等待ACK, 此时地址发送完成了 */

    /* 因为写数据的时候,不需要进入接收模式了,所以这里不用重新发送起始信号了 */
    IIC_Send_Byte( data );      /* 发送1字节 */
    IIC_Wait_Ack();             /* 等待ACK */
    IIC_Stop();                 /* 产生一个停止条件 */
    Delay_Ms( 10 );             /* 注意: EEPROM 写入比较慢,必须等到10ms后再写下一个字节 */
}

/**
 * @brief       检查AT24CXX是否正常
 *   @note      检测原理: 在器件的末地址写如0X55, 然后再读取, 如果读取值为0X55
 *              则表示检测正常. 否则,则表示检测失败.
 *
 * @param       无
 * @retval      检测结果
 *              0: 检测成功
 *              1: 检测失败
 */
uint8_t AT24C02_Check( void )
{
    uint8_t temp;
    uint16_t addr = EE_TYPE;
    temp = AT24C02_Read_One_Byte( addr ); /* 避免每次开机都写AT24CXX */

    if ( temp == 0X55 ) /* 读取数据正常 */
    {
        Debug_Printf( "at24c02 check ok...\r\n" );
        return 0;
    }
    else    /* 排除第一次初始化的情况 */
    {
        AT24C02_Write_One_Byte( addr, 0X55 ); /* 先写入数据 */
        temp = AT24C02_Read_One_Byte( 255 ); /* 再读取数据 */

        if ( temp == 0X55 )
        {
            Debug_Printf( "at24c02 check ok...\r\n" );
            return 0;
        }
    }
    Debug_Printf( "at24c02 check fail...\r\n" );
    return 1;
}

/**
 * @brief       在AT24CXX里面的指定地址开始读出指定个数的数据
 * @param       addr    : 开始读出的地址 对24c02为0~255
 * @param       pbuf    : 数据数组首地址
 * @param       datalen : 要读出数据的个数
 * @retval      无
 */
void AT24C02_Read( uint16_t addr, uint8_t *pbuf, uint16_t datalen )
{
    while ( datalen-- )
    {
        *pbuf++ = AT24C02_Read_One_Byte( addr++ );
    }
}


/**
 * @brief       在AT24CXX里面的指定地址开始写入指定个数的数据
 * @param       addr    : 开始写入的地址 对24c02为0~255
 * @param       pbuf    : 数据数组首地址
 * @param       datalen : 要写入数据的个数
 * @retval      无
 */
void AT24C02_Write( uint16_t addr, uint8_t *pbuf, uint16_t datalen )
{
    while ( datalen-- )
    {
        AT24C02_Write_One_Byte( addr, *pbuf );
        addr++;
        pbuf++;
    }
}

