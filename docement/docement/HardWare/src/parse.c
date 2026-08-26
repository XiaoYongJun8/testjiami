/**
  ==============================================================================
  * @file    parse.c
  * @author  麦豆健康
  * @brief   协议帧解析
  *
  ==============================================================================
*/

#include "parse.h"
#include "debug.h"
#include "crc.h"
#include "random.h"
#include "comm.h"
#include "cmsis_os.h"
#include "string.h"
#include "cryption.h"
#include "flash.h"
#include "soft_reset.h"
#include "temperature.h"
#include "at24c02.h"
#include "iap.h"
#include "dac.h"


/**
 * @brief			通信接口数据解析
 * @param			待解析的数据地址
 * @retval
 */
void Data_Frame_Parse( uint8_t *buf )
{
    uint16_t crc_res = 0;					/*CRC16校验结果*/
    uint16_t ntc_adc = 0;					/*NRF52832下发的NTC_ADC原始值*/
    uint8_t	i = 0;							/*临时值*/
    uint8_t eeprom_block_num = 0;			/*EEPROM操作的块号,8个字节一块*/
    uint8_t eeprom_buf[8];					/*EEPROM操作的缓冲区,8个字节一块*/

    uint16_t pulse_count = 0;				/*丛内脉冲个数*/
    uint16_t pulse_frequency = 0;			/*丛内脉冲频率*/
    uint8_t  crowd_interval = 0;			/*丛间间隔*/
    uint8_t  block_interval = 0;			/*块间间隔*/
    uint16_t dac_value = 0;					/*强度DAC值*/
    uint8_t  dac_level = 0;					/*强度档位值*/

    uint8_t rise_time = 0;					/*丛内爬升时间*/
    uint8_t fall_time = 0;					/*丛内缓降时间*/
    uint8_t key_tips[3] = {1, 100, 100};	/*按键提示*/

    if( ( ( CMD_FRAME_DOWNSTRAEM_HEADER_1 == buf[0] ) && ( CMD_FRAME_DOWNSTRAEM_HEADER_2 == buf[1] ) ) \
            || ( ( IAP_FRAME_DOWNSTRAEM_HEADER_1 == buf[0] ) && ( IAP_FRAME_DOWNSTRAEM_HEADER_2 == buf[1] ) ) )		/*固件升级命令帧头*/
    {
        crc_res = CRC16_Cal( buf + 3, buf[2] );
        if( crc_res != ( ( ( uint16_t )buf[buf[2] + 3] << 8 ) | ( ( ( uint16_t )buf[buf[2] + 4] << 0 ) ) ) )		/*CRC校验不正确，直接返回*/
        {
            return ;
        }

        switch( buf[4] )													/*指令位*/
        {
            /*******************************************************************************************************************************/
            /*******************************************************************************************************************************/
            case 0X03:																								/*查询设备状态*/
                Report_Device_State( &device_p, &magnetism_operation_p );
                break;

            case 0X05:																								/*读EEPROM数据*/
                eeprom_block_num = buf[5];
                AT24C02_Read( eeprom_block_num * 8, eeprom_buf, 8 );												/*按8个字节操作*/
                Report_Eeprom_Data( eeprom_block_num, eeprom_buf );													/*上报读取的数据*/
                break;

            case 0X06:																								/*写EEPROM数据*/
                eeprom_block_num = buf[5];
                memcpy( eeprom_buf, buf + 6, 8 );																	/*协议规定一次操作8个字节*/
                AT24C02_Write( eeprom_block_num * 8, eeprom_buf, 8 );
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X06 );
                break;

            case 0X10:																								/*丛内脉冲个数*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    pulse_count = ( ( uint16_t )( buf[5 + i * 2] ) << 8 | ( uint16_t )( buf[6 + i * 2] ) );
                    if( pulse_count != 0 )
                    {
                        magnetism_dummy_p.block_wave.crowd[i].pulse_count =  pulse_count;							/*把脉冲个数赋值给对应的丛*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X10 );
                break;

            case 0X11:																								/*丛内脉冲频率*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    pulse_frequency = ( ( uint16_t )( buf[5 + i * 2] ) << 8 | ( uint16_t )( buf[6 + i * 2] ) );
                    if( pulse_frequency != 0 )
                    {
                        magnetism_dummy_p.block_wave.crowd[i].pulse_frequency =  pulse_frequency * 0.1f;			/*把脉冲频率赋值给对应的丛，单位为0.1HZ*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X11 );
                break;

            case 0X12:																								/*丛内间隔*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    crowd_interval = buf[5 + i];
                    if( crowd_interval != 0 )
                    {
                        magnetism_dummy_p.block_wave.crowd[i].crowd_interval =  crowd_interval * 0.1f;				/*把丛内间隔赋值给对应的丛，单位为0.1S*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X12 );
                break;

            case 0X13:																								/*块间间隔*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    block_interval = buf[5 + i];
                    if( block_interval != 0 )
                    {
                        magnetism_dummy_p.block_interval =  block_interval * 0.1f;									/*把块间间隔赋值给对应的丛，单位为0.1S*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X13 );
                break;

            case 0X14:																								/*以DAC源数据控制丛强度*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    dac_value = ( ( uint16_t )( buf[5 + i * 2] ) << 8 | ( uint16_t )( buf[6 + i * 2] ) );
                    if( dac_value != 0 )
                    {
                        magnetism_dummy_p.block_wave.crowd[i].pulse_intensity =  dac_value;							/*把脉冲强度赋值给对应的丛*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X14 );
                break;

            case 0X15:																								/*以档位控制强度*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    dac_level = buf[5 + i];
                    if( dac_level != 0 )
                    {
                        magnetism_dummy_p.block_wave.crowd[i].pulse_intensity =  magnetism_level_dac[dac_level];	/*把块间间隔赋值给对应的丛，单位为0.1S*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X15 );
                break;

            case 0X16:																								/*丛强度爬升时间*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    rise_time = buf[5 + i];
                    if( rise_time != 0 )
                    {
                        magnetism_dummy_p.block_wave.crowd[i].rise_time =  rise_time * 0.1f;						/*把上升时间赋值给对应的丛，单位为0.1S*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X16 );
                break;

            case 0X17:																								/*丛强度缓降时间*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    rise_time = buf[5 + i];
                    if( fall_time != 0 )
                    {
                        magnetism_dummy_p.block_wave.crowd[i].fall_time =  fall_time * 0.1f;						/*把缓降时间隔赋值给对应的丛，单位为0.1S*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X17 );
                break;


            case 0X18:																								/*开始或者停止*/
                if( 0X01 == buf[5] )																				/*开始指令*/
                {

                }
                else if( 0X00 == buf[5] )																			/*停止指令*/
                {

                }
                magnetism_dummy_p.work_mode = buf[6];																/*磁疗工作模式*/
                magnetism_dummy_p.block_count = ( ( uint16_t )( buf[7] ) << 8 ) | ( ( uint16_t )( buf[8] ) );		/*磁疗块数量*/
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X18 );
                break;

            case 0XD0:
                for( i = 0; i < 2; i++ )																			/*NRF52832下发2个温度原始值+1个红外对射检测结果*/
                {
                    ntc_adc = ( ( uint16_t )( buf[5 + i * 2] ) << 8 | ( uint16_t )( buf[6 + i * 2] ) );
                    device_p.temperature[i] = NRF_Ntc_Temperature_Get( ntc_adc );
                }
                device_p.person_exist = buf[9];

                break;

            case 0XD1:																								/*NRF52832下发的按键状态*/
                if( ( 0x01 == buf[5] ) || ( 0x01 == buf[6] ) || ( 0x01 == buf[7] ) || ( 0x01 == buf[8] ) )
                {
                    osMessageQueuePut( Buzzer_QueneHandle, key_tips, 1, 0 );
                    if( 0x01 == buf[5] )
                    {
                        Debug_Printf( "start/stop\r\n" );
                        if( device_p.work_state == WORK_STATE_RUN )
                        {
                            device_p.work_state = WORK_STATE_IDLE;
                            Magnetism_Prepare_Stop();
                        }
                        else
                        {
                            device_p.work_state = WORK_STATE_RUN;
                            Magnetism_Start();
                        }
                    }
                    else if( 0x01 == buf[6] )
                    {
                        Debug_Printf( "mode select\r\n" );
                    }
                    else if( 0x01 == buf[7] )
                    {
                        Debug_Printf( "intensity increase\r\n" );
                    }
                    else if( 0x01 == buf[8] )
                    {
                        Debug_Printf( "intensity decrease\r\n" );
                    }
                    Report_Simple_Ack( DEVICE_MODULE_INDEX, 0XD1 );
                }
                break;

            /*******************************************************************************************************************************/
            /*******************************************************************************************************************************/
            /*******************************************************************************************************************************/
            /*******************************************************************************************************************************/
            case 0XE0:		/*升级指令握手*/
            case 0XE1:		/*升级指令解密*/
            case 0XE2:		/*升级指令解密验证*/
            case 0XE3:		/*升级指令擦除*/
            case 0XE4:		/*升级指令下发数据包*/
            case 0XE5:		/*升级指令下发完成*/
            case 0XE6:		/*升级指令成功*/
                Iap_Frame_Parse( buf, &iap_p, &bootloader_iap );
                break;
        }
    }
}

/************************************************************************************************************************************************************************/

/**
 * @brief			读取固件版本信息(命令:0x00)
 * @param
 * @retval
 */
void Report_Version( void )
{


}


/**
 * @brief			设备复位(命令:0x01)
 * @param
 * @retval
 */
void Report_Reset( void )
{


}


/**
 * @brief			无需回复数据的应答
 * @param			模块索引号
 * @param			功能码
 * @retval
 */
void Report_Firmwar_Version( device_s *dev )
{
    uint8_t		buf[30] = {0X00};													/*数据缓冲区*/
    uint8_t		data_cnt = 0;															/*数据个数*/
    uint16_t	crc_res = 0;															/*CRC校验值*/

    buf[data_cnt++] = CMD_FRAME_UPSTRAEM_HEADER_1;										/*帧头*/
    buf[data_cnt++] = CMD_FRAME_UPSTRAEM_HEADER_2;										/*帧头*/
    buf[data_cnt++] = 0X02;															/*数据长度*/

    crc_res = CRC16_Cal( buf + 3, buf[2] );

    buf[data_cnt++] = ( uint8_t )( crc_res >> 8 );										/*CRC16校验*/
    buf[data_cnt++] = ( uint8_t )( crc_res );											/*CRC16校验*/

    /*发送数据*/
//    osSemaphoreAcquire( Comm_SemaphoresHandle, osWaitForever );
//    memcpy( comm_tx_buf, buf, data_cnt );
//    Comm_Transmit_Dma( comm_tx_buf, data_cnt );
//    osSemaphoreRelease( Comm_SemaphoresHandle );
}


/**
 * @brief			无需回复数据的应答
 * @param			模块索引号
 * @param			功能码
 * @retval
 */
void Report_Simple_Ack( uint8_t module_index, uint8_t function_code )
{
    uint8_t		buf[30] = {0X00};														/*数据缓冲区*/
    uint8_t		data_cnt = 0;															/*数据个数*/
    uint16_t	crc_res = 0;															/*CRC校验值*/

    buf[data_cnt++] = CMD_FRAME_UPSTRAEM_HEADER_1;										/*帧头*/
    buf[data_cnt++] = CMD_FRAME_UPSTRAEM_HEADER_2;										/*帧头*/
    buf[data_cnt++] = 0X02;																/*数据长度*/
    buf[data_cnt++] = module_index;														/*单片机索引*/
    buf[data_cnt++] = function_code;													/*功能码*/

    crc_res = CRC16_Cal( buf + 3, buf[2] );

    buf[data_cnt++] = ( uint8_t )( crc_res >> 8 );										/*CRC16校验*/
    buf[data_cnt++] = ( uint8_t )( crc_res );											/*CRC16校验*/

    /*发送数据*/
    osSemaphoreAcquire( Comm_SemaphoresHandle, osWaitForever );
    Usart1_Tx_Data( buf, data_cnt );
    osSemaphoreRelease( Comm_SemaphoresHandle );
}


/**
 * @brief			上报状态0X03
 * @param			设备参数结构体
 * @param			磁疗参数结构体
 * @retval
 */
void Report_Device_State( device_s *dev, mag_block_s *mag )
{
    uint8_t		buf[30] = {0X00};													/*数据缓冲区*/
    uint8_t		data_cnt = 0;															/*数据个数*/
    uint16_t	crc_res = 0;															/*CRC校验值*/

    buf[data_cnt++] = CMD_FRAME_UPSTRAEM_HEADER_1;										/*帧头*/
    buf[data_cnt++] = CMD_FRAME_UPSTRAEM_HEADER_2;										/*帧头*/
    buf[data_cnt++] = 0X11;															/*数据长度*/
    buf[data_cnt++] = 0X02;															/*单片机索引*/
    buf[data_cnt++] = 0X03;															/*功能码*/

    buf[data_cnt++] = 0x00;															/*VO电压值*/
    buf[data_cnt++] = 0x00;															/*VO电压值*/

    buf[data_cnt++] = 0x00;															/*VCAP电压值*/
    buf[data_cnt++] = 0x00;															/*VCAP电压值*/

    buf[data_cnt++] = dev->temperature[0];											/*温度值*/
    buf[data_cnt++] = dev->temperature[1];											/*温度值*/
    buf[data_cnt++] = dev->temperature[2];											/*温度值*/
    buf[data_cnt++] = dev->temperature[3];											/*温度值*/

    buf[data_cnt++] = dev->work_state;												/*工作状态*/
    buf[data_cnt++] = ( uint8_t )( ( mag->block_count - mag->block_accumulator ) >> 8 );	/*剩余的块数量设定的块数量减去已执行的块数量*/
    buf[data_cnt++] = ( uint8_t )( mag->block_count - mag->block_accumulator );	    	/*剩余的块数量设定的块数量减去已执行的块数量*/

    buf[data_cnt++] = dev->person_exist;											/*人是否在位*/

    crc_res = CRC16_Cal( buf + 3, buf[2] );

    buf[data_cnt++] = ( uint8_t )( crc_res >> 8 );										/*CRC16校验*/
    buf[data_cnt++] = ( uint8_t )( crc_res );											/*CRC16校验*/

    /*发送数据*/
//    osSemaphoreAcquire( Comm_SemaphoresHandle, osWaitForever );
//    memcpy( comm_tx_buf, buf, data_cnt );
//    Comm_Transmit_Dma( comm_tx_buf, data_cnt );
//    osSemaphoreRelease( Comm_SemaphoresHandle );
}


/**
 * @brief			上报EEPROM数据0X05
 * @param			EEPROM块号
 * @param			EEPROM块号位置的实际数据缓冲区
 * @retval
 */
void Report_Eeprom_Data( uint8_t block_num, uint8_t *data )
{
    uint8_t		buf[30] = {0X00};													/*数据缓冲区*/
    uint8_t		data_cnt = 0;															/*数据个数*/
    uint16_t	crc_res = 0;															/*CRC校验值*/
    uint8_t		i = 0;																/*临时变量*/

    buf[data_cnt++] = CMD_FRAME_UPSTRAEM_HEADER_1;										/*帧头*/
    buf[data_cnt++] = CMD_FRAME_UPSTRAEM_HEADER_2;										/*帧头*/
    buf[data_cnt++] = 0X0C;															/*数据长度*/
    buf[data_cnt++] = 0X02;															/*单片机索引*/
    buf[data_cnt++] = 0X05;															/*功能码*/

    buf[data_cnt++] = block_num;													/*EEPROM的块号*/

    for( i = 0; i < 8; i++ )	/*读写一次操作8个数据*/
    {
        buf[data_cnt++] = data[i];													/*复制数据*/
    }

    buf[data_cnt++] = 0XFF;															/*预留占位*/

    crc_res = CRC16_Cal( buf + 3, buf[2] );

    buf[data_cnt++] = ( uint8_t )( crc_res >> 8 );										/*CRC16校验*/
    buf[data_cnt++] = ( uint8_t )( crc_res );											/*CRC16校验*/

    /*发送数据*/
//    osSemaphoreAcquire( Comm_SemaphoresHandle, osWaitForever );
//    memcpy( comm_tx_buf, buf, data_cnt );
//    Comm_Transmit_Dma( comm_tx_buf, data_cnt );
//    osSemaphoreRelease( Comm_SemaphoresHandle );
}


/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/
/******************************************************************************************************************************************************************/

/**
 * @brief			通信接口数据解析
 * @param			待解析的数据地址
 * @retval
 */
void Debug_Data_Frame_Parse( uint8_t *buf )
{
    uint16_t crc_res = 0;					/*CRC16校验结果*/
//    uint16_t ntc_adc = 0;					/*NRF52832下发的NTC_ADC原始值*/
    uint8_t	i = 0;							/*临时值*/
//    uint8_t eeprom_block_num = 0;			/*EEPROM操作的块号,8个字节一块*/
//    uint8_t eeprom_buf[8];					/*EEPROM操作的缓冲区,8个字节一块*/

    uint16_t pulse_count = 0;				/*丛内脉冲个数*/
    uint16_t pulse_frequency = 0;			/*丛内脉冲频率*/
    uint8_t  crowd_interval = 0;			/*丛间间隔*/
    uint8_t  block_interval = 0;			/*块间间隔*/
    uint16_t dac_value = 0;					/*强度DAC值*/
    uint8_t  dac_level = 0;					/*强度档位值*/

    uint8_t rise_time = 0;					/*丛内爬升时间*/
    uint8_t fall_time = 0;					/*丛内缓降时间*/
    uint8_t key_tips[3] = {1, 100, 100};	/*按键提示*/

    if( ( ( CMD_FRAME_DOWNSTRAEM_HEADER_1 == buf[0] ) && ( CMD_FRAME_DOWNSTRAEM_HEADER_2 == buf[1] ) ) \
            || ( ( IAP_FRAME_DOWNSTRAEM_HEADER_1 == buf[0] ) && ( IAP_FRAME_DOWNSTRAEM_HEADER_2 == buf[1] ) ) )		/*固件升级命令帧头*/
    {
        crc_res = CRC16_Cal( buf + 3, buf[2] );
        if( crc_res != ( ( ( uint16_t )buf[buf[2] + 3] << 8 ) | ( ( ( uint16_t )buf[buf[2] + 4] << 0 ) ) ) )		/*CRC校验不正确，直接返回*/
        {
            return ;
        }
        osMessageQueuePut( Buzzer_QueneHandle, key_tips, 1, 0 );

        switch( buf[4] )													/*指令位*/
        {
            /*******************************************************************************************************************************/
            /*******************************************************************************************************************************/

            case 0X10:																								/*丛内脉冲个数*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    pulse_count = ( ( uint16_t )( buf[5 + i * 2] ) << 8 | ( uint16_t )( buf[6 + i * 2] ) );
                    if( pulse_count != 0 )
                    {
                        magnetism_dummy_p.block_wave.crowd[i].pulse_count =  pulse_count;							/*把脉冲个数赋值给对应的丛*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X10 );
                break;

            case 0X11:																								/*丛内脉冲频率*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    pulse_frequency = ( ( uint16_t )( buf[5 + i * 2] ) << 8 | ( uint16_t )( buf[6 + i * 2] ) );
                    if( pulse_frequency != 0 )
                    {
                        magnetism_dummy_p.block_wave.crowd[i].pulse_frequency =  pulse_frequency * 0.1f;			/*把脉冲频率赋值给对应的丛，单位为0.1HZ*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X11 );
                break;

            case 0X12:																								/*丛内间隔*/
                for( i = 0; i < CROWD_MAX_COUNT - 1; i++ )	/*从数量-1*/
                {
                    crowd_interval = buf[5 + i];
                    if( crowd_interval != 0 )
                    {
                        magnetism_dummy_p.block_wave.crowd[i].crowd_interval =  crowd_interval * 0.1f;				/*把丛内间隔赋值给对应的丛，单位为0.1S*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X12 );
                break;

            case 0X13:																								/*块间间隔*/
//                for( i = 0; i < CROWD_MAX_COUNT; i++ )
//                {
                block_interval = buf[5];
//                    if( block_interval != 0 )
//                    {
                magnetism_dummy_p.block_interval =  block_interval * 0.1f;											/*把块间间隔赋值给对应的丛，单位为0.1S*/
//                    }
//                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
//                    {
//                        break;
//                    }
//                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X13 );
                break;
#if 1
            case 0X14:																								/*以DAC源数据控制丛强度*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    dac_value = ( ( uint16_t )( buf[5 + i * 2] ) << 8 | ( uint16_t )( buf[6 + i * 2] ) );
                    if( dac_value <= 4095 )
                    {
                        if( magnetism_operation_p.mag_out_state == PULSE_IS_SUSPEND )
                        {
                            magnetism_dummy_p.block_wave.crowd[i].pulse_intensity =  dac_value;
                        }
                        else
                        {
//                            magnetism_operation_p.block_wave.crowd[i].pulse_intensity =  dac_value;						/*把脉冲强度赋值给运行参数对应的丛(实际操作值,非中间值)*/
//                            Magnetism_Slope_Cal();

//                            if( magnetism_operation_p.mag_out_state == PULSE_IS_RUNNING )												/*正在脉冲输出*/
//                            {
//                                if( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_accumulator < magnetism_operation_p.slope.rise_tick )			/*强度爬升阶段*/
//                                {
//                                    if( magnetism_operation_p.dac_value <= magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity )
//                                    {
//                                        if( magnetism_operation_p.dac_value < magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity )
//                                        {
//                                            magnetism_operation_p.dac_value += magnetism_operation_p.slope.rise_step;

//                                            if( magnetism_operation_p.dac_value > magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity )
//                                            {
//                                                magnetism_operation_p.dac_value = magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity;	/*限制范围*/
//                                            }

//                                            Dac_Ch1_Output( magnetism_operation_p.dac_value );
//                                        }
//                                    }
//                                }
//                                else if( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_accumulator > \
//                                         magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_count - magnetism_operation_p.slope.fall_tick )			/*强度缓降阶段*/
//                                {
//                                    if( magnetism_operation_p.dac_value >= magnetism_operation_p.slope.fall_step )
//                                    {
//                                        magnetism_operation_p.dac_value -= magnetism_operation_p.slope.fall_step;
//                                        if( magnetism_operation_p.dac_value < 0 )
//                                        {
//                                            magnetism_operation_p.dac_value = 0;
//                                        }
//                                        Dac_Ch1_Output( magnetism_operation_p.dac_value );
//                                    }
//                                }
//                                else
//                                {
//                                    Dac_Ch1_Output( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity );
//                                    magnetism_operation_p.dac_value = magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity;
//                                }
//                            }
//                            else
//                            {

//                            }
                        }
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X14 );
                break;
#endif
            case 0X15:																								/*以档位控制强度*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    dac_level = buf[5 + i];
                    if( dac_level != 0 )
                    {
                        magnetism_dummy_p.block_wave.crowd[i].pulse_intensity =  magnetism_level_dac[dac_level];	/*把块间间隔赋值给对应的丛，单位为0.1S*/
                    }
                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
                    {
                        break;
                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X15 );
                break;
#if 1
            case 0X16:																								/*丛强度爬升时间*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    rise_time = buf[5 + i];
//                    if( rise_time != 0 )
//                    {
                    magnetism_dummy_p.block_wave.crowd[i].rise_time =  rise_time * 0.1f;						/*把上升时间赋值给对应的丛，单位为0.1S*/
//                    }
//                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
//                    {
//                        break;
//                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X16 );
                break;

            case 0X17:																								/*丛强度缓降时间*/
                for( i = 0; i < CROWD_MAX_COUNT; i++ )
                {
                    fall_time = buf[5 + i];
//                    if( fall_time != 0 )
//                    {
                    magnetism_dummy_p.block_wave.crowd[i].fall_time =  fall_time * 0.1f;						/*把缓降时间隔赋值给对应的丛，单位为0.1S*/
//                    }
//                    else																							/*如果遇到0，认为后面所有丛数据都是0，跳出*/
//                    {
//                        break;
//                    }
                }
                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X17 );
                break;
#endif

            case 0X18:																								/*开始或者停止*/

                magnetism_dummy_p.work_mode = buf[6];																/*磁疗工作模式*/
                magnetism_dummy_p.block_count = ( ( uint16_t )( buf[7] ) << 8 ) | ( ( uint16_t )( buf[8] ) );		/*磁疗块数量*/

                if( 0X01 == buf[5] )																				/*开始指令*/
                {
                    device_p.work_state = WORK_STATE_RUN;
                    Magnetism_Start();
                }
                else if( 0X00 == buf[5] )																			/*停止指令*/
                {
                    device_p.work_state = WORK_STATE_IDLE;
                    Magnetism_Prepare_Stop();
                }

                Report_Simple_Ack( DEVICE_MODULE_INDEX, 0X18 );
                break;

            default:
                break;
        }
    }
}





