/*******************************************************************************
|  File Name:  main.c
|  Description:  Implementation of the Os Task Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|	  All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun         MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/


/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "LogUtil.h"
#include "std_sysm.h"
#include "std_wave.h"
#include "FreeRTOS.h"

#include "Mcal_Pwm.h"
#include "Mcal_Gpio.h"
#include "Mcal_adc.h"
#include "Mcal_dac.h"
#include "Mcal_timer.h"


#include "AppStim.h"
#include "AppOS.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define	M_STIM_MUTEX_RCU				RCU_GPIOA						/*主机电刺激同步引脚时钟*/
#define M_STIM_MUTEX_PORT				GPIOA							/*主机电刺激同步引脚端口*/
#define M_STIM_MUTEX_PIN				GPIO_PIN_3						/*主机电刺激同步引脚号*/


#define	S_STIM_MUTEX_RCU				RCU_GPIOA						/*从机电刺激同步引脚时钟*/
#define S_STIM_MUTEX_PORT				GPIOA							/*从机电刺激同步引脚端口*/
#define S_STIM_MUTEX_PIN				GPIO_PIN_12						/*从机电刺激同步引脚号*/

#define S_STIM_MUTEX_EXIT_IRQ			EXTI10_15_IRQn
#define S_STIM_MUTEX_EXIT_IRQ_LINE		EXTI_12
#define S_STIM_MUTEX_EXIT_SOURCE		GPIO_PORT_SOURCE_GPIOA
#define S_STIM_MUTEX_EXIT_PIN			GPIO_PIN_SOURCE_12

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/
uint16_t	multi_wave_buf_p[WAVE_TABLE_POINT_CNT];						/*前半波形输出数组(非对称模式下,数据表点不一样)*/
uint16_t	multi_wave_buf_n[WAVE_TABLE_POINT_CNT];						/*后半波形输出数组(非对称模式下,数据表点不一样)*/
uint16_t    modulate_test_buf[180];
static uint8_t g_ModulateStart = 0;
static uint8_t g_ParaSetResault = 0;
static double t_period = 0.0f;

static float wavepointcount = 0.0f;
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/
/*用户预设定的参数*/
stim_parameter_setting_s stim_user_settings =
{
    /*****************************************/
    .wave_recipe_type = RECIPE_MF_MODULATE,								/*波形:低频、中频爆发、中频调制*/
    .wave_carrier_type = WAVE_TYPE_SQUARE,								/*波形种类*/
    .wave_alternation_mode = WAVE_NONE_INVERTER,						/*交替模式*/
    .wave_modulate_type = MODULATE_SINE,								/*调制波形*/
    .wave_polar_mode = WAVE_BIPOLAR,									/*极性模式*/
    /*****************************************/
    .wave_frequency[0] = 2000.0f,
    .wave_frequency[1] = 2000.0f,
    .wave_frequency[2] = 2000.0f,

    .wave_p_pulse_width[0] = 5,
    .wave_p_pulse_width[1] = 5,
    .wave_p_pulse_width[2] = 5,

    .wave_p_n_interval = 0,

    .wave_n_pulse_width[0] = 5,
    .wave_n_pulse_width[1] = 5,
    .wave_n_pulse_width[2] = 5,
    /*****************************************/
    .wave_rise_time = 2.0f,												/*S*/
    .wave_fall_time = 2.0f,
    /*****************************************/
    .wave_fre_vary_mode = WAVE_FRE_VARY_MODE,
    .wave_fre_vary_time = 0,
    /*****************************************/
    .output_current = 0.0f,												/*MA*/
    /*****************************************/
    .burst_frequency = 10.0f,
    .burst_percent = 50,
    /*****************************************/
    .modulate_frequency = 10.0f,
    .modulate_percent = 100,
    .wave_modulate_depth = 0,
    /*****************************************/
};
stim_parameter_process_s	stim_proc_para;								/*脉冲输出涉及的参数*/
static uint32_t	rise_moment_point = 0;
static uint32_t current_moment_point = 0;


static float fac_us = 0;		/*us延时倍乘数*/
static uint16_t fac_ms = 0;		/*ms延时倍乘数,在os下,代表每个节拍的ms数*/
static uint16_t difference_ms = 0;

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static void Difference_Ms_Clear( void );
static uint32_t Systick_Current_Value_Get( uint8_t flag );
static uint32_t Time_Difference_Get( uint32_t previous, uint32_t current );

static void Stim_Ctrl_Pin_Init( void );
static uint16_t Stim_Dac_Calculate( float voltage );
static void Stim_Power_On( void );
static void Stim_Power_Off( void );
static void Stim_Spst_Connect( void );
static void Stim_Spst_Disconnect( void );
static void Stim_Bridge_Left_On_Right_Off( void );
static void Stim_Bridge_Left_Off_Right_On( void );
static void Stim_Bridge_All_Off( void );
static void Stim_Timer_Enable( void );
static void Stim_Timer_Disable( void );
static void Stim_Parameter_Compensate( void );
static void Stim_Para_Prepare( void );
static void Relay_All_Off( void );
static void Stim_On_Emg_Off(void);
static void Stim_Suspend( void );
static void Stim_Variable_Statistic( void );
static void Lf_Mf_BurstWave_Generation( void );
static void Stim_Ctrl_Pin_Init( void );
static void Mf_Modulate_Wave_Generation( void );
static void Stim_Wave_GenerationMainFunction(void);
/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 低频阶段
Call By         : 
|******************************************************************************/

static void Difference_Ms_Clear( void )
{
    difference_ms = 0;
}

static uint32_t Systick_Current_Value_Get( uint8_t flag )
{
    if( PREVIOUS == flag )
    {
        Difference_Ms_Clear();
    }
    return	SysTick->VAL;
}

static uint32_t Time_Difference_Get( uint32_t previous, uint32_t current )
{
    uint32_t difference = 0;
    uint32_t reload = SysTick->LOAD;

    if( difference_ms == 0 )
    {
        difference =  previous - current ;
        return ceil( difference * 1.0f / fac_us );
    }
    else
    {
        difference = previous + reload - current;
        return	ceil( difference * 1.0f / fac_us ) + ( difference_ms - 1 ) * 1000;
    }

}
void Difference_Ms_Add( void )
{
    difference_ms++;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 初始化管脚
Call By         : 
|******************************************************************************/
static void Stim_Ctrl_Pin_Init( void )
{

   if(SYSM_GetDevRole() == MCU_MASTER){
        gpio_init( M_STIM_MUTEX_PORT, GPIO_MODE_OUT_OD, GPIO_OSPEED_50MHZ, M_STIM_MUTEX_PIN );
    }else {
		gpio_init( S_STIM_MUTEX_PORT, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, S_STIM_MUTEX_PIN );
        gpio_exti_source_select( S_STIM_MUTEX_EXIT_SOURCE, S_STIM_MUTEX_EXIT_PIN );
        exti_init( S_STIM_MUTEX_EXIT_IRQ_LINE, EXTI_INTERRUPT, EXTI_TRIG_BOTH );
        exti_interrupt_flag_clear( S_STIM_MUTEX_EXIT_IRQ_LINE );
    }
 
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 同步信号
Call By         : 
|******************************************************************************/
void EXTI10_15_IRQHandler( void )
{
    if( RESET != exti_interrupt_flag_get( S_STIM_MUTEX_EXIT_IRQ_LINE ) )
    {
        exti_interrupt_flag_clear( S_STIM_MUTEX_EXIT_IRQ_LINE );
        if( gpio_input_bit_get ( S_STIM_MUTEX_PORT, S_STIM_MUTEX_PIN ) != SET ){

        } else {
			 rise_moment_point = Systick_Current_Value_Get( PREVIOUS );
		}
    }
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 根据用户设置的电流得到需要输出的电压从而计算出adc输出的数值
Call By         : 
|******************************************************************************/
static uint16_t Stim_Dac_Calculate( float voltage )
{

	/*计算公式*/
    if( voltage < 15.5f )
    {
        voltage = 15.5f;
    }

    float dac_voltage = 0.7f - ( voltage - 42.0f ) / 33.0f;

    return ( uint16_t )( 4095.0f * dac_voltage / 3.0f );
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 给0x34电刺激调节命令使用
Call By         : 
|******************************************************************************/
int Stim_Output_Current_Set( float current )
{
    float stim_vol = 0.0f;
    /*前面已经下发了电流值*/
    if( ( stim_user_settings.output_current >= 0.5f ) && ( stim_proc_para.intensity_state != STIM_INTENSITY_HOLD ) )	/*电刺激未输出时或者处于非上坡、非下坡时可以修改电流*/
    {
        return 0;
    }

    if( current <= 100.0f )		/*限定硬件电流输出上限*/
    {
		/*计算公式*/
        stim_user_settings.output_current = current;
        stim_vol = stim_user_settings.output_current * 0.5f + 10.0f;

        if( stim_vol < 16.0f )													/*定义DC-DC最小输出值*/
        {
            stim_vol = 16.0f;
        }
		if(SYSM_GetDevRole() == MCU_MASTER){
			Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH1_STIMBOOST,Stim_Dac_Calculate( stim_vol ));
		} else {
			Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH1_STIMBOOST,Stim_Dac_Calculate( stim_vol ));
		}
        //Stim_Power_Dac_Output( Stim_Dac_Calculate( stim_vol ) );				/*设定刺激电路供电电压*/
    }
	log_info("set cur[%.2f]",stim_user_settings.output_current);
	return 1;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 给0x34电刺激调节命令使用，如果调节成功，上报当前设置的电流值
Call By         : 
|******************************************************************************/
uint16_t Stim_Output_Current_Para_Get( void )
{
    uint16_t stim_current = 0;
    stim_current = ( uint16_t )( stim_user_settings.output_current * 10.0f );
    log_info("get cur[%.2f]",stim_user_settings.output_current);
    return stim_current;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 给0x30,0x31,0x32设置低频参数、中频爆发参数、中频调制参数。设置成功返回0
Call By         : 
|******************************************************************************/
uint8_t Stim_Parameter_Set( stim_parameter_setting_s *parameter )
{
    uint8_t i = 0;
    uint16_t p_dummy = 0;
    uint16_t n_dummy = 0;
    /****************************************************************************************************************************/
    if( stim_proc_para.intensity_state != STIM_INTENSITY_STOP )
    {
		//log_error("stim is running");
        return 1;																		/*状态不允许设置参数*/
    }
    /****************************************************************************************************************************/
	
	g_ParaSetResault = 0;
    /*参数超限判断,超出限制,直接返回*/
    if( ( parameter->wave_recipe_type >= RECIPE_LF ) && ( parameter->wave_recipe_type <= RECIPE_MF_MODULATE ) )								/*治疗模式*/
    {
        if( ( parameter->wave_carrier_type >= WAVE_TYPE_SQUARE ) && ( parameter->wave_carrier_type <= WAVE_TYPE_CI ) )						/*载波*/
        {
            if( ( parameter->wave_alternation_mode >= WAVE_NONE_INVERTER ) && ( parameter->wave_alternation_mode <= WAVE_INVERTER ) )		/*交替模式*/
            {
                if( ( parameter->wave_polar_mode >= WAVE_UNIPOLAR ) && ( parameter->wave_polar_mode <= WAVE_BIPOLAR ) )						/*极性*/
                {
                    if( ( parameter->wave_rise_time <= RISE_FALL_TIME_TOP ) && ( parameter->wave_fall_time <= RISE_FALL_TIME_TOP ) )
                    {
                        switch( parameter->wave_recipe_type )
                        {
                            case RECIPE_LF:

                                if( parameter->wave_p_n_interval <= LF_P_N_INTERVAL_TOP )
                                {
                                    if( ( parameter->wave_fre_vary_time == 0 ) || ( ( parameter->wave_fre_vary_time >= LF_VARY_TIME_BOTTOM ) &&
                                            ( parameter->wave_fre_vary_time <= LF_VARY_TIME_TOP ) ) )
                                    {

                                    }
                                    else
                                    {
                                        break;
                                    }
                                }
                                else
                                {
									log_error("LF MODE PHASE INTERVAL IS ERROR");
                                    return 2;
                                }
                                /**--------**/
                                for( i = 0; i < 3; i++ )																					/*频率、脉宽*/
                                {
                                    if( i == 0 )
                                    {
                                        if( ( parameter->wave_frequency[i] >= LF_FREQUENCY_BOTTOM ) &&
                                                ( parameter->wave_frequency[i] <= LF_FREQUENCY_TOP ) )
                                        {
                                            if( ( parameter->wave_p_pulse_width[i] >= LF_PULSE_WIDTH_BOTTOM ) && ( parameter->wave_p_pulse_width[i] <= LF_PULSE_WIDTH_TOP ) )
                                            {
                                                if( ( parameter->wave_n_pulse_width[i] >= LF_PULSE_WIDTH_BOTTOM ) && ( parameter->wave_n_pulse_width[i] <= LF_PULSE_WIDTH_TOP ) )
                                                {
                                                    if( parameter->wave_n_pulse_width[i] >= parameter->wave_p_pulse_width[i] )
                                                    {
                                                        /*判定频率、脉宽是否符合周期与频率的换算*/
                                                        switch( parameter->wave_carrier_type )
                                                        {
                                                            case WAVE_TYPE_SQUARE:
                                                                p_dummy = parameter->wave_p_pulse_width[i] * 1;
                                                                n_dummy = parameter->wave_n_pulse_width[i] * 1;
                                                                break;

                                                            case WAVE_TYPE_SIN:
                                                                p_dummy = ( ceil )( parameter->wave_p_pulse_width[i] * 1.5f );
                                                                n_dummy = ( ceil )( parameter->wave_n_pulse_width[i] * 1.5f );
                                                                break;

                                                            case WAVE_TYPE_TRIANGLE:
                                                                p_dummy = parameter->wave_p_pulse_width[i] * 2;
                                                                n_dummy = parameter->wave_n_pulse_width[i] * 2;
                                                                break;

                                                            case WAVE_TYPE_EXP_TRIANGLE:
                                                                p_dummy = parameter->wave_p_pulse_width[i] * 2;
                                                                n_dummy = parameter->wave_n_pulse_width[i] * 2;
                                                                break;

                                                            case WAVE_TYPE_CI:
                                                                p_dummy = parameter->wave_p_pulse_width[i] * 1;
                                                                n_dummy = ( ceil )( parameter->wave_n_pulse_width[i] * 5.46f );
                                                                break;

                                                            default:
                                                                break;

                                                        }
                                                        if( ( parameter->wave_frequency[i] >= LF_FREQUENCY_BOTTOM ) &&
                                                                ( ( uint16_t )( 100000 / parameter->wave_frequency[i] ) >=
                                                                  ( p_dummy +
                                                                    parameter->wave_p_n_interval +
                                                                    n_dummy ) ) )
                                                        {

                                                        }
                                                        else
                                                        {
															log_error("LF MODE FREQ FREQ PLUSE CONV ERROR");
                                                            return 2;
                                                        }
                                                    }
                                                    else
                                                    {
														log_error("LF MODE PULSE N > P IS ERROR");
                                                        return 2;
                                                    }
                                                }
                                                else
                                                {
													log_error("LF MODE PILSE_N IS ERROR");
                                                    return 2;
                                                }
                                            }
                                            else
                                            {
											    log_error("LF MODE PULSE IS ERROR");
                                                return 2;
                                            }
                                        }
                                        else
                                        {
											log_error("LF MODE FREQ IS ERROR");
                                            return 2;
                                        }
                                    }
                                    else if( i != 0 )
                                    {
                                        if( ( parameter->wave_frequency[i] < 0.1f ) || ( ( parameter->wave_frequency[i] >= LF_FREQUENCY_BOTTOM ) &&
                                                ( parameter->wave_frequency[i] <= LF_FREQUENCY_TOP ) ) )
                                        {
                                            if( ( parameter->wave_p_pulse_width[i] == 0x00 ) || ( ( parameter->wave_p_pulse_width[i] >= LF_PULSE_WIDTH_BOTTOM ) &&
                                                    ( parameter->wave_p_pulse_width[i] <= LF_PULSE_WIDTH_TOP ) ) )
                                            {
                                                if( ( parameter->wave_n_pulse_width[i] == 0x00 ) || ( ( parameter->wave_n_pulse_width[i] >= LF_PULSE_WIDTH_BOTTOM ) &&
                                                        ( parameter->wave_n_pulse_width[i] <= LF_PULSE_WIDTH_TOP ) ) )
                                                {
                                                    if( parameter->wave_n_pulse_width[i] >= parameter->wave_p_pulse_width[i] )
                                                    {
                                                        /*判定频率、脉宽是否符合周期与频率的换算*/
                                                        switch( parameter->wave_carrier_type )
                                                        {
                                                            case WAVE_TYPE_SQUARE:
                                                                p_dummy = parameter->wave_p_pulse_width[i] * 1;
                                                                n_dummy = parameter->wave_n_pulse_width[i] * 1;
                                                                break;

                                                            case WAVE_TYPE_SIN:
                                                                p_dummy = ( ceil )( parameter->wave_p_pulse_width[i] * 1.5f );
                                                                n_dummy = ( ceil )( parameter->wave_n_pulse_width[i] * 1.5f );
                                                                break;

                                                            case WAVE_TYPE_TRIANGLE:
                                                                p_dummy = parameter->wave_p_pulse_width[i] * 2;
                                                                n_dummy = parameter->wave_n_pulse_width[i] * 2;
                                                                break;

                                                            case WAVE_TYPE_EXP_TRIANGLE:
                                                                p_dummy = parameter->wave_p_pulse_width[i] * 2;
                                                                n_dummy = parameter->wave_n_pulse_width[i] * 2;
                                                                break;

                                                            case WAVE_TYPE_CI:
                                                                p_dummy = parameter->wave_p_pulse_width[i] * 1;
                                                                n_dummy = ( ceil )( parameter->wave_n_pulse_width[i] * 5.46f );
                                                                break;

                                                            default:
                                                                break;

                                                        }
                                                        if( ( parameter->wave_frequency[i] >= LF_FREQUENCY_BOTTOM ) &&
                                                                ( ( uint16_t )( 100000 / parameter->wave_frequency[i] ) >=
                                                                  ( p_dummy +
                                                                    parameter->wave_p_n_interval +
                                                                    n_dummy ) ) )
                                                        {

                                                        }
                                                        else
                                                        {
															log_error("LF MODE FREQ PULSE 12 CONV ERROR");
                                                            return 2;
                                                        }
                                                    }
                                                    else
                                                    {
														log_error("LF MODE PULSE_P12 < N12 ERROR");
                                                        return 2;
                                                    }
                                                }
                                                else
                                                {
													log_error("LF MODE PULSE_N12 ERROR");
                                                    return 2;
                                                }
                                            }
                                            else
                                            {
												log_error("LF MODE PULSE_P12 ERROR");
                                                return 2;
                                            }
                                        }
                                        else
                                        {
											log_error("LF MODE FREQ12 ERROR");
                                            return 2;
                                        }
                                    }
                                }

                                break;

                            case RECIPE_MF_BURST:
                                if( parameter->wave_p_n_interval <= MF_BURST_P_N_INTERVAL_TOP )
                                {
                                    if( ( parameter->wave_frequency[0] >= MF_BURST_FREQUENCY_BOTTOM ) &&
                                            ( parameter->wave_frequency[0] <= MF_BURST_FREQUENCY_TOP ) )
                                    {
                                        if( ( parameter->wave_p_pulse_width[0] >= MF_BURST_PULSE_WIDTH_BOTTOM ) &&
                                                ( parameter->wave_p_pulse_width[0] <= MF_BURST_PULSE_WIDTH_TOP ) )
                                        {
                                            if( ( parameter->wave_n_pulse_width[0] >= MF_BURST_PULSE_WIDTH_BOTTOM ) &&
                                                    ( parameter->wave_n_pulse_width[0] <= MF_BURST_PULSE_WIDTH_TOP ) )
                                            {
                                                if( parameter->wave_n_pulse_width[0] >= parameter->wave_p_pulse_width[0] )
                                                {
                                                    /*判定频率、脉宽是否符合周期与频率的换算*/
                                                    switch( parameter->wave_carrier_type )
                                                    {
                                                        case WAVE_TYPE_SQUARE:
                                                            p_dummy = parameter->wave_p_pulse_width[0] * 1;
                                                            n_dummy = parameter->wave_n_pulse_width[0] * 1;
															log_info("p_dummy[%d]n_dummy[%d]wave_frequency[%.2f]wave_p_n_interval[%.2f]",p_dummy,n_dummy,parameter->wave_frequency[0],parameter->wave_p_n_interval);
                                                            break;

                                                        case WAVE_TYPE_SIN:
                                                            p_dummy = ( ceil )( parameter->wave_p_pulse_width[0] * 1.5f );
                                                            n_dummy = ( ceil )( parameter->wave_n_pulse_width[0] * 1.5f );
														log_info("p_dummy[%d]n_dummy[%d]",p_dummy,n_dummy);
                                                            break;

                                                        case WAVE_TYPE_TRIANGLE:
                                                            p_dummy = parameter->wave_p_pulse_width[0] * 2;
                                                            n_dummy = parameter->wave_n_pulse_width[0] * 2;
														log_info("p_dummy[%d]n_dummy[%d]",p_dummy,n_dummy);
                                                            break;

                                                        case WAVE_TYPE_EXP_TRIANGLE:
                                                            p_dummy = parameter->wave_p_pulse_width[i] * 2;
                                                            n_dummy = parameter->wave_n_pulse_width[i] * 2;
														log_info("p_dummy[%d]n_dummy[%d]",p_dummy,n_dummy);
                                                            break;

                                                        case WAVE_TYPE_CI:
                                                            p_dummy = parameter->wave_p_pulse_width[i] * 1;
                                                            n_dummy = ( ceil )( parameter->wave_n_pulse_width[i] * 5.46f );
														log_info("p_dummy[%d]n_dummy[%d]",p_dummy,n_dummy);
                                                            break;

                                                        default:
                                                            break;

                                                    }
													log_info("wave_frequency[%.2f]:p+n+pn[%.2f]",parameter->wave_frequency[0] ,p_dummy+parameter->wave_p_n_interval+n_dummy);
                                                    if( ( parameter->wave_frequency[0] >= MF_BURST_FREQUENCY_BOTTOM ) &&
                                                            ( ( uint16_t )( 100000 / parameter->wave_frequency[0] ) >=
                                                              ( p_dummy +
                                                                parameter->wave_p_n_interval +
                                                                n_dummy ) ) )
                                                    {
                                                        if( parameter->burst_frequency <= MF_BURST_BURST_FREQUENCY_TOP )
                                                        {
                                                            if( parameter->burst_percent >= MF_BURST_PERCENT_BOTTOM )
                                                            {

                                                            }
                                                            else
                                                            {
																log_error("MFBURST MODE BURST FREQBOTTOM  ERROR");
                                                                return 2;
                                                            }
                                                        }
                                                        else
                                                        {
															log_error("MFBURST MODE BURST FREQTOP  ERROR");
                                                            return 2;
                                                        }

                                                    }
                                                    else
                                                    {
														log_error("MFBURST MODE FREQ PULSE CONV ERROR");
                                                        return 2;
                                                    }
                                                }
                                                else
                                                {
													log_error("MFBURST MODE PULSE N > P ERROR");
                                                    return 2;
                                                }
                                            }
                                            else
                                            {
												log_error("MFBURST MODE PULSE N ERROR");
                                                return 2;
                                            }
                                        }
                                        else
                                        {
											log_error("MFBURST MODE PULSE P ERROR");
                                            return 2;
                                        }
                                    }
                                    else
                                    {
										log_error("MFBURST MODE FREQ ERROR");
                                        return 2;
                                    }
                                }
                                else
                                {
									log_error("MFBURST MODE PHASE INTERVAL ERROR");
                                    return 2;
                                }
                                /**--------**/
                                break;

                            case RECIPE_MF_MODULATE:
                                if( parameter->wave_p_n_interval <= MF_MODULATE_P_N_INTERVAL_TOP )
                                {
                                    if( ( parameter->wave_frequency[0] >= MF_MODULATE_FREQUENCY_BOTTOM ) &&
                                            ( parameter->wave_frequency[0] <= MF_MODULATE_FREQUENCY_TOP ) )
                                    {
                                        if( ( parameter->wave_p_pulse_width[0] >= MF_MODULATE_PULSE_WIDTH_BOTTOM ) &&
                                                ( parameter->wave_p_pulse_width[0] <= MF_MODULATE_PULSE_WIDTH_TOP ) )
                                        {
                                            if( ( parameter->wave_n_pulse_width[0] >= MF_MODULATE_PULSE_WIDTH_BOTTOM ) &&
                                                    ( parameter->wave_n_pulse_width[0] <= MF_MODULATE_PULSE_WIDTH_TOP ) )
                                            {
                                                if( parameter->wave_n_pulse_width[0] >= parameter->wave_p_pulse_width[0] )
                                                {
                                                    if( ( parameter->wave_frequency[0] >= MF_MODULATE_FREQUENCY_BOTTOM ) &&
                                                            ( ( uint16_t )( 100000 / parameter->wave_frequency[0] ) >=
                                                              ( parameter->wave_p_pulse_width[0] +
                                                                parameter->wave_p_n_interval +
                                                                parameter->wave_n_pulse_width[0] ) ) )
                                                    {
                                                        if( parameter->modulate_frequency <= MF_MODULATE_BURST_FREQUENCY_TOP )
                                                        {
                                                            if( parameter->modulate_percent >= MF_MODULATE_PERCENT_BOTTOM )
                                                            {
                                                                if( parameter->wave_modulate_depth <= 100 )
                                                                {

                                                                }
                                                                else
                                                                {
																	log_error("MODULATE MODE MODULATE  DEPTH ERROR");
                                                                    return 2;
                                                                }
                                                            }
                                                            else
                                                            {
																log_error("MODULATE MODE MODULATE  PERCENT ERROR");
                                                                return 2;
                                                            }
                                                        }
                                                        else
                                                        {
															log_error("MODULATE MODE MODULATE FREQ  ERROR");
                                                            return 2;
                                                        }

                                                    }
                                                    else
                                                    {
														log_error("MODULATE MODE FREQ CONV ERROR");
                                                        return 2;
                                                    }
                                                }
                                                else
                                                {
													log_error("MODULATE MODE PULSE P > N ERROR");
                                                    return 2;
                                                }

                                            }
                                            else
                                            {
												log_error("MODULATE MODE PULSE N ERROR");
                                                return 2;
                                            }
                                        }
                                        else
                                        {
											log_error("MODULATE MODE PULSE P ERROR");
                                            return 2;
                                        }
                                    }
                                    else
                                    {
										log_error("MODULATE MODE FREQ ERROR");
                                        return 2;
                                    }
                                }
                                else
                                {
									log_error("MODULATE MODE PHASE INTERVAL ERROR");
                                    return 2;
                                }
                                /**--------**/
                                break;

                            default:
                                break;
                        }
                    }
                    else
                    {
						log_error("wave riseorfailed time is error");
                        return 2;
                    }
                }
                else
                {
					log_error("wave polar is error ");
                    return 2;
                }
            }
            else
            {
				log_error("wave alternation mode is error");
                return 2;
            }
        }
        else
        {
			log_error("wave type is error");
            return 2;
        }
    }
    else
    {
		log_error("wave mode is error");
        return 2;
    }
    /****************************************************************************************************************************/
    stim_user_settings.wave_recipe_type = parameter->wave_recipe_type;
    stim_user_settings.wave_carrier_type = parameter->wave_carrier_type;
    stim_user_settings.wave_alternation_mode = parameter->wave_alternation_mode;
    stim_user_settings.wave_modulate_type = parameter->wave_modulate_type;
    stim_user_settings.wave_polar_mode = parameter->wave_polar_mode;
    /*****************************************/
    stim_user_settings.wave_frequency[0] = parameter->wave_frequency[0];
    stim_user_settings.wave_frequency[1] = parameter->wave_frequency[1];
    stim_user_settings.wave_frequency[2] = parameter->wave_frequency[2];

    stim_user_settings.wave_p_pulse_width[0] = parameter->wave_p_pulse_width[0];
    stim_user_settings.wave_p_pulse_width[1] = parameter->wave_p_pulse_width[1];
    stim_user_settings.wave_p_pulse_width[2] = parameter->wave_p_pulse_width[2];

    stim_user_settings.wave_p_n_interval = parameter->wave_p_n_interval;

    stim_user_settings.wave_n_pulse_width[0] = parameter->wave_n_pulse_width[0];
    stim_user_settings.wave_n_pulse_width[1] = parameter->wave_n_pulse_width[1];
    stim_user_settings.wave_n_pulse_width[2] = parameter->wave_n_pulse_width[2];
    /*****************************************/
    stim_user_settings.wave_rise_time = parameter->wave_rise_time;
    stim_user_settings.wave_fall_time = parameter->wave_fall_time;
    /*****************************************/
    stim_user_settings.wave_fre_vary_mode = parameter->wave_fre_vary_mode;
    stim_user_settings.wave_fre_vary_time = parameter->wave_fre_vary_time;
    /*****************************************/
    stim_user_settings.output_current = parameter->output_current;
    /*****************************************/
    stim_user_settings.burst_frequency = parameter->burst_frequency;
    stim_user_settings.burst_percent = parameter->burst_percent;
    /*****************************************/
    stim_user_settings.modulate_frequency = parameter->modulate_frequency;
    stim_user_settings.modulate_percent = parameter->modulate_percent;
    stim_user_settings.wave_modulate_depth = parameter->wave_modulate_depth;
    /****************************************************************************************************************************/
	g_ParaSetResault = 1;
	log_info("SET STIM PARA SUCESS");
    return 0;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void Stim_Power_On( void )
{
	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_ResetGpioPin(MCAL1_GPIO_STIM_BOOST_EN_OP);//PB12
		Mcal1_SetGpioPin(MCAL1_GPIO_STIM_POWER_EN_OP);//PB8
	} else {
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_BOOST_EN_OP);
		Mcal2_SetGpioPin(MCAL2_GPIO_STIM_POWER_EN_OP);
		
	}
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void Stim_Power_Off( void )
{
	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_SetGpioPin(MCAL1_GPIO_STIM_BOOST_EN_OP);
		Mcal1_ResetGpioPin(MCAL1_GPIO_STIM_POWER_EN_OP);
	} else {
		Mcal2_SetGpioPin(MCAL2_GPIO_STIM_BOOST_EN_OP);
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_POWER_EN_OP);
		
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 单刀单掷开关连通
Call By         : 
|******************************************************************************/
static void Stim_Spst_Connect( void )
{

	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_SetGpioPin(MCAL1_GPIO_STIM_SPST_EN_OP);
		
	} else {
		Mcal2_SetGpioPin(MCAL2_GPIO_STIM_SPST_EN_OP);
		
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 单刀单掷开关断开
Call By         : 
|******************************************************************************/
static void Stim_Spst_Disconnect( void )
{

	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_ResetGpioPin(MCAL1_GPIO_STIM_SPST_EN_OP);
		
	} else {
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_SPST_EN_OP);
		
	}
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 左桥臂打开
Call By         : 
|******************************************************************************/
static void Stim_Bridge_Left_On_Right_Off( void )
{

	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_ResetGpioPin(MCAL1_GPIO_STIM_CTL_POSI_EN_OP);/*PB14*/
		Mcal1_SetGpioPin(MCAL1_GPIO_STIM_CTL_NEGA_EN_OP);
		
		Mcal1_ResetGpioPin(MCAL1_GPIO_STIM_SPST_EN_OP);
		
	} else {
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_CTL_POSI_EN_OP);
		Mcal2_SetGpioPin(MCAL2_GPIO_STIM_CTL_NEGA_EN_OP);
		
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_SPST_EN_OP);
		
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 右桥臂打开
Call By         : 
|******************************************************************************/
static void Stim_Bridge_Left_Off_Right_On( void )
{

	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_SetGpioPin(MCAL1_GPIO_STIM_CTL_POSI_EN_OP);
		Mcal1_ResetGpioPin(MCAL1_GPIO_STIM_CTL_NEGA_EN_OP);
		
		Mcal1_ResetGpioPin(MCAL1_GPIO_STIM_SPST_EN_OP);
		
	} else {
		Mcal2_SetGpioPin(MCAL2_GPIO_STIM_CTL_POSI_EN_OP);
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_CTL_NEGA_EN_OP);
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_SPST_EN_OP);	
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 桥臂全部关闭
Call By         : 
|******************************************************************************/
static void Stim_Bridge_All_Off( void )
{
	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_SetGpioPin(MCAL1_GPIO_STIM_CTL_POSI_EN_OP);
		Mcal1_SetGpioPin(MCAL1_GPIO_STIM_CTL_NEGA_EN_OP);
		Mcal1_SetGpioPin(MCAL1_GPIO_STIM_SPST_EN_OP);
		
	} else {
		Mcal2_SetGpioPin(MCAL2_GPIO_STIM_CTL_POSI_EN_OP);
		Mcal2_SetGpioPin(MCAL2_GPIO_STIM_CTL_NEGA_EN_OP);
		Mcal2_SetGpioPin(MCAL2_GPIO_STIM_SPST_EN_OP);
		
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 电刺激定时器使能
Call By         : 
|******************************************************************************/
static void Stim_Timer_Enable( void )
{
	Mcal_HardTimerStart(MCAL_HARDTIMER_STIM);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 电刺激定时器失能
Call By         : 
|******************************************************************************/
static void Stim_Timer_Disable( void )
{
	Mcal_HardTimerStop(MCAL_HARDTIMER_STIM);
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 电刺激补偿
Call By         : 
|******************************************************************************/
static void Stim_Parameter_Compensate( void )
{
	/*计算公式*/
    if( stim_user_settings.output_current < 2.0f )
    {

    }
    else if( stim_user_settings.output_current < 3.0f )
    {

    }
    else if( stim_user_settings.output_current < 4.0f )
    {

    }
    else if( stim_user_settings.output_current < 5.0f )
    {

    }
    else if( stim_user_settings.output_current < 6.0f )
    {

    }
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 电刺激参数准备
Call By         : 
|******************************************************************************/
static void Stim_Para_Prepare( void )
{
    if(SYSM_GetDevRole() == MCU_MASTER){
        stim_proc_para.wave_out_stage = WAVE_STAGE_P_START;				/*重置输出状态标志位*/
    } else  {
        stim_proc_para.wave_out_stage = WAVE_STAGE_CHECK_M_OUTPUT;		/*重置输出状态标志位*/
    }

    //stim_proc_para.wave_out_stage = WAVE_STAGE_P_START;				/*重置输出状态标志位*/

    memset( multi_wave_buf_p, 0, sizeof( multi_wave_buf_p ) );
    memset( multi_wave_buf_n, 0, sizeof( multi_wave_buf_n ) );

    if( stim_user_settings.wave_alternation_mode == 1 )		/*交替模式*/
    {
        stim_proc_para.wave_alternation_turn = 0;			/*开始时的左右先后顺序*/
    }

    stim_proc_para.n_p_intensity_rate = stim_user_settings.wave_p_pulse_width[0] * 1.0f / stim_user_settings.wave_n_pulse_width[0];

    switch( stim_user_settings.wave_carrier_type )			/*脉宽处理(除去方波外,定义脉宽为1/2强度时间差)*/
    {
        case WAVE_TYPE_SQUARE:								/*方波*/

            stim_user_settings.wave_p_pulse_width[0] *= 1;
            stim_user_settings.wave_p_pulse_width[1] *= 1;
            stim_user_settings.wave_p_pulse_width[2] *= 1;

            stim_user_settings.wave_n_pulse_width[0] *= 1;
            stim_user_settings.wave_n_pulse_width[1] *= 1;
            stim_user_settings.wave_n_pulse_width[2] *= 1;

            stim_proc_para.wave_p_carrier_type = WAVE_TYPE_SQUARE;
            stim_proc_para.wave_n_carrier_type = WAVE_TYPE_SQUARE;
		
		

            break;

        case WAVE_TYPE_SIN:									/*正弦波*/

            stim_user_settings.wave_p_pulse_width[0] *= 1.5;
            stim_user_settings.wave_p_pulse_width[1] *= 1.5;
            stim_user_settings.wave_p_pulse_width[2] *= 1.5;

            stim_user_settings.wave_n_pulse_width[0] *= 1.5;
            stim_user_settings.wave_n_pulse_width[1] *= 1.5;
            stim_user_settings.wave_n_pulse_width[2] *= 1.5;

            stim_proc_para.wave_p_carrier_type = WAVE_TYPE_SIN;
            stim_proc_para.wave_n_carrier_type = WAVE_TYPE_SIN;
            break;

        case WAVE_TYPE_TRIANGLE:							/*三角波*/

            stim_user_settings.wave_p_pulse_width[0] *= 2;
            stim_user_settings.wave_p_pulse_width[1] *= 2;
            stim_user_settings.wave_p_pulse_width[2] *= 2;

            stim_user_settings.wave_n_pulse_width[0] *= 2;
            stim_user_settings.wave_n_pulse_width[1] *= 2;
            stim_user_settings.wave_n_pulse_width[2] *= 2;

            stim_proc_para.wave_p_carrier_type = WAVE_TYPE_TRIANGLE;
            stim_proc_para.wave_n_carrier_type = WAVE_TYPE_TRIANGLE;

            break;


        case WAVE_TYPE_EXP_TRIANGLE:						/*指数三角波*/
            stim_user_settings.wave_p_pulse_width[0] *= 2;
            stim_user_settings.wave_p_pulse_width[1] *= 2;
            stim_user_settings.wave_p_pulse_width[2] *= 2;

            stim_user_settings.wave_n_pulse_width[0] *= 2;
            stim_user_settings.wave_n_pulse_width[1] *= 2;
            stim_user_settings.wave_n_pulse_width[2] *= 2;

            stim_proc_para.wave_p_carrier_type = WAVE_TYPE_EXP_TRIANGLE;
            stim_proc_para.wave_n_carrier_type = WAVE_TYPE_EXP_TRIANGLE;

            break;


        case WAVE_TYPE_CI:									/*CI波*/
            stim_user_settings.wave_p_pulse_width[0] *= 1;
            stim_user_settings.wave_p_pulse_width[1] *= 1;
            stim_user_settings.wave_p_pulse_width[2] *= 1;

            stim_user_settings.wave_n_pulse_width[0] *= 5.46f;
            stim_user_settings.wave_n_pulse_width[1] *= 5.46f;
            stim_user_settings.wave_n_pulse_width[2] *= 5.46f;

            stim_proc_para.wave_p_carrier_type = WAVE_TYPE_SQUARE;
            stim_proc_para.wave_n_carrier_type = WAVE_TYPE_CI;

            break;

        default:
            break;
    }

    {   /*最小脉冲*/
        stim_proc_para.wave_frequency		= stim_user_settings.wave_frequency[0];

        stim_proc_para.wave_pulse_accumulator = 0;
        stim_proc_para.wave_pulse_total_ticks = ceil( 100000.0f / stim_user_settings.wave_frequency[0] );		/*单个完整脉冲消耗的ticks*/

        stim_proc_para.wave_p_adc_check_ticks	=	 stim_user_settings.wave_p_pulse_width[0] * 1.0f / 2.0f;	/*前半波ADC检测点*/

        stim_proc_para.wave_p_end_ticks		= stim_user_settings.wave_p_pulse_width[0];

        stim_proc_para.wave_interval_end_ticks = stim_user_settings.wave_p_pulse_width[0] + stim_user_settings.wave_p_n_interval;

        stim_proc_para.wave_n_adc_check_ticks	=  	 stim_user_settings.wave_p_pulse_width[0] +				/*后半波ADC检测点*/
                stim_user_settings.wave_p_n_interval + stim_user_settings.wave_n_pulse_width[0] * 1.0f / 2.0f;

        stim_proc_para.wave_n_end_ticks	= stim_user_settings.wave_p_pulse_width[0] +
                                          stim_user_settings.wave_p_n_interval + stim_user_settings.wave_n_pulse_width[0];
    }

    stim_proc_para.wave_rise_accumulator = 0;
    stim_proc_para.wave_rise_ticks = ( uint16_t )( stim_user_settings.wave_rise_time * 1000.0f );	/*协议里时间乘以10,此处*10/1000ms=100*/

    stim_proc_para.wave_fall_accumulator = ( uint16_t )( stim_user_settings.wave_fall_time * 1000.0f );
    stim_proc_para.wave_fall_ticks = ( uint16_t )( stim_user_settings.wave_fall_time * 1000.0f );

    switch( stim_user_settings.wave_recipe_type )	/*不同模式下的特性参数*/
    {
        case RECIPE_LF:
            stim_proc_para.wave_fre_vary_ticks = stim_user_settings.wave_fre_vary_time * 1000;	/*低频变频,1MS变化一次*/

            stim_proc_para.frequency_difference[0] = stim_user_settings.wave_frequency[1] - stim_user_settings.wave_frequency[0];
            stim_proc_para.frequency_difference[1] = stim_user_settings.wave_frequency[2] - stim_user_settings.wave_frequency[1];

            stim_proc_para.pulse_p_width_difference[0] = stim_user_settings.wave_p_pulse_width[1] - stim_user_settings.wave_p_pulse_width[0];
            stim_proc_para.pulse_p_width_difference[1] = stim_user_settings.wave_p_pulse_width[2] - stim_user_settings.wave_p_pulse_width[1];

            stim_proc_para.pulse_n_width_difference[0] = stim_user_settings.wave_n_pulse_width[1] - stim_user_settings.wave_n_pulse_width[0];
            stim_proc_para.pulse_n_width_difference[1] = stim_user_settings.wave_n_pulse_width[2] - stim_user_settings.wave_n_pulse_width[1];
            break;

        case RECIPE_MF_BURST:
            stim_proc_para.burst_accumulator = 0;		/*爆发占比*/
            stim_proc_para.burst_total_ticks = ceil( 100000.0f / stim_user_settings.burst_frequency  );		/*10US时基*/
            stim_proc_para.burst_valid_ticks = ceil( stim_proc_para.burst_total_ticks / 100.0f * stim_user_settings.burst_percent );
            break;

        case RECIPE_MF_MODULATE:
            stim_proc_para.modulate_accumulator = 0;	/*调制占比*/
            stim_proc_para.modulate_wave_point = 0;
            stim_proc_para.modulate_total_ticks = ceil( 1000.0f / stim_user_settings.modulate_frequency );		/*1MS时基*/
            stim_proc_para.modulate_valid_ticks = ceil( stim_proc_para.modulate_total_ticks / 100.0f * stim_user_settings.modulate_percent );
		log_info("totick[%d],vailed[%d]",stim_proc_para.modulate_total_ticks,stim_proc_para.modulate_valid_ticks);
            break;

        default:
            break;
    }

}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 电刺激继电器
Call By         : 
|******************************************************************************/
static void Relay_All_Off( void )
{
	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_ResetGpioPin(MCAL1_GPIO_STIM_EMG_ISO_OP);
		Mcal1_ResetGpioPin(MCAL1_GPIO_STIM_OR_EMG_OP);
		Mcal1_ResetGpioPin(MCAL1_GPIO_EMG_EN_OP);
		
	} else {
	  	Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_EMG_ISO_OP);
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_OR_EMG_OP);
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_EMG_EN_OP);
	}
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void Stim_On_Emg_Off(void)
{
	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_SetGpioPin(MCAL1_GPIO_STIM_EMG_ISO_OP); /*连接耐压隔离继电器*/
		Mcal1_SetGpioPin(MCAL1_GPIO_STIM_OR_EMG_OP);  /*选择电刺激功能*/
		Mcal1_ResetGpioPin(MCAL1_GPIO_EMG_EN_OP);       /*不选择右腿驱动*/
	} else {
		
		Mcal2_ResetGpioPin(MCAL2_GPIO_STIM_EMG_ISO_OP);  /*不连接耐压隔离继电器*/
		Mcal2_SetGpioPin(MCAL2_GPIO_STIM_OR_EMG_OP);     /*选择电刺激功能*/
		Mcal2_SetGpioPin(MCAL2_GPIO_STIM_EMG_EN_OP);     /*从机电刺激输出时,选择右腿驱动复用为输出引脚*/
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 电刺激停止
Call By         : 
|******************************************************************************/
static void Stim_Suspend( void )
{
    stim_proc_para.intensity_state =  STIM_INTENSITY_STOP;
    Stim_Timer_Disable();									/*停止定时器,开始输出*/
    //Stim_Current_Dac_Output( 0 );							/*DAC不输出*/
	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH1_STIMBOOST,0);
		Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,0);
	} else {
		Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH1_STIMBOOST,0);
		Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,0);
	}
    Stim_Bridge_All_Off();									/*关闭桥*/
	
   // One_Ms_SoftTimer_Stop();
    Stim_Power_Off();										/*停止供电*/
  //  Stim_Power_Dac_Output( 0 );								/*DC-DC的DAC输出0*/
    Relay_All_Off();										/*关闭继电器*/
   // Led_Off();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 电刺激上升阶段
Call By         : 
|******************************************************************************/
void Stim_Intensity_Up_Hold_Down( void )
{
    static float fall_down_current = 0.0f;
    if( stim_proc_para.wave_out_stage >= WAVE_STAGE_P_START )	/*正在电刺激中*/
    {
        /*****************************************************************************/
        if( ( stim_proc_para.wave_rise_ticks == 0 ) && ( stim_proc_para.wave_rise_accumulator == 0 ) && ( stim_proc_para.intensity_state ==  STIM_INTENSITY_RISE ) )	/*无上升时间*/
        {
            stim_proc_para.intensity_state =  STIM_INTENSITY_HOLD;
            /*强度计算*/
        }
        else if( stim_proc_para.intensity_state ==  STIM_INTENSITY_RISE )
        {
            if( stim_proc_para.wave_rise_accumulator < stim_proc_para.wave_rise_ticks )
            {
                stim_proc_para.wave_rise_accumulator++;
                //stim_proc_para.wave_current = stim_proc_para.wave_rise_accumulator * 1.0f / stim_proc_para.wave_rise_ticks * stim_user_settings.output_current;	/*当前电流强度*/

                stim_proc_para.output_p_current = stim_proc_para.wave_rise_accumulator * 1.0f / stim_proc_para.wave_rise_ticks * stim_user_settings.output_current;		/*当前电流强度*/
                stim_proc_para.output_n_current = stim_proc_para.output_p_current * stim_proc_para.n_p_intensity_rate;	/*当前电流强度*/
                fall_down_current = stim_proc_para.output_p_current;

                /*强度计算,限幅*/
                Wave_Table_Build( stim_proc_para.wave_p_carrier_type, multi_wave_buf_p, stim_user_settings.wave_p_pulse_width[0], stim_proc_para.output_p_current );
                Wave_Table_Build( stim_proc_para.wave_n_carrier_type, multi_wave_buf_n, stim_user_settings.wave_n_pulse_width[0], stim_proc_para.output_n_current );
            }
            else
            {
                stim_proc_para.intensity_state =  STIM_INTENSITY_HOLD;																			/*恒定阶段以设定值输出*/
                //stim_proc_para.wave_current = stim_proc_para.wave_current;
                stim_proc_para.output_p_current = stim_proc_para.wave_rise_accumulator * 1.0f / stim_proc_para.wave_rise_ticks * stim_user_settings.output_current;		/*当前电流强度*/
                stim_proc_para.output_n_current = stim_proc_para.output_p_current * stim_proc_para.n_p_intensity_rate;	/*当前电流强度*/
                fall_down_current = stim_proc_para.output_p_current;
				//log_info("holed on[%d][%.2f][%.2f][%d][%.2f]",stim_proc_para.wave_rise_accumulator,stim_proc_para.output_p_current,stim_user_settings.output_current,stim_user_settings.wave_recipe_type,stim_user_settings.burst_frequency);
                Wave_Table_Build( stim_proc_para.wave_p_carrier_type, multi_wave_buf_p, stim_user_settings.wave_p_pulse_width[0], stim_proc_para.output_p_current );
                Wave_Table_Build( stim_proc_para.wave_n_carrier_type, multi_wave_buf_n, stim_user_settings.wave_n_pulse_width[0], stim_proc_para.output_n_current );

            }
        }

        if( stim_proc_para.intensity_state ==  STIM_INTENSITY_HOLD )
        {
            stim_proc_para.output_p_current =  stim_user_settings.output_current;		/*当前电流强度*/
            stim_proc_para.output_n_current = stim_proc_para.output_p_current * stim_proc_para.n_p_intensity_rate;	/*当前电流强度*/
            fall_down_current = stim_proc_para.output_p_current;

            Wave_Table_Build( stim_proc_para.wave_p_carrier_type, multi_wave_buf_p, stim_user_settings.wave_p_pulse_width[0], stim_proc_para.output_p_current );
            Wave_Table_Build( stim_proc_para.wave_n_carrier_type, multi_wave_buf_n, stim_user_settings.wave_n_pulse_width[0], stim_proc_para.output_n_current );
        }
        /*****************************************************************************/
        if( stim_proc_para.intensity_state == STIM_INTENSITY_FALL )
        {
            if( stim_proc_para.wave_fall_ticks == 0 )
            {
                stim_proc_para.intensity_state =  STIM_INTENSITY_STOP;
                Stim_Suspend();
				/*如果是中频调制关闭调制输出*/
				if(stim_user_settings.wave_recipe_type == RECIPE_MF_MODULATE){
					g_ModulateStart = 0;
				}
            }
            else
            {
                if( stim_proc_para.wave_fall_accumulator > 0 )
                {
                    stim_proc_para.wave_fall_accumulator--;
                    //stim_proc_para.wave_current = stim_proc_para.wave_fall_accumulator * 1.0f / stim_proc_para.wave_fall_ticks * stim_user_settings.output_current;
                    stim_proc_para.output_p_current = stim_proc_para.wave_fall_accumulator * 1.0f / stim_proc_para.wave_fall_ticks * fall_down_current;						/*当前电流强度*/
                    stim_proc_para.output_n_current = stim_proc_para.output_p_current * stim_proc_para.n_p_intensity_rate;	/*当前电流强度*/
                    /*强度计算,限幅*/
                    Wave_Table_Build( stim_proc_para.wave_p_carrier_type, multi_wave_buf_p, stim_user_settings.wave_p_pulse_width[0], stim_proc_para.output_p_current );
                    Wave_Table_Build( stim_proc_para.wave_n_carrier_type, multi_wave_buf_n, stim_user_settings.wave_n_pulse_width[0], stim_proc_para.output_n_current );
                }
                else
                {
                    /*如果是中频调制关闭调制输出*/
					if(stim_user_settings.wave_recipe_type == RECIPE_MF_MODULATE){
						g_ModulateStart = 0;
					}
                    Stim_Suspend();
                }
            }
        }
        /*****************************************************************************/
    }
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 电刺激下降阶段 给0x33 电刺激启动停止命令使用。
Call By         : 
|******************************************************************************/
void Stim_Dummy_Stop( void )
{
    stim_proc_para.intensity_state = STIM_INTENSITY_FALL ;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 电刺激立刻停止阶段 给0x33 电刺激启动停止命令使用。
Call By         : 
|******************************************************************************/
void Stim_Stop( void )
{
    stim_proc_para.intensity_state =  STIM_INTENSITY_STOP;
    stim_user_settings.output_current = 0.0f;
    Stim_Timer_Disable();									/*停止定时器,开始输出*/
	
	if(SYSM_GetDevRole() == MCU_MASTER){
		Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH1_STIMBOOST,0);
		Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,0);
	} else {
		Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH1_STIMBOOST,0);
		Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,0);
	}
    //Stim_Current_Dac_Output( 0 );							/*DAC不输出*/
    Stim_Bridge_All_Off();									/*关闭桥*/
    //One_Ms_SoftTimer_Stop();
    Stim_Power_Off();										/*停止供电*/
    //Stim_Power_Dac_Output( 0 );								/*DC-DC的DAC输出0*/
    Relay_All_Off();										/*关闭继电器*/
	
	/*中频调制不开启*/
	g_ModulateStart = 0;
   // Led_Off();
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 电刺激开始阶段 给0x33 电刺激启动停止命令使用。
Call By         : 
|******************************************************************************/
void Stim_Start( void )
{
	/*参数设定失败不能开启电刺激*/
	if(g_ParaSetResault == 0){
		return;
	}
    float stim_vol = 0.0f;
    /*计算公式*/
    stim_vol = stim_user_settings.output_current * 0.5f + 10.0f;

    Stim_Parameter_Compensate();
	
    Stim_Para_Prepare();													/*工作参数确定*/

    Stim_Power_On();
    //Stim_Power_Dac_Output( Stim_Dac_Calculate( stim_vol ) );				/*设定刺激电路供电电压*/
	if(SYSM_GetDevRole() == MCU_MASTER){
		
		Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH1_STIMBOOST,Stim_Dac_Calculate( stim_vol ));
	} else {
		Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH1_STIMBOOST,Stim_Dac_Calculate( stim_vol ));
	}

    Stim_On_Emg_Off();
    //Delay_Ms( 100 );														/*等待升压、继电器*/
    //vTaskDelay(100);
	log_info("wave_recipe_type[%d]",stim_user_settings.wave_recipe_type);
	/*如果是中频调制开启调制功能*/
	wavepointcount = 0.0;
	if(stim_user_settings.wave_recipe_type == RECIPE_MF_MODULATE){
		g_ModulateStart = 1;
	}
    //One_Ms_SoftTimer_Start();
    Stim_Timer_Enable();													/*使能定时器,开始输出*/
	
	/*波形设置上升阶段*/
    stim_proc_para.intensity_state = STIM_INTENSITY_RISE ;
    //Led_On();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 变频阶段
Call By         : 
|******************************************************************************/
static void Stim_Variable_Statistic( void )
{
    static uint8_t us_to_ms = 0;	/*变频1ms变化一次,在10us ticks里调用转化*/
    if( stim_proc_para.intensity_state != STIM_INTENSITY_HOLD )		/*强度稳定时才开启变频的逻辑*/
    {
        return ;
    }
	if(stim_user_settings.wave_fre_vary_mode == WAVE_FRE_VARY_MODE ){
		us_to_ms++;
	} else {
		
	}
    
    if( ( stim_user_settings.wave_fre_vary_mode == WAVE_FRE_VARY_MODE ) && ( us_to_ms >= 100 ) )	/*100*10=1000us=1ms*/
    {
        us_to_ms = 0;
        stim_proc_para.wave_fre_vary_accumulator++;
    }
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 变频阶段
Call By         : 
|******************************************************************************/
void Stim_Variable_Frequency( void )
{
    /*强度稳定阶段、并且为变频模式,才执行变频逻辑*/
    if( ( stim_proc_para.intensity_state != STIM_INTENSITY_HOLD ) ||  ( stim_user_settings.wave_fre_vary_mode == WAVE_NONE_FRE_VARY_MODE ) || ( stim_proc_para.wave_fre_vary_ticks == 0 )  )		/*强度稳定时才开启变频的逻辑*/
    {
        return ;
    }

    if( stim_proc_para.wave_fre_vary_accumulator < ( stim_proc_para.wave_fre_vary_ticks / 2 ) )	/*<1变2>*/
    {
        stim_proc_para.wave_frequency = stim_user_settings.wave_frequency[0] +
                                        stim_proc_para.frequency_difference[0] * stim_proc_para.wave_fre_vary_accumulator / ( stim_proc_para.wave_fre_vary_ticks / 2 );

        stim_proc_para.wave_pulse_total_ticks = ceil( 100000.0f / stim_proc_para.wave_frequency );	/*单个完整脉冲消耗的ticks,控制频率*/

        {
            stim_proc_para.output_p_width = stim_user_settings.wave_p_pulse_width[0] +
                                            stim_proc_para.pulse_p_width_difference[0] * stim_proc_para.wave_fre_vary_accumulator / ( stim_proc_para.wave_fre_vary_ticks / 2 );

            stim_proc_para.output_n_width = stim_user_settings.wave_n_pulse_width[0] +
                                            stim_proc_para.pulse_n_width_difference[0] * stim_proc_para.wave_fre_vary_accumulator / ( stim_proc_para.wave_fre_vary_ticks / 2 );

            stim_proc_para.wave_p_adc_check_ticks	=	 stim_proc_para.output_p_width * 3.0f / 4.0f;	/*前半波ADC检测点*/
            stim_proc_para.wave_p_end_ticks		= stim_proc_para.output_p_width;
            stim_proc_para.wave_interval_end_ticks = stim_proc_para.output_p_width + stim_user_settings.wave_p_n_interval;
            stim_proc_para.wave_n_adc_check_ticks	=  	 stim_proc_para.output_p_width + stim_user_settings.wave_p_n_interval + stim_proc_para.output_n_width * 3.0f / 4.0f; /*后半波ADC检测点*/
            stim_proc_para.wave_n_end_ticks	= stim_proc_para.output_p_width + stim_user_settings.wave_p_n_interval + stim_proc_para.output_n_width;

            Wave_Table_Build( stim_proc_para.wave_p_carrier_type, multi_wave_buf_p, stim_proc_para.output_p_width, stim_proc_para.output_p_current );
            Wave_Table_Build( stim_proc_para.wave_n_carrier_type, multi_wave_buf_n, stim_proc_para.output_n_width, stim_proc_para.output_n_current );
//			Debug_Printf("n_w is %d\r\n",stim_proc_para.output_n_width);
        }
        //Debug_Printf( "fre1_ticks is %d\r\n", stim_proc_para.wave_pulse_total_ticks );
    }
    else if( stim_proc_para.wave_fre_vary_accumulator < stim_proc_para.wave_fre_vary_ticks )	/*2变3*/
    {
        stim_proc_para.wave_frequency = stim_user_settings.wave_frequency[1] +
                                        stim_proc_para.frequency_difference[1] * ( stim_proc_para.wave_fre_vary_accumulator - stim_proc_para.wave_fre_vary_ticks / 2 ) / ( stim_proc_para.wave_fre_vary_ticks / 2 );

        stim_proc_para.wave_pulse_total_ticks = ceil( 100000.0f / stim_proc_para.wave_frequency );	/*单个完整脉冲消耗的ticks,控制频率*/

        {
            stim_proc_para.output_p_width = stim_user_settings.wave_p_pulse_width[1] +
                                            stim_proc_para.pulse_p_width_difference[1] * ( stim_proc_para.wave_fre_vary_accumulator - stim_proc_para.wave_fre_vary_ticks / 2 ) / ( stim_proc_para.wave_fre_vary_ticks / 2 );

            stim_proc_para.output_n_width = stim_user_settings.wave_n_pulse_width[1] +
                                            stim_proc_para.pulse_n_width_difference[1] * ( stim_proc_para.wave_fre_vary_accumulator - stim_proc_para.wave_fre_vary_ticks / 2 ) / ( stim_proc_para.wave_fre_vary_ticks / 2 );

            stim_proc_para.wave_p_adc_check_ticks	=	 stim_proc_para.output_p_width * 3.0f / 4.0f;	/*前半波ADC检测点*/
            stim_proc_para.wave_p_end_ticks		= stim_proc_para.output_p_width;
            stim_proc_para.wave_interval_end_ticks = stim_proc_para.output_p_width + stim_user_settings.wave_p_n_interval;
            stim_proc_para.wave_n_adc_check_ticks	=  	 stim_proc_para.output_p_width + stim_user_settings.wave_p_n_interval + stim_proc_para.output_n_width * 3.0f / 4.0f; /*后半波ADC检测点*/
            stim_proc_para.wave_n_end_ticks	= stim_proc_para.output_p_width + stim_user_settings.wave_p_n_interval + stim_proc_para.output_n_width;

            Wave_Table_Build( stim_proc_para.wave_p_carrier_type, multi_wave_buf_p, stim_proc_para.output_p_width, stim_proc_para.output_p_current );
            Wave_Table_Build( stim_proc_para.wave_n_carrier_type, multi_wave_buf_n, stim_proc_para.output_n_width, stim_proc_para.output_n_current );
//			Debug_Printf("n_w is %d\r\n",stim_proc_para.output_n_width);
        }
        //Debug_Printf( "fre2_ticks is %d\r\n", stim_proc_para.wave_pulse_total_ticks );
    }
    else	/*一轮结束,清零,重新开始*/
    {
        stim_proc_para.wave_fre_vary_accumulator = 0;
    }

//    }

}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 低频阶段
Call By         : 
|******************************************************************************/
static void Lf_Mf_BurstWave_Generation( void )
{
    static uint8_t mutex_master_delay = 0;
    uint32_t mutex_difference = 0;
	static uint32_t count = 0;
	
	

    stim_proc_para.wave_pulse_accumulator++;																	/*波形计数累加值,一个波完成后,该数值清零*/
    stim_proc_para.burst_accumulator++;

    switch ( stim_proc_para.wave_out_stage )																	/*根据波形的不同阶段,执行对应的逻辑*/
    {
	
        case WAVE_STAGE_CHECK_M_OUTPUT:
            if( gpio_input_bit_get ( S_STIM_MUTEX_PORT, S_STIM_MUTEX_PIN ) == SET )								/*主机正在输出,捕获不输出状态*/
            {
                current_moment_point = Systick_Current_Value_Get( CURRENT );
                mutex_difference = Time_Difference_Get( rise_moment_point, current_moment_point );

                if( ( stim_proc_para.wave_pulse_total_ticks - stim_proc_para.wave_n_end_ticks - ceil( mutex_difference / 10.0F ) - 3 ) > \
                        stim_proc_para.wave_n_end_ticks ) 					/*时间足够输出,预留30US*/
                {
                    stim_proc_para.wave_out_stage = WAVE_STAGE_P_START;		/*直接开始输出*/
                }
                else														/*时间不足输出*/
                {
                    stim_proc_para.wave_out_stage = WAVE_STAGE_CHECK_M_LOW;	/*等待低*/
                }
            }
            else
            {
                stim_proc_para.wave_out_stage = WAVE_STAGE_CHECK_M_HIGH;
            }
            break;

        case WAVE_STAGE_CHECK_M_LOW:
            if( gpio_input_bit_get ( S_STIM_MUTEX_PORT, S_STIM_MUTEX_PIN ) == RESET )								/*捕获到不输出状态*/
            {
                stim_proc_para.wave_out_stage = WAVE_STAGE_CHECK_M_HIGH;
            }
            break;

        case WAVE_STAGE_CHECK_M_HIGH:
            if( gpio_input_bit_get ( S_STIM_MUTEX_PORT, S_STIM_MUTEX_PIN ) == SET )								/*捕获到不输出状态*/
            {
                stim_proc_para.wave_out_stage = WAVE_STAGE_P_START;
            }
            break;


        /* 波形初始化状态 */
        case WAVE_STAGE_P_START:																				
				if(count++>=1000){
		      count = 0;
		   //log_info("WAVE_STAGE_P_START%d%d",stim_user_settings.wave_n_pulse_width[0],stim_user_settings.wave_p_pulse_width[0]);
					
	     }
          
		    /*主机先抢占总线输出*/
			if(SYSM_GetDevRole() == MCU_MASTER){
				 gpio_bit_reset( M_STIM_MUTEX_PORT, M_STIM_MUTEX_PIN );
			}
			/*开始打点描绘上半波图形*/
			stim_proc_para.wave_table_pointer_counter = 0;	
			if(SYSM_GetDevRole() == MCU_MASTER){
				Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,multi_wave_buf_p[stim_proc_para.wave_table_pointer_counter++]);
			} else {
				
				Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,multi_wave_buf_p[stim_proc_para.wave_table_pointer_counter++]);
			}
            													/*波形点置0*/
           // Stim_Current_Dac_Output( multi_wave_buf_p[stim_proc_para.wave_table_pointer_counter++] );			/*DAC输出波形对应的数据点*/
			/*如果是交替输出波形-每个周期结束后 管子的开关顺序反转*/
            if( stim_proc_para.wave_alternation_turn == 0 )														
            {
                Stim_Bridge_Left_On_Right_Off();
            }
            else
            {
                Stim_Bridge_Left_Off_Right_On();
            }
            /**********************************************/
            stim_proc_para.wave_out_stage = WAVE_STAGE_P_CHECK;													/*下个状态为正极检测电流ADC*/
            break;

        case WAVE_STAGE_P_CHECK:	
			
         	/*一直输出上半波脉宽的点 wave_p_adc_check_ticks 这个值怎么来的*/
			if(SYSM_GetDevRole() == MCU_MASTER){
				Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,multi_wave_buf_p[stim_proc_para.wave_table_pointer_counter++]);
			} else {
				
				Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,multi_wave_buf_p[stim_proc_para.wave_table_pointer_counter++]);
			}
            //Stim_Current_Dac_Output( multi_wave_buf_p[stim_proc_para.wave_table_pointer_counter++] );			/*DAC输出波形对应的数据点*/
            if ( stim_proc_para.wave_pulse_accumulator >= stim_proc_para.wave_p_adc_check_ticks )				/*累加值为正极性脉宽的4分之3，在此位置检测ADC*/
            {
                if ( stim_proc_para.wave_alternation_turn == 0 )												/* 交替输出判断 */
                {
                }
               else
                {
                }


                stim_proc_para.wave_out_stage = WAVE_STAGE_P_STOP;												/*下个状态为正极结束状态*/
            }

            break;


        /*正弦波以及异形波脉宽需要调整*/
        case WAVE_STAGE_P_STOP:																				
            	/*当前状态为正极结束状态*/
            if ( stim_proc_para.wave_pulse_accumulator > stim_proc_para.wave_p_end_ticks )					/*累加值累加到脉宽结束*/
            {

                /*没有相间间隔不输出波形-延时一会在开始输出P极性波形*/
                if( stim_user_settings.wave_p_n_interval == 0 )													/*前半波与后半波没有间隔,直接跳到后半波*/
                {
                    stim_proc_para.wave_table_pointer_counter = 0 ;												/*波形点下标计数值清0*/
                    /**********************************************/
                    //Stim_Current_Dac_Output( 0 );		/*输出DAC对应点数据*/
					if(SYSM_GetDevRole() == MCU_MASTER){
						Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,0);
					} else {
						Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,0);
					}
                    __NOP();
                    __NOP();
                    __NOP();
                    __NOP();
                    __NOP();
                    __NOP();
					if(SYSM_GetDevRole() == MCU_MASTER){
						Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++]);
					} else {
						
						Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++]);
					}
                    //Stim_Current_Dac_Output( multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++] );		/*输出DAC对应点数据*/
					/*进行交替和单双极的判断*/
                    if ( stim_proc_para.wave_alternation_turn == 0 )												
                    {
                        if( stim_user_settings.wave_polar_mode == WAVE_BIPOLAR )
                        {
                            Stim_Bridge_Left_Off_Right_On();
                        }
                        else
                        {
                            Stim_Bridge_Left_On_Right_Off();
                        }
                    }
                    else
                    {
                        if( stim_user_settings.wave_polar_mode == WAVE_BIPOLAR )
                        {
                            Stim_Bridge_Left_On_Right_Off();
                        }
                        else
                        {
                            Stim_Bridge_Left_Off_Right_On();
                        }
                    }
                    /**********************************************/

                    stim_proc_para.wave_out_stage = WAVE_STAGE_N_CHECK;												/*设置下个状态为负极电流ADC检测状态*/
//                    Debug_Printf( "%d,%d\r\n", stim_proc_para.wave_table_pointer_counter, multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter] );
                }
                else																								/*前半波与后半波之间有间隔,进入间歇阶段*/
                {
                    //Stim_Current_Dac_Output( 0 );
					if(SYSM_GetDevRole() == MCU_MASTER){
						Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,0);
					} else {
						
						Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,0);
					}
					
                    stim_proc_para.wave_out_stage = WAVE_STAGE_P_N_INTERVAL;
                }
            }
            else
            {
				/*正极没有结束一直打点输出图像*/
                //Stim_Current_Dac_Output( multi_wave_buf_p[stim_proc_para.wave_table_pointer_counter++] );		/*DAC输出对应的数据点*/
				if(SYSM_GetDevRole() == MCU_MASTER){
					Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,multi_wave_buf_p[stim_proc_para.wave_table_pointer_counter++]);
				} else {
					Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,multi_wave_buf_p[stim_proc_para.wave_table_pointer_counter++]);
				}
            }
            break;


        case WAVE_STAGE_P_N_INTERVAL:																			/*当前状态为死区状态*/

            if ( stim_proc_para.wave_pulse_accumulator > stim_proc_para.wave_interval_end_ticks )				/*累加器累加到死区结束,开始负极波形输出*/
            {
                stim_proc_para.wave_table_pointer_counter = 0;													/*波形点下标计数值清0*/
                /**********************************************/
                //Stim_Current_Dac_Output( multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++] );		/*输出DAC对应点数据*/
					if(SYSM_GetDevRole() == MCU_MASTER){
						Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++]);
					} else {
						
						Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++]);
					}
                if ( stim_proc_para.wave_alternation_turn == 0 )												/*进行交替和单双极的判断*/
                {
                    if( stim_user_settings.wave_polar_mode == WAVE_BIPOLAR )
                    {
                        Stim_Bridge_Left_Off_Right_On();
                    }
                    else
                    {
                        Stim_Bridge_Left_On_Right_Off();
                    }
                }
                else
                {
                    if( stim_user_settings.wave_polar_mode == WAVE_BIPOLAR )
                    {
                        Stim_Bridge_Left_On_Right_Off();
                    }
                    else
                    {
                        Stim_Bridge_Left_Off_Right_On();
                    }
                }
                /**********************************************/

                stim_proc_para.wave_out_stage = WAVE_STAGE_N_CHECK;												/*设置下个状态为负极电流ADC检测状态*/
//                Debug_Printf( "%d,%d\r\n", stim_proc_para.wave_table_pointer_counter, multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter] );
            }
            break;


        case WAVE_STAGE_N_CHECK:																				/*当前状态为负极电流ADC检测状态*/

            if ( stim_proc_para.wave_pulse_accumulator > stim_proc_para.wave_n_adc_check_ticks )				/*负极波形已达到4分之3*/
            {
//					u16ADC_Buf = StimCur_ADC(u8Chan);															/* 读取ADC采样值 */
                if ( stim_proc_para.wave_alternation_turn == 0 )												/* 交替输出 */
                {

                }
                else
                {
                }
//                stim_vol = Stim_Output_Voltage_Get();

                stim_proc_para.wave_out_stage = WAVE_STAGE_N_STOP;												/*设置下个状态为负极结束状态*/
            }
            //Stim_Current_Dac_Output( multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++] );
			if(SYSM_GetDevRole() == MCU_MASTER){
				Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++]);
			} else {
				Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++]);
			}
//            Debug_Printf( "%d,%d\r\n", stim_proc_para.wave_table_pointer_counter, multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter] );
            break;


        case WAVE_STAGE_N_STOP:																					/*当前状态为负极结束状态*/
            if ( stim_proc_para.wave_pulse_accumulator > stim_proc_para.wave_n_end_ticks )						/*有效波形已经结束*/
            {
                //Stim_Current_Dac_Output( 0 );

                Stim_Bridge_All_Off();
                mutex_master_delay = 0;
                if(SYSM_GetDevRole() == MCU_MASTER){
                
                    stim_proc_para.wave_out_stage = WAVE_STAGE_M_WAIT;
                } else
                {
                    stim_proc_para.wave_out_stage = WAVE_STAGE_SPARE;
                }

//                stim_p.wave_single_finish = 1;																/*一个波形周期执行完*/
                //osSemaphoreRelease( Stim_Vary_SemaphoresHandle );
				if(stim_user_settings.wave_fre_vary_mode == WAVE_FRE_VARY_MODE ){
					AppOs_ReleaseSem(AppOs_GetSemListHandle(APPOS_VARFREQ_SEM),1);
				}
				
				
                /*设置状态为空白状态*/
//                Debug_Printf( "out_v is %.1f\r\n", stim_vol );
            }
            else
            {
               // Stim_Current_Dac_Output( multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++] );			/*DAC输出对应的波形数据*/
//                Debug_Printf( "%d,%d\r\n", stim_proc_para.wave_table_pointer_counter, multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter] );
				if(SYSM_GetDevRole() == MCU_MASTER){
					Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++]);
				} else {
					Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,multi_wave_buf_n[stim_proc_para.wave_table_pointer_counter++]);
				}
            }
            break;

        case WAVE_STAGE_M_WAIT:
            mutex_master_delay++;
            if( mutex_master_delay >= 3 )
            {
                gpio_bit_set( M_STIM_MUTEX_PORT, M_STIM_MUTEX_PIN );
                stim_proc_para.wave_out_stage = WAVE_STAGE_SPARE;
            }
            break;


        case WAVE_STAGE_SPARE:																					/*设置状态为波形空白状态,正负向皆无波形输出*/
//            stim_p.wave_is_stiming = 0;																		/*波形未输出*/

            if ( stim_proc_para.wave_pulse_accumulator >= stim_proc_para.wave_pulse_total_ticks )				/*整个周期的时间已经结束*/
            {
                if(SYSM_GetDevRole() == MCU_SLAVE){
                    /*等待总线拉低*/
                    if( gpio_input_bit_get ( S_STIM_MUTEX_PORT, S_STIM_MUTEX_PIN ) != SET )
                    {
						log_info("wait slave");
                        break;
                    }
                }

                stim_proc_para.wave_out_stage = WAVE_STAGE_P_START;												/*重新下一个周期,状态复位*/

                stim_proc_para.wave_pulse_accumulator = 0;														/*周期累加器清0*/
                stim_proc_para.wave_table_pointer_counter = 0;

                if ( stim_user_settings.wave_alternation_mode == WAVE_INVERTER )								/*交替输出判断*/
                {
                    if ( stim_proc_para.wave_alternation_turn == 0 )											/*交换H桥先后顺序*/
                    {
                        stim_proc_para.wave_alternation_turn = 1;
                    }
                    else
                    {
                        stim_proc_para.wave_alternation_turn = 0;
                    }
                }
                else
                {
                    stim_proc_para.wave_alternation_turn = 0;													/*非交替下的默认先后顺序*/
                }


                Stim_Bridge_All_Off();


                /*判断是否进入爆发模式*/
                if( stim_user_settings.wave_recipe_type == RECIPE_MF_BURST )	/*爆发模式有间断输出*/
                {
                    if( stim_proc_para.burst_accumulator > stim_proc_para.burst_valid_ticks )
                    {
                        stim_proc_para.wave_out_stage = WAVE_STAGE_MIDFRE_IDLE;
                    }
                }
                else
                {
                    stim_proc_para.burst_accumulator = 0;
                }
            }

            break;

        case WAVE_STAGE_MIDFRE_IDLE:
            if( stim_user_settings.wave_recipe_type == RECIPE_MF_BURST )
            {
                if( stim_proc_para.burst_accumulator > stim_proc_para.burst_total_ticks )
                {
                    stim_proc_para.burst_accumulator = 0;
					//Stim_Bridge_All_Off();
					stim_proc_para.wave_pulse_accumulator = 0;
                    stim_proc_para.wave_out_stage = WAVE_STAGE_P_START;
                }
            }


            break;

        default:
            stim_proc_para.wave_out_stage = WAVE_STAGE_P_START;
            break;
    }
    Stim_Variable_Statistic();

}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 中频调制阶段
Call By         : 
|******************************************************************************/
static void Mf_Modulate_Wave_Generation( void )
{
    stim_proc_para.wave_pulse_accumulator++;																	/*波形计数累加值,一个波完成后,该数值清零*/
    stim_proc_para.burst_accumulator++;

    switch ( stim_proc_para.wave_out_stage )																	/*根据波形的不同阶段,执行对应的逻辑*/
    {
        /* 波形初始化状态 */
        case WAVE_STAGE_P_START:																				/*当前状态为正极输出开始*/

            /**********************************************/
            if( stim_proc_para.wave_alternation_turn == 0 )														/*电刺激交替输出判断*/
            {
                Stim_Bridge_Left_On_Right_Off();
            }
            else
            {
                Stim_Bridge_Left_Off_Right_On();
            }
            /**********************************************/
            stim_proc_para.wave_out_stage = WAVE_STAGE_P_CHECK;													/*下个状态为正极检测电流ADC*/
            break;

        case WAVE_STAGE_P_CHECK:																				/*当前状态为正极检测电流ADC*/

            if ( stim_proc_para.wave_pulse_accumulator >= stim_proc_para.wave_p_adc_check_ticks )				/*累加值为正极性脉宽的4分之3，在此位置检测ADC*/
            {
                if ( stim_proc_para.wave_alternation_turn == 0 )												/* 交替输出判断 */
                {
                }
                else
                {
                }

                stim_proc_para.wave_out_stage = WAVE_STAGE_P_STOP;												/*下个状态为正极结束状态*/
            }

            break;

        case WAVE_STAGE_P_STOP:																					/*当前状态为正极结束状态*/

            if ( stim_proc_para.wave_pulse_accumulator > stim_proc_para.wave_p_end_ticks )					/*累加值累加到脉宽结束*/
            {


                //Stim_Bridge_All_Off();

                if( stim_user_settings.wave_p_n_interval == 0 )													/*前半波与后半波没有间隔,直接跳到后半波*/
                {
                    /**********************************************/
                    if ( stim_proc_para.wave_alternation_turn == 0 )											/*进行交替和单双极的判断*/
                    {
                        if( stim_user_settings.wave_polar_mode == WAVE_BIPOLAR )
                        {
                            Stim_Bridge_Left_Off_Right_On();
                        }
                        else
                        {
                            Stim_Bridge_Left_On_Right_Off();
                        }
                    }
                    else
                    {
                        if( stim_user_settings.wave_polar_mode == WAVE_BIPOLAR )
                        {
                            Stim_Bridge_Left_On_Right_Off();
                        }
                        else
                        {
                            Stim_Bridge_Left_Off_Right_On();
                        }
                    }
                    /**********************************************/

                    stim_proc_para.wave_out_stage = WAVE_STAGE_N_CHECK;												/*设置下个状态为负极电流ADC检测状态*/
                }
                else																								/*前半波与后半波之间有间隔,进入间歇阶段*/
                {
                    Stim_Bridge_All_Off();
                    stim_proc_para.wave_out_stage = WAVE_STAGE_P_N_INTERVAL;
                }
            }
            else
            {

            }
            break;


        case WAVE_STAGE_P_N_INTERVAL:																			/*当前状态为死区状态*/

            if ( stim_proc_para.wave_pulse_accumulator > stim_proc_para.wave_interval_end_ticks )				/*累加器累加到死区结束,开始负极波形输出*/
            {
                /**********************************************/
                if ( stim_proc_para.wave_alternation_turn == 0 )												/*进行交替和单双极的判断*/
                {
                    if( stim_user_settings.wave_polar_mode == WAVE_BIPOLAR )
                    {
                        Stim_Bridge_Left_Off_Right_On();
                    }
                    else
                    {
                        Stim_Bridge_Left_On_Right_Off();
                    }
                }
                else
                {
                    if( stim_user_settings.wave_polar_mode == WAVE_BIPOLAR )
                    {
                        Stim_Bridge_Left_On_Right_Off();
                    }
                    else
                    {
                        Stim_Bridge_Left_Off_Right_On();
                    }
                }
                /**********************************************/

                stim_proc_para.wave_out_stage = WAVE_STAGE_N_CHECK;												/*设置下个状态为负极电流ADC检测状态*/
            }
            break;


        case WAVE_STAGE_N_CHECK:																				/*当前状态为负极电流ADC检测状态*/

            if ( stim_proc_para.wave_pulse_accumulator > stim_proc_para.wave_n_adc_check_ticks )				/*负极波形已达到4分之3*/
            {
                if ( stim_proc_para.wave_alternation_turn == 0 )												/* 交替输出 */
                {

                }
                else
                {
                }

                stim_proc_para.wave_out_stage = WAVE_STAGE_N_STOP;												/*设置下个状态为负极结束状态*/
            }

            break;


        case WAVE_STAGE_N_STOP:																					/*当前状态为负极结束状态*/
            if ( stim_proc_para.wave_pulse_accumulator > stim_proc_para.wave_n_end_ticks )						/*有效波形已经结束*/
            {
                Stim_Bridge_All_Off();

                stim_proc_para.wave_out_stage = WAVE_STAGE_SPARE;												/*设置状态为空白状态*/
            }
            else
            {

            }
            break;


        case WAVE_STAGE_SPARE:																					/*设置状态为波形空白状态,正负向皆无波形输出*/

            if ( stim_proc_para.wave_pulse_accumulator >= stim_proc_para.wave_pulse_total_ticks )				/*整个周期的时间已经结束*/
            {
                stim_proc_para.wave_pulse_accumulator = 0;														/*周期累加器清0*/
                stim_proc_para.wave_out_stage = WAVE_STAGE_P_START;												/*重新下一个周期,状态复位*/

                if ( stim_user_settings.wave_alternation_mode == WAVE_INVERTER )								/*交替输出判断*/
                {
                    if ( stim_proc_para.wave_alternation_turn == 0 )											/*交换H桥先后顺序*/
                    {
                        stim_proc_para.wave_alternation_turn = 1;
                    }
                    else
                    {
                        stim_proc_para.wave_alternation_turn = 0;
                    }
                }
                else
                {
                    stim_proc_para.wave_alternation_turn = 0;													/*非交替下的默认先后顺序*/
                }

                Stim_Bridge_All_Off();
            }

            break;

        default:
            stim_proc_para.wave_out_stage = WAVE_STAGE_P_START;
            break;
    }
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 调制阶段
Call By         : 
|******************************************************************************/

void Stim_Modulate( void )
{
    //if( (stim_user_settings.wave_recipe_type != RECIPE_MF_MODULATE)||(g_ModulateStart == 0) )
	   if(g_ModulateStart == 0){
		  return; 
	   }
		
    // static float wave_point_modulate = 0;
    float new_depth = 0.0f;

    float depth = 0.0f;

    float dac_top_value = 0.0f;
    float dac_bottom_dac = 0.0f;

	
    stim_proc_para.modulate_accumulator++;
    /*计算公式*/
    if( stim_proc_para.modulate_accumulator <= (stim_proc_para.modulate_valid_ticks) )				/*调制占比有效输出时间*/
    {
        if( stim_proc_para.modulate_wave_point == 0 )
        {
            dac_top_value = DAC_FORMULA_OFFSET + DAC_CURRENT_FACTOR * stim_proc_para.output_p_current;
            dac_bottom_dac = DAC_FORMULA_OFFSET + DAC_CURRENT_FACTOR * ( 1.0f - stim_user_settings.wave_modulate_depth / 100.0f ) / ( 1.0f + stim_user_settings.wave_modulate_depth / 100.0f ) * stim_proc_para.output_p_current;
            new_depth = ( dac_top_value - dac_bottom_dac ) / ( dac_top_value + dac_bottom_dac );

            //Debug_Printf( "top is %f,bottom is %f,new_depth is %f\r\n", dac_top_value, dac_bottom_dac, new_depth );
            t_period = stim_proc_para.modulate_valid_ticks;							/*MS*/

            depth = ( 1.0f - new_depth  ) / ( 1.0f + new_depth  );

            for( uint8_t i = 0; i < 180; i++ )
            {
                modulate_test_buf[i] = ( depth + ( 1 - depth ) * ( ( float )modulate_table[i] * 1.0f / 4095.0f ) ) * ( dac_top_value );
            }
        }

        //stim_proc_para.modulate_wave_point += ( ( 180.0f  ) / t_period );				/*联动*/
		//stim_proc_para.modulate_wave_point = (float)(stim_proc_para.modulate_wave_point+( ( 180.0f  ) / t_period ));
		
		wavepointcount += ( ( 180.0f  ) / t_period );	
		stim_proc_para.modulate_wave_point  = wavepointcount;
		log_info("modulate_wave_point[%.2f][%d][%.2f]",wavepointcount,stim_proc_para.modulate_accumulator,( 180.0f  ) / t_period);
        if( stim_proc_para.modulate_wave_point >= ( 180  ) )							/*联动*/
        {
			//log_info("modulate_wave_point[%.2f][%d][%.2f][%d]",stim_proc_para.modulate_wave_point,stim_proc_para.modulate_valid_ticks,( 180.0f  ) / t_period,stim_proc_para.modulate_accumulator);
            stim_proc_para.modulate_wave_point = 0;
			wavepointcount = 0;
        }
        //Stim_Current_Dac_Output( modulate_test_buf[( uint8_t )stim_proc_para.modulate_wave_point ] );
//        Debug_Printf( "%d\r\n", modulate_test_buf[( uint8_t )stim_proc_para.modulate_wave_point ] );
		if(SYSM_GetDevRole() == MCU_MASTER){
			Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,modulate_test_buf[(uint8_t)stim_proc_para.modulate_wave_point++]);
		} else {
			Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,modulate_test_buf[(uint8_t)stim_proc_para.modulate_wave_point++]);
		}
    }
    else if( stim_proc_para.modulate_accumulator <= stim_proc_para.modulate_total_ticks )		/*调制占比无效输出时间*/
    {
        //Stim_Current_Dac_Output( 78 );
		if(SYSM_GetDevRole() == MCU_MASTER){
			Mcal1_DacSetOutValue(MCAL1_DAC0_STIM,MCAL1_DAC0CH0_STIMCUR,78);
		} else {
			Mcal2_DacSetOutValue(MCAL2_DAC0_STIM,MCAL2_DAC0CH0_STIMCUR,78);
		}
    }
    else																						/*一个周期结束,清零*/
    {
		stim_proc_para.wave_pulse_accumulator = 0;																	/*波形计数累加值,一个波完成后,该数值清零*/
        stim_proc_para.burst_accumulator = 0;
        stim_proc_para.modulate_accumulator = 0;
        stim_proc_para.modulate_wave_point = 0;													/*波形点位置同步清零*/
//        Debug_Printf( "--------\r\n" );
		stim_proc_para.wave_out_stage = WAVE_STAGE_P_START;
    }
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 波形发生主函数
Call By         : 
|******************************************************************************/
static void Stim_Wave_GenerationMainFunction(void)
{
	
   switch( stim_user_settings.wave_recipe_type )
	{
		case RECIPE_LF:					/*低频电刺激方案*/
		case RECIPE_MF_BURST:			/*中频爆发方案*/
			Lf_Mf_BurstWave_Generation();
			break;

		case RECIPE_MF_MODULATE:		/*中频调制方案*/
			Mf_Modulate_Wave_Generation();
			break;

		default:
			break;
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 电刺激初始化
Call By         : 
|******************************************************************************/
void Stim_Init( void )
{
    stim_proc_para.intensity_state =  STIM_INTENSITY_STOP;
	
	fac_us = ( float ) SystemCoreClock / 1000000.0f;
    fac_ms = 1000 / configTICK_RATE_HZ;	
	
	Stim_Ctrl_Pin_Init();
	
	Mcal_HardTimerSetCallFun(MCAL_HARDTIMER_STIM,Stim_Wave_GenerationMainFunction);

	
}

