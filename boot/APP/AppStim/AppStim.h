/*******************************************************************************
|  File Name:  platform_config.h
|  Description:  Implementation of the Lib Config Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD
|     All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun              MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/

#if!defined (__APPSTIM_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define __APPSTIM_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include "STD_Lib.h"
/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
#define  WAVE_TABLE_POINT_CNT			1100
#define  RISE_FALL_TIME_TOP				20.0f  //上升/下降时长0-20S，0.1S可调


#define  LF_FREQUENCY_BOTTOM			0.5f
#define  LF_FREQUENCY_TOP				1000.0f //低频刺激频率是(0.5HZ-1000HZ,1HZ可调)
#define  LF_P_N_INTERVAL_TOP			200     //低频相间间隔是0-2000us，由于基准频率是100K，200*10 = 2000us
#define  LF_PULSE_WIDTH_BOTTOM			3   
#define  LF_PULSE_WIDTH_TOP				200  //低频脉宽是30-2000us，由于基准频率是100K，200*10 = 2000us，调节精度是10us
#define  LF_VARY_TIME_BOTTOM			2
#define  LF_VARY_TIME_TOP				20  //变频时间是2-20S，调解精度是0.1


#define MF_BURST_FREQUENCY_BOTTOM		1000.0f
#define MF_BURST_FREQUENCY_TOP			10000.0f  //中频爆发频率是1000-10000HZ，100HZ调节
#define MF_BURST_P_N_INTERVAL_TOP		90        //中频爆发相间间隔是0-900us，由于基准频率是100K，90*10 = 900us  
#define MF_BURST_PULSE_WIDTH_BOTTOM		3
#define MF_BURST_PULSE_WIDTH_TOP		50         //中频爆发相间间隔是0-900us，由于基准频率是100K，90*10 = 900us 
#define MF_BURST_BURST_FREQUENCY_TOP	150.0f     //调制/爆发频率 0-150HZ  1HZ可调
#define MF_BURST_PERCENT_BOTTOM			20         //爆发/调制占比 20%-100%  10%调节


#define MF_MODULATE_FREQUENCY_BOTTOM	1000.0f
#define MF_MODULATE_FREQUENCY_TOP		10000.0f
#define MF_MODULATE_P_N_INTERVAL_TOP	90
#define MF_MODULATE_PULSE_WIDTH_BOTTOM	3
#define MF_MODULATE_PULSE_WIDTH_TOP		50
#define MF_MODULATE_BURST_FREQUENCY_TOP	150.0f
#define MF_MODULATE_PERCENT_BOTTOM		20								 
								 

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum
{
    RECIPE_LF = 0,						/*低频刺激模式*/
    RECIPE_MF_BURST,					/*中频爆发模式*/
    RECIPE_MF_MODULATE,					/*中频调制模式*/
} recipe_enum;

typedef enum
{
    MODULATE_NULL,						/*无调制*/
    MODULATE_SINE,						/*正弦波调制*/
} modulate_type_enum;

typedef enum
{
    WAVE_UNIPOLAR = 0,					/*单极性波形*/
    WAVE_BIPOLAR,						/*双极性波形*/
} wave_polar_enum;						/*波形极性*/

typedef enum
{
    WAVE_NONE_FRE_VARY_MODE = 0,		/*非变频模式*/
    WAVE_FRE_VARY_MODE,					/*变频模式*/
} wave_vary_enum;	

typedef enum
{
    WAVE_NONE_INVERTER = 0,				/*非交替波形*/
    WAVE_INVERTER,						/*交替波形*/
} wave_inverter_enum;					/*波形是否交替,P、N在前在后(数据表不交换)*/

typedef enum
{
    STIM_NORMAL_STOP,					/*正常停止,有个强度缓慢下降过程*/
    STIM_INSTANTLY_STOP,				/*立即停止输出*/
} wave_excute_cmd_enum;					/*电刺激接收到的控制指令*/

typedef enum
{
    STIM_INTENSITY_RISE,				/*电刺激强度爬升阶段*/
    STIM_INTENSITY_HOLD,				/*电刺激强度保持阶段*/
    STIM_INTENSITY_FALL,				/*电刺激强度下降阶段*/
    STIM_INTENSITY_STOP,				/*电刺激强度停止阶段*/
} wave_intensity_enum;					/*电刺激强度阶段*/

typedef enum
{
    WAVE_STAGE_CHECK_M_OUTPUT = 0,		/*检测主机正在输出*/
    WAVE_STAGE_CHECK_M_LOW,				/*检测主机指示低*/
    WAVE_STAGE_CHECK_M_HIGH,			/*检测主机指示高*/


    WAVE_STAGE_P_START,					/*正向波形起始*/
    WAVE_STAGE_P_CHECK,					/*正向波形检测电流值*/
    WAVE_STAGE_P_STOP,					/*正向波形结束*/
    WAVE_STAGE_P_N_INTERVAL,			/*前半波与后半波的时间间隔,此阶段根据设置可能跳过*/
    WAVE_STAGE_N_CHECK,					/*负向波形检测电流值*/
    WAVE_STAGE_N_STOP,					/*负向波形结束*/
    WAVE_STAGE_M_WAIT,
    WAVE_STAGE_SPARE,					/*空余时间(在一个周期内,波形发生时间的其它时间)*/
    WAVE_STAGE_MIDFRE_IDLE,				/*<中频爆发模式下,不输出状态>*/

    WAVE_STAGE_IDLE,					/*休息时间*/
} wave_stage_enum;						/*波形产生的几个阶段*/


typedef enum
{
    PREVIOUS = 0,
    CURRENT,
} difference_enum;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct
{
    volatile int8_t				wave_recipe_type;					/*电刺激方案,低频,中频爆发,中频调制*/
    volatile int8_t 				wave_carrier_type;					/*波形种类,方波、正弦波、三角波、指数三角波、梯形波、马鞍波、CS波、CI波......*/

    volatile int8_t 				wave_alternation_mode ;				/*交替模式,是否交替*/
    volatile int8_t				wave_polar_mode;					/*波形极性,单向、双向*/


    /**********************************************************************/
    volatile float				wave_frequency[3];					/*波形频率*/
    volatile uint16_t			wave_p_pulse_width[3];				/*波形前半部脉宽,单位10US*/
    volatile uint16_t			wave_p_n_interval;					/*前半脉冲与后半脉冲之间的间隔时间,,单位10US*/
    volatile uint16_t			wave_n_pulse_width[3];				/*波形后半部脉宽,单位10US*/
    /*********************************************************************/
    volatile float				wave_rise_time;						/*波形上升时间,单位S*/
    volatile float				wave_fall_time;						/*波形下降时间,单位S*/
    /**********************************************************************/
    volatile uint8_t				wave_fre_vary_mode;					/*变频模式*/
    volatile uint8_t				wave_fre_vary_time;					/*变频时间,单位S*/
    /**********************************************************************/
    volatile float 				output_current;						/*输出强度电流*/
    /**********************************************************************/
    volatile float				burst_frequency;					/*中频爆发频率*/
    volatile uint8_t				burst_percent;						/*中频爆发占比*/
    /**********************************************************************/
    volatile float				modulate_frequency;					/*中频调制频率*/
    volatile uint8_t				modulate_percent;					/*中频调制占比*/
    /**********************************************************************/
    volatile uint8_t				wave_modulate_type;					/*调制波形*/
//    uint8_t				wave_modulate_frequency;			/*调制频率*/
    volatile uint8_t				wave_modulate_depth;				/*调制深度*/

} stim_parameter_setting_s;	/*人机交互结构体*/


typedef struct
{
    volatile wave_stage_enum 	wave_out_stage ;						/*最小单元脉冲的状态*/

    volatile uint8_t				wave_table_pointer_counter;				/*波形点索引*/

    volatile uint8_t				wave_alternation_turn;					/*波形交替桥臂谁先谁后*/

    volatile float				wave_frequency;							/*当前频率*/
    /*************************************************/
    /*脉冲控制(10US的时基)*/
    volatile uint32_t			wave_pulse_accumulator;					/*单个脉冲时间计数器*/

    volatile uint32_t			wave_pulse_total_ticks;					/*一个脉冲的周期时间对应的ticks,决定波形频率*/
    volatile uint16_t			wave_p_adc_check_ticks;					/*前半波的ADC检测ticks*/
    volatile uint16_t			wave_p_end_ticks;						/*前半波的脉宽ticks*/
    volatile uint16_t			wave_interval_end_ticks;				/*前半波与后半波的间隙ticks*/
    volatile uint16_t			wave_n_adc_check_ticks;					/*后半波的ADC检测*/
    volatile uint16_t			wave_n_end_ticks;						/*后半波的脉宽ticks*/
    /*************************************************/
    /*强度上升下降*/
    volatile int16_t				wave_rise_accumulator;					/*爬升时间计数器(最大20秒)*/
    volatile uint16_t			wave_rise_ticks;						/*波形强度需要爬升时间对应的ticks*/

    volatile int16_t				wave_fall_accumulator;					/*缓降时间计数器(最大20秒)*/
    volatile uint16_t			wave_fall_ticks;						/*波形强度需要缓降时间对应的ticks*/

    volatile uint8_t 			intensity_state;						/*强度所处状态(爬上、保持、缓降)*/
    /*************************************************/
    volatile float				n_p_intensity_rate;						/*N脉冲与P脉冲的强度比*/
    /*************************************************/
    /*变频*/
    volatile uint16_t			wave_fre_vary_accumulator;				/*变频时间计数器(最大20秒)*/
    volatile uint16_t			wave_fre_vary_ticks;					/*波形变频时间对应的ticks*/
    volatile float				frequency_difference[2];				/*变频下,第一与第二频率差*/
    volatile int16_t				pulse_p_width_difference[2];			/*变频下,P脉宽第一与第二脉宽差*/
    volatile int16_t				pulse_n_width_difference[2];			/*变频下,N脉宽第一与第二脉宽差*/
    /*************************************************/
    /*爆发模式*/
    volatile uint32_t			burst_accumulator;
    volatile uint32_t			burst_valid_ticks;
    volatile uint32_t			burst_total_ticks;
    /*************************************************/
    /*调制模式*/
    volatile float				modulate_wave_point;					/*调制模式,控制调制频率*/
    volatile uint32_t			modulate_accumulator;					/*调制模式,tick累加器,1MS单位*/
    volatile uint32_t			modulate_valid_ticks;					/*调制模式,有效占比的tick,1MS单位*/
    volatile uint32_t			modulate_total_ticks;					/*调制模式,整个周期的ticks,1MS单位*/
    /*************************************************/
    /*当前电流*/
    volatile float 				output_p_current;						/*输出强度电流*/
    volatile float 				output_n_current;						/*输出强度电流*/
    /*************************************************/
    /*当前脉宽*/
    volatile uint8_t 			output_p_width;							/*当前P脉宽*/
    volatile uint8_t 			output_n_width;							/*当前N脉宽*/
    /*************************************************/
    /*CI、CS波的波形为方波叠加CI、CS*/
    volatile uint8_t 			wave_p_carrier_type;
    volatile uint8_t 			wave_n_carrier_type;
    /*************************************************/
    volatile uint8_t				electrodes_off_on_off_enable;			/*电极片脱落功能是否启动*/

} stim_parameter_process_s;	/*电刺激运行时参数*/

/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/

extern uint8_t Stim_Parameter_Set( stim_parameter_setting_s *parameter );
extern void Difference_Ms_Add( void );
extern int Stim_Output_Current_Set( float current );
extern uint16_t Stim_Output_Current_Para_Get( void );

extern void Stim_Init( void );
extern void Stim_Intensity_Up_Hold_Down( void );
extern void Stim_Stop( void );
extern void Stim_Start( void );
extern void Stim_Variable_Frequency( void );
extern void Stim_Modulate( void );
extern void Stim_Dummy_Stop( void );
#endif
/*EOF*/
