/*******************************************************************************
|  File Name:  app_com.h
|  Description:  Head file of the communicate application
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

#ifndef _APP_COM_H_
#define _APP_COM_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include "config_platform.h"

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
    eAppComCmdHandshake = 0x01,             // 开机握手指令
    eAppComCmdReadFW = 0x02,                // 读取固件版本号指令
    eAppComCmdCheckState = 0x03,            // 查询设备状态
    eAppComCmdReadEEPROM = 0x05,            // 读取EEPROM指令
    eAppComCmdWriteEEPROM = 0x06,           // 写EEPROM指令
    eAppComCmdProtoclError = 0x0F,          // 协议解析错误指令

    eAppComCmdEmgSample = 0x10,             // 肌电采集指令
    eAppComCmdEmgData = 0x11,               // 肌电数据指令
    eAppComCmdStimSetPW = 0x12,             // 脉宽指令
    eAppComCmdStimSetFreq = 0x13,           // 频率指令
    eAppComCmdStimSetTime = 0x14,           // 电刺激时间指令
    eAppComCmdStimCtrl = 0x15,              // 电刺激控制指令
    eAppComCmdStimAdjustCurrent = 0x16,     // 调节电流指令
    eAppComCmdStimOff = 0x18,               // 电极脱落反馈指令

    eAppComCmdScan = 0x30,                  // 扫描无线电极指令
    eAppComCmdVibrate = 0x31,               // 震动控制指令

    eAppComCmdECCtrl = 0x32,                // 加密芯片控制指令
    eAppComCmdReadEC = 0x33,                // 读加密芯片指令
    eAppComCmdWriteEC = 0x34,               // 写加密芯片指令
    eAppComCmdECSetTimeAndCount = 0x35,     // 设置加密电极使用次数/时间指令
    eAppComCmdECReadTimeAndCount = 0x36,    // 读加密电极使用次数/时间指令
    eAppComCmdVerification = 0x37,          // APP校验完成指令
    eAppComCmdReportVerifition = 0x38,      // 返回开机前后电压
    eAppComCmdAllLightOperator = 0x3A,      // 打开所有的灯光
    eAppComCmdSetHighValue = 0x3B,          // 高通滤波配置

    eAppComCmdReadBatteryParam = 0x80,      // 电池电压校准参数读
    eAppComCmdWriteBatteryParam = 0x81,     // 电池电压校准参数写

    eAppComCmdChangeBLEName = 0xE0,         // 修改蓝牙广播名指令
    eAppComCmdOTAStart = 0xF0,              // 在线升级开始
    eAppComCmdOTAJumpBoot = 0xF1,           // 在线升级跳转BOOT
    eAppComCmdOTASeed = 0xF2,               // 在线升级获取种子
    eAppComCmdOTAKey = 0xF3,                // 在线升级校验密钥
    eAppComCmdOTAAddr = 0xF4,               // 在线升级校验起始地址
    eAppComCmdOTAImageSize = 0xF5,          // 在线升级校验固件长度
    eAppComCmdOTAErase = 0xF6,               // 在线升级擦除备份区
    eAppComCmdOTAProgram = 0xF7,            // 在线升级写入新程序
    eAppComCmdOTACheckSum = 0xF8,           // 在线升级校验程序
    eAppComCmdOTAJumpAPP = 0xF9,            // 在线跳转APP
} eAppComCmd_e;

/* 协议解析错误代码 */
typedef enum {
    eAppComErrorNone = 0x00,                // 无故障
    eAppComErrorHead = 0x01,                // 帧头错误
    eAppComErrorCmd = 0x02,                 // 指令错误
    eAppComErrorLen = 0x03,                 // 数据长度错误
    eAppComErrorCrc = 0x04,                 // 数据CRC错误
    eAppComErrorBlock = 0x05,               // EEPROM Block错误
    eAppComErrorWdog = 0x06,                // 看门狗功能控制错误

    eAppComErrorStimMode = 0x10,            // 电刺激模式错误
    eAppComErrorStimFreq1 = 0x11,           // 电刺激频率1错误
    eAppComErrorStimFreq2 = 0x12,           // 电刺激频率2错误
    eAppComErrorStimFreq3 = 0x13,           // 电刺激频率3错误
    eAppComErrorStimPw1 = 0x14,             // 电刺激脉宽1错误
    eAppComErrorStimPw2 = 0x15,             // 电刺激脉宽2错误
    eAppComErrorStimPw3 = 0x16,             // 电刺激脉宽3错误
    eAppComErrorStimRiseTime = 0x17,        // 电刺激上升时间错误
    eAppComErrorStimFallTime = 0x18,        // 电刺激下降时间错误
    eAppComErrorStimVaryTime = 0x19,        // 电刺激变频时间错误
    eAppComErrorStimCurrent = 0x1A,         // 电刺激电流参数错误
    eAppComErrorStimCtrl = 0x1B,            // 电刺激启停控制错误
    eAppComErrorStimOff = 0x1C,             // 电刺激脱落检测控制错误

    eAppComErrorEmgCtrl = 0x20,             // 肌电采集启停控制错误
    eAppComErrorScanCtrl = 0x30,            // 无线电极扫描控制错误
    eAppComErrorVibrateCtrl = 0x31,         // 震动控制错误
} eAppComErrorCode_e;

typedef enum {
    /* 治疗初始化 */
    eAppComCureInit = 0x00,
    /* 治疗开始 */
    eAppComCureStart,
    /* 治疗暂停 */
    eAppComCurePause,
    /* 治疗结束 */
    eAppComCureStop
} eAppComCureState_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    uint8_t ucCmd;
    void (*pHandleCmdFun)( uint8_t* pucData, uint16_t usDataLen );
} AppComCmdHandle_t;

typedef struct {
    /* 0x01:澜渟1代; 0x02:澜渟2代；0x03:澜渟3代HA，0x04:澜渟3代HD；0x05:初澜二代; 0x06:E10系列 */
    uint8_t ucModuleType;
    /* 0x40-E10,0x41-E11，0x42-E12，0x43-E13，0x44-E14，....0x49-E19； */
    uint8_t ucDevType;
    uint8_t ucHardWareVision;
    uint8_t ucSoftWareMajorVision;
    uint8_t ucSoftWareMinorVision;
    uint8_t ucSoftWareBuildVision;
    uint8_t ucFirstPowerOn;
} xHandShakeInfo_t;

typedef struct {
    uint8_t ucDevType;
    uint8_t ucManufacYear;
    uint8_t ucManufacMonth;
    uint8_t ucSquenceNumArray[3];
    uint8_t ucReserveArray[3];
} xEEPROMBlock0Info_t;

typedef struct {
    /* 0x00-VE100,0x01-VE101 ..... */
    uint8_t ucBlock0DevType;
    uint8_t ucBlock0Reserve[6];
    uint8_t ucBlock1ManufacYear;
    uint8_t ucBlock1ManufacMonth;
    uint8_t ucBlock1SquenceNumArr[3];
    uint8_t ucBlock3ActiveInfo[3];
    uint8_t ucReserve[2];
} xECBlockInfo_t;

typedef struct {
    /*0-初始化；1-使能看门狗； 2-失能看门狗*/
    uint8_t ucWdogEnableFlag : 3;
    uint8_t ucReserve : 5;
} xWdogInfo_t;

typedef struct {
    /*陷波选择 50hz 或者60 hz*/
    uint8_t ucNotchSwitch;
    uint16_t usCutoffHighFreq;
    uint16_t usCutoffLowFreq;
} xGatherInfo_t;

typedef struct {
    uint8_t ucRemainMin;
    uint8_t ucRemainSec;
    /*0-方案初始化 1-方案开始 2-方案暂停 3-方案结束*/
    uint8_t ucCureState;
} xCureInfo_t;

typedef struct {
    uint8_t ucReadEcInfo : 1;
    uint8_t ucReadEcInfoBlock : 4;
    uint8_t ucReadEcStatus : 1;
    uint8_t ucReserve : 2;
} xCmdHandFlag_t;

typedef struct {
    uint8_t ucstatus;
    uint8_t ucTiming;
} xFrontBackInfo_t;

typedef struct {
    xHandShakeInfo_t xHandShakeInfo;
    xEEPROMBlock0Info_t xEEPROMBlock0Info;
    xECBlockInfo_t xEcBlockInfo;
    xCmdHandFlag_t xHandCmdFlag;
    xWdogInfo_t xWdogInfo;
    xFrontBackInfo_t xFrontBackInfo;
    xGatherInfo_t xGatherInfo;
    xCureInfo_t xCureInfo;
} xAppComReportData_t;

typedef union {
    struct {
        uint8_t ucJZVal:1;
        uint8_t ucWdgReset:1;
        uint8_t ucSysReset:1;
        uint8_t ucVddReset:1;
        uint8_t ucEEPROMError:1;
        uint8_t ucBoost:1;
        uint8_t ucBat:1;
        uint8_t ucReserver:1;
    } xBits;
    uint8_t ucData;
} xAppComSysError_t;

typedef union {
    struct {
        /* 0:无故障,1:读取超时,2:没有写过数据 */
        uint8_t ucEC : 7;
        uint8_t ucReserver : 1;
    } xBits;
    uint8_t ucData;
} xAppComEcError_t;

typedef struct {
    xAppComSysError_t xSysErrCode;
    xAppComEcError_t xEcErrCode;
} xAppComErrorCode_t;

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void AppCom_Init( void );
void AppCom_5MSFunction( void );
void AppCom_ReportStimOffStatus( uint8_t ucChannel );
uint8_t AppCom_GetCureMinTime( void );
eAppComCureState_e AppCom_GetCureState( void );
void AppCom_SetCureState( eAppComCureState_e eNewState );
uint8_t AppCom_GetWdogInfo( void );
void AppCom_ClearWdogInfo( void );
int32_t AppCom_ReadEEPROMBlock0( xEEPROMBlock0Info_t* pxData );
void AppCom_SendCmd( eAppComCmd_e eCmd, uint8_t* pucData, uint16_t usDataLen );
eDeviceType_e AppCom_GetDeviceType( void );

#ifdef __cplusplus
}
#endif

#endif /* _APP_COM_H_ */
