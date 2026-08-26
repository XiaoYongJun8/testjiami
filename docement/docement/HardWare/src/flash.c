/**
  ==============================================================================
  * @file    flash.c
  * @author  麦豆健康
  * @brief   GD32F30X内部FLASH读写
  *
  ==============================================================================
*/

#include "flash.h"


/**
 * @brief			内部FLASH标志位初始化
 * @param
 * @retval
 */
void GD_FLASH_Init( void )
{

    fmc_unlock();		/*解锁FLASH*/

    fmc_flag_clear( FMC_FLAG_BANK0_END );			/*清除FMC BANK0 完成标志位*/
    fmc_flag_clear( FMC_FLAG_BANK0_WPERR );		/*清除FMC BANK0 写保护错误标志位*/
    fmc_flag_clear( FMC_FLAG_BANK0_PGERR );		/*清除FMC BANK0 操作错误标志位*/

    fmc_lock();			/*锁定FLASH*/
}


/**
  * @brief		获取地址所在的页
  * @param		Addr: 	要计算的地址
  * @retval		：	地址所在页
  */
static uint32_t GD_FLASH_Get_Page( uint32_t Addr )
{
    return	( Addr - FLASH_BASE ) / GD_FLASH_PAGE_SIZE;
}

/**
 * @brief			内部FLASH擦除，以页为单位擦除
 * @param			要擦除的起始地址
 * @param			要擦除的结束地址
 * @retval
 */
uint8_t GD_FLASH_Erase_Pages( uint32_t start_addr, uint32_t end_addr )
{
    fmc_state_enum fmc_state;
    uint32_t EraseCounter;
    uint32_t PageNum = GD_FLASH_Get_Page( end_addr ) - GD_FLASH_Get_Page( start_addr ) + 1;	/*计算页的数量*/

    fmc_unlock();		/*解锁FLASH*/

    fmc_flag_clear( FMC_FLAG_BANK0_END );			/*清除FMC BANK0 完成标志位*/
    fmc_flag_clear( FMC_FLAG_BANK0_WPERR );		/*清除FMC BANK0 写保护错误标志位*/
    fmc_flag_clear( FMC_FLAG_BANK0_PGERR );		/*清除FMC BANK0 操作错误标志位*/

    /* 从 start_addr 地址开始擦除 page_num 页*/
    for( EraseCounter = 0; EraseCounter < PageNum; EraseCounter++ )
    {
        fmc_state = fmc_page_erase( start_addr + ( GD_FLASH_PAGE_SIZE * EraseCounter ) );
        fmc_flag_clear( FMC_FLAG_BANK0_END );
        fmc_flag_clear( FMC_FLAG_BANK0_WPERR );
        fmc_flag_clear( FMC_FLAG_BANK0_PGERR );
        if( fmc_state != FMC_READY )
        {
            break;
        }
    }

    fmc_lock();		/*锁定FLASH*/

    return fmc_state;	/*0为成功,其余为失败*/
}


/**
 * @brief			内部FLASH写数据
 * @param			写入数据的起始FLASH地址
 * @param			待写入数据的数据源地址
 * @param			待写入数据的数据源大小，4的倍数
 * @retval
 */
uint8_t GD_FLASH_Write( uint32_t addr, uint8_t * src, uint16_t size )
{
    uint32_t status = FMC_READY;
    uint16_t i = 0;
    fmc_unlock();

    for( i = 0; i < size; i += 4 )	/*一次写入WORD类型，地址偏移4*/
    {
        if( fmc_word_program( ( uint32_t )( addr + i ), *( uint32_t* )( src + i ) ) == FMC_READY )
        {
            if ( *( uint32_t* )( addr + i ) != *( uint32_t * )( src +  i ) )
            {
                status = FMC_PGERR;
                break;
            }
        }
        else
        {
            status = FMC_PGERR;
            break;
        }
    }

    fmc_lock();

    return status;
}



/**
 * @brief			读取内部FLASH指定地址的数据
 * @param			待读取的内部FLASH地址
 * @retval			指定FLASH地址的数据，BYTE形式
 */
uint8_t GD_FLASH_ReadByte( uint32_t addr )
{
    return *( __IO uint8_t* )( addr );
}


/**
 * @brief			读取内部FLASH指定地址的数据
 * @param			待读取的内部FLASH地址
 * @retval			指定FLASH地址的数据，WORD形式
 */
uint32_t GD_FLASH_ReadWord( uint32_t addr )
{
    return *( __IO uint32_t* )( addr );
}


/**
 * @brief			读取内部FLASH指定连续地址的数据(以字节方式读取)
 * @param			待读取的内部FLASH地址
 * @retval			读取数据后的数据存放地址
 * @retval			待读取的内部FLASH数据的大小
 */
void GD_FLASH_ReadByteBuf( uint32_t addr, uint8_t * buff, uint16_t byte_size )
{
    uint16_t i = 0;
    for(  i = 0; i < byte_size; i++ )
    {
        buff[i] = *( __IO uint8_t* )( addr + i );
    }
    return;
}



/**
 * @brief			读取内部FLASH指定连续地址的数据(以WORD方式读取)
 * @param			待读取的内部FLASH地址
 * @retval			读取数据后的数据存放地址
 * @retval			待读取的内部FLASH数据的大小，数量为4的倍数
 */
void GD_FLASH_ReadWordBuf( uint32_t addr, uint8_t * buff, uint16_t byte_size )
{
    uint16_t i = 0;
    for(  i = 0; i < byte_size; i += 4 )
    {
        *( __IO uint32_t* )( buff + i ) = *( __IO uint32_t* )( addr + i );
    }
    return;
}


/**
 * @brief			读取内部FLASH数据，并进行校验和
 * @param			待校验和的内部FLASH起始地址
 * @retval			待校验和的数据长度，为4的倍数
 * @retval
 */
uint32_t Flash_Sum_Check( uint32_t add, uint32_t length )
{
    volatile uint32_t i = 0;						/*临时计数变量*/
    volatile uint32_t flash_data = 0;				/*读取的flash数据*/
    volatile uint32_t sum_check = 0;		/*校验和*/
    for( i = 0; i < length; i++ )				/*以BYTE读取，地址加1*/
    {
        flash_data = ( uint32_t )GD_FLASH_ReadByte( add + i );
        sum_check += flash_data;
    }
    return sum_check;
}









