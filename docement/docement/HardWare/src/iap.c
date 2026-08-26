/**
  ==============================================================================
  * @file    iap.c
  * @author  麦豆健康
  * @brief   在线升级功能
  *
  ==============================================================================
*/

#include "iap.h"
#include "comm.h"
#include "random.h"
#include "crc.h"
#include "string.h"
#include "cryption.h"
#include "debug.h"
#include "flash.h"
#include "device.h"
#include "soft_reset.h"
#include "delay.h"
#include "watchdog.h"

iap_para iap_p;	/*IAP升级涉及到的各参数*/

extern osSemaphoreId_t Comm_SemaphoresHandle;
__align( 4 ) static uint8_t	flash_buf[2048];



/**
 * @brief			IAP参数初始化
 * @param
 * @retval
 * @retval
 */
void IAP_Init( void )
{
    iap_p.flash_address_offset = 0;
    iap_p.bin_total_bytes = 0;
    iap_p.block_num = 0;
    iap_p.random_seed = 0;
    iap_p.sum_check = 0;
}


/*进入到此函数已经验证了CRC*/
void Iap_Frame_Parse( uint8_t *buf, iap_para *iap, bootloader_iap_s *bootloader )
{
    uint8_t		shake_result = 0x01;		/*升级握手结果*/
    uint8_t		decode_result = 0x01;		/*解密对比结果*/
    uint32_t	decode_key = 0;			/*下发的解密结果*/
    uint8_t		erase_result = 0X01;		/*FLASH擦除结果*/
    uint8_t		write_result = 0X01;		/*写FLASH结果*/
    uint8_t		check_sum_res = 0X01;		/*数据包校验结果*/
    uint32_t	check_sum = 0;			/*累加和*/

    switch( buf[4] )	/*指令位*/
    {
        case 0XE0:	/*握手*/
            iap->token = ( ( uint32_t )buf[9] << 24 ) | ( ( uint32_t )buf[10] << 16 ) | ( ( uint32_t )buf[11] << 8 ) | ( ( uint32_t )buf[12] << 0 );
            if( IAP_TOKEN == iap->token )		/*固定数据验证成功,或者其它验证数据同样通过*/
            {
                shake_result = 0x00;
                iap->bin_total_bytes = ( ( uint32_t )buf[13] << 24 ) | ( ( uint32_t )buf[14] << 16 ) | ( ( uint32_t )buf[15] << 8 ) | ( ( uint32_t )buf[16] << 0 );
                iap->sum_check = ( ( uint32_t )buf[17] << 24 ) | ( ( uint32_t )buf[18] << 16 ) | ( ( uint32_t )buf[19] << 8 ) | ( ( uint32_t )buf[20] << 0 );
                Debug_Printf( "bin_total_bytes is %08x\r\n", iap->bin_total_bytes );
                Debug_Printf( "sum_check is %08x\r\n", iap->sum_check );
            }
            Report_Shake_Result( shake_result );
            break;

        case 0XE1:	/*发送解密数据*/
            iap->random_seed =  Get_Seed();		/*随机数种子*/
            Debug_Printf( "random value ori is %08x\r\n", iap->random_seed );
            Debug_Printf( "random value cal is %08x\r\n", Decode_Calculate( iap->random_seed ) );
            Report_Decode_Seed( iap->random_seed );
            break;

        case 0XE2:	/*验证解密数据*/
            decode_key = ( ( uint32_t )buf[5] << 24 ) | ( ( uint32_t )buf[6] << 16 ) | ( ( uint32_t )buf[7] << 8 ) | ( ( uint32_t )buf[8] << 0 );
            if( decode_key == Decode_Calculate( iap->random_seed ) )
            {
                decode_result = 0x00;
            }
            Report_Decode_Result( decode_result );
            break;

        case 0XE3:	/*擦除FLASH*/
            WatchDog_Feed();
            erase_result = GD_FLASH_Erase_Pages( IAP_APP_UPDATE_ADDRESS, APP_PARA_ADDRESS - 1 );	/*擦除升级时存放BIN文件的区域*/
            if( erase_result != 0x00 )
            {
                erase_result = 0X01;	/*其它错误都归结为0X01*/
            }
            Report_Erase_Result( erase_result );
            break;

        case 0XE4:	/*发送升级数据*/
            iap->block_num = ( uint16_t )( buf[5] << 8 ) | ( uint16_t )( buf[6] << 0 );									/*固件包序列号*/
            memcpy( flash_buf, buf + 7, 128 );
            WatchDog_Feed();
            write_result = GD_FLASH_Write( IAP_APP_UPDATE_ADDRESS + iap->flash_address_offset, flash_buf, 128 );	/*单次写入128个字节固件数据*/
            iap->flash_address_offset += 128;																	/*偏移量增加128个地址*/
            Debug_Printf( "iap block number is %d\r\n", iap->block_num );
            if( write_result != 0X00 )
            {
                write_result = 0X01;
            }
            Report_RecData_Response( iap->block_num, write_result );
            break;

        case 0XE5:	/*发送数据完成*/
            check_sum = Flash_Sum_Check( IAP_APP_UPDATE_ADDRESS, iap->bin_total_bytes );
            Debug_Printf( "check_sum is %08X\r\n", check_sum );
            if( check_sum == iap->sum_check )	/*累加和相等,数据接收正确,写入升级标志位!*/
            {
                check_sum_res = 0;
                bootloader->bin_total_bytes = iap->bin_total_bytes;															/*传递给BOOTLOADER总字节数*/
                bootloader->sum_check = iap->sum_check;																		/*传递给BOOTLOADER累加和*/
                bootloader->iap_flag = IAP_WAIT_COPY;																		/*告诉BOOTLOADER等待复制*/
                WatchDog_Feed();
                GD_FLASH_Erase_Pages( IAP_PARA_ADDRESS, IAP_APP_EXCUTE_ADDRESS - 1 );											/*擦除参数区*/
                write_result = GD_FLASH_Write( IAP_PARA_ADDRESS, ( uint8_t* )&bootloader_iap, sizeof( bootloader_iap ) );			/*把新的参数写入到片上FLASH*/

                if( FMC_READY == write_result )		/*传递给BOOTLOADER的参数写入正确,软复位*/
                {
                    Debug_Printf( "write ok ,reset,size is %d\r\n", sizeof( bootloader_iap ) );
                }
                else
                {
                    Debug_Printf( "write error\r\n" );
                }
            }

            Report_Sum_Check_Result( check_sum_res );
            Delay_Ms( 5 );	/*要延迟一会，否则直接软启动重启，发不出指令*/
            if( FMC_READY == write_result )
            {
                GD_SoftReset();
            }
            break;

        case 0XE6:	/*升级成功*/
            iap->need_report_sucess = 0	;	/*APP回复,无需上报*/
            break;

        default:
            break;
    }
}


/**
 * @brief			上报握手状态0XE0,需要1~2秒
 * @param
 * @retval
 */
void Report_Shake_Result( uint8_t result )
{
    uint8_t buf[20] = {0};									/*数据缓冲区*/
    uint8_t data_cnt = 0;										/*数据个数*/
    uint16_t crc_res = 0;

    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_1;			/*帧头*/
    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_2;			/*帧头*/
    buf[data_cnt++] = 0x03;									/*数据长度*/
    buf[data_cnt++] = 0X02;									/*模块索引*/
    buf[data_cnt++] = 0XE0;									/*命令*/
    buf[data_cnt++] = result;									/*握手结果*/

    crc_res = CRC16_Cal( buf + 3, buf[2] );

    buf[data_cnt++] = ( uint8_t )( crc_res >> 8 );
    buf[data_cnt++] = ( uint8_t )( crc_res >> 0 );

    /*发送数据*/
//    osSemaphoreAcquire( Comm_SemaphoresHandle, osWaitForever );
//    memcpy( comm_tx_buf, buf, data_cnt );
//    Comm_Transmit_Dma( comm_tx_buf, data_cnt );
//    osSemaphoreRelease( Comm_SemaphoresHandle );
}



/**
 * @brief			上报解密种子0XE1
 * @param
 * @retval
 */
void Report_Decode_Seed( uint32_t seed )
{
    uint8_t buf[20] = {0};								/*数据缓冲区*/
    uint8_t data_cnt = 0;									/*数据个数*/
    uint16_t crc_res = 0;

    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_1;		/*帧头*/
    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_2;		/*帧头*/
    buf[data_cnt++] = 0x06;								/*数据长度*/
    buf[data_cnt++] = 0X02;								/*模块索引*/
    buf[data_cnt++] = 0XE1;								/*命令*/

    buf[data_cnt++] = ( uint8_t )( seed >> 24 );
    buf[data_cnt++] = ( uint8_t )( seed >> 16 );
    buf[data_cnt++] = ( uint8_t )( seed >> 8 );
    buf[data_cnt++] = ( uint8_t )( seed >> 0 );

    crc_res = CRC16_Cal( buf + 3, buf[2] );

    buf[data_cnt++] = ( uint8_t )( crc_res >> 8 );
    buf[data_cnt++] = ( uint8_t )( crc_res >> 0 );

    /*发送数据*/
//    osSemaphoreAcquire( Comm_SemaphoresHandle, osWaitForever );
//    memcpy( comm_tx_buf, buf, data_cnt );
//    Comm_Transmit_Dma( comm_tx_buf, data_cnt );
//    osSemaphoreRelease( Comm_SemaphoresHandle );

}



/**
 * @brief			上报解密结果0XE2
 * @param			解密验证结果
 * @retval
 */
void Report_Decode_Result( uint8_t result )
{
    uint8_t buf[20] = {0};									/*数据缓冲区*/
    uint8_t data_cnt = 0;										/*数据个数*/
    uint16_t crc_res = 0;

    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_1;			/*帧头*/
    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_2;			/*帧头*/
    buf[data_cnt++] = 0x03;									/*数据长度*/
    buf[data_cnt++] = 0X02;									/*模块索引*/
    buf[data_cnt++] = 0XE2;									/*命令*/
    buf[data_cnt++] = result;									/*解密结果*/

    crc_res = CRC16_Cal( buf + 3, buf[2] );

    buf[data_cnt++] = ( uint8_t )( crc_res >> 8 );
    buf[data_cnt++] = ( uint8_t )( crc_res >> 0 );

    /*发送数据*/
//    osSemaphoreAcquire( Comm_SemaphoresHandle, osWaitForever );
//    memcpy( comm_tx_buf, buf, data_cnt );
//    Comm_Transmit_Dma( comm_tx_buf, data_cnt );
//    osSemaphoreRelease( Comm_SemaphoresHandle );

}


/**
 * @brief			擦除FLASH应答指令0XE3
 * @param			擦除FLASH结果
 * @retval
 */
void Report_Erase_Result( uint8_t result )
{
    uint8_t buf[20] = {0};									/*数据缓冲区*/
    uint8_t data_cnt = 0;										/*数据个数*/
    uint16_t crc_res = 0;

    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_1;			/*帧头*/
    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_2;			/*帧头*/
    buf[data_cnt++] = 0x03;									/*数据长度*/
    buf[data_cnt++] = 0X02;									/*模块索引*/
    buf[data_cnt++] = 0XE3;									/*命令*/
    buf[data_cnt++] = result;									/*擦除FLASH结果*/

    crc_res = CRC16_Cal( buf + 3, buf[2] );

    buf[data_cnt++] = ( uint8_t )( crc_res >> 8 );
    buf[data_cnt++] = ( uint8_t )( crc_res >> 0 );

    /*发送数据*/
//    osSemaphoreAcquire( Comm_SemaphoresHandle, osWaitForever );
//    memcpy( comm_tx_buf, buf, data_cnt );
//    Comm_Transmit_Dma( comm_tx_buf, data_cnt );
//    osSemaphoreRelease( Comm_SemaphoresHandle );
}


/**
 * @brief			反馈接收数据状态0XE4
 * @param			固件包序列号
 * @param			接收数据结果
 * @retval
 */
void Report_RecData_Response( uint16_t block_num, uint8_t result )
{
    uint8_t buf[20] = {0};									/*数据缓冲区*/
    uint8_t data_cnt = 0;										/*数据个数*/
    uint16_t crc_res = 0;

    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_1;			/*帧头*/
    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_2;			/*帧头*/
    buf[data_cnt++] = 0x05;									/*数据长度*/
    buf[data_cnt++] = 0X02;									/*模块索引*/
    buf[data_cnt++] = 0XE4;									/*命令*/
    buf[data_cnt++] = ( uint8_t )( block_num >> 8 );				/*数据包序号*/
    buf[data_cnt++] = ( uint8_t )( block_num );					/*数据包序号*/
    buf[data_cnt++] = result;									/*接收结果/写FLASH结果*/

    crc_res = CRC16_Cal( buf + 3, buf[2] );

    buf[data_cnt++] = ( uint8_t )( crc_res >> 8 );
    buf[data_cnt++] = ( uint8_t )( crc_res >> 0 );

    /*发送数据*/
//    osSemaphoreAcquire( Comm_SemaphoresHandle, osWaitForever );
//    memcpy( comm_tx_buf, buf, data_cnt );
//    Comm_Transmit_Dma( comm_tx_buf, data_cnt );
//    osSemaphoreRelease( Comm_SemaphoresHandle );

}


/**
 * @brief			反馈数据累加校验和结果0XE5
 * @param
 * @param
 * @retval
 */
void Report_Sum_Check_Result( uint8_t result )
{
    uint8_t buf[20] = {0};									/*数据缓冲区*/
    uint8_t data_cnt = 0;										/*数据个数*/
    uint16_t crc_res = 0;

    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_1;			/*帧头*/
    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_2;			/*帧头*/
    buf[data_cnt++] = 0x03;									/*数据长度*/
    buf[data_cnt++] = 0X02;									/*模块索引*/
    buf[data_cnt++] = 0XE5;									/*命令*/
    buf[data_cnt++] = result;									/*擦除FLASH结果*/

    crc_res = CRC16_Cal( buf + 3, buf[2] );

    buf[data_cnt++] = ( uint8_t )( crc_res >> 8 );
    buf[data_cnt++] = ( uint8_t )( crc_res >> 0 );

    /*发送数据*/
//    osSemaphoreAcquire( Comm_SemaphoresHandle, osWaitForever );
//    memcpy( comm_tx_buf, buf, data_cnt );
//    Comm_Transmit_Dma( comm_tx_buf, data_cnt );
//    osSemaphoreRelease( Comm_SemaphoresHandle );

}


/**
 * @brief			反馈数据累加校验和结果0XE6
 * @param
 * @param
 * @retval
 */
void Report_Iap_Sucess( void )
{
    uint8_t buf[20] = {0};									/*数据缓冲区*/
    uint8_t data_cnt = 0;										/*数据个数*/
    uint16_t crc_res = 0;

    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_1;			/*帧头*/
    buf[data_cnt++] = IAP_FRAME_UPSTRAEM_HEADER_2;			/*帧头*/
    buf[data_cnt++] = 0x02;									/*数据长度*/
    buf[data_cnt++] = 0X02;									/*模块索引*/
    buf[data_cnt++] = 0XE6;									/*命令*/

    crc_res = CRC16_Cal( buf + 3, buf[2] );

    buf[data_cnt++] = ( uint8_t )( crc_res >> 8 );
    buf[data_cnt++] = ( uint8_t )( crc_res >> 0 );

    /*发送数据*/
//    osSemaphoreAcquire( Comm_SemaphoresHandle, osWaitForever );
//    memcpy( comm_tx_buf, buf, data_cnt );
//    Comm_Transmit_Dma( comm_tx_buf, data_cnt );
//    osSemaphoreRelease( Comm_SemaphoresHandle );

}

