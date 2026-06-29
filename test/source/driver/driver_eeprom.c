/*******************************************************************************
|  File Name:  driver_eeprom.c
|  Description:  Implementation of the EEPROM driver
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
|    Header File Inclusion
|******************************************************************************/
#include "driver_eeprom.h"
#include "driver_gx2431.h"
#include "utils_crc16modbus.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define DRIVER_EEPROM_BLOCK_LENGTH ( DRIVER_EEPROM_SIZE / DRIVER_EEPROM_BLOCK_NUMBER )

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eOptionNone = 0,
    eOptionError,
    eOptionRead,
    eOptionReadDone,
    eOptionWrite,
    eOptionWriteDone,
} eEEPROMOption_e;

typedef enum {
    eReadExecute = 0,
    eReadCheck,
    eReadError,
    eWriteExecute,
    eWriteCheck,
    eWriteError,
} eStateMachine_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    uint16_t usSize;
    uint16_t usBlockNum;
    uint16_t usBlockLen;
    uint8_t* pucData;
} xEepromInfoCfg_t;

typedef struct {
    uint8_t ucOption;
    uint8_t ucOptionResult;
    uint8_t ucStateMachine;
    uint8_t ucRetry;
    uint8_t ucSameCheckCnt;
    uint8_t ucDataIsValid;
    uint8_t ucDataArray[DRIVER_EEPROM_BLOCK_LENGTH];
} xEepromControl_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static uint8_t s_ucEepromDataArray[DRIVER_EEPROM_SIZE];
static xEepromInfoCfg_t s_xEepromInfo;
static xEepromControl_t s_xEepromHandleArray[DRIVER_EEPROM_BLOCK_NUMBER];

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
Name            : DriverEEPROM_ReadHanle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : EEPROM异步读处理
|******************************************************************************/
static void DriverEEPROM_ReadHanle( void )
{
    int32_t siBlockId = 0;
    int32_t siReadResult = eErrNone;
    uint32_t ulAddr = 0;
    uint16_t usCRC1 = 0;
    uint16_t usCRC2 = 0;

    for ( siBlockId = 0; siBlockId < DRIVER_EEPROM_BLOCK_NUMBER; ++siBlockId ) {
        if ( s_xEepromHandleArray[siBlockId].ucOption == eOptionRead ) {
            ulAddr = siBlockId * s_xEepromInfo.usBlockLen;
            break;
        }
    }

    if ( siBlockId == DRIVER_EEPROM_BLOCK_NUMBER ) {
        return;
    }

    if ( DriverGX2431_IsExist() == false ) {
        s_xEepromHandleArray[siBlockId].ucOption = eOptionError;
        s_xEepromHandleArray[siBlockId].ucSameCheckCnt = 0;
        s_xEepromHandleArray[siBlockId].ucRetry = 0;
        s_xEepromHandleArray[siBlockId].ucStateMachine = eReadExecute;
        return;
    }

    if ( s_xEepromHandleArray[siBlockId].ucDataIsValid == true ) {
        s_xEepromHandleArray[siBlockId].ucOption = eOptionReadDone;
        return;
    }

    switch( s_xEepromHandleArray[siBlockId].ucStateMachine ) {
        case eReadExecute: {
            siReadResult = DriverGX2431_ReadMemory( ulAddr, s_xEepromInfo.usBlockLen, s_xEepromHandleArray[siBlockId].ucDataArray );
            if ( siReadResult == eErrNone ) {
                s_xEepromHandleArray[siBlockId].ucStateMachine = eReadCheck;
            } else {
                s_xEepromHandleArray[siBlockId].ucStateMachine = eReadError;
            }
            break;
        }
        case eReadCheck: {
            usCRC1 = UtilsCRC16Modbus_Calculate( s_xEepromHandleArray[siBlockId].ucDataArray, s_xEepromInfo.usBlockLen - 1 );
            usCRC1 = (uint8_t)( (uint8_t)( usCRC1 >> 8 ) + (uint8_t)( usCRC1 >> 0 ) );
            usCRC2 = s_xEepromHandleArray[siBlockId].ucDataArray[s_xEepromInfo.usBlockLen - 1];
            if( usCRC2 == usCRC1 ) {
                if( s_xEepromHandleArray[siBlockId].ucSameCheckCnt == 0 ) {
                    memcpy( &s_xEepromInfo.pucData[ulAddr], s_xEepromHandleArray[siBlockId].ucDataArray, s_xEepromInfo.usBlockLen );
                    s_xEepromHandleArray[siBlockId].ucSameCheckCnt++;
                } else {
                    if( memcmp(&s_xEepromInfo.pucData[ulAddr], s_xEepromHandleArray[siBlockId].ucDataArray, s_xEepromInfo.usBlockLen) == 0 ) {
                        s_xEepromHandleArray[siBlockId].ucSameCheckCnt++;
                    } else {
                        s_xEepromHandleArray[siBlockId].ucStateMachine = eReadError;
                        s_xEepromHandleArray[siBlockId].ucSameCheckCnt = 0;
                    }

                    memset( s_xEepromHandleArray[siBlockId].ucDataArray, 0, s_xEepromInfo.usBlockLen );
                }

                if( s_xEepromHandleArray[siBlockId].ucSameCheckCnt >= DRIVER_EEPROM_CHECK_SAME ) {
                    s_xEepromHandleArray[siBlockId].ucSameCheckCnt = 0;
                    s_xEepromHandleArray[siBlockId].ucRetry = 0;
                    s_xEepromHandleArray[siBlockId].ucOption = eOptionReadDone;
                    s_xEepromHandleArray[siBlockId].ucStateMachine = eReadExecute;
                    s_xEepromHandleArray[siBlockId].ucDataIsValid = true;
                }
            } else {
                s_xEepromHandleArray[siBlockId].ucStateMachine = eReadError;
            }
            break;
        }
        case eReadError: {
            if( s_xEepromHandleArray[siBlockId].ucRetry < DRIVER_EEPROM_RW_RETRY_MAX ) {
                s_xEepromHandleArray[siBlockId].ucRetry++;
            } else {
                s_xEepromHandleArray[siBlockId].ucOption = eOptionError;
                s_xEepromHandleArray[siBlockId].ucRetry = 0;
                s_xEepromHandleArray[siBlockId].ucSameCheckCnt = 0;
            }
            s_xEepromHandleArray[siBlockId].ucStateMachine = eReadExecute;
            break;
        }
        default: {
            s_xEepromHandleArray[siBlockId].ucStateMachine = eReadExecute;
            break;
        }
    }
}

/*******************************************************************************
Name            : DriverEEPROM_WriteHanle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : EEPROM异步写处理
|******************************************************************************/
static void DriverEEPROM_WriteHanle( void )
{
    uint8_t ucCheckBuffArray[DRIVER_EEPROM_BLOCK_LENGTH] = { 0 };
    int32_t siBlockId = 0;
    int32_t siResult = eErrNone;
    uint32_t ulAddr = 0;

    for ( siBlockId = 0; siBlockId < DRIVER_EEPROM_BLOCK_NUMBER; ++siBlockId ) {
        if ( s_xEepromHandleArray[siBlockId].ucOption == eOptionWrite ) {
            ulAddr = siBlockId * s_xEepromInfo.usBlockLen;
            break;
        }
    }

    if ( siBlockId == DRIVER_EEPROM_BLOCK_NUMBER ) {
        return;
    }

    if ( DriverGX2431_IsExist() == false ) {
        s_xEepromHandleArray[siBlockId].ucOption = eOptionError;
        s_xEepromHandleArray[siBlockId].ucRetry = 0;
        s_xEepromHandleArray[siBlockId].ucStateMachine = eWriteExecute;
        return;
    }

    switch( s_xEepromHandleArray[siBlockId].ucStateMachine ) {
        case eWriteExecute: {
            s_xEepromHandleArray[siBlockId].ucDataIsValid = false;
            siResult = DriverGX2431_WriteMemory( ulAddr, s_xEepromHandleArray[siBlockId].ucDataArray );
            if ( siResult == eErrNone ) {
                s_xEepromHandleArray[siBlockId].ucStateMachine = eWriteCheck;
            } else {
                s_xEepromHandleArray[siBlockId].ucStateMachine = eWriteError;
            }
            break;
        }
        case eWriteCheck: {
            siResult = DriverGX2431_ReadMemory( ulAddr, s_xEepromInfo.usBlockLen, ucCheckBuffArray );
            if ( memcmp( ucCheckBuffArray, s_xEepromHandleArray[siBlockId].ucDataArray, s_xEepromInfo.usBlockLen ) == 0 ) {
                s_xEepromHandleArray[siBlockId].ucOption = eOptionWriteDone;
                s_xEepromHandleArray[siBlockId].ucStateMachine = eWriteExecute;
                s_xEepromHandleArray[siBlockId].ucRetry = 0;
                s_xEepromHandleArray[siBlockId].ucDataIsValid = true;
                memcpy( &s_xEepromInfo.pucData[ulAddr], s_xEepromHandleArray[siBlockId].ucDataArray, s_xEepromInfo.usBlockLen );
            } else {
                s_xEepromHandleArray[siBlockId].ucStateMachine = eWriteError;
            }
            break;
        }
        case eWriteError: {
            if( s_xEepromHandleArray[siBlockId].ucRetry < DRIVER_EEPROM_RW_RETRY_MAX ) {
                s_xEepromHandleArray[siBlockId].ucRetry++;
            } else {
                s_xEepromHandleArray[siBlockId].ucOption = eOptionError;
                s_xEepromHandleArray[siBlockId].ucRetry = 0;
            }
            s_xEepromHandleArray[siBlockId].ucStateMachine = eWriteExecute;
            break;
        }
        default: {
            s_xEepromHandleArray[siBlockId].ucStateMachine = eWriteExecute;
            break;
        }
    }

    DriverEEPROM_WriteResult( siBlockId );
}

/*******************************************************************************
Name            : DriverEEPROM_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : EEPROM管理初始化
|******************************************************************************/
void DriverEEPROM_Init( void )
{
    s_xEepromInfo.usSize = DRIVER_EEPROM_SIZE;
    s_xEepromInfo.usBlockNum = DRIVER_EEPROM_BLOCK_NUMBER;
    s_xEepromInfo.usBlockLen = DRIVER_EEPROM_BLOCK_LENGTH;
    s_xEepromInfo.pucData = s_ucEepromDataArray;

    memset( &s_xEepromHandleArray, 0, sizeof( s_xEepromHandleArray ) );
}

/*******************************************************************************
Name            : DriverEEPROM_ReadCommit
Parameters(in)  : usBlockId:读取目标块
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : EEPROM读请求提交
|******************************************************************************/
int32_t DriverEEPROM_ReadCommit( uint16_t usBlockId )
{
    int32_t siRet = -1;

    if ( DRIVER_EEPROM_BLOCK_NUMBER <= usBlockId ) {
        return siRet;
    }

    if ( s_xEepromHandleArray[usBlockId].ucOption == eOptionNone ) {
        s_xEepromHandleArray[usBlockId].ucOption = eOptionRead;
        siRet = 0;
    }

    return siRet;
}

/*******************************************************************************
Name            : DriverEEPROM_ReadData
Parameters(in)  : None
Parameters(out) : None
Return value    : 0-success
                  1-reading
                  -1-error
Description     : EEPROM读数据
|******************************************************************************/
int32_t DriverEEPROM_ReadData( uint16_t usBlockId, uint8_t* pucData )
{
    int32_t siRet = -1;

    if ( ( DRIVER_EEPROM_BLOCK_NUMBER <= usBlockId ) || ( pucData == NULL ) ) {
        return siRet;
    }

    if ( s_xEepromHandleArray[usBlockId].ucOption == eOptionError ) {
        s_xEepromHandleArray[usBlockId].ucOption = eOptionNone;
    } else if ( s_xEepromHandleArray[usBlockId].ucOption == eOptionRead ) {
        siRet = 1;
    } else if ( s_xEepromHandleArray[usBlockId].ucOption == eOptionReadDone ) {
        memcpy( pucData, &s_xEepromInfo.pucData[usBlockId * s_xEepromInfo.usBlockLen], s_xEepromInfo.usBlockLen );
        s_xEepromHandleArray[usBlockId].ucOption = eOptionNone;
        siRet = 0;
    }

    return siRet;
}

/*******************************************************************************
Name            : DriverEEPROM_WriteCommit
Parameters(in)  : usBlockId:写入目标块
                  pucData:待写入数据，固定8字节
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 提交EEPROm写入请求
|******************************************************************************/
int32_t DriverEEPROM_WriteCommit( uint16_t usBlockId, uint8_t* pucData )
{
    int32_t siRet = -1;
    uint16_t usCRC = 0;
    uint8_t ucCRCData = 0;

    if ( ( DRIVER_EEPROM_BLOCK_NUMBER <= usBlockId ) || ( pucData == NULL ) ) {
        return siRet;
    }

    if ( s_xEepromHandleArray[usBlockId].ucOption == eOptionNone ) {
        memcpy( s_xEepromHandleArray[usBlockId].ucDataArray, pucData, s_xEepromInfo.usBlockLen - 1 );
        usCRC = UtilsCRC16Modbus_Calculate( s_xEepromHandleArray[usBlockId].ucDataArray, s_xEepromInfo.usBlockLen - 1 );
        ucCRCData = (uint8_t)( (uint8_t)( usCRC >> 8 ) + (uint8_t)( usCRC >> 0 ) );
        s_xEepromHandleArray[usBlockId].ucDataArray[s_xEepromInfo.usBlockLen - 1] = ucCRCData;
        s_xEepromHandleArray[usBlockId].ucOption = eOptionWrite;
        siRet = 0;
    }

    return siRet;
}

/*******************************************************************************
Name            : DriverEEPROM_WriteResult
Parameters(in)  : usBlockId:写入目标块
Parameters(out) : None
Return value    : 0-success
                  1-writing
                  -1-error
Description     : 获取EEPROM写入结果
|******************************************************************************/
int32_t DriverEEPROM_WriteResult( uint16_t usBlockId )
{
    int32_t siRet = -1;

    if ( DRIVER_EEPROM_BLOCK_NUMBER <= usBlockId ) {
        return siRet;
    }

    if ( s_xEepromHandleArray[usBlockId].ucOption == eOptionError ) {
        s_xEepromHandleArray[usBlockId].ucOption = eOptionNone;
    } else if ( s_xEepromHandleArray[usBlockId].ucOption == eOptionWrite ) {
        siRet = 1;
    } else if ( s_xEepromHandleArray[usBlockId].ucOption == eOptionWriteDone ) {
        s_xEepromHandleArray[usBlockId].ucOption = eOptionNone;
        siRet = 0;
    }

    return siRet;
}

/*******************************************************************************
Name            : DriverEEPROM_50MSFuntion
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : EEPROM循环处理函数
|******************************************************************************/
void DriverEEPROM_50MSFuntion( void )
{
    static bool s_bLastState = false;

    if ( ( DriverGX2431_IsExist() == false ) && ( s_bLastState == true ) ) {
        s_bLastState = false;
        for ( int32_t siBlockId = 0; siBlockId < DRIVER_EEPROM_BLOCK_NUMBER; ++siBlockId ) {
            s_xEepromHandleArray[siBlockId].ucDataIsValid = false;
        }
    } else if ( ( s_bLastState == false ) && ( DriverGX2431_IsExist() == true ) ) {
        s_bLastState = true;
    }

    DriverEEPROM_WriteHanle();
    DriverEEPROM_ReadHanle();
}
