/*******************************************************************************
|  File Name:  app_com.c
|  Description:  Implementation of the communicate application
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

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "config_platform.h"
#include "utils_log.h"
#include "utils_protocolparser.h"
#include "driver_gx2431.h"
#include "driver_ble.h"
#include "driver_ntc.h"
#include "driver_adc.h"
#include "driver_flash.h"
#include "utils_stdcrc.h"

#include "app_com.h"
#include "app_battery.h"
#include "app_emg.h"
#include "app_stim.h"
#include "app_online.h"
#include "app_led.h"
#include "app_ota.h"
#include "app_motor.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define APP_UART_CMD_TABLE_SIZE ( sizeof( s_xAppCmdTable ) / sizeof( AppComCmdHandle_t ) )

#define APP_COM_DEBUG
#ifdef APP_COM_DEBUG
#define AppCom_Print UTILS_LOG_DEBUG
#else
#define AppCom_Print(...)
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static xAppComReportData_t s_xAppReportData;
static xProtocolCtrl_t s_xAppProtocol;
static xEEPROMBlock0Info_t s_xSysInfo;
static eDeviceType_e s_eDeviceTypeT20;
static uint8_t* s_pucDevNameArray[] = {
    "NA",
    /* 0x50 1 */
    "H31",
    "H32",
    "H33",
    "H39",
    "HE21",
    "HE22",
    "HE23",
    /* 0x57 8 */
    "HE29",
    "NA",
    /* 0x20 10 */
    "T20",
    "T21",
    "T22",
    "T23",
    "NA",
    "NA",
    "T26",
    "T27",
    "T28",
    "T29",
    /* 0x2A 20 */
    "T200",
    "T260",
    "T270",
    "T280",
    "T290",
    /* 0x30 25 */
    "T30",
    "T31",
    "T32",
    "T33",
    "NA",
    "T35",
    "T36",
    "T37",
    "NA",
    /* 0x33 29 */
    "T39",
};

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static void AppCom_HandShakeInfoHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_VisionInfoHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_WriteEepromInfoHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_ReadEepromInfoHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_GetDevInfoHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_SetVerifiCationHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_OtaStartHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_OtaJumpBootHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_OtaSeedHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_OtaKeyHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_OtaAddrHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_OtaImageSizeHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_OtaEraseHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_OtaProgramHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_OtaCheckSumHandle( uint8_t* pucData, uint16_t usDataLen );
static void AppCom_OtaJumpAppHandle( uint8_t* pucData, uint16_t usDataLen );

static AppComCmdHandle_t s_xAppCmdTable[] = {
  { eAppComCmdHandshake, AppCom_HandShakeInfoHandle },
  { eAppComCmdReadFW, AppCom_VisionInfoHandle },
  { eAppComCmdCheckState, AppCom_GetDevInfoHandle },
  { eAppComCmdReadEEPROM, AppCom_ReadEepromInfoHandle },
  { eAppComCmdWriteEEPROM, AppCom_WriteEepromInfoHandle },
  { eAppComCmdProtoclError, NULL },

  { eAppComCmdEmgSample, NULL },
  { eAppComCmdStimSetPW, NULL },
  { eAppComCmdStimSetFreq, NULL },
  { eAppComCmdStimSetTime, NULL },
  { eAppComCmdStimCtrl, NULL },
  { eAppComCmdStimAdjustCurrent, NULL },
  { eAppComCmdStimOff, NULL },

  { eAppComCmdScan, NULL },
  { eAppComCmdVibrate, NULL },

  { eAppComCmdECCtrl, NULL },
  { eAppComCmdReadEC, NULL },
  { eAppComCmdWriteEC, NULL },
  { eAppComCmdECSetTimeAndCount, NULL },
  { eAppComCmdECReadTimeAndCount, NULL },
  { eAppComCmdVerification, AppCom_SetVerifiCationHandle },

  { eAppComCmdReportVerifition, NULL },
  { eAppComCmdAllLightOperator, NULL },
  { eAppComCmdSetHighValue, NULL },
  { eAppComCmdChangeBLEName, NULL },

  {eAppComCmdReadBatteryParam, NULL},
  {eAppComCmdWriteBatteryParam, NULL},

  { eAppComCmdOTAStart, AppCom_OtaStartHandle },
  { eAppComCmdOTAJumpBoot, AppCom_OtaJumpBootHandle },
  { eAppComCmdOTASeed, AppCom_OtaSeedHandle },
  { eAppComCmdOTAKey, AppCom_OtaKeyHandle },
  { eAppComCmdOTAAddr, AppCom_OtaAddrHandle },
  { eAppComCmdOTAImageSize, AppCom_OtaImageSizeHandle },
  { eAppComCmdOTAErase, AppCom_OtaEraseHandle },
  { eAppComCmdOTAProgram, AppCom_OtaProgramHandle },
  { eAppComCmdOTACheckSum, AppCom_OtaCheckSumHandle },
  { eAppComCmdOTAJumpAPP, AppCom_OtaJumpAppHandle },
};

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : AppCom_ReadPara
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯参数读取
|******************************************************************************/
static void AppCom_ReadPara( void )
{
    uint8_t ucBleNameArray[32];
    uint32_t ulSeriesNum = 0;
    uint8_t ucDevNameIdx = 0;
    uint8_t ucHighType = 0;
    uint8_t ucLowType = 0;
    int32_t siRet = 0;
    int16_t usDeviceVol = 0;

    DriverAdc_GetCode( eDriverAdcDevice, (uint16_t*)&usDeviceVol );
    /* 比较电压单位0.01V，故此转换出来的电压单位1mV除10转换为0.01V */
    usDeviceVol = DriverADC_CodeToVoltage( usDeviceVol ) / 10;

    if( usDeviceVol < CFG_DEV_TYPE_VOL ) {
        s_eDeviceTypeT20 = eDevicMain;
        sprintf( (char*)ucBleNameArray, "MD2-" );
    } else {
        s_eDeviceTypeT20 = eDevicElectrode;
        sprintf( (char*)ucBleNameArray, "MDF-" );
    }

    siRet = AppCom_ReadEEPROMBlock0( &s_xSysInfo );
    if( siRet == 0 ) {
        /* 设备类型合法性检验 */
        if( CFG_DEV_TYPE_IS_VALID( s_xSysInfo.ucDevType ) == false ) {
            sprintf( (char*)&ucBleNameArray[4], "T2-TYPE-ERROR" );
            DriverBLE_SetDeviceName( ucBleNameArray, strlen( (char*)ucBleNameArray ) );
            return;
        }

        /* 根据产品型号设置设备类型 */
        if( ( s_xSysInfo.ucDevType >= CFG_DEV_TYPE_T20 ) && ( s_xSysInfo.ucDevType <= CFG_DEV_TYPE_T39 ) ) {
            s_xAppReportData.xHandShakeInfo.ucModuleType = CFG_MODULE_CHULAN_SECOND_GENERATION;
            if( ( s_xSysInfo.ucDevType >= CFG_DEV_TYPE_T20 ) && ( s_xSysInfo.ucDevType <= CFG_DEV_TYPE_T290 ) ) {
                ucDevNameIdx = 10 + s_xSysInfo.ucDevType - CFG_DEV_TYPE_T20;
            } else {
                ucDevNameIdx = 25 + s_xSysInfo.ucDevType - CFG_DEV_TYPE_T30;
            }
        } else if( ( s_xSysInfo.ucDevType >= CFG_DEV_TYPE_H31 ) && ( s_xSysInfo.ucDevType <= CFG_DEV_TYPE_H39 ) ) {
            s_xAppReportData.xHandShakeInfo.ucModuleType = CFG_MODULE_H30_SERIES;
            ucDevNameIdx = ( s_xSysInfo.ucDevType - CFG_DEV_TYPE_H31 ) + 1;
        } else if( ( s_xSysInfo.ucDevType >= CFG_DEV_TYPE_HE21 ) && ( s_xSysInfo.ucDevType <= CFG_DEV_TYPE_HE29 ) ) {
            s_xAppReportData.xHandShakeInfo.ucModuleType = CFG_MODULE_HE_SERIES;
            ucDevNameIdx = ( s_xSysInfo.ucDevType - CFG_DEV_TYPE_H31 ) + 1;
        }

        /* 年份有效判断 */
        if( ( s_xSysInfo.ucManufacYear < 1 ) || ( s_xSysInfo.ucManufacYear > 99 ) ) {
            sprintf( (char*)&ucBleNameArray[4], "T2-YEAR-ERR" );
            DriverBLE_SetDeviceName( ucBleNameArray, strlen( (char*)ucBleNameArray ) );
            return ;
        }
        /* 月份有效判断 */
        if( ( s_xSysInfo.ucManufacMonth < 1 ) || ( s_xSysInfo.ucManufacMonth > 12 ) ) {
            sprintf( (char*)&ucBleNameArray[4], "T2-MONTH-ERR" );
            DriverBLE_SetDeviceName( ucBleNameArray, strlen( (char*)ucBleNameArray ) );
            return;
        }

        /* 序列号有效判断 */
        ulSeriesNum = s_xSysInfo.ucSquenceNumArray[0] << 16 | s_xSysInfo.ucSquenceNumArray[1] << 8 | s_xSysInfo.ucSquenceNumArray[2];
        if( ulSeriesNum > 99999 ) {
            sprintf( (char*)&ucBleNameArray[4], "T2-SN-ERR" );
            DriverBLE_SetDeviceName( ucBleNameArray, strlen( (char*)ucBleNameArray ) );
            return;
        }

        if ( ( ucDevNameIdx < 25 ) && ( ucDevNameIdx >= 20 ) ) {
            ucHighType = s_xSysInfo.ucDevType >> 4;
            ucLowType= ( ( s_xSysInfo.ucDevType & 0xF ) - 0xA ) + 'A';
            sprintf( (char*)&ucBleNameArray[4], "%s-%01x%c20%02d%02d%05d",
                    /* 型号 */
                    s_pucDevNameArray[ucDevNameIdx],
                    /* 型号代码 */
                    ucHighType,
                    ucLowType,
                    /* 生产年份 */
                    s_xSysInfo.ucManufacYear,
                    /* 生产月份 */
                    s_xSysInfo.ucManufacMonth,
                    /* 序列号 */
                    ulSeriesNum );
        } else {
            sprintf( (char*)&ucBleNameArray[4], "%s-%02x20%02d%02d%05d",
                    /* 型号 */
                    s_pucDevNameArray[ucDevNameIdx],
                    /* 型号代码 */
                    s_xSysInfo.ucDevType,
                    /* 生产年份 */
                    s_xSysInfo.ucManufacYear,
                    /* 生产月份 */
                    s_xSysInfo.ucManufacMonth,
                    /* 序列号 */
                    ulSeriesNum );
        }
        DriverBLE_SetDeviceName( ucBleNameArray, strlen( (char*)ucBleNameArray ) );
    }
}

/*******************************************************************************
Name            : AppCom_ErrCodeInfoHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯错误处理
|******************************************************************************/
static void AppCom_ErrCodeInfoHandle( eAppComErrorCode_e eErrCode )
{
    uint8_t ucErrCodeArray[2] = { eErrCode, 0xFF };

    AppCom_SendCmd( eAppComCmdProtoclError, ucErrCodeArray, 2 );
}

/*******************************************************************************
Name            : AppCom_HandShakeInfoHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯握手处理
|******************************************************************************/
static void AppCom_HandShakeInfoHandle( uint8_t* pucData, uint16_t usDataLen )
{
    static uint8_t ucFirstPowerOn = 1;
    uint8_t ucSendBuffArray[10] = { 0 };

    ucSendBuffArray[0] = s_xAppReportData.xHandShakeInfo.ucModuleType;
    ucSendBuffArray[1] = s_xAppReportData.xHandShakeInfo.ucDevType;
    ucSendBuffArray[2] = s_xAppReportData.xHandShakeInfo.ucHardWareVision;
    ucSendBuffArray[3] = s_xAppReportData.xHandShakeInfo.ucSoftWareMajorVision;
    ucSendBuffArray[4] = s_xAppReportData.xHandShakeInfo.ucSoftWareMinorVision;
    ucSendBuffArray[5] = ucFirstPowerOn;
    /* WCH584M 芯片区分标志，nrf52832没有 */
    ucSendBuffArray[6] = 1;
    ucFirstPowerOn = 0;

    AppCom_SendCmd( eAppComCmdHandshake, ucSendBuffArray, 10 );
}

/*******************************************************************************
Name            : AppCom_VisionInfoHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯版本号读取处理
|******************************************************************************/
static void AppCom_VisionInfoHandle( uint8_t* pucData, uint16_t usDataLen )
{
    uint8_t ucSendBuffArray[10];

    ucSendBuffArray[0] = s_xAppReportData.xHandShakeInfo.ucSoftWareMajorVision;
    ucSendBuffArray[1] = s_xAppReportData.xHandShakeInfo.ucSoftWareMinorVision;
    ucSendBuffArray[2] = s_xAppReportData.xHandShakeInfo.ucSoftWareBuildVision;
    ucSendBuffArray[3] = 1;
    ucSendBuffArray[4] = 0;
    ucSendBuffArray[5] = 0;

    AppCom_SendCmd( eAppComCmdReadFW, ucSendBuffArray, 6 );
}

/*******************************************************************************
Name            : AppCom_WriteEepromInfoHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯写EEPROM处理
|******************************************************************************/
static void AppCom_WriteEepromInfoHandle( uint8_t* pucData, uint16_t usDataLen )
{
    int32_t siRet;
    uint8_t ucCrcVal = 0;
    uint8_t ucBlock = 0;
    uint32_t ulAddr = 0;
    uint8_t ucBlockBuffArray[16];

    ucBlock = pucData[0];
    if( ucBlock > 6 ) {
        AppCom_ErrCodeInfoHandle( eAppComErrorBlock );
        UTILS_LOG_ERROR( "Write invalid block" );
        return;
    }

    ulAddr = CFG_BLOCK0_INFO_ADDRESS + ucBlock * CFG_FLASH_BLOCK_SIZE;
    siRet = DriverFlash_Erase( ulAddr, CFG_FLASH_BLOCK_SIZE );
    if( siRet != 0 ) {
        UTILS_LOG_ERROR( "Erase block [%d] fail", ucBlock );
        return;
    }
    ucCrcVal = UtilsStdCRC_CalculateCRC8( pucData + 1, 7, 0, 1 );
    *(pucData + 8) = ucCrcVal;
    memcpy( ucBlockBuffArray, &pucData[1], 8 );

    /* 8字节对齐访问 */
    siRet = DriverFlash_Write( ulAddr, ucBlockBuffArray, 8 );
    if( siRet != 0 ) {
        UTILS_LOG_ERROR( "Write block [%d] fail", ucBlock );
    } else {
        if( ucBlock == 0 ) {
            s_xAppReportData.xEEPROMBlock0Info.ucDevType = pucData[1];
            s_xAppReportData.xEEPROMBlock0Info.ucManufacYear = pucData[2];
            s_xAppReportData.xEEPROMBlock0Info.ucManufacMonth = pucData[3];
            s_xAppReportData.xEEPROMBlock0Info.ucSquenceNumArray[0] = pucData[4];
            s_xAppReportData.xEEPROMBlock0Info.ucSquenceNumArray[1] = pucData[5];
            s_xAppReportData.xEEPROMBlock0Info.ucSquenceNumArray[2] = pucData[6];
            s_xAppReportData.xHandShakeInfo.ucDevType = s_xAppReportData.xEEPROMBlock0Info.ucDevType;

            AppCom_ReadPara();
        }
    }
}

/*******************************************************************************
Name            : AppCom_ReadEepromInfoHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯读EEPROM处理
|******************************************************************************/
static void AppCom_ReadEepromInfoHandle( uint8_t* pucData, uint16_t usDataLen )
{
    int32_t siRet;
    uint8_t ucBlock = 0;
    uint32_t ulAddr = 0;
    uint8_t ucReadBuffArray[12];
    uint8_t ucBlockBuffArray[16];

    ucBlock = pucData[0];
    if( ucBlock > 5 ) {
        AppCom_ErrCodeInfoHandle( eAppComErrorBlock );
        return;
    }

    ulAddr = CFG_BLOCK0_INFO_ADDRESS + ucBlock * CFG_FLASH_BLOCK_SIZE;
    ucReadBuffArray[0] = ucBlock;
    /* 8字节对齐访问 */
    siRet = DriverFlash_Read( ulAddr, ucBlockBuffArray, 8 );
    memcpy( &ucReadBuffArray[1], ucBlockBuffArray, 8 );

    if( siRet != 0 ) {
        UTILS_LOG_ERROR( "Read block [%d] fail", ucBlock );
        return;
    }

    if( ucBlock == 0 ) {
        ucReadBuffArray[8] = 0xFF;
        ucReadBuffArray[9] = 0xFF;
        s_xAppReportData.xEEPROMBlock0Info.ucDevType = ucReadBuffArray[1];
        s_xAppReportData.xEEPROMBlock0Info.ucManufacYear = ucReadBuffArray[2];
        s_xAppReportData.xEEPROMBlock0Info.ucManufacMonth = ucReadBuffArray[3];
        s_xAppReportData.xEEPROMBlock0Info.ucSquenceNumArray[0] = ucReadBuffArray[4];
        s_xAppReportData.xEEPROMBlock0Info.ucSquenceNumArray[1] = ucReadBuffArray[5];
        s_xAppReportData.xEEPROMBlock0Info.ucSquenceNumArray[2] = ucReadBuffArray[6];
        s_xAppReportData.xHandShakeInfo.ucDevType = ucReadBuffArray[1];
    } else {
        ucReadBuffArray[9] = 0xFF;
    }

    AppCom_SendCmd( eAppComCmdReadEEPROM, ucReadBuffArray, 10 );
}

/*******************************************************************************
Name            : AppCom_GetDevInfoHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯设备状态信息获取处理
|******************************************************************************/
static void AppCom_GetDevInfoHandle( uint8_t* pucData, uint16_t usDataLen )
{

}

/*******************************************************************************
Name            : AppCom_SetVerifiCationHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯连接确认处理
|******************************************************************************/
static void AppCom_SetVerifiCationHandle( uint8_t* pucData, uint16_t usDataLen )
{
    DriverBLE_SetConnectState( eBLESlaveConnected );
}

/*******************************************************************************
Name            : AppCom_OtaStartHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯升级握手开始
|******************************************************************************/
static void AppCom_OtaStartHandle( uint8_t* pucData, uint16_t usDataLen )
{
    uint8_t ucReportBuffArray[12] = { 0 };

    ucReportBuffArray[0] = AppOta_HandShake();

    AppCom_SendCmd( eAppComCmdOTAStart, ucReportBuffArray, 1 );
}

/*******************************************************************************
Name            : AppCom_OtaJumpBootHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯升级跳转BOOT
|******************************************************************************/
static void AppCom_OtaJumpBootHandle( uint8_t* pucData, uint16_t usDataLen )
{
    uint8_t ucReportBuffArray[12] = { 0 };

    ucReportBuffArray[0] = AppOta_IsInBoot();

    AppCom_SendCmd( eAppComCmdOTAJumpBoot, ucReportBuffArray, 1 );
}

/*******************************************************************************
Name            : AppCom_OtaSeedHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯升级种子获取
|******************************************************************************/
static void AppCom_OtaSeedHandle( uint8_t* pucData, uint16_t usDataLen )
{
    uint8_t ucReportBuffArray[12] = { 0 };
    uint32_t* pulSeed = (uint32_t*)ucReportBuffArray;

    (*pulSeed) = AppOta_GetSeed();

    AppCom_SendCmd( eAppComCmdOTASeed, ucReportBuffArray, 4 );
}

/*******************************************************************************
Name            : AppCom_OtaKeyHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯升级密钥校验
|******************************************************************************/
static void AppCom_OtaKeyHandle( uint8_t* pucData, uint16_t usDataLen )
{
    uint8_t ucReportBuffArray[12] = { 0 };
    uint32_t ulKey = ( (uint32_t)pucData[0] << 24 ) | ( (uint32_t)pucData[1] << 16 ) | ( (uint32_t)pucData[2] << 8 ) | ( (uint32_t)pucData[3] );

    ucReportBuffArray[0] = AppOta_CompareKey( ulKey );

    AppCom_SendCmd( eAppComCmdOTAKey, ucReportBuffArray, 1 );
}

/*******************************************************************************
Name            : AppCom_OtaAddrHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯升级起始地址检查
|******************************************************************************/
static void AppCom_OtaAddrHandle( uint8_t* pucData, uint16_t usDataLen )
{
    uint8_t ucReportBuffArray[12] = { 0 };
    uint32_t ulAddr = ( (uint32_t)pucData[0] << 24 ) | ( (uint32_t)pucData[1] << 16 ) | ( (uint32_t)pucData[2] << 8 ) | ( (uint32_t)pucData[3] );

    ucReportBuffArray[0] = AppOta_CheckStartAddr( ulAddr );

    AppCom_SendCmd( eAppComCmdOTAAddr, ucReportBuffArray, 1 );
}

/*******************************************************************************
Name            : AppCom_OtaImageSizeHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯升级程序大小
|******************************************************************************/
static void AppCom_OtaImageSizeHandle( uint8_t* pucData, uint16_t usDataLen )
{
    uint8_t ucReportBuffArray[12] = { 0 };
    uint32_t ulSize = ( (uint32_t)pucData[0] << 24 ) | ( (uint32_t)pucData[1] << 16 ) | ( (uint32_t)pucData[2] << 8 ) | ( (uint32_t)pucData[3] );

    ucReportBuffArray[0] = AppOta_CheckDataSize( ulSize );

    AppCom_SendCmd( eAppComCmdOTAImageSize, ucReportBuffArray, 1 );
}

/*******************************************************************************
Name            : AppCom_OtaEraseHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯升级擦除
|******************************************************************************/
static void AppCom_OtaEraseHandle( uint8_t* pucData, uint16_t usDataLen )
{
    uint8_t ucReportBuffArray[12] = { 0 };

    ucReportBuffArray[0] = AppOta_EarseFlash();
    ucReportBuffArray[1] = 0x32;
    ucReportBuffArray[2] = 0xFF;
    ucReportBuffArray[3] = 0xFF;

    AppCom_SendCmd( eAppComCmdOTAErase, ucReportBuffArray, 4 );
}

/*******************************************************************************
Name            : AppCom_OtaProgramHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯升级数据写入
|******************************************************************************/
static void AppCom_OtaProgramHandle( uint8_t* pucData, uint16_t usDataLen )
{
    uint8_t ucReportBuffArray[12] = { 0 };
    uint16_t usBlock = ( (uint16_t)pucData[0] << 8 ) | pucData[1];

    ucReportBuffArray[0] = pucData[0];
    ucReportBuffArray[1] = pucData[1];
    ucReportBuffArray[2] = AppOta_WriteData( usBlock, pucData + 2, usDataLen - 2);
    ucReportBuffArray[3] = 0xFF;

    AppCom_SendCmd( eAppComCmdOTAProgram, ucReportBuffArray, 4 );
}

/*******************************************************************************
Name            : AppCom_OtaCheckSumHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯升级校验和
|******************************************************************************/
static void AppCom_OtaCheckSumHandle( uint8_t* pucData, uint16_t usDataLen )
{
    uint8_t ucReportBuffArray[12] = { 0 };
    uint32_t ulCheckSum = ( (uint32_t)pucData[0] << 24 ) | ( (uint32_t)pucData[1] << 16 ) | ( (uint32_t)pucData[2] << 8 ) | ( (uint32_t)pucData[3] );

    ucReportBuffArray[0] = AppOta_CheckSumData( ulCheckSum );

    AppCom_SendCmd( eAppComCmdOTACheckSum, ucReportBuffArray, 1 );
}

/*******************************************************************************
Name            : AppCom_OtaJumpAppHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯升级完成跳转
|******************************************************************************/
static void AppCom_OtaJumpAppHandle( uint8_t* pucData, uint16_t usDataLen )
{
    uint8_t ucReportBuffArray[12] = { 0 };

    ucReportBuffArray[0] = AppOta_Rest();

    AppCom_SendCmd( eAppComCmdOTAJumpAPP, ucReportBuffArray, 1 );
}

/*******************************************************************************
Name            : AppCom_ECRemove
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : APP通讯加密电极拔出回调
|******************************************************************************/
static uint16_t AppCom_BLECallBackRXFun( uint8_t* pucData, uint16_t usDataLen )
{
    return UtilsProtocolParser_DataPush( &s_xAppProtocol, pucData, usDataLen);
}

/*******************************************************************************
Name            : AppCom_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 蓝牙通讯初始化
|******************************************************************************/
void AppCom_Init( void )
{
    s_eDeviceTypeT20 = eDevicMain;
    /* 更新固件版本信息 */
    memset( &s_xAppReportData, 0, sizeof( s_xAppReportData ) );
    s_xAppReportData.xHandShakeInfo.ucHardWareVision = 1;
    s_xAppReportData.xHandShakeInfo.ucSoftWareMajorVision = CFG_DEV_MAJOR_VISION;
    s_xAppReportData.xHandShakeInfo.ucSoftWareMinorVision = CFG_DEV_MAINOR_VISION;
    s_xAppReportData.xHandShakeInfo.ucSoftWareBuildVision = CFG_DEV_BUILD_VISION;
    s_xAppReportData.xHandShakeInfo.ucModuleType = CFG_MODULE_CHULAN_SECOND_GENERATION;
    /* 解析器配置 */
    s_xAppProtocol.xCfg.ucHasAddr = false;
    s_xAppProtocol.xCfg.ulTimeOutCntSet = 200;
    s_xAppProtocol.xCfg.ucSourceAddr = 0;
    s_xAppProtocol.xCfg.ucTargetAddr = 0;
    s_xAppProtocol.xCfg.ucHeadRecvArray[0] = 0xAA;
    s_xAppProtocol.xCfg.ucHeadRecvArray[1] = 0xA5;
    s_xAppProtocol.xCfg.ucHeadSendArray[0] = 0xBB;
    s_xAppProtocol.xCfg.ucHeadSendArray[1] = 0xA5;
    UtilsProtocolParser_Init( &s_xAppProtocol );

    AppCom_ReadPara();
    DriverBLE_RXCallRegister( AppCom_BLECallBackRXFun );
    DriverBLE_Init();
}

/*******************************************************************************
Name            : AppCom_5MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 蓝牙通讯循环处理
|******************************************************************************/
void AppCom_5MSFunction( void )
{
    eProtocolRet_e eRet;
    uint8_t iteratorcmd = 0;

    while( true ) {
        eRet = UtilsProtocolParser_GetFrame( &s_xAppProtocol, s_xAppProtocol.ucTempBuffArray, &s_xAppProtocol.ulLengthOfFrame );
        if( eRet == eProtocolOK ) {
            for( iteratorcmd = 0; iteratorcmd < APP_UART_CMD_TABLE_SIZE; iteratorcmd++) {
                if( ( s_xAppCmdTable[iteratorcmd].ucCmd == s_xAppProtocol.ucTempBuffArray[3] ) ) {
                    if( s_xAppCmdTable[iteratorcmd].pHandleCmdFun != NULL ) {
                        s_xAppCmdTable[iteratorcmd].pHandleCmdFun( s_xAppProtocol.ucTempBuffArray + 4 , s_xAppProtocol.ulLengthOfFrame - 6 );
                        break;
                    }
                    break;
                }
            }
            /* 未定义的命令 */
            if( iteratorcmd == APP_UART_CMD_TABLE_SIZE ) {
                AppCom_Print( "Undefined CMD:%x", s_xAppProtocol.ucTempBuffArray[3] );
                AppCom_ErrCodeInfoHandle( eAppComErrorCmd );
            }
        } else if(eRet == eProtocolLenError) {
            AppCom_ErrCodeInfoHandle( eAppComErrorLen );
            break;
        } else if(eRet == eProtocolCRCError) {
            AppCom_ErrCodeInfoHandle( eAppComErrorCrc );
            break;
        } else if( eRet == eProtocolRXbuffError ) {
            break;
        } else {
            break;
        }
    }
}

/*******************************************************************************
Name            : AppCom_GetWdogInfo
Parameters(in)  : None
Parameters(out) : None
Return value    : 1-使能看门狗 2-关闭看门狗
Description     : 获取软件看门狗标志
|******************************************************************************/
uint8_t AppCom_GetWdogInfo( void )
{
    return s_xAppReportData.xWdogInfo.ucWdogEnableFlag;
}

/*******************************************************************************
Name            : AppCom_ClearWdogInfo
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 清除软件看门狗标志
|******************************************************************************/
void AppCom_ClearWdogInfo( void )
{
    s_xAppReportData.xWdogInfo.ucWdogEnableFlag = 0;
}

/*******************************************************************************
Name            : AppCom_ReadEEPROMBlock0
Parameters(in)  : None
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 上电读取用户存储设备型号信息
|******************************************************************************/
int32_t AppCom_ReadEEPROMBlock0( xEEPROMBlock0Info_t* pxData )
{
    int32_t siRet = 0;
    uint32_t ulSeriesNum = 0;
    uint32_t ulAddr = CFG_BLOCK0_INFO_ADDRESS;
    uint8_t ucBlockBuffArray[16];

    siRet = DriverFlash_Read( ulAddr, ucBlockBuffArray, 8 );
    if( CFG_DEV_TYPE_IS_VALID( ucBlockBuffArray[0] ) == true ) {
        s_xAppReportData.xEEPROMBlock0Info.ucDevType = ucBlockBuffArray[0];
    }
    /* 年份有效判断 */
    if( ( ucBlockBuffArray[1] >= 1 ) && ( ucBlockBuffArray[1] <= 99 ) ) {
        s_xAppReportData.xEEPROMBlock0Info.ucManufacYear = ucBlockBuffArray[1];
    }
    /* 月份有效判断 */
    if( ( ucBlockBuffArray[2] >= 1 ) && ( ucBlockBuffArray[2] <= 12 ) ) {
        s_xAppReportData.xEEPROMBlock0Info.ucManufacMonth = ucBlockBuffArray[2];
    }
    /* 序列号有效判断 */
    ulSeriesNum = ( ucBlockBuffArray[3] << 16 | ucBlockBuffArray[4] | ucBlockBuffArray[5] );
    if( ulSeriesNum <= 99999 ) {
        s_xAppReportData.xEEPROMBlock0Info.ucSquenceNumArray[0] = ucBlockBuffArray[3];
        s_xAppReportData.xEEPROMBlock0Info.ucSquenceNumArray[1] = ucBlockBuffArray[4];
        s_xAppReportData.xEEPROMBlock0Info.ucSquenceNumArray[2] = ucBlockBuffArray[5];
    }

    s_xAppReportData.xEEPROMBlock0Info.ucReserveArray[0] = 0xFF;
    s_xAppReportData.xEEPROMBlock0Info.ucReserveArray[1] = 0xFF;
    s_xAppReportData.xEEPROMBlock0Info.ucReserveArray[2] = 0xFF;

    s_xAppReportData.xHandShakeInfo.ucDevType = s_xAppReportData.xEEPROMBlock0Info.ucDevType;

    memcpy( pxData, &s_xAppReportData.xEEPROMBlock0Info, sizeof( xEEPROMBlock0Info_t ) );

    return siRet;
}

/*******************************************************************************
Name            : AppCom_SendCmd
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 蓝牙通讯发送命令
|******************************************************************************/
void AppCom_SendCmd( eAppComCmd_e eCmd, uint8_t* pucData, uint16_t usDataLen )
{
    uint16_t usSendLen;
    int32_t ulRet = 0;

    usSendLen = UtilsProtocolParser_PackFrame( &s_xAppProtocol, eCmd, pucData, usDataLen );
    ulRet = DriverBLE_Send( s_xAppProtocol.ucTXBuffArray, usSendLen );
    if ( ulRet ) {
        UTILS_LOG_ERROR( "BLE send error %d", ulRet );
    }
}

/*******************************************************************************
Name            : AppCom_GetDeviceType
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 蓝牙通讯获取当前设备角色类型
|******************************************************************************/
eDeviceType_e AppCom_GetDeviceType( void )
{
    return s_eDeviceTypeT20;
}
