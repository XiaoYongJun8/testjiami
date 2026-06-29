/*******************************************************************************
|  File Name:  app_stim.h
|  Description:  Head file of the electrical stimulation application
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|          All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| CM            ChenMin                MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   -----------------------------------------
| 2026-01-16    01.00.00     CM        Creation
|
|******************************************************************************/

#ifndef _APP_STIM_H_
#define _APP_STIM_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    /* 初始化 */
    eAppStimCmdInit = 0,
    /* 电刺激定频开始 */
    eAppStimCmdStartNomal,
    /* 电刺激变频开始 */
    eAppStimCmdStartVary,
    /* 电刺激停止 */
    eAppStimCmdStopNomal = 0x10,
    /* 电刺激立即停止 */
    eAppStimCmdStopNow,
    /* 关机 未实现 */
    eAppStimCmdPowerOff,
} eStimWorkCmd_e;

/* 电刺激脱落检测指令 */
typedef enum {
    /* 初始化 */
    eStimOffInit = 0,
    /* 开启脱落检测命令 */
    eStimOffNormal = 0x01,
    /* 忽略脱落检测命令 */
    eStimOffIgnored = 0x02,
} eAppStimOffCmd_e;

/* 电刺激工作状态 */
typedef enum {
    /* 初始化状态 */
    eStimStateInit = 0,
    /* 等待状态 */
    eStimStateWait,
    /* 电刺激上升状态 */
    eStimStateRise,
    /* 电刺激保持并调节状态 */
    eStimStateHold,
    /* 电刺激下降状态 */
    eStimStateFall,
    /* 电刺激停止状态 */
    eStimStateStop,
    /* 高压释放状态 */
    eStimStateRelease,
    /* 电刺激故障状态 */
    eStimStateFault
} eAppStimWorkStatus_e;

/* 电刺激脱落状态 */
typedef enum {
    /* 未脱落 */
    eStimOffStateNone = 0x01,
    /* 脱落 */
    eStimOffStateDetected = 0x02,
} eAppStimOffStatus_e;

typedef enum {
    /* 设定电流 */
    eStimCurrentSet = 0x01,
    /* 调整电流 */
    eStimCurrentAdjust = 0x02,
} eAppStimCurerentCmd_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    /* 通道序号 未使用 */
    uint8_t ucChan;
    /* 脉宽单位 us 范围 30~500 */
    /* 脉宽1 高位 */
    uint8_t ucPw1High;
    /* 脉宽1 低位 */
    uint8_t ucPw1Low;
    /* 脉宽2 高位 */
    uint8_t ucPw2High;
    /* 脉宽2 低位 */
    uint8_t ucPw2Low;
    /* 脉宽3 高位 */
    uint8_t ucPw3High;
    /* 脉宽3 低位 */
    uint8_t ucPw3Low;
    /* 预留 */
    uint8_t ucReserved;
} xStimPulseCfg_t;

typedef struct {
    /* 通道序号 未使用 */
    uint8_t ucChan;
    /* 频率单位 0.1Hz 范围 50~5000 */
    /* 频率1 高位 */
    uint8_t ucFreq1High;
    /* 频率1 低位 */
    uint8_t ucFreq1Low;
    /* 频率2 高位 */
    uint8_t ucFreq2High;
    /* 频率2 低位 */
    uint8_t ucFreq2Low;
    /* 频率3 高位 */
    uint8_t ucFreq3High;
    /* 频率3 低位 */
    uint8_t ucFreq3Low;
    /* 预留 */
    uint8_t ucReserved;
} xStimFreqCfg_t;

typedef struct {
    /* 通道序号 未使用 */
    uint8_t ucChan;
    /* 电流单位 0.1mA 范围 0~800 */
    /* 电流说明 01-设置  02-调节 */
    uint8_t ucSettingMode;
    /* 电流 高位 */
    uint8_t ucCurrentHigh;
    /* 电流 低位 */
    uint8_t ucCurrentLow;
    /* 预留 */
    uint8_t ucReserved;
} xStimCurrentCfg_t;

typedef struct {
    /* 通道序号 未使用 */
    uint8_t ucChan;
    /* 时间单位 0.1s 上升下降范围0~200  变频范围20~500 */
    /* 上升时间 高位 */
    uint8_t ucRiseTimeHigh;
    /* 上升时间 低位 */
    uint8_t ucRiseTimeLow;
    /* 下降时间 高位 */
    uint8_t ucFallTimeHigh;
    /* 下降时间 低位 */
    uint8_t ucFallTimeLow;
    /* 变频时间 高位 */
    uint8_t ucVaryTimeHigh;
    /* 变频时间 低位 */
    uint8_t ucVaryTimeLow;
    /* 预留 */
    uint8_t ucReservedArray[5];
} xStimTimeCfg_t;

typedef struct {
    /* 通道序号 未使用 */
    uint8_t ucChan;
    /* 脱落检测指令   01-正常    02-频闭 */
    uint8_t ucStimOffCmd;
    /* 工作指令  01-定频开始  02-变频开始  10-结束  11-紧急停止  12-关机 */
    uint8_t ucStimWorkCmd;
    /* 预留 */
    uint8_t ucReserved;
} xStimWorkCtrl_t;

/* 电刺激定时停止 */
typedef struct {
    /* 定时停止使能 */
    uint8_t  ucEnable;
    /* 定时时间 ms */
    uint32_t ulSetTime;
    /* 定时计数值 ms */
    uint32_t ulCnt;
} xAppStimTimerCfg_t;

typedef struct {
    uint16_t usPw:1;
    uint16_t usFreq:1;
    uint16_t usTime:1;
    uint16_t usCur:1;
    uint16_t usReserved:14;
} xAppStimConfigDoneFlag_t;

typedef struct {
    /* 频率1设置数值 0.1Hz */
    uint16_t usFreq1;
    /* 频率1设置数值 0.1Hz */
    uint16_t usFreq2;
    /* 频率1设置数值 0.1Hz */
    uint16_t usFreq3;
    /* 脉宽1设置数值 us */
    uint16_t usPw1;
    /* 脉宽1设置数值 us */
    uint16_t usPw2;
    /* 脉宽1设置数值 us */
    uint16_t usPw3;
    /* 电刺激波形上升时间 ms */
    uint32_t ulUpTime;
    /* 电刺激波形下降时间 ms */
    uint32_t ulDnTime;
    /* 电刺激变频时间 ms */
    uint32_t ulVaryTime;
} xAppStimParaCfg_t;

typedef struct {
    /* 工作指令 */
    eStimWorkCmd_e eWorkCmd;
    /* 工作状态 */
    eAppStimWorkStatus_e eWorkState;
    /* 脱落检测指令 */
    eAppStimOffCmd_e eStimOffCmd;
    /* 电极脱落计数 */
    uint32_t ulStimOffCnt;
    /* 电极脱落状态 1-未脱落 2-脱落 */
    eAppStimOffStatus_e eStimOffState;
    /* 参数设定标志位 */
    xAppStimConfigDoneFlag_t xParaSetFlag;
    /* 参数结构体 */
    xAppStimParaCfg_t xParaCfg;
    /* 占空比设定 */
    uint16_t usBoostDuty;
    // 电流设定值 */
    uint16_t usCurSet;
    /* 电流设定值缓存 */
    uint16_t usCurSetBuf;
    /* 电刺激波形上升计数时间 */
    uint32_t ulUpTimeCnt;
    /* 电刺激波形下降计数时间 */
    uint32_t ulDnTimeCnt;
    /* 电刺激变频计数时间 */
    uint32_t ulVaryTimeCnt;
    /* 是否变频模式 */
    uint8_t ucVaryEnable;
    /* 当前频率 0.1Hz */
    uint16_t usFreqSet;
    /* 当前脉宽 us */
    uint16_t usPwSet;
    /* 波形输出计时，用于4Hz以下输出 */
    uint16_t usWaveCnt;
    /* 变频间隔计数 */
    uint16_t usVaryIntelCnt;
} xAppStimHandle_t;

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void AppStim_Init( void );
void AppStim_1MSFunction( void );
void AppStim_ProcessHandle1MSFunction( void );
void AppStim_100MSFunction( void );
int32_t AppStim_ParaSetPwWithoutParaCheck( xStimPulseCfg_t* pxParam );
int32_t AppStim_ParaSetPw( xStimPulseCfg_t *pxParam );
int32_t AppStim_ParaSetFreqWithoutParaCheck( xStimFreqCfg_t *pxParam );
int32_t AppStim_ParaSetFreq( xStimFreqCfg_t *pxParam );
int32_t AppStim_ParaSetCurrWithoutParaCheck( xStimCurrentCfg_t *pxParam );
int32_t AppStim_ParaSetCurr( xStimCurrentCfg_t *pxParam );
int32_t AppStim_ParaSetTime( xStimTimeCfg_t *pxParam );
int32_t AppStim_ParaSetCtrl( xStimWorkCtrl_t *pxParam );
void AppStim_TimelyStopSet( uint8_t ucEnable, uint16_t ucTimeSecond );
void AppStim_PowerOff( void );
bool AppStim_IsWorking( void );
eStimWorkCmd_e AppStim_GetWorkCmd( void );
void AppStim_SetWorkCmd( eStimWorkCmd_e eCmd );
uint16_t AppStim_GetCurrent( void );

#ifdef __cplusplus
}
#endif

#endif /* _APP_STIM_H_ */
