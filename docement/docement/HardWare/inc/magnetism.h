#ifndef _MAGNETISM_H
#define _MAGNETISM_H


#include "gd32f30x.h"


#define CROWD_MAX_COUNT					10			/*最多10个丛*/

#define PULSE_IS_RUNNING				1			/*磁疗脉冲输出状态*/
#define PULSE_IS_SUSPEND				0			/*磁疗脉冲输出暂停*/

#define MAG_MODE_STANDARD				0			/*磁疗标准模式*/
#define MAG_MODE_TBS					1			/*磁疗爆发模式*/
#define MAG_MODE_MODULATE				2			/*磁疗调制模式*/


#define	POWER_SCR_INTERVAL_TICKS		38			/*38*10=380US*/
#define SCR_CTRL_TICKS					4			/*4*10=40US*/
#define SCR_POWER_INTERVAL_TICKS		(54-1)		/*54*10=540US,由于POWER_ON的存在,扣除一个*/


#define SCR_DISCHARGE_TICKS				4			/*4*10=40US*/
#define SCR_DISCHARGE_INTERVAL_TICKS	4996		/*4996*10=49960US,计20HZ放电速度*/

#define SCR_CAP_DISCHARGE_CNT			100			/*电容放电时间,100个20HZ脉冲*/

typedef struct										/*10US时基*/
{
    uint32_t ticks_counter;							/*时基计数器*/

    uint32_t power_exist_ticks;						/*一个脉冲中,电源的存在ticks,从脉冲频率计算总ticks,减去780US*/
    uint32_t power_to_scr_ticks;					/*一个脉冲中,电源OFF到可控硅触发的时间,固定200US,20个ticks*/
    uint32_t scr_exist_ticks;						/*一个脉冲中,可控硅触发到关闭的时间,固定40US,4个ticks*/
    uint32_t scr_to_power_ticks;					/*一个脉冲中,可控硅关闭到电源ON的时间,固定540US,54个ticks*/

    uint32_t crowd_interval_ticks;					/*丛的间隔时间*/
    uint32_t block_interval_ticks;					/*块的间隔时间*/

//	uint32_t scr_discharge_interval_ticks;			/*结束后放电SCR关闭*/
//	uint32_t scr_discharge_on_ticks;				/*结束后放电SCR开启*/

} mag_base_ticks_s;

typedef enum
{
    MAG_POWER_MAGIC = -1,
    MAG_POWER_ON = 0,								/*电源供电阶段*/
    MAG_POWER_EXIST,
    MAG_POWER_ON_TO_SCR_ON,							/*电源OFF到可控硅开启阶段*/
    MAG_SCR_ON,										/*可控硅信号存在阶段*/
    MAG_SCR_OFF_TO_POWER_ON,						/*可控硅关闭到电源开启阶段*/

    MAG_CROWD_INTERVAL,								/*丛间休息阶段*/
    MAG_BLCOK_INTERVAL,								/*块间休息阶段*/

    SCR_DISCHARGE_INTERVAL,							/*结束时放电周期,关闭SCR时间*/
    SCR_DISCHARGE_ON,								/*结束时放电周期,开启SCR时间*/

} mag_state_enum;



typedef struct
{
    uint16_t	pulse_count;					/*最小波形的脉冲个数*/
    uint16_t    pulse_accumulator;				/*最小波形个数累加器*/
    uint16_t	pulse_intensity;				/*最小波形的脉冲强度*/
    float		pulse_frequency;				/*最小波形的脉冲频率*/
    float		crowd_interval;					/*丛间间歇时间,当块只有一个丛时,此变量无效*/
    float 		rise_time;						/*丛的强度爬升时间*/
    float 		fall_time;						/*丛的强度缓降时间*/
} mag_wave_s;									/*最小单元结构体定义*/

typedef struct
{
    mag_wave_s		crowd[CROWD_MAX_COUNT];		/*丛的数据存储区，数量为CROWD_MAX_COUNT*/

    uint16_t        crowd_count;				/*丛的个数*/
    uint16_t 		crowd_accumulator;			/*最小单元的个数累加器*/
} mag_sector_s;									/*块的结构体定义*/


typedef struct
{
//    uint16_t rise_tick;							/*丛强度爬升时间对应的脉冲个数*/
//    uint16_t fall_tick;							/*丛强度缓降时间对应的脉冲个数*/

//    float rise_step;							/*丛强度爬升时间每次的DAC台阶*/
//    float fall_step;							/*丛强度缓降时间每次的DAC台阶*/

    /***********************************************************************************/

    uint32_t crowd_total_ticks;					/*一个丛总时间ticks*/
	uint32_t crowd_total_ticks_accumulator;		/*一个丛总时间ticks累加*/

    uint32_t rise_total_ticks;					/*丛强度爬升时间对应的ticks*/
    uint32_t fall_total_ticks;					/*丛强度缓降时间对应的ticks*/

    uint16_t rise_per_step_ticks;				/*丛强度爬升一个step时间对应的ticks*/
	uint16_t rise_per_step_ticks_accumulator;	/*丛强度爬升一个step时间对应的ticks*/
    uint16_t fall_per_step_ticks;				/*丛强度缓降一个step时间对应的ticks*/
	uint16_t fall_per_step_ticks_accumulator;	/*丛强度缓降一个step时间对应的ticks*/

    uint16_t rise_per_step_dac_inc;				/*丛强度爬升一个step的dac*/
    uint16_t fall_per_step_dac_dec;				/*丛强度缓降一个step的dac*/

    uint8_t rise_step_count;					/*上升阶梯个数*/
    uint8_t fall_step_count;					/*下降阶梯个数*/


} slope_s;


typedef struct
{
    mag_sector_s	block_wave;					/*块波形*/
    slope_s         slope;						/*强度缓慢变化坡的定义*/
    float			block_interval;				/*块的间歇时间*/
    uint16_t		block_count;				/*块的个数*/
    uint16_t		block_accumulator;			/*块个数累加器*/
    float			dac_value;					/*DAC输出值*/
    uint8_t			work_mode;					/*磁工作模式:标准模式、爆发模式、调制模式 --》 0-1-2*/
    uint8_t			mag_out_state;				/*波形输出状态,输出或者暂停*/
    uint16_t		scr_discharge_cnt;

} mag_block_s;									/*整个波形的结构体定义*/


extern mag_block_s		magnetism_operation_p;	/*磁疗参数*/
extern mag_block_s		magnetism_dummy_p;		/*磁疗参数*/

extern const uint16_t magnetism_level_dac[];
extern const mag_block_s default_p;


void Magnetism_Driver_Init( void );
void Magnetism_Start( void );
void Magnetism_Prepare_Stop( void );

void Magnetism_Slope_Cal( void );

void Magnetism_Para_Storage( void );
void Magnetism_Para_Read( void );
void Magnetism_Pulse_Timer_Stop( void );

uint16_t Mag_Vout_Get( void );
uint16_t Mag_VCap_Get( void );
uint16_t Mag_VPfc_Get( void );

void Mag_BaseTimer_Init( void );
void Mag_Base_Ticks_Cal( float frequency );
uint32_t Mag_Interval_Ticks_Cal( float interval );
void Mag_BaseTimer_Start( void );
void Mag_BaseTimer_Stop( void );
#endif


