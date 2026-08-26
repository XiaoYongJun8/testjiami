/**
  ==============================================================================
  * @file    comm.c
  * @author  麦豆健康
  * @brief   串口通讯
  *
  ==============================================================================
*/

#include "comm.h"
#include "stddef.h"
#include "cmsis_os.h"


uint8_t usart0_dma_buf[BUFFER_CNT];			/*串口接收区*/
uint8_t usart1_dma_buf[BUFFER_CNT];			/*串口接收区*/


extern osMessageQueueId_t Comm_QueneHandle;
extern osMessageQueueId_t Debug_QueneHandle;

/**
 * @brief			初始化通信接口,启用DMA+空闲中断处理数据
 * @brief			串口0的接收DMA挂载在DMA0的通道4，发送DMA挂载在DMA0的通道3
 * @param
 * @retval
 */

void Comm_Init( void )
{
    dma_parameter_struct dma_init_struct;
    /****************************************************************************/
    nvic_irq_enable( USART0_IRQn, 5, 0 );
    nvic_irq_enable( USART1_IRQn, 5, 0 );													/*配置串口0中断优先级,FreeRtos管理下，最高的优先级为5*/
    /****************************************************************************/
    rcu_periph_clock_enable( RCU_DMA0 );													/*使能串口0时钟*/
    rcu_periph_clock_enable( RCU_GPIOA );
    rcu_periph_clock_enable( RCU_USART0 );
    rcu_periph_clock_enable( RCU_USART1 );
    /****************************************************************************/
    dma_deinit( DMA0, DMA_CH4 );															/*串口0的接收通道挂在DMA0的CH4*/
    dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;
    dma_init_struct.memory_addr = ( uint32_t )usart0_dma_buf;
    dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
    dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
    dma_init_struct.number = BUFFER_CNT;
    dma_init_struct.periph_addr = ( ( uint32_t )&USART_DATA( USART0 ) );
    dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
    dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
    dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
    dma_init( DMA0, DMA_CH4, &dma_init_struct );
    dma_circulation_disable( DMA0, DMA_CH4 );
    dma_channel_enable( DMA0, DMA_CH4 );

    dma_deinit( DMA0, DMA_CH5 );															/*串口1的接收通道挂在DMA0的CH5*/
    dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;
    dma_init_struct.memory_addr = ( uint32_t )usart1_dma_buf;
    dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
    dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
    dma_init_struct.number = BUFFER_CNT;
    dma_init_struct.periph_addr = ( ( uint32_t )&USART_DATA( USART1 ) );
    dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
    dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
    dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
    dma_init( DMA0, DMA_CH5, &dma_init_struct );
    dma_circulation_disable( DMA0, DMA_CH5 );
    dma_channel_enable( DMA0, DMA_CH5 );
    /****************************************************************************/
    gpio_init( GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9 );
    gpio_init( GPIOA, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_10 );

    gpio_init( GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_2 );
    gpio_init( GPIOA, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_3 );
    /****************************************************************************/
    usart_deinit( USART0 );																/*配置串口1的收发功能*/
    usart_baudrate_set( USART0, COMM_BAUDRATE );
    usart_receive_config( USART0, USART_RECEIVE_ENABLE );
    usart_transmit_config( USART0, USART_TRANSMIT_ENABLE );
    usart_dma_receive_config( USART0, USART_RECEIVE_DMA_ENABLE );

    usart_deinit( USART1 );																/*配置串口1的收发功能*/
    usart_baudrate_set( USART1, COMM_BAUDRATE );
    usart_receive_config( USART1, USART_RECEIVE_ENABLE );
    usart_transmit_config( USART1, USART_TRANSMIT_ENABLE );
    usart_dma_receive_config( USART1, USART_RECEIVE_DMA_ENABLE );

    usart_enable( USART0 );
    usart_enable( USART1 );
    /****************************************************************************/
    usart_interrupt_enable( USART0, USART_INT_IDLE );										/*使能串口空闲中断*/
    usart_interrupt_enable( USART1, USART_INT_IDLE );										/*使能串口空闲中断*/
}


/**
 * @brief			串口0发送数据
 * @param			待发送的数据地址
 * @param			待发送的数据长度
 * @retval
 */
void Usart0_Tx_Data( uint8_t *buf, uint16_t  length  )
{
    for( uint16_t i = 0; i < length; i++ )
    {
        while( RESET == usart_flag_get( USART0, USART_FLAG_TBE ) );
        usart_data_transmit( USART0, ( uint8_t )buf[i] );
    }
    while( RESET == usart_flag_get( USART0, USART_FLAG_TC ) );
}


/**
 * @brief			串口1发送数据
 * @param			待发送的数据地址
 * @param			待发送的数据长度
 * @retval
 */
void Usart1_Tx_Data( uint8_t *buf, uint16_t  length  )
{
    for( uint16_t i = 0; i < length; i++ )
    {
        while( RESET == usart_flag_get( USART1, USART_FLAG_TBE ) );
        usart_data_transmit( USART1, ( uint8_t )buf[i] );
    }
    while( RESET == usart_flag_get( USART1, USART_FLAG_TC ) );
}


/**
 * @brief			串口0中断处理函数
 * @param
 * @retval
 */
void USART0_IRQHandler( void )
{
//    uint8_t rx_count = 0;
    if( RESET != usart_interrupt_flag_get( USART0, USART_INT_FLAG_IDLE ) )				/*产生空闲中断*/
    {
        osMessageQueuePut( Debug_QueneHandle, usart0_dma_buf, 1, 0 );						/*推送给任务处理数据*/
        usart_data_receive( USART0 );													/*清除接收标志*/
//        rx_count = RX_DMA_BUF_CNT - (dma_transfer_number_get(DMA0, DMA_CH5));			/*获取接收到的数据长度*/
        dma_channel_disable( DMA0, DMA_CH4 );											/*重新配置，等待新的一轮数据*/
        dma_transfer_number_config( DMA0, DMA_CH4, BUFFER_CNT );
        dma_channel_enable( DMA0, DMA_CH4 );
    }
}


/**
 * @brief			串口1中断处理函数
 * @param
 * @retval
 */
void USART1_IRQHandler( void )
{
//    uint8_t rx_count = 0;
    if( RESET != usart_interrupt_flag_get( USART1, USART_INT_FLAG_IDLE ) )				/*产生空闲中断*/
    {
        osMessageQueuePut( Comm_QueneHandle, usart1_dma_buf, 1, 0 );						/*推送给任务处理数据*/
        usart_data_receive( USART1 );													/*清除接收标志*/
//        rx_count = RX_DMA_BUF_CNT - (dma_transfer_number_get(DMA0, DMA_CH5));			/*获取接收到的数据长度*/
        dma_channel_disable( DMA0, DMA_CH5 );											/*重新配置，等待新的一轮数据*/
        dma_transfer_number_config( DMA0, DMA_CH5, BUFFER_CNT );
        dma_channel_enable( DMA0, DMA_CH5 );
    }
}



