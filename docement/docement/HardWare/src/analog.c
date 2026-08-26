/**
  ==============================================================================
  * @file    analog.c
  * @author  麦豆健康
  * @brief   模拟量ADC数据处理
  *
  ==============================================================================
*/

#include "analog.h"


static uint16_t adc_value[ADC_CHANNEL_NUM];		/*ADC DMA转换缓存,为单次缓存*/

#define ADC_CHANNEL1_CLK		RCU_GPIOA			/*ADC通道1时钟*/
#define ADC_CHANNEL1_PORT		GPIOA				/*ADC通道1端口*/
#define ADC_CHANNEL1_PIN		GPIO_PIN_0			/*ADC通道1引脚号*/

#define ADC_CHANNEL2_CLK		RCU_GPIOA			/*ADC通道2时钟*/
#define ADC_CHANNEL2_PORT		GPIOA				/*ADC通道2端口*/
#define ADC_CHANNEL2_PIN		GPIO_PIN_1			/*ADC通道2引脚号*/

#define ADC_CHANNEL3_CLK		RCU_GPIOA			/*ADC通道3时钟*/
#define ADC_CHANNEL3_PORT		GPIOA				/*ADC通道3端口*/
#define ADC_CHANNEL3_PIN		GPIO_PIN_4			/*ADC通道3引脚号*/

#define ADC_CHANNEL4_CLK		RCU_GPIOA			/*ADC通道4时钟*/
#define ADC_CHANNEL4_PORT		GPIOA				/*ADC通道4端口*/
#define ADC_CHANNEL4_PIN		GPIO_PIN_6			/*ADC通道4引脚号*/

#define ADC_CHANNEL5_CLK		RCU_GPIOA			/*ADC通道5时钟*/
#define ADC_CHANNEL5_PORT		GPIOA				/*ADC通道5端口*/
#define ADC_CHANNEL5_PIN		GPIO_PIN_7			/*ADC通道5引脚号*/

#define ADC_CHANNEL6_CLK		RCU_GPIOB			/*ADC通道6时钟*/
#define ADC_CHANNEL6_PORT		GPIOB				/*ADC通道6端口*/
#define ADC_CHANNEL6_PIN		GPIO_PIN_0			/*ADC通道6引脚号*/

#define ADC_CHANNEL7_CLK		RCU_GPIOB			/*ADC通道7时钟*/
#define ADC_CHANNEL7_PORT		GPIOB				/*ADC通道7端口*/
#define ADC_CHANNEL7_PIN		GPIO_PIN_1			/*ADC通道7引脚号*/

/**
 * @brief			GD片上ADC外设初始化，以DMA模式运行
 * @param
 * @retval
 */
void GD_ADC_Init( void )
{
    /****************************************************************/
    /*配置时钟*/
    rcu_periph_clock_enable( ADC_CHANNEL1_CLK );
    rcu_periph_clock_enable( ADC_CHANNEL2_CLK );
    rcu_periph_clock_enable( ADC_CHANNEL3_CLK );
    rcu_periph_clock_enable( ADC_CHANNEL4_CLK );
    rcu_periph_clock_enable( ADC_CHANNEL5_CLK );
    rcu_periph_clock_enable( ADC_CHANNEL6_CLK );
    rcu_periph_clock_enable( ADC_CHANNEL7_CLK );

    rcu_periph_clock_enable( RCU_ADC0 );
    rcu_periph_clock_enable( RCU_DMA0 );

    rcu_adc_clock_config( RCU_CKADC_CKAPB2_DIV6 );
    /****************************************************************/
    /*配置引脚*/
    gpio_init( ADC_CHANNEL1_PORT, GPIO_MODE_AIN, GPIO_OSPEED_10MHZ, ADC_CHANNEL1_PIN );
    gpio_init( ADC_CHANNEL2_PORT, GPIO_MODE_AIN, GPIO_OSPEED_10MHZ, ADC_CHANNEL2_PIN );
    gpio_init( ADC_CHANNEL3_PORT, GPIO_MODE_AIN, GPIO_OSPEED_10MHZ, ADC_CHANNEL3_PIN );
    gpio_init( ADC_CHANNEL4_PORT, GPIO_MODE_AIN, GPIO_OSPEED_10MHZ, ADC_CHANNEL4_PIN );
    gpio_init( ADC_CHANNEL5_PORT, GPIO_MODE_AIN, GPIO_OSPEED_10MHZ, ADC_CHANNEL5_PIN );
    gpio_init( ADC_CHANNEL6_PORT, GPIO_MODE_AIN, GPIO_OSPEED_10MHZ, ADC_CHANNEL6_PIN );
    gpio_init( ADC_CHANNEL7_PORT, GPIO_MODE_AIN, GPIO_OSPEED_10MHZ, ADC_CHANNEL7_PIN );
    /****************************************************************/
    /*配置DMA*/
    dma_parameter_struct dma_data_parameter;

    dma_deinit( DMA0, DMA_CH0 );

    dma_data_parameter.periph_addr  = ( uint32_t )( &ADC_RDATA( ADC0 ) );
    dma_data_parameter.periph_inc   = DMA_PERIPH_INCREASE_DISABLE;
    dma_data_parameter.memory_addr  = ( uint32_t )( &adc_value );						/*DMA转换缓存*/
    dma_data_parameter.memory_inc   = DMA_MEMORY_INCREASE_ENABLE;
    dma_data_parameter.periph_width = DMA_PERIPHERAL_WIDTH_16BIT;
    dma_data_parameter.memory_width = DMA_MEMORY_WIDTH_16BIT;
    dma_data_parameter.direction    = DMA_PERIPHERAL_TO_MEMORY;
    dma_data_parameter.number       = ADC_CHANNEL_NUM;
    dma_data_parameter.priority     = DMA_PRIORITY_HIGH;
    dma_init( DMA0, DMA_CH0, &dma_data_parameter );

    dma_circulation_enable( DMA0, DMA_CH0 );

    dma_channel_enable( DMA0, DMA_CH0 );
    /****************************************************************/
    /*配置ADC通道*/
    adc_mode_config( ADC_MODE_FREE );
    adc_resolution_config( ADC0, ADC_RESOLUTION_12B );									/*ADC转换设置为为12bit*/
    adc_special_function_config( ADC0, ADC_CONTINUOUS_MODE, ENABLE );
    adc_special_function_config( ADC0, ADC_SCAN_MODE, ENABLE );
    adc_data_alignment_config( ADC0, ADC_DATAALIGN_RIGHT );

    adc_channel_length_config( ADC0, ADC_REGULAR_CHANNEL, ADC_CHANNEL_NUM );			/*配置ADC转换通道数*/

    adc_regular_channel_config( ADC0, 0, ADC_CHANNEL_0, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 1, ADC_CHANNEL_1, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 2, ADC_CHANNEL_4, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 3, ADC_CHANNEL_6, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 4, ADC_CHANNEL_7, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 5, ADC_CHANNEL_8, ADC_SAMPLETIME_55POINT5 );
    adc_regular_channel_config( ADC0, 6, ADC_CHANNEL_9, ADC_SAMPLETIME_55POINT5 );

    adc_regular_channel_config( ADC0, 7, ADC_CHANNEL_16, ADC_SAMPLETIME_55POINT5 );	/*GD芯片内部温度传感器通道*/
    adc_regular_channel_config( ADC0, 8, ADC_CHANNEL_17, ADC_SAMPLETIME_55POINT5 );	/*GD芯片内部VREF通道*/
    /****************************************************************/
    /*配置ADC为软件启动*/

    adc_external_trigger_source_config( ADC0, ADC_REGULAR_CHANNEL, ADC0_1_2_EXTTRIG_REGULAR_NONE );
    adc_external_trigger_config( ADC0, ADC_REGULAR_CHANNEL, ENABLE );

    adc_tempsensor_vrefint_enable();												/*使能内部温度传感器和内部VREF通道*/

    adc_dma_mode_enable( ADC0 );
    adc_enable( ADC0 );

    adc_calibration_enable( ADC0 );

    adc_software_trigger_enable( ADC0, ADC_REGULAR_CHANNEL );
}



/**
 * @brief			获取ADC DMA转换序列原始值
 * @param
 * @retval
 */
uint16_t Get_Adc_Value( uint8_t channel )
{
    if( channel > ( ADC_CHANNEL_NUM - 1 ) )		/*防止数组越界*/
    {
        return 0;
    }
    return adc_value[channel];
}
