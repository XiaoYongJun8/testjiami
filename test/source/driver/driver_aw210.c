/*******************************************************************************
|  File Name:  driver_aw210.c
|  Description:  Implementation of the aw210 management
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
#include "mcal_gpio.h"
#include "mcal_iic.h"
#include "utils_log.h"
#include "driver_aw210.h"
#include "driver_sys.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define DRIVER_AW210_RETRY_TIMES    0x03
#define DRIVER_AW210_IIC_CHANNEL    0x00
#define DRIVER_AW210_RESET_VALUE    0x55AA

#define DRIVER_AW210_CHIPID         0x18
#define DRIVER_AW210_DEVICE_ADDR    0x30

#define DRIVER_AW210_LED_MAX_NUM    24

#define DRIVER_AW210_DEBUG
#ifdef DRIVER_AW210_DEBUG
#define DriverAW210_Print    UTILS_LOG_DEBUG
#else
#define DriverAW210_Print(...)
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
static uint8_t s_ucLastLedBrightness[DRIVER_AW210_LED_MAX_NUM] = { 0 };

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
Name            : DriverAW210_ChipSelect
Parameters(in)  : ucEnable:芯片使能参数
Parameters(out) : None
Return value    : None
Description     : 初始化AW210驱动芯片
|******************************************************************************/
static void DriverAW210_ChipSelect( uint8_t ucEnable )
{
    if ( ucEnable ) {
        MCAL_GPIO_AW210_ENABLE();
    } else {
        MCAL_GPIO_AW210_DISABLE();
    }

    DriverSys_DelayMs( 15 );
}

/*******************************************************************************
Name            : DriverAW210_WriteOneByte
Parameters(in)  : ucRegAddr:aw210寄存器地址
                  ucRegData:待写入寄存器数据
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 写AW210芯片单寄存器数据
|******************************************************************************/
static int32_t DriverAW210_WriteOneByte(uint8_t ucRegAddr, uint8_t ucRegData)
{
    int32_t siStatus = 0;
    uint8_t ucCnt = 0;
    uint8_t ucBuffArray[5] = {0};

    while ( ucCnt < DRIVER_AW210_RETRY_TIMES ) {
        ucBuffArray[0] = ucRegAddr;
        ucBuffArray[1] = ucRegData;
        siStatus = McalIIC_MasterWrite( DRIVER_AW210_DEVICE_ADDR, ucBuffArray, 2, true, true );
        if (siStatus != 0) {
            UTILS_LOG_ERROR("WriteOneB err_code %d", siStatus);
        } else {
            break;
        }
        ucCnt++;
    }

    return siStatus;
}

/*******************************************************************************
Name            : DriverAW210_ReadOneByte
Parameters(in)  : ucRegAddr:aw210寄存器地址
                  pucData:读回寄存器数据缓存地址指针
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 初始化AW210驱动芯片
|******************************************************************************/
static int32_t DriverAW210_ReadOneByte(uint8_t ucRegAddr, uint8_t *pucData)
{
    int32_t siErrCode;
    int32_t siReadLen = 1;

    siErrCode = McalIIC_MasterWrite( DRIVER_AW210_DEVICE_ADDR, &ucRegAddr, 1, true, true );
    if ( ( siErrCode != 0 ) ) {
        UTILS_LOG_ERROR( "ReadOneB err_code %d", siErrCode );
        return siErrCode;
    }
    siReadLen = McalIIC_MasterRead( DRIVER_AW210_DEVICE_ADDR, pucData, 1, true, 10 );
    if ( ( siReadLen != 1 ) ) {
        UTILS_LOG_ERROR( "ReadOneB err len %d", siReadLen );
        return -1;
    }

    return siErrCode;
}

/*******************************************************************************
Name            : DriverAW210_Init
Parameters(in)  : ucCurrent:aw210芯片Led电流挡位
Parameters(out) : None
Return value    : None
Description     : 设置AW210芯片Led电流
|******************************************************************************/
static void DriverAW210_SetGlobalCurrent( uint8_t ucCurrent )
{
    DriverAW210_WriteOneByte( DRIVER_AW210_REG_GCCR, ucCurrent );
}

/*******************************************************************************
Name            : DriverAW210_UpdateShow
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 更新AW210显示Led状态
|******************************************************************************/
static void DriverAW210_UpdateShow( void )
{
    DriverAW210_WriteOneByte( DRIVER_AW210_REG_UPDATE, 0x00 );
}

/*******************************************************************************
Name            : DriverAW210_SetBrightness
Parameters(in)  : ucIndex:aw210芯片Led序号
                  ucBrightness:Led目标亮度
Parameters(out) : None
Return value    : None
Description     : 设置AW210驱动芯片Led亮度
|******************************************************************************/
static void DriverAW210_SetBrightness( uint8_t ucIndex, uint8_t ucBrightness )
{
    DriverAW210_WriteOneByte( ucIndex, ucBrightness );
    DriverAW210_UpdateShow();
}

/*******************************************************************************
Name            : DriverAW210_SetColor
Parameters(in)  : ucIndex:aw210芯片Led序号
                  ucColor:Led目标颜色（需要三色灯）
Parameters(out) : None
Return value    : None
Description     : 设置AW210驱动芯片Led颜色
|******************************************************************************/
static void DriverAW210_SetColor( uint8_t ucIndex, uint8_t ucColor )
{
    DriverAW210_WriteOneByte( ucIndex, ucColor );
    DriverAW210_UpdateShow();
}

/*******************************************************************************
Name            : DriverAW210_SoftReset
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 软件复位AW210驱动芯片
|******************************************************************************/
static void DriverAW210_SoftReset( void )
{
    uint8_t ucVal = 0;

    DriverAW210_WriteOneByte( DRIVER_AW210_REG_RESET, 0x00 );
    DriverAW210_ReadOneByte( DRIVER_AW210_REG_RESET, &ucVal ); /* 0x7f 0x18 */

    if ( ucVal != DRIVER_AW210_CHIPID ) {
        UTILS_LOG_ERROR( "AW210_SoftReset Failed %x", ucVal );
    }
}

/*******************************************************************************
Name            : DriverAW210_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 初始化AW210驱动芯片
|******************************************************************************/
int32_t DriverAW210_Init( void )
{
    uint8_t ucVal = 0;
    uint8_t ucCount = 3;

    McalIIC_Init();

    do {
        DriverAW210_ChipSelect( true );
        DriverAW210_SoftReset();

        /* 1. enable chip and enable auto power-saving */
        DriverAW210_WriteOneByte( DRIVER_AW210_REG_GCR, 0x01 ); /* 0x00 0x01 */

        /* 2. check id */
        DriverAW210_ReadOneByte( DRIVER_AW210_REG_RESET, &ucVal );/* 0x7f 0x18 */
        if ( ucVal != DRIVER_AW210_CHIPID ) {
            UTILS_LOG_ERROR( "Read AW210ID Failed %x", ucVal );
            DriverAW210_ChipSelect( false );
        }
        ucCount--;
    } while( ( ucVal != DRIVER_AW210_CHIPID ) && ( ucCount > 0 ) );

    /* 3. config global current */
    DriverAW210_SetGlobalCurrent( 0xff );/* 0x6e 0xff */

    return (ucCount == 0);
}

/*******************************************************************************
Name            : DriverAW210_OperatorOneLed
Parameters(in)  : ucIndx:AW210芯片Led序号
                  eStatus:Led开关状态
                  ucBrightness:Led亮度
Parameters(out) : None
Return value    : None
Description     : 操作AW210驱动芯片Led
|******************************************************************************/
void DriverAW210_OperatorOneLed( uint8_t ucIndx, eAW210LedStatus_e eStatus, uint8_t ucBrightness )
{
    uint8_t AddrColor = 0;
    uint8_t AddrBright = 0;

    if( ucBrightness == s_ucLastLedBrightness[ucIndx] ) {
        return;
    } else {
        s_ucLastLedBrightness[ucIndx] = ucBrightness;
    }

    AddrBright = ucIndx + DRIVER_AW210_REG_BR0;
    AddrColor = ucIndx + DRIVER_AW210_REG_COL0;

    if( eStatus == eAWLedOpen ) {
        DriverAW210_SetBrightness( AddrBright, ucBrightness );
        DriverAW210_SetColor( AddrColor, DRIVER_AW210_MAX_COLOR );
    } else if( eStatus == eAWLedClose) {
        DriverAW210_SetBrightness( AddrBright, 0 );
        DriverAW210_SetColor( AddrColor, 0 );
    }
    DriverAW210_UpdateShow();
}
