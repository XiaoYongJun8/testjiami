/*******************************************************************************
|  File Name:  driver_gx2431.c
|  Description:  Implementation of the gx2431 management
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
#include "driver_gx2431.h"
#include "driver_sys.h"
#include "mcal_gpio.h"
#include "utils_log.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* GX2431 ROM功能命令 */
/* Read ROM */
#define DRIVER_ROM_READ_CMD         0x33
/* Match ROM */
#define DRIVER_ROM_MATCH_CMD        0x55
/* Skip ROM */
#define DRIVER_ROM_SKIP_CMD         0xCC
/* Search ROM */
#define DRIVER_ROM_SEARCH_CMD       0xF0

/* GX2431 存储器功能命令 */
/* Read Memory */
#define DRIVER_MEMORY_READ_CMD          0xF0
/* Read Scratchpad */
#define DRIVER_SCRATCHPAD_READ_CMD      0xAA
/* Write Scratchpad */
#define DRIVER_SCRATCHPAD_WRITE_CMD     0x0F
/* Copy Scratchpad */
#define DRIVER_SCRATCHPAD_COPY_CMD      0x55

#define DRIVER_GX2431_MAX_LINE          18

#define DRIVER_GX2431_Write(num)        (num) ? MCAL_GPIO_APP_EC_ENABLE() : MCAL_GPIO_APP_EC_DISABLE()
#define DRIVER_GX2431_ReadBit()         MCAL_GPIO_APP_EC_GET()
/* 重新传输次数 */
#define DRIVER_GX2431_RETRANSE_NUM      10

#define DRIVER_GX2431_DelayUs(us)       DriverSys_DelayUs(us)
#define DRIVER_GX2431_DelayMs(us)       DriverSys_DelayMs(us)

#define DRIVER_GX2431_CRITICAL_ENTER()  PFIC_DisableAllIRQ()
#define DRIVER_GX2431_CRITICAL_EXIT()   PFIC_EnableAllIRQ()

#define DRIVER_GX2431_WR_TEST           1

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct xGX2431Instance {
    /* 0不存在，1存在 */
    uint8_t ucDevIsExist : 4;
    /* 0不存在，1存在 */
    uint8_t ucDevLastIsExist : 4;
} xGX2431Instance_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static xGX2431Instance_t s_xGX2431Handle = { 0 };
static xGX2431_CB_t* s_pxCallBack;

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
Name            : DriverGX2431_SetOutMode
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : GX2431芯片通讯引脚置为输出模式
|******************************************************************************/
static inline void DriverGX2431_SetOutMode( void )
{
    GPIOA_ModeCfg( MCAL_GPIO_EC_CTRL, GPIO_ModeOut_PP_5mA );
}

/*******************************************************************************
Name            : DriverGX2431_SetInputMode
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : GX2431芯片通讯引脚置为输入模式
|******************************************************************************/
static inline void DriverGX2431_SetInputMode( void )
{
    GPIOA_ModeCfg( MCAL_GPIO_EC_CTRL, GPIO_ModeIN_Floating );
}

/*******************************************************************************
Name            : DriverGX2431_Reset
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 通讯复位GX2431芯片
|******************************************************************************/
static int32_t DriverGX2431_Reset( void )
{
    int32_t siRet = 0;

    /* 该函数执行约花费1.2ms */
    DriverGX2431_SetOutMode();
    DRIVER_GX2431_Write( 1 );
    DRIVER_GX2431_Write( 0 );
    /* 复位低脉冲保持至少480us,需要实际值（约520us）,软件延时误差要考虑 */
    DRIVER_GX2431_DelayUs( 345 );
    /* 释放总线后70us读应答,取值范围60-75 */
    DRIVER_GX2431_Write( 1 );
    DRIVER_GX2431_CRITICAL_ENTER();
    /* 实际约70us */
    DRIVER_GX2431_DelayUs( 45 );
    DriverGX2431_SetInputMode();
    DRIVER_GX2431_DelayUs(1);
    siRet = DRIVER_GX2431_ReadBit();
    DRIVER_GX2431_CRITICAL_EXIT();
    if( 0 == siRet ) {
        /* 延时430us以上，实际440us */
        DRIVER_GX2431_DelayUs( 300 );
    }

    return siRet;
}

/*******************************************************************************
Name            : DriverGX2431_WriteBitOne
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : GX2431芯片通讯写bit 1
|******************************************************************************/
static inline void DriverGX2431_WriteBitOne( void )
{
    DriverGX2431_SetOutMode();
    DRIVER_GX2431_Write( 1 );
    DRIVER_GX2431_DelayUs( 5 );
    DRIVER_GX2431_CRITICAL_ENTER();
    /* 拉低总线保持6us */
    DRIVER_GX2431_Write( 0 );
    DRIVER_GX2431_DelayUs( 2 );
    /* 释放总线延时65us */
    DRIVER_GX2431_Write( 1 );
    DRIVER_GX2431_CRITICAL_EXIT();
    /* 实际约70us */
    DRIVER_GX2431_DelayUs( 45 );
}

/*******************************************************************************
Name            : DriverGX2431_WriteBitZero
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : GX2431芯片通讯写bit 0
|******************************************************************************/
static inline void DriverGX2431_WriteBitZero( void )
{
    DriverGX2431_SetOutMode();
    DRIVER_GX2431_Write( 1 );
    DRIVER_GX2431_DelayUs( 5 );
    DRIVER_GX2431_CRITICAL_ENTER();
    /* 拉低总线保持65us */
    DRIVER_GX2431_Write( 0 );
    DRIVER_GX2431_DelayUs( 40 );
    /* 释放总线延时6us */
    DRIVER_GX2431_Write( 1 );
    DRIVER_GX2431_CRITICAL_EXIT();
    DRIVER_GX2431_DelayUs( 6 );
}

/*******************************************************************************
Name            : DriverGX2431_ReadBit
Parameters(in)  : None
Parameters(out) : None
Return value    : 一个bit的数据
Description     : GX2431芯片通讯读bit
|******************************************************************************/
static inline uint8_t DriverGX2431_ReadBit( void )
{
    uint32_t siValue = 0;

    DRIVER_GX2431_CRITICAL_ENTER();
    DriverGX2431_SetOutMode();
    DRIVER_GX2431_Write( 1 );
    /* 拉低总线保持6us */
    DRIVER_GX2431_Write( 0 );
    DRIVER_GX2431_DelayUs( 5 );
    /* 释放总线延时9us */
    DRIVER_GX2431_Write( 1 );
    DriverGX2431_SetInputMode();
    DRIVER_GX2431_DelayUs( 2 );
    /* 读取总线状态延时55us */
    siValue = DRIVER_GX2431_ReadBit();
    DRIVER_GX2431_CRITICAL_EXIT();
    DRIVER_GX2431_DelayUs( 45 );

    return ( siValue != 0 );
}

/*******************************************************************************
Name            : DriverGX2431_WriteByte
Parameters(in)  : ucValue:待写入的字节数据
Parameters(out) : None
Return value    : None
Description     : GX2431芯片通讯写入一字节
|******************************************************************************/
static void DriverGX2431_WriteByte( uint8_t ucValue )
{
    uint8_t ucIterator;

    for( ucIterator = 0; ucIterator < 8; ucIterator++ ) {
        if( ucValue & 0x01 ) {
            DriverGX2431_WriteBitOne();
        } else {
            DriverGX2431_WriteBitZero();
        }
        ucValue = ucValue >> 1;
    }
}

/*******************************************************************************
Name            : DriverGX2431_ReadByte
Parameters(in)  : None
Parameters(out) : None
Return value    : 读取到的一字节数据
Description     : GX2431芯片通讯读取一字节
|******************************************************************************/
static uint8_t DriverGX2431_ReadByte( void )
{
    uint8_t ucIterator, ucValue = 0;

    for( ucIterator = 0; ucIterator < 8; ucIterator++ ) {
        ucValue >>= 1;
        if( DriverGX2431_ReadBit() ) {
            ucValue |= 0x80;
        }
    }

    return ucValue;
}

/*******************************************************************************
Name            : DriverGX2431_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化GX2431芯片
|******************************************************************************/
void DriverGX2431_Init( void )
{
    memset( &s_xGX2431Handle, 0, sizeof( s_xGX2431Handle ) );
}

/*******************************************************************************
Name            : DriverGX2431_Register
Parameters(in)  : pxCB:GX2431芯片回调函数结构体指针
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 注册GX2431芯片插拔回调函数
|******************************************************************************/
int32_t DriverGX2431_Register( xGX2431_CB_t *pxCB )
{
    s_pxCallBack = pxCB;

    return 0;
}

/*******************************************************************************
Name            : DriverGX2431_WriteMemory
Parameters(in)  : ucAddr:GX2431芯片存储器地址
                  pucBuff:待写入数据地址指针
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 向GX2431芯片存储器写入数据
|******************************************************************************/
int32_t DriverGX2431_WriteMemory( uint8_t ucAddr, uint8_t* pucBuff )
{
    uint8_t ucTempBuffArray[16], ucCrcArray[4];
    uint8_t ucIterator, ucNumBlock;

    /* 该函数执行约花费43ms */
    ucNumBlock = ucAddr / 8;
    if( ucNumBlock >= DRIVER_GX2431_MAX_LINE ) {
        /* 地址超出范围 */
        return eErrBlock;
    }

    /* 构造要写入的命令和数据 */
    ucTempBuffArray[0] = DRIVER_ROM_SKIP_CMD;
    /* 写寄存器 */
    ucTempBuffArray[1] = DRIVER_SCRATCHPAD_WRITE_CMD;
    /* 写地址低字节 */
    ucTempBuffArray[2] = ucAddr;
    /* 写地址高字节 */
    ucTempBuffArray[3] = 0;
    /* 8字节数据 */
    for( ucIterator = 0; ucIterator < 8; ucIterator++ ) {
        ucTempBuffArray[ucIterator + 4] =  pucBuff[ucIterator];
    }

    /* 器件复位 */
    if( DriverGX2431_Reset() ) {
        return eErrReset;
    }

    /* 写命令和数据 */
    /* 4字节命令+8字节数据 */
    for( ucIterator = 0; ucIterator < 12; ucIterator++ ) {
        DriverGX2431_WriteByte( ucTempBuffArray[ucIterator] );
    }

    /******************读暂存器比较写入的数据**************/
    if( DriverGX2431_Reset() ) {
        return eErrReset;
    }

    DriverGX2431_WriteByte( DRIVER_ROM_SKIP_CMD);
    /* 读寄存器 */
    DriverGX2431_WriteByte( DRIVER_SCRATCHPAD_READ_CMD);
    for( ucIterator = 1; ucIterator < 12; ucIterator++) {
        ucTempBuffArray[ucIterator] = DriverGX2431_ReadByte();
    }

    if( ( ucTempBuffArray[1] != ucAddr ) || ( ucTempBuffArray[2] != 0 ) ) {
        return eErrAddr;
    } else if ( ucTempBuffArray[3] != 7 ) {
        return eErrPermit;
    }

    for( ucIterator = 0; ucIterator < 8; ucIterator++) {
        if( ucTempBuffArray[ucIterator + 4] != pucBuff[ucIterator] ) {
            return eErrData;
        }
    }

    /******************拷贝暂存器数据到主存储器***************/
    /* 构造要写入的命令和数据 */
    ucTempBuffArray[0] = DRIVER_ROM_SKIP_CMD;
    ucTempBuffArray[1] = DRIVER_SCRATCHPAD_COPY_CMD;
    /* 写地址低字节 */
    ucTempBuffArray[2] = ucAddr;
    /* 写地址高字节 */
    ucTempBuffArray[3] = 0;
    ucTempBuffArray[4] = 7;

    /* 器件复位 */
    if( DriverGX2431_Reset() ) {
        return eErrReset;
    }

    for( ucIterator = 0; ucIterator < 5; ucIterator++ ) {
        DriverGX2431_WriteByte( ucTempBuffArray[ucIterator] );
    }

    /* 等待写入EEPROM，最大10ms */
    DRIVER_GX2431_DelayMs( 8 );

    ucTempBuffArray[0] = DriverGX2431_ReadByte();
    if ( ucTempBuffArray[0] != 0xAA ) {
        return eErrCopy;
    }

    return eErrNone;
}

/*******************************************************************************
Name            : DriverGX2431_ReadMemory
Parameters(in)  : ucAddr:GX2431芯片存储器地址
                  ucLen:预期读取数据长度
                  pucBuff:读回数据缓存地址指针
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 读出GX2431芯片存储器数据
|******************************************************************************/
int32_t DriverGX2431_ReadMemory( uint8_t ucAddr, uint8_t ucLen, uint8_t* pucBuff )
{
    uint8_t ucIterator;

    /* 该函数执行约花费13ms */
    if( DriverGX2431_Reset() ) {
        return eErrReset;
    }

    DriverGX2431_WriteByte( DRIVER_ROM_SKIP_CMD );       /*写命令*/
    DriverGX2431_WriteByte( DRIVER_MEMORY_READ_CMD );    /*写命令*/
    DriverGX2431_WriteByte( ucAddr );             /*写地址低字节*/
    DriverGX2431_WriteByte( 0 );                  /*写地址高字节*/

    DRIVER_GX2431_DelayUs(100);
    for( ucIterator = 0; ucIterator < ucLen; ucIterator++ ) {
        pucBuff[ucIterator] = DriverGX2431_ReadByte();
    }

    if( DriverGX2431_Reset() ) {
        return eErrReset;
    }

    return eErrNone;
}

/*******************************************************************************
Name            : DriverGX2431_IsExist
Parameters(in)  : None
Parameters(out) : None
Return value    : true:GX2431芯片在位
                  false:GX2431芯片不在位
Description     : 获取GX2431芯片在位状态
|******************************************************************************/
bool DriverGX2431_IsExist( void )
{
    return s_xGX2431Handle.ucDevLastIsExist;
}

/*******************************************************************************
Name            : DriverGX2431_100MSFunction
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : GX2431芯片循环处理驱动函数
|******************************************************************************/
void DriverGX2431_100MSFunction( void )
{
    static uint8_t s_ucDebounce = 0;
    static uint8_t s_ucFlagInverse = 0;

    if ( DriverGX2431_Reset() == 0 ) {
        s_ucFlagInverse = 0;
        if ( ++s_ucDebounce >= 3 ) {
           s_ucDebounce = 3;
           s_xGX2431Handle.ucDevIsExist = true;
        }
    } else {
        if ( s_ucDebounce == 0 ) {
            if ( s_ucFlagInverse ) {
                DriverGX2431_SetOutMode();
                DRIVER_GX2431_Write(0);
                s_ucFlagInverse = 0;
            } else {
                s_ucFlagInverse = 1;
                DriverGX2431_SetOutMode();
                DRIVER_GX2431_Write(1);
            }
            s_xGX2431Handle.ucDevIsExist = false;
        } else {
            s_ucDebounce--;
        }
    }

    if ( s_xGX2431Handle.ucDevIsExist && ( s_xGX2431Handle.ucDevLastIsExist == 0 ) ) {
        UTILS_LOG_INFO("Electrode insert");
        s_xGX2431Handle.ucDevLastIsExist = true;
        if ( s_pxCallBack ) {
            if ( s_pxCallBack->Insert ) {
                s_pxCallBack->Insert();
            }
        }
    } else if ( ( s_xGX2431Handle.ucDevIsExist == 0 ) && s_xGX2431Handle.ucDevLastIsExist ) {
        UTILS_LOG_INFO( "Electrode remove" );
        s_xGX2431Handle.ucDevLastIsExist = false;
        if ( s_pxCallBack ) {
            if ( s_pxCallBack->Remove ) {
                s_pxCallBack->Remove();
            }
        }
    }
}
