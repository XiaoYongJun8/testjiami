/*******************************************************************************
|  File Name:  app_ota.c
|  Description:  Implementation of the application Over-The-Air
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
#include "app_ota.h"
#include "app_com.h"
#include "app_emg.h"
#include "app_stim.h"
#include "app_power.h"
#include "app_led.h"
#include "driver_sys.h"
#include "driver_adc.h"
#include "driver_wdog.h"
#include "driver_ble.h"
#include "driver_flash.h"
#include "utils_log.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define APP_OTA_RUN_TIME        100
#define APP_OTA_OVER_TIME       ( 2 * 1000 )
#define APP_OTA_OVER_RSET_TIME  ( 2 * 60 * 1000 )
#define APP_OTA_OFF_TIME        ( 10 * 60 * 1000 )
#define APP_OTA_TEST            0
#define APP_OTA_FRAME_LEN       128

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef union {
    uint32_t ulData;
    uint32_t ucDataArray[4];
} xFlashData_t;

typedef struct {
    bool bEraseStart;
    bool bEraseError;
    uint16_t usCurBlock;
} xEraseCtrl_t;

typedef struct {
    int32_t siProgramError;
    uint16_t usCurBlock;
    uint16_t usLastBlock;
} xProgramCtrl_t;

typedef struct {
    bool bCheckSumError;
    uint32_t ulCheckSumData;
    uint32_t ulCheckSumCalculat;
} xCheckSumCtrl_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static eAppOtaStep_e s_eCurOtaStep;
static uint32_t s_ulSeed = 0;
static uint32_t s_ulCalSeedGetKey = 0;
static uint32_t s_ulTotalSize = 0;
static uint16_t s_usTimerOutCnt = 0;
static xCheckSumCtrl_t s_xCheckSumHandle = { 0 };
static xEraseCtrl_t s_xEraseHandle = { 0 };
static xProgramCtrl_t s_xProgramHandle = { 0 };
static uint8_t s_ucOtaBuffArray[512];

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : AppOta_GetKeyFromSeed
Parameters(in)  : ulSeed:种子数据
Parameters(out) : None
Return value    : 密钥
Description     : 秘钥计算函数，上位机和MCU端均是通过种子数据调用该函数计算秘钥,主要是解密环节用于判断上位机和MCU是否解密机制一致
|******************************************************************************/
static uint32_t AppOta_GetKeyFromSeed( uint32_t ulSeed )
{
    uint8_t ucSeedArray[4];
    uint8_t ucConst[4];
    uint8_t ucKey1Array[4];
    uint8_t ucKey2Array[4];
    uint8_t ucKey3Array[4];
    uint8_t ucCount;
    uint32_t ulKey;

    ucSeedArray[0] = (uint8_t)( ( ulSeed & 0xff000000 ) >> 24 );
    ucSeedArray[1] = (uint8_t)( ( ulSeed & 0x00ff0000 ) >> 16 );
    ucSeedArray[2] = (uint8_t)( ( ulSeed & 0x0000ff00 ) >> 8 );
    ucSeedArray[3] = (uint8_t)( ( ulSeed & 0x000000ff ) >> 0 );

    ucConst[3] = (uint8_t)( ( 0x20130116 & 0xff000000 ) >> 24 );
    ucConst[2] = (uint8_t)( ( 0x20130116 & 0x00ff0000 ) >> 16 );
    ucConst[1] = (uint8_t)( ( 0x20130116 & 0x0000ff00 ) >> 8 );
    ucConst[0] = (uint8_t)( ( 0x20130116 & 0x000000ff ) >> 0 );

    for( ucCount = 0; ucCount < 4; ucCount++ ) {
        ucKey1Array[ucCount] = ucSeedArray[ucCount] ^ ucConst[ucCount];
        ucKey2Array[ucCount] = ucSeedArray[3 - ucCount] ^ ucConst[ucCount];
        ucKey3Array[ucCount] = (uint8_t)(ucKey1Array[ucCount] + ucKey2Array[ucCount]);
    }

    ulKey = ( ( ( (uint32_t)ucKey3Array[3] ) & 0x000000ff ) + ( (uint32_t)( ucKey3Array[2] << 8 ) & 0x0000ff00 )
            + ( (uint32_t)( ucKey3Array[1] << 16 ) & 0x00ff0000 ) + ( (uint32_t)( ucKey3Array[0] << 24 ) & 0xff000000 ) );

    return ulKey;
}

/*******************************************************************************
Name            : AppOta_SwitchImageFlag
Parameters(in)  : ucNewFlag:新启动标志
Parameters(out) : None
Return value    : None
Description     : 更新启动标志
|******************************************************************************/
static void AppOta_SwitchImageFlag( uint8_t ucNewFlag )
{
    /* flash的启动信息数据临时存储 */
    uint8_t ucTempBuffArray[16];

    DriverWdog_FeedDog();
    /* 读取启动信息 */
    DriverFlash_Read( CFG_OTA_DATAFLASH_ADDRESS, (uint8_t*)&ucTempBuffArray[0], 4 );

    /* 擦除启动信息 */
    DriverFlash_Erase( CFG_OTA_DATAFLASH_ADDRESS, CFG_FLASH_BLOCK_SIZE );

    DriverWdog_FeedDog();
    /* 更新启动信息 */
    ucTempBuffArray[0] = ucNewFlag;

    /* 写入启动信息，等待复位bootloader搬运新固件 */
    DriverFlash_Write( CFG_OTA_DATAFLASH_ADDRESS, (uint8_t *)&ucTempBuffArray[0], 4 );
}

/*******************************************************************************
Name            : AppOta_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : OTA初始化
|******************************************************************************/
void AppOta_Init( void )
{
    uint16_t usCode;

    DriverAdc_GetCode( eDriverAdcBattery, &usCode );
    srand( usCode );
    s_xCheckSumHandle.ulCheckSumCalculat = rand();
    s_eCurOtaStep = eAppOtaIdle;
    s_xCheckSumHandle.bCheckSumError = true;
}

/*******************************************************************************
Name            : AppOta_HandShake
Parameters(in)  : None
Parameters(out) : None
Return value    : true-握手成功 false-握手失败
Description     : OTA握手
|******************************************************************************/
bool AppOta_HandShake( void )
{
    uint16_t usCode;

    if ( s_eCurOtaStep == eAppOtaRest ) {
        return false;
    }

    AppLed_SetLedStatus( eLedStatusSystemOTA );
    DriverAdc_GetCode( eDriverAdcBattery, &usCode );
    srand( usCode );

    s_xCheckSumHandle.bCheckSumError = true;
    s_usTimerOutCnt = 0;
    s_eCurOtaStep = eAppOtaHandShake;
    s_xCheckSumHandle.ulCheckSumCalculat = rand();

    return ( s_eCurOtaStep == eAppOtaHandShake );
}

/*******************************************************************************
Name            : AppOta_IsInBoot
Parameters(in)  : None
Parameters(out) : None
Return value    : true-在boot程序 false-不在boot程序
Description     : OTA检查在boot程序中
|******************************************************************************/
bool AppOta_IsInBoot( void )
{
    return AppOta_IsRuning();
}

/*******************************************************************************
Name            : AppOta_GetSeed
Parameters(in)  : None
Parameters(out) : None
Return value    : 随机种子
Description     : OTA获取随机种子
|******************************************************************************/
uint32_t AppOta_GetSeed( void )
{
    if ( s_eCurOtaStep == eAppOtaRest ) {
        return false;
    }

    s_usTimerOutCnt = 0;
    s_ulSeed = rand();
    s_eCurOtaStep = eAppOtaGetSeed;

    return s_ulSeed;
}

/*******************************************************************************
Name            : AppOta_CompareKey
Parameters(in)  : ulTargetKey:目标密钥
Parameters(out) : None
Return value    : true-密钥正确 false-密钥错误
Description     : OTA比较密钥
|******************************************************************************/
bool AppOta_CompareKey( uint32_t ulTargetKey )
{
    if ( s_eCurOtaStep == eAppOtaRest ) {
        return false;
    }

    s_usTimerOutCnt = 0;
    s_ulCalSeedGetKey = AppOta_GetKeyFromSeed( s_ulSeed );
    s_eCurOtaStep = eAppOtaCompareKey;
    if ( ulTargetKey == s_ulCalSeedGetKey ) {
        s_xCheckSumHandle.ulCheckSumCalculat = 0;
    }

    return ( ulTargetKey == s_ulCalSeedGetKey );
}

/*******************************************************************************
Name            : AppOta_CheckStartAddr
Parameters(in)  : ulStartAddr:目标起始地址
Parameters(out) : None
Return value    : true-起始地址正确 false-起始地址错误
Description     : OTA检查起始地址
|******************************************************************************/
bool AppOta_CheckStartAddr( uint32_t ulStartAddr )
{
    if ( s_eCurOtaStep == eAppOtaRest ) {
        return false;
    }

    s_usTimerOutCnt = 0;
    s_eCurOtaStep = eAppOtaGetStartAddr;

    return ( ulStartAddr == 0 );
}

/*******************************************************************************
Name            : AppOta_CheckDataSize
Parameters(in)  : ulDataSize:数据长度
Parameters(out) : None
Return value    : true-数据长度正确 false-数据长度错误
Description     : OTA检查数据长度
|******************************************************************************/
bool AppOta_CheckDataSize( uint32_t ulDataSize )
{
    if ( s_eCurOtaStep == eAppOtaRest ) {
        return false;
    }

    s_usTimerOutCnt = 0;
    s_ulTotalSize = ulDataSize;
    s_eCurOtaStep = eAppOtaCompareSize;

    /* 留点空间 */
    return ( s_ulTotalSize < ( 4096 - APP_OTA_FRAME_LEN ) );
}

/*******************************************************************************
Name            : AppOta_EarseFlash
Parameters(in)  : None
Parameters(out) : None
Return value    : 0-擦除失败 1-擦除成功 2-擦除中
Description     : OTA擦除Flash备份区
|******************************************************************************/
int32_t AppOta_EarseFlash( void )
{
    int32_t siRet = 1;

    if ( s_eCurOtaStep == eAppOtaRest ) {
        return siRet;
    }

    if ( s_xEraseHandle.bEraseStart == false ) {
        s_usTimerOutCnt = 0;
        /* 刚擦除过 */
        if  ( s_xEraseHandle.usCurBlock == ( ( 1 / 1 ) - 1 ) )  {
            siRet = 1;
        } else {
            /* 没擦除过 */
            s_eCurOtaStep = eAppOtaEarseFlash;
            s_xEraseHandle.bEraseStart = true;
            s_xEraseHandle.bEraseError = false;
            s_xEraseHandle.usCurBlock = 0;
            siRet = 2;
        }
    } else {
        /* 擦除中且无错误 */
        if ( s_xEraseHandle.bEraseError == false ) {
            siRet = 2;
        }
    }

    return siRet;
}

/*******************************************************************************
Name            : AppOta_WriteData
Parameters(in)  : usBlock:写入数据块号
                  pucData:待写入数据
                  ucLen:待写入数据长度
Parameters(out) : None
Return value    : false-写入失败 true-写入成功
Description     : OTA写入新固件数据
|******************************************************************************/
bool AppOta_WriteData( uint16_t usBlock, uint8_t* pucData,uint8_t ucLen )
{
    if ( s_eCurOtaStep == eAppOtaRest ) {
        return false;
    }

    s_usTimerOutCnt = 0;
    s_xProgramHandle.usCurBlock = usBlock;
    s_xCheckSumHandle.bCheckSumError = true;

    /* 块序号检查，向上取整 */
    if ( ( usBlock < 1 ) || ( usBlock > ( ( s_ulTotalSize + ( APP_OTA_FRAME_LEN - 1 ) ) / APP_OTA_FRAME_LEN ) ) ) {
        return false;
    }

    /* 块长度检查 */
    if ( ( ucLen != APP_OTA_FRAME_LEN ) && ( usBlock != ( ( s_ulTotalSize + ( APP_OTA_FRAME_LEN - 1 ) ) / APP_OTA_FRAME_LEN ) ) ) {
        return false;
    }

    memcpy( s_ucOtaBuffArray, pucData, ucLen );

    /*上次的结果已经写入成功了不能重复写入*/
    if( ( s_xProgramHandle.siProgramError == 0 ) && ( s_xProgramHandle.usLastBlock == s_xProgramHandle.usCurBlock ) ) {

    } else {
        s_xProgramHandle.siProgramError = DriverFlash_Write( CFG_OTA_IMAGE_B_START_ADDRESS + ( ( s_xProgramHandle.usCurBlock - 1 ) * APP_OTA_FRAME_LEN ), s_ucOtaBuffArray, ucLen );
        DriverWdog_FeedDog();
        s_xProgramHandle.siProgramError |= DriverFlash_Verify( CFG_OTA_IMAGE_B_START_ADDRESS + ( ( s_xProgramHandle.usCurBlock - 1 ) * APP_OTA_FRAME_LEN ), s_ucOtaBuffArray, ucLen );
        DriverWdog_FeedDog();
    }

    s_xProgramHandle.usLastBlock = usBlock;
    s_eCurOtaStep = eAppOtaWriteData;

    return ( s_xProgramHandle.siProgramError == 0 );
}

/*******************************************************************************
Name            : AppOta_CheckSumData
Parameters(in)  : ulCheckSum:APP校验和
Parameters(out) : None
Return value    : false-校验失败 true-校验成功
Description     : OTA校验写入新固件数据
|******************************************************************************/
bool AppOta_CheckSumData( uint32_t ulCheckSum )
{
    uint32_t ulSumLen = 0;

    if ( s_eCurOtaStep == eAppOtaRest ) {
        return false;
    }

    s_usTimerOutCnt = 0;
    s_xCheckSumHandle.ulCheckSumData = ulCheckSum;
    s_eCurOtaStep = eAppOtaCheckSum;

    for ( int i = 0; i < s_ulTotalSize; ) {
        memcpy( s_ucOtaBuffArray, (uint8_t*)( CFG_OTA_IMAGE_B_START_ADDRESS + i ), sizeof( s_ucOtaBuffArray ) );
        if ( ( i + sizeof( s_ucOtaBuffArray ) ) < s_ulTotalSize ) {
            i += sizeof( s_ucOtaBuffArray );
            ulSumLen = sizeof( s_ucOtaBuffArray );
        } else {
            ulSumLen = s_ulTotalSize - i;
            i = s_ulTotalSize;
        }

        for ( int j = 0; j < ulSumLen; ++j  ) {
            s_xCheckSumHandle.ulCheckSumCalculat += s_ucOtaBuffArray[j];
        }
        DriverWdog_FeedDog();
    }

    if ( s_xCheckSumHandle.ulCheckSumCalculat != s_xCheckSumHandle.ulCheckSumData ) {
        s_xCheckSumHandle.bCheckSumError = true;
    } else {
        s_xCheckSumHandle.bCheckSumError = false;
    }

    return ( s_xCheckSumHandle.bCheckSumError == false );
}

/*******************************************************************************
Name            : AppOta_Rest
Parameters(in)  : None
Parameters(out) : None
Return value    : false-结束复位失败 true-结束复位成功
Description     : OTA升级结束复位
|******************************************************************************/
bool AppOta_Rest( void )
{
    uint32_t irq_status;

    if ( s_xCheckSumHandle.bCheckSumError == false ) {
//        SYS_DisableAllIrq( &irq_status );
//        /* 修改启动标志，复位后bootloader根据启动信息搬运新固件到运行区 */
//        AppOta_SwitchImageFlag( IMAGE_IAP_FLAG );
//        SYS_RecoverIrq( irq_status );
        s_eCurOtaStep = eAppOtaRest;
        AppLed_SetLedStatus( eLedStatusSystemOTAEnd );
        return true;
    } else {
        return false;
    }
}

/*******************************************************************************
Name            : AppOta_100MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : OTA循环处理
|******************************************************************************/
void AppOta_100MSFunction( void )
{
    static uint8_t s_ucOtaResetCnt = 3;
    static uint16_t s_usOTAOffCount = 0;
    uint8_t ucReportBuffArray[10];

//    eAppEmgCmd_e eEmgWorkCmd = AppEmg_GetWorkCmd();

    if ( AppOta_IsRuning() ) {
        DriverBLE_SetAdvertising( false , 3);
        /* 升级中不工作，关闭电刺激和采集 */
//        if( ( eEmgWorkCmd == eEmgCmdStart ) || AppStim_IsWorking() ) {
//            AppEmg_SetWorkCmd( eEmgCmdStop );
//            AppStim_SetWorkCmd( eAppStimCmdStopNomal );
//        }

        if( ++s_usTimerOutCnt >= ( APP_OTA_OVER_TIME / APP_OTA_RUN_TIME ) ) {
            /* 超时异常，不管有的没的直接复位 */
            AppLed_SetLedStatus( eLedStatusSystemOTATimeout );
            if ( s_usTimerOutCnt >= ( APP_OTA_OVER_RSET_TIME / APP_OTA_RUN_TIME ) ) {
                DriverSys_Reset();
            }
        }

        if ( ++s_usOTAOffCount > ( APP_OTA_OFF_TIME / APP_OTA_RUN_TIME ) ) {
            s_usOTAOffCount = 0;
            /* OTA超10min未完成关机睡觉 */
            AppPower_SetPowerStatus( ePowerWaitDown );
        }
    }

//    switch ( s_eCurOtaStep ) {
//    case eAppOtaEarseFlash: {
//        if ( s_xEraseHandle.bEraseStart ) {
//            s_xEraseHandle.bEraseError = FLASH_ROM_ERASE( IMAGE_B_START_ADD + s_xEraseHandle.usCurBlock * FLASH_BLOCK_SIZE, FLASH_BLOCK_SIZE );
//            if ( s_xEraseHandle.bEraseError ) {
//                if ( AppLed_GetLedStatus() != eLedStatusSystemOTAError ) {
//                    ucReportBuffArray[0] = 0;
//                    ucReportBuffArray[1] = 0;
//                    ucReportBuffArray[2] = 0xFF;
//                    ucReportBuffArray[3] = 0xFF;
//                    AppCom_SendCmd( eAppComCmdOTAErase, ucReportBuffArray, 4 );
//                }
//                AppLed_SetLedStatus( eLedStatusSystemOTAError );
//            } else {
//                s_usTimerOutCnt = 0;
//                if ( s_xEraseHandle.usCurBlock < ( ( IMAGE_SIZE / FLASH_BLOCK_SIZE ) - 1 ) ) {
//                    s_xEraseHandle.usCurBlock++;
//                } else {
//                    /* 通知上位机擦除结束 */
//                    s_xEraseHandle.bEraseStart = false;
//                    ucReportBuffArray[0] = 1;
//                    ucReportBuffArray[1] = 0;
//                    ucReportBuffArray[2] = 0xFF;
//                    ucReportBuffArray[3] = 0xFF;
//                    AppCom_SendCmd( eAppComCmdOTAErase, ucReportBuffArray, 4 );
//                }
//            }
//        }
//        break;
//    }
//    case eAppOtaRest: {
//        if ( --s_ucOtaResetCnt == 0 ) {
//            /* 关闭当前所有使用中断，或者方便一点直接全部关闭 */
//            SYS_DisableAllIrq( NULL );
//            DriverWdog_Enable( false );
//            /* 复位 */
//            DriverSys_Reset();
//        }
//        break;
//    }
//    default:
//        break;
//    }
}

/*******************************************************************************
Name            : AppOta_IsRuning
Parameters(in)  : None
Parameters(out) : None
Return value    : true-升级中 false-不在升级中
Description     : OTA状态获取
|******************************************************************************/
bool AppOta_IsRuning( void )
{
    return ( s_eCurOtaStep != eAppOtaIdle );
}
