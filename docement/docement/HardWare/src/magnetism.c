/**
  ==============================================================================
  * @file    magnetism.c
  * @author  麦豆健康
  * @brief   磁控制相关
  *
  ==============================================================================
*/

#include "magnetism.h"
#include "debug.h"
#include "dac.h"
#include "flash.h"
#include "analog.h"
#include "delay.h"
#include "math.h"

#define	MAG_POWER_CTRL_CLK		RCU_GPIOB		/*高压电源控制脚时钟*/
#define MAG_POWER_CTRL_PORT		GPIOB			/*高压电源控制脚端口*/
#define MAG_POWER_CTRL_PIN		GPIO_PIN_14		/*高压电源控制脚引脚号*/

#define	SCR_A_CTRL_CLK			RCU_GPIOB		/*可控硅控制脚时钟*/
#define SCR_A_CTRL_PORT			GPIOB			/*可控硅控制脚端口*/
#define SCR_A_CTRL_PIN			GPIO_PIN_8		/*可控硅控制脚引脚号*/

#define	SCR_B_CTRL_CLK			RCU_GPIOB		/*可控硅控制脚时钟*/
#define SCR_B_CTRL_PORT			GPIOB			/*可控硅控制脚端口*/
#define SCR_B_CTRL_PIN			GPIO_PIN_9		/*可控硅控制脚引脚号*/


__align( 4 )	mag_block_s		magnetism_dummy_p;				/*中间量磁疗参数*/
__align( 4 )	mag_block_s		magnetism_operation_p;			/*真正运行的磁疗参数*/

mag_base_ticks_s mag_base_ticks;
mag_state_enum mag_state = MAG_POWER_ON;


#define	MAGNETISM_TIMER	TIMER1


/*磁疗不同档位对应的DAC原始值*/
const uint16_t magnetism_level_dac[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};


/*磁疗默认参数*/
const mag_block_s default_p =
{
    .block_count = 10000,									/*总的块数*/
    .block_interval = 100 * 0.1f,							/*块间间歇时间*/
    .work_mode = MAG_MODE_MODULATE,							/*工作模式*/
    /*************************************************************************************************************************/
    .block_wave.crowd_count = 10,							/*块内的丛个数*/
    /*************************************************************************************************************************/
    .block_wave.crowd[0].pulse_count = 200,					/*丛内个数*/
    .block_wave.crowd[0].pulse_accumulator = 0,				/*丛内已输出个数累加器*/
    .block_wave.crowd[0].pulse_frequency = 20.0f,			/*丛内脉冲频率*/
    .block_wave.crowd[0].pulse_intensity = 4000,			/*丛内强度*/
    .block_wave.crowd[0].crowd_interval = 30 * 0.1f,		/*丛间间歇时间,当块只有一个丛时,此变量无效*/
    .block_wave.crowd[0].rise_time = 20 * 0.1f,				/*坡的上升时间为30*0.1S=3S*/
    .block_wave.crowd[0].fall_time = 5 * 0.1f,				/*坡的缓降时间为30*0.1S=3S*/

    .block_wave.crowd[1].pulse_count = 500,					/*丛内个数*/
    .block_wave.crowd[1].pulse_accumulator = 0,				/*丛内已输出个数累加器*/
    .block_wave.crowd[1].pulse_frequency = 50.0f,			/*丛内脉冲频率*/
    .block_wave.crowd[1].pulse_intensity = 3000,			/*丛内强度*/
    .block_wave.crowd[1].crowd_interval = 30 * 0.1f,		/*丛间间歇时间,当块只有一个丛时,此变量无效*/
    .block_wave.crowd[1].rise_time = 20 * 0.1f,				/*坡的上升时间为30*0.1S=3S*/
    .block_wave.crowd[1].fall_time = 5 * 0.1f,				/*坡的缓降时间为30*0.1S=3S*/

    .block_wave.crowd[2].pulse_count = 200,					/*丛内个数*/
    .block_wave.crowd[2].pulse_accumulator = 0,				/*丛内已输出个数累加器*/
    .block_wave.crowd[2].pulse_frequency = 20.0f,			/*丛内脉冲频率*/
    .block_wave.crowd[2].pulse_intensity = 2000,			/*丛内强度*/
    .block_wave.crowd[2].crowd_interval = 30 * 0.1f,		/*丛间间歇时间,当块只有一个丛时,此变量无效*/
    .block_wave.crowd[2].rise_time = 20 * 0.1f,				/*坡的上升时间为30*0.1S=3S*/
    .block_wave.crowd[2].fall_time = 5 * 0.1f,				/*坡的缓降时间为30*0.1S=3S*/

    .block_wave.crowd[3].pulse_count = 500,					/*丛内个数*/
    .block_wave.crowd[3].pulse_accumulator = 0,				/*丛内已输出个数累加器*/
    .block_wave.crowd[3].pulse_frequency = 50.0f,			/*丛内脉冲频率*/
    .block_wave.crowd[3].pulse_intensity = 1000,			/*丛内强度*/
    .block_wave.crowd[3].crowd_interval = 30 * 0.1f,		/*丛间间歇时间,当块只有一个丛时,此变量无效*/
    .block_wave.crowd[3].rise_time = 20 * 0.1f,				/*坡的上升时间为30*0.1S=3S*/
    .block_wave.crowd[3].fall_time = 5 * 0.1f,				/*坡的缓降时间为30*0.1S=3S*/

    .block_wave.crowd[4].pulse_count = 200,					/*丛内个数*/
    .block_wave.crowd[4].pulse_accumulator = 0,				/*丛内已输出个数累加器*/
    .block_wave.crowd[4].pulse_frequency = 20.0f,			/*丛内脉冲频率*/
    .block_wave.crowd[4].pulse_intensity = 4000,			/*丛内强度*/
    .block_wave.crowd[4].crowd_interval = 30 * 0.1f,		/*丛间间歇时间,当块只有一个丛时,此变量无效*/
    .block_wave.crowd[4].rise_time = 20 * 0.1f,				/*坡的上升时间为30*0.1S=3S*/
    .block_wave.crowd[4].fall_time = 5 * 0.1f,				/*坡的缓降时间为30*0.1S=3S*/

    .block_wave.crowd[5].pulse_count = 200,					/*丛内个数*/
    .block_wave.crowd[5].pulse_accumulator = 0,				/*丛内已输出个数累加器*/
    .block_wave.crowd[5].pulse_frequency = 20.0f,			/*丛内脉冲频率*/
    .block_wave.crowd[5].pulse_intensity = 3000,			/*丛内强度*/
    .block_wave.crowd[5].crowd_interval = 30 * 0.1f,		/*丛间间歇时间,当块只有一个丛时,此变量无效*/
    .block_wave.crowd[5].rise_time = 20 * 0.1f,				/*坡的上升时间为30*0.1S=3S*/
    .block_wave.crowd[5].fall_time = 5 * 0.1f,				/*坡的缓降时间为30*0.1S=3S*/

    .block_wave.crowd[6].pulse_count = 200,					/*丛内个数*/
    .block_wave.crowd[6].pulse_accumulator = 0,				/*丛内已输出个数累加器*/
    .block_wave.crowd[6].pulse_frequency = 20.0f,			/*丛内脉冲频率*/
    .block_wave.crowd[6].pulse_intensity = 2000,			/*丛内强度*/
    .block_wave.crowd[6].crowd_interval = 30 * 0.1f,		/*丛间间歇时间,当块只有一个丛时,此变量无效*/
    .block_wave.crowd[6].rise_time = 20 * 0.1f,				/*坡的上升时间为30*0.1S=3S*/
    .block_wave.crowd[6].fall_time = 5 * 0.1f,				/*坡的缓降时间为30*0.1S=3S*/

    .block_wave.crowd[7].pulse_count = 200,					/*丛内个数*/
    .block_wave.crowd[7].pulse_accumulator = 0,				/*丛内已输出个数累加器*/
    .block_wave.crowd[7].pulse_frequency = 20.0f,			/*丛内脉冲频率*/
    .block_wave.crowd[7].pulse_intensity = 1000,			/*丛内强度*/
    .block_wave.crowd[7].crowd_interval = 30 * 0.1f,		/*丛间间歇时间,当块只有一个丛时,此变量无效*/
    .block_wave.crowd[7].rise_time = 20 * 0.1f,				/*坡的上升时间为30*0.1S=3S*/
    .block_wave.crowd[7].fall_time = 5 * 0.1f,				/*坡的缓降时间为30*0.1S=3S*/

    .block_wave.crowd[8].pulse_count = 200,					/*丛内个数*/
    .block_wave.crowd[8].pulse_accumulator = 0,				/*丛内已输出个数累加器*/
    .block_wave.crowd[8].pulse_frequency = 20.0f,			/*丛内脉冲频率*/
    .block_wave.crowd[8].pulse_intensity = 4000,			/*丛内强度*/
    .block_wave.crowd[8].crowd_interval = 30 * 0.1f,		/*丛间间歇时间,当块只有一个丛时,此变量无效*/
    .block_wave.crowd[8].rise_time = 20 * 0.1f,				/*坡的上升时间为30*0.1S=3S*/
    .block_wave.crowd[8].fall_time = 5 * 0.1f,				/*坡的缓降时间为30*0.1S=3S*/

    .block_wave.crowd[9].pulse_count = 200,					/*丛内个数*/
    .block_wave.crowd[9].pulse_accumulator = 0,				/*丛内已输出个数累加器*/
    .block_wave.crowd[9].pulse_frequency = 20.0f,			/*丛内脉冲频率*/
    .block_wave.crowd[9].pulse_intensity = 3000,			/*丛内强度*/
    .block_wave.crowd[9].crowd_interval = 30 * 0.1f,		/*丛间间歇时间,当块只有一个丛时,此变量无效*/
    .block_wave.crowd[9].rise_time = 20 * 0.1f,				/*坡的上升时间为30*0.1S=3S*/
    .block_wave.crowd[9].fall_time = 5 * 0.1f,				/*坡的缓降时间为30*0.1S=3S*/

    .slope.rise_step_count = 5,
    .slope.fall_step_count = 5,

};


/**
 * @brief			存储参数到片上FLASH
 * @param
 * @retval
 */
void Magnetism_Para_Storage( void )
{
    GD_FLASH_Erase_Pages( APP_PARA_ADDRESS, APP_PARA_ADDRESS + GD_FLASH_PAGE_SIZE - 1 );				/*擦除参数页*/
    GD_FLASH_Write( APP_PARA_ADDRESS, ( uint8_t* )&magnetism_dummy_p, sizeof( magnetism_dummy_p ) );	/*写入参数*/
}

/**
 * @brief			从片上FLASH读取磁疗参数,如果之前未写入,赋值为默认值,并写入FLASH
 * @param
 * @retval
 */
void Magnetism_Para_Read( void )
{
    GD_FLASH_ReadByteBuf( APP_PARA_ADDRESS, ( uint8_t* )&magnetism_dummy_p, sizeof( magnetism_dummy_p ) );	/*读取内部FLASH存储的数据*/

    if( 0XFFFF == magnetism_dummy_p.block_count )		/*说明之前没存储过,存入默认值*/
    {
        magnetism_dummy_p = default_p;					/*赋值为默认值*/
        GD_FLASH_Erase_Pages( APP_PARA_ADDRESS, APP_PARA_ADDRESS + GD_FLASH_PAGE_SIZE - 1 );				/*擦除参数页*/
        GD_FLASH_Write( APP_PARA_ADDRESS, ( uint8_t* )&magnetism_dummy_p, sizeof( magnetism_dummy_p ) );	/*写入参数*/
    }
}


/**
 * @brief			打开磁疗电源控制脚
 * @param
 * @retval
 */
void Magnetism_Power_On( void )
{
    gpio_bit_write( MAG_POWER_CTRL_PORT, MAG_POWER_CTRL_PIN, RESET );
}


/**
 * @brief			关闭磁疗电源控制脚
 * @param
 * @retval
 */
void Magnetism_Power_Off( void )
{
    gpio_bit_write( MAG_POWER_CTRL_PORT, MAG_POWER_CTRL_PIN, SET );
}

/**
 * @brief			打开可控硅控制引脚
 * @param
 * @retval
 */
void Scr_Ctrl_On( void )
{
    gpio_bit_write( SCR_A_CTRL_PORT, SCR_A_CTRL_PIN, SET );
    gpio_bit_write( SCR_B_CTRL_PORT, SCR_B_CTRL_PIN, SET );
}

/**
 * @brief			关闭可控硅控制引脚
 * @param
 * @retval
 */
void Scr_Ctrl_Off( void )
{
    gpio_bit_write( SCR_A_CTRL_PORT, SCR_A_CTRL_PIN, RESET );
    gpio_bit_write( SCR_B_CTRL_PORT, SCR_B_CTRL_PIN, RESET );
}


/**
 * @brief			家用磁驱动引脚初始化、定时器初始化,运行后，频率和比较值根据需要动态变化
 * @param
 * @retval
 */
void Magnetism_Driver_Init( void )
{
    rcu_periph_clock_enable( MAG_POWER_CTRL_CLK );
    rcu_periph_clock_enable( SCR_A_CTRL_CLK );
    rcu_periph_clock_enable( SCR_B_CTRL_CLK );

    rcu_periph_clock_enable( RCU_TIMER1 );

    gpio_bit_write( MAG_POWER_CTRL_PORT, MAG_POWER_CTRL_PIN, SET );			/*默认不上电*/
    gpio_bit_write( SCR_A_CTRL_PORT, SCR_A_CTRL_PIN, RESET );
    gpio_bit_write( SCR_B_CTRL_PORT, SCR_B_CTRL_PIN, RESET );

    gpio_init( MAG_POWER_CTRL_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, MAG_POWER_CTRL_PIN );
    gpio_init( SCR_A_CTRL_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, SCR_A_CTRL_PIN );
    gpio_init( SCR_B_CTRL_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, SCR_B_CTRL_PIN );


    Mag_BaseTimer_Init();

}

/**
 * @brief			家用磁运行参数初始化并开始输出,目前做的比较简单，实际应用，会对比各种参数确定运行参数
 * @param
 * @retval
 */
void Magnetism_Start( void )
{
    uint8_t i = 0;
    float frequency = 0.0f;

    magnetism_operation_p = magnetism_dummy_p;									/*将配置参数赋值给运行参数<----------*/
//    magnetism_operation_p = default_p;										/*测试参数<----------------------------------------------*/
    magnetism_operation_p.dac_value = 0;										/*DAC值清零*/
    magnetism_operation_p.mag_out_state = PULSE_IS_SUSPEND;						/*磁疗未输出*/
    /*******************************************************************************************************************************/
    magnetism_operation_p.block_accumulator = 0;								/*已输出的块数累加*/
    magnetism_operation_p.block_wave.crowd_accumulator = 0;						/*已输出的丛个数累加*/
    /*******************************************************************************************************************************/
    for( i = 0; i < magnetism_operation_p.block_wave.crowd_count; i++ )
    {
        magnetism_operation_p.block_wave.crowd[i].pulse_accumulator = 0;		/*丛内已输出个数累加器*/
    }
    /*******************************************************************************************************************************/
    Magnetism_Slope_Cal();														/*计算第一次的爬坡、下降参数*/
    /*******************************************************************************************************************************/
    magnetism_operation_p.mag_out_state = PULSE_IS_RUNNING;						/*开始输出*/

    frequency = magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_frequency;		/*配置丛内的第一个脉冲频率*/

    Mag_BaseTimer_Stop();				/*防止中断处理的状态机标志位错乱*/
    Mag_Base_Ticks_Cal( frequency );

    mag_base_ticks.ticks_counter = 0;	/*清除计数器*/
    mag_state = MAG_POWER_ON;

    magnetism_operation_p.dac_value = magnetism_operation_p.slope.rise_per_step_dac_inc;
    Dac_Ch1_Output( ( uint16_t )( magnetism_operation_p.dac_value ) );
    Debug_Printf( "dac_%d\r\n", ( uint16_t )( magnetism_operation_p.dac_value ) );

    Mag_BaseTimer_Start();

}

/**
 * @brief			家用磁停止工作
 * @param
 * @retval
 */
void Magnetism_Prepare_Stop( void )
{
//    if( magnetism_operation_p.mag_out_state == PULSE_IS_RUNNING )
//    {
    Mag_BaseTimer_Stop();
    Dac_Ch1_Output( 0 );		/*DAC输出归0*/
    Magnetism_Power_Off();		/*关闭电源*/
    Scr_Ctrl_Off( );			/*关闭可控硅*/
    magnetism_operation_p.mag_out_state = PULSE_IS_SUSPEND;			/*停止输出*/

    Delay_Ms( 200 );

    magnetism_operation_p.scr_discharge_cnt = 0;
    mag_state = SCR_DISCHARGE_INTERVAL;
    Mag_BaseTimer_Start();
//    }
}

/**
 * @brief			家用磁运行过程中参数计算,不同的丛频率不同,对应的爬坡参数不同
 * @param
 * @retval
 */
void Magnetism_Slope_Cal( void )
{
//    if( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].rise_time != 0 )
//    {
//        magnetism_operation_p.slope.rise_tick = ( uint16_t )( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].rise_time * \
//                                                magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_frequency );
//        magnetism_operation_p.slope.rise_step = ( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity * 1.0f / magnetism_operation_p.slope.rise_tick );
//    }
//    else
//    {
//        magnetism_operation_p.slope.rise_tick = 0;
//        magnetism_operation_p.slope.rise_step = 0;
//    }

//    if( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].fall_time != 0 )
//    {
//        magnetism_operation_p.slope.fall_tick = ( uint16_t )( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].fall_time * \
//                                                magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_frequency );
//        magnetism_operation_p.slope.fall_step = ( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity * 1.0f / magnetism_operation_p.slope.fall_tick );
//    }
//    else
//    {
//        magnetism_operation_p.slope.fall_tick = 0;
//        magnetism_operation_p.slope.fall_step = 0;
//    }

    magnetism_operation_p.slope.crowd_total_ticks_accumulator = 0;
    magnetism_operation_p.slope.rise_per_step_ticks_accumulator = 0;
    magnetism_operation_p.slope.fall_per_step_ticks_accumulator = 0;

    magnetism_operation_p.slope.crowd_total_ticks =
        ceil( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_count * 1.0f / magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_frequency * 100000 );

    if( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].rise_time != 0 )
    {

        magnetism_operation_p.slope.rise_total_ticks =  magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].rise_time * 100000;
        magnetism_operation_p.slope.rise_per_step_ticks =
            magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].rise_time * 100000 / magnetism_operation_p.slope.rise_step_count;
        magnetism_operation_p.slope.rise_per_step_dac_inc = ( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity * 1.0f / magnetism_operation_p.slope.rise_step_count );
    }
    else
    {
        magnetism_operation_p.slope.rise_total_ticks = 0;
        magnetism_operation_p.slope.rise_per_step_ticks = 0;
        magnetism_operation_p.slope.rise_per_step_dac_inc = 0;
    }


    if( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].fall_time != 0 )
    {
        magnetism_operation_p.slope.fall_total_ticks = magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].fall_time * 100000;
        magnetism_operation_p.slope.fall_per_step_ticks =
            magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].fall_time * 100000 / magnetism_operation_p.slope.fall_step_count;
        magnetism_operation_p.slope.fall_per_step_dac_dec = ( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity * 1.0f / magnetism_operation_p.slope.fall_step_count );

    }
    else
    {
        magnetism_operation_p.slope.fall_total_ticks = 0;
        magnetism_operation_p.slope.fall_per_step_ticks = 0;
        magnetism_operation_p.slope.fall_per_step_dac_dec = 0;
    }
}

/**
 * @brief			家用磁输出电压检测
 * @param
 * @retval			检测到的VOUT
 */
uint16_t Mag_Vout_Get( void )
{
    float vout_value;
    uint16_t vout_adc = 0;
    vout_adc  = Get_Adc_Value( ADC_CHANNEL_VO );

    vout_value = vout_adc / 4095.0f * 3.3f * ( 4500.0f + 11.0f ) / 11.0f;
    return ( uint16_t )( vout_value );

}

/**
 * @brief			家用磁电容电压检测
 * @param
 * @retval			检测到的电容电压
 */
uint16_t Mag_VCap_Get( void )
{
    float vout_value;
    uint16_t vout_adc = 0;
    vout_adc  = Get_Adc_Value( ADC_CHANNEL_VCAP );

    vout_value = vout_adc / 4095.0f * 3.3f * ( 4500.0f + 18.0795f ) * ( 20.0f + 12.0f ) / 20.0f / 18.0795f;
    return ( uint16_t )( vout_value );

}


/**
 * @brief			家用磁电容电压检测
 * @param
 * @retval			检测到的电容电压
 */
uint16_t Mag_VPfc_Get( void )
{
    float vout_value;
    uint16_t vout_adc = 0;
    vout_adc  = Get_Adc_Value( ADC_CHANNEL_VPFC );

    vout_value = vout_adc / 4095.0f * 3.3f * ( 14.0f + 3.3f ) / 3.3f * 27.0f * 100.0f / 85.0f;
    return ( uint16_t )( vout_value );

}

/************************************************************************************************************************************************************/
/************************************************************************************************************************************************************/
/************************************************************************************************************************************************************/
/************************************************************************************************************************************************************/
/************************************************************************************************************************************************************/
/************************************************************************************************************************************************************/
/************************************************************************************************************************************************************/
/************************************************************************************************************************************************************/
/************************************************************************************************************************************************************/
/************************************************************************************************************************************************************/



#define	MAG_BASE_TICK_TIMER				TIMER6			/*定时器*/
#define MAG_BASE_TICK_TIMER_CLK			RCU_TIMER6		/*时钟*/
#define MAG_BASE_TICK_TIMER_IRQ			TIMER6_IRQn		/*中断*/


/**
 * @brief			初始化磁疗驱动时基定时器,周期10US
 * @param
 * @retval
 */
void Mag_BaseTimer_Init( void )
{

    timer_parameter_struct timer_initpara;

    rcu_periph_clock_enable( MAG_BASE_TICK_TIMER_CLK );

    timer_deinit( MAG_BASE_TICK_TIMER );

    timer_initpara.prescaler         = 0;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 1199;
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init( MAG_BASE_TICK_TIMER, &timer_initpara );

    timer_interrupt_flag_clear( MAG_BASE_TICK_TIMER, TIMER_INT_UP );			/*初始化时需要清空对应的中断标志位,否则会进一次中断*/

    timer_interrupt_enable( MAG_BASE_TICK_TIMER, TIMER_INT_UP );				/*定时器计数溢出中断源TIMER_INT_UP，中断服务函数TIMERx_IRQHandler*/

    nvic_irq_enable( MAG_BASE_TICK_TIMER_IRQ, 5, 0 );

    timer_disable( MAG_BASE_TICK_TIMER );
}

/**
 * @brief			关闭脉冲模式下的脉冲
 * @param
 * @retval
 */
void Mag_BaseTimer_Start( void )
{
    timer_counter_value_config( MAG_BASE_TICK_TIMER, 0 );              							/*计数器清零*/
    timer_enable( MAG_BASE_TICK_TIMER );														/*关闭定时器*/

}

/**
 * @brief			关闭脉冲模式下的脉冲
 * @param
 * @retval
 */
void Mag_BaseTimer_Stop( void )
{
    timer_disable( MAG_BASE_TICK_TIMER );														/*关闭定时器*/
    timer_counter_value_config( MAG_BASE_TICK_TIMER, 0 );              							/*计数器清零*/
}




/**
 * @brief			10US周期时基定时器中断处理函数
 * @param
 * @retval
 */
void TIMER6_IRQHandler( void )
{
    float frequency = 0.0f;
//    static uint16_t cap_scr_discharge = 0;

    if( SET == timer_interrupt_flag_get( MAG_BASE_TICK_TIMER, TIMER_INT_FLAG_UP ) )
    {
        timer_interrupt_flag_clear( MAG_BASE_TICK_TIMER, TIMER_INT_FLAG_UP );

        /*DAC强度控制,不与脉冲控制放在一起,独立出来,全部以时间去计算,不以脉冲数量计算*/
        if( ( mag_state >= MAG_POWER_ON ) && ( mag_state <= MAG_SCR_OFF_TO_POWER_ON ) )	/*非停歇期间*/
        {
            magnetism_operation_p.slope.crowd_total_ticks_accumulator++;
            if( magnetism_operation_p.slope.crowd_total_ticks_accumulator <= magnetism_operation_p.slope.rise_total_ticks )	/*爬升阶段*/
            {
                magnetism_operation_p.slope.rise_per_step_ticks_accumulator++;
                if( magnetism_operation_p.slope.rise_per_step_ticks_accumulator >= magnetism_operation_p.slope.rise_per_step_ticks )	/*阶梯*/
                {
                    magnetism_operation_p.slope.rise_per_step_ticks_accumulator = 0;
                    magnetism_operation_p.dac_value += magnetism_operation_p.slope.rise_per_step_dac_inc;

                    if( magnetism_operation_p.dac_value > magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity )
                    {
                        magnetism_operation_p.dac_value = magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity;		/*限制范围*/
                    }

                    Dac_Ch1_Output( ( uint16_t )( magnetism_operation_p.dac_value ) );
                    Debug_Printf( "dac_%d\r\n", ( uint16_t )( magnetism_operation_p.dac_value ) );
                }

            }
            else if( magnetism_operation_p.slope.crowd_total_ticks_accumulator >=
                     ( magnetism_operation_p.slope.crowd_total_ticks - magnetism_operation_p.slope.fall_total_ticks ) )		/*下降阶段*/
            {
                magnetism_operation_p.slope.fall_per_step_ticks_accumulator++;
                if( magnetism_operation_p.slope.fall_per_step_ticks_accumulator >= magnetism_operation_p.slope.fall_per_step_ticks )	/*阶梯*/
                {
                    magnetism_operation_p.slope.fall_per_step_ticks_accumulator = 0;
                    magnetism_operation_p.dac_value -= magnetism_operation_p.slope.fall_per_step_dac_dec;
                    if( magnetism_operation_p.dac_value < 0 )
                    {
                        magnetism_operation_p.dac_value = 0;
                    }
                    Dac_Ch1_Output( ( uint16_t )magnetism_operation_p.dac_value );
                    Debug_Printf( "dac_%d\r\n", ( uint16_t )( magnetism_operation_p.dac_value ) );
                }
            }
            else																											/*稳定阶段*/
            {
                Dac_Ch1_Output( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity );
            }
#if 0
            if( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_accumulator < magnetism_operation_p.slope.rise_tick )			/*强度爬升阶段*/
            {
                if( magnetism_operation_p.dac_value <= magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity )
                {
                    magnetism_operation_p.dac_value += magnetism_operation_p.slope.rise_step;

                    if( magnetism_operation_p.dac_value > magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity )
                    {
                        magnetism_operation_p.dac_value = magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity;		/*限制范围*/
                    }

                    Dac_Ch1_Output( ( uint16_t )( magnetism_operation_p.dac_value ) );
                    Debug_Printf( "dac_%d\r\n", ( uint16_t )( magnetism_operation_p.dac_value ) );
                }
            }
            else if( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_accumulator >= \
                     magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_count - magnetism_operation_p.slope.fall_tick  )			/*强度缓降阶段*/
            {
                magnetism_operation_p.dac_value -= magnetism_operation_p.slope.fall_step;
                if( magnetism_operation_p.dac_value < 0 )
                {
                    magnetism_operation_p.dac_value = 0;
                }
                Dac_Ch1_Output( ( uint16_t )magnetism_operation_p.dac_value );
                Debug_Printf( "dac_%d\r\n", ( uint16_t )( magnetism_operation_p.dac_value ) );
            }
            else		/*维持阶段*/
            {
                Dac_Ch1_Output( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_intensity );
            }
#endif
        }

        switch( mag_state )
        {
            case MAG_POWER_ON:
                mag_state = MAG_POWER_EXIST;
                break;

            case MAG_POWER_EXIST:							/*POWER存在阶段*/
                magnetism_operation_p.mag_out_state = PULSE_IS_RUNNING;
                mag_base_ticks.ticks_counter++;
                if( mag_base_ticks.ticks_counter < mag_base_ticks.power_exist_ticks )
                {
                    Magnetism_Power_On();					/*打开电源*/
                    Scr_Ctrl_Off();
                }
                else
                {
                    mag_base_ticks.ticks_counter = 0;		/*归零,下个阶段重新计数*/
                    mag_state = MAG_POWER_ON_TO_SCR_ON;
                }
                break;

            case MAG_POWER_ON_TO_SCR_ON:					/*POWER关闭到开启可控硅的延迟阶段*/
                mag_base_ticks.ticks_counter++;
                if( mag_base_ticks.ticks_counter < mag_base_ticks.power_to_scr_ticks )
                {
                    Magnetism_Power_Off();					/*关闭电源*/
                    Scr_Ctrl_Off();
                }
                else
                {
                    mag_base_ticks.ticks_counter = 0;		/*归零,下个阶段重新计数*/
                    mag_state = MAG_SCR_ON;
                }
                break;

            case MAG_SCR_ON:								/*开启可控硅阶段*/
                mag_base_ticks.ticks_counter++;
                if( mag_base_ticks.ticks_counter < mag_base_ticks.scr_exist_ticks )
                {
                    Magnetism_Power_Off();
                    Scr_Ctrl_On();							/*打开可控硅控制信号*/
                }
                else
                {
                    mag_base_ticks.ticks_counter = 0;		/*归零,下个阶段重新计数*/
                    mag_state = MAG_SCR_OFF_TO_POWER_ON;
                }
                break;

            case MAG_SCR_OFF_TO_POWER_ON:					/*关闭可控硅到开启电源阶段*/
                mag_base_ticks.ticks_counter++;
                if( mag_base_ticks.ticks_counter < mag_base_ticks.scr_to_power_ticks )
                {
                    Magnetism_Power_Off();
                    Scr_Ctrl_Off();							/*关闭可控硅控制信号*/
                }
                else
                {

//                    Magnetism_Power_On();					/*打开电源*/
//                    Scr_Ctrl_Off();
                    /*****************************************************************************************/
                    /*****************************************************************************************/
                    /*****************************************************************************************/
                    /*****************************************************************************************/
                    mag_base_ticks.ticks_counter = 0;		/*归零,下个阶段重新计数*/

                    magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_accumulator++;					/*一个脉冲周期结束，脉冲数量加1*/

                    if( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_accumulator >= \
                            magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_count )				/*最小单元的个数已到*/
                    {

                        magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_accumulator = 0;			/*最小单元计数器归0*/

                        if( magnetism_operation_p.block_wave.crowd_count == 1 )																		/*如果最小单元只有1个，即标准模式*/
                        {
                            magnetism_operation_p.block_accumulator++;					/*块个数累加*/

                            if( magnetism_operation_p.block_accumulator >= magnetism_operation_p.block_count )										/*总治疗时间到*/
                            {
                                Magnetism_Prepare_Stop();
                            }
                            else																													/*总输出块数未到，配置块间间歇时间*/
                            {
                                Debug_Printf( "block interval  is %f\r\n", magnetism_operation_p.block_interval );
                                mag_base_ticks.block_interval_ticks = Mag_Interval_Ticks_Cal( magnetism_operation_p.block_interval );				/*计算块间隔*/
                                mag_state = MAG_BLCOK_INTERVAL;
                            }
                        }
                        else
                        {
                            magnetism_operation_p.block_wave.crowd_accumulator++;		/*丛个数累加*/

                            /*扇区个数累加*/
                            if( magnetism_operation_p.block_wave.crowd_accumulator >= magnetism_operation_p.block_wave.crowd_count )				/*丛内个数已到*/
                            {
                                magnetism_operation_p.block_wave.crowd_accumulator = 0;

                                magnetism_operation_p.block_accumulator++;																			/*块个数累加*/

                                if( magnetism_operation_p.block_accumulator >= magnetism_operation_p.block_count )									/*总治疗时间到*/
                                {
                                    Magnetism_Prepare_Stop();	/*停止治疗*/
                                }
                                else																												/*配置为块间的间隔*/
                                {
                                    /*重新配置定时器周期，处理块间间歇时间magnetism_operation_p.block_wave.crowd_interval*/

                                    Debug_Printf( "block %d ,interval  is %f\r\n", magnetism_operation_p.block_accumulator, magnetism_operation_p.block_interval );
                                    mag_base_ticks.block_interval_ticks = Mag_Interval_Ticks_Cal( magnetism_operation_p.block_interval );			/*计算块间隔*/
                                    mag_state = MAG_BLCOK_INTERVAL;

                                }
                            }
                            else	/*丛内个数未到，继续执行丛内的间歇时间*/
                            {
                                /*重新配置定时器周期，处理单元间间间歇时间magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_interval*/
                                Debug_Printf( "crowd  %d ,interval  is %f\r\n", magnetism_operation_p.block_wave.crowd_accumulator, magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator - 1].crowd_interval );
                                mag_base_ticks.crowd_interval_ticks = Mag_Interval_Ticks_Cal( magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator - 1].crowd_interval );			/*计算块间隔*/
                                mag_state = MAG_CROWD_INTERVAL;
                            }

                        }

                    }
                    else
                    {
                        mag_state = MAG_POWER_ON;			/*脉冲数未到,继续下一个脉冲*/
                    }

                }
                break;

            case MAG_CROWD_INTERVAL:						/*丛间间歇时间*/
                magnetism_operation_p.mag_out_state = PULSE_IS_SUSPEND;
                mag_base_ticks.ticks_counter++;
                if( mag_base_ticks.ticks_counter >= mag_base_ticks.crowd_interval_ticks )
                {
                    mag_base_ticks.ticks_counter = 0;		/*归零,下个阶段重新计数*/

                    frequency = magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_frequency;			/*重新配置丛内的脉冲频率*/
                    Magnetism_Slope_Cal();
                    Mag_Base_Ticks_Cal( frequency );
                    magnetism_operation_p.dac_value = 0;

                    magnetism_operation_p.dac_value = magnetism_operation_p.slope.rise_per_step_dac_inc;
                    Dac_Ch1_Output( ( uint16_t )( magnetism_operation_p.dac_value ) );
                    Debug_Printf( "dac_%d\r\n", ( uint16_t )( magnetism_operation_p.dac_value ) );

                    mag_state = MAG_POWER_ON;				/*块间间歇时间到,继续脉冲*/
                }
                break;

            case MAG_BLCOK_INTERVAL:						/*块间间歇时间*/
                magnetism_operation_p.mag_out_state = PULSE_IS_SUSPEND;
                mag_base_ticks.ticks_counter++;
                if( mag_base_ticks.ticks_counter >= mag_base_ticks.block_interval_ticks )
                {
                    mag_base_ticks.ticks_counter = 0;		/*归零,下个阶段重新计数*/

                    frequency = magnetism_operation_p.block_wave.crowd[magnetism_operation_p.block_wave.crowd_accumulator].pulse_frequency;			/*重新配置丛内的脉冲频率*/
                    Magnetism_Slope_Cal();
                    Mag_Base_Ticks_Cal( frequency );
                    magnetism_operation_p.dac_value = 0;

                    magnetism_operation_p.dac_value = magnetism_operation_p.slope.rise_per_step_dac_inc;
                    Dac_Ch1_Output( ( uint16_t )( magnetism_operation_p.dac_value ) );
                    Debug_Printf( "dac_%d\r\n", ( uint16_t )( magnetism_operation_p.dac_value ) );

                    mag_state = MAG_POWER_ON;				/*块间间歇时间到,继续脉冲*/
                }
                break;

            case SCR_DISCHARGE_INTERVAL:					/*电容放电SCR_OFF*/
                mag_base_ticks.ticks_counter++;
                if( mag_base_ticks.ticks_counter >= SCR_DISCHARGE_INTERVAL_TICKS )
                {
                    mag_base_ticks.ticks_counter = 0;		/*归零,下个阶段重新计数*/
                    Scr_Ctrl_On();
                    mag_state = SCR_DISCHARGE_ON;
                }
                break;

            case SCR_DISCHARGE_ON:							/*电容放电SCR_ON*/
                mag_base_ticks.ticks_counter++;
                if( mag_base_ticks.ticks_counter >= SCR_DISCHARGE_TICKS )
                {
                    Scr_Ctrl_Off();
                    mag_state = SCR_DISCHARGE_INTERVAL;

                    magnetism_operation_p.scr_discharge_cnt++;	/*放电次数累加*/
                    if( magnetism_operation_p.scr_discharge_cnt >= SCR_CAP_DISCHARGE_CNT )
                    {
                        Mag_BaseTimer_Stop();						/*关闭定时器*/
                        magnetism_operation_p.scr_discharge_cnt = 0;
                    }
                }

                break;

            default:
                break;
        }
    }
}


/**
 * @brief			根据频率求一个脉冲的基础ticks
* @param			时间,单位:HZ
 * @retval			计算出的ticks数量
 */
void Mag_Base_Ticks_Cal( float frequency )
{
    uint32_t total_ticks = ( uint32_t )( 100000.0f / frequency );	/*10US为1个tick,所以用1000000除以频率*/

    mag_base_ticks.power_exist_ticks =  total_ticks - POWER_SCR_INTERVAL_TICKS - SCR_CTRL_TICKS - SCR_POWER_INTERVAL_TICKS;

    mag_base_ticks.power_to_scr_ticks = POWER_SCR_INTERVAL_TICKS;
    mag_base_ticks.scr_exist_ticks = SCR_CTRL_TICKS;
    mag_base_ticks.scr_to_power_ticks = SCR_POWER_INTERVAL_TICKS;
}

/**
 * @brief			根据时间,计算ticks数量
* @param			时间,单位:秒
 * @retval			计算出的ticks数量
 */
uint32_t Mag_Interval_Ticks_Cal( float interval )
{
    return ( uint32_t )( interval * 100000 );
}

