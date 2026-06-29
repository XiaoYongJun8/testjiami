/*******************************************************************************
|  File Name:  mcal_ble.c
|  Description:  Implementation of the ble management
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
#include "mcal_ble.h"
#include "mcal_wdog.h"
#include "ble_uart_service.h"
#include "devinfoservice.h"
#include "gattprofile.h"
#include "OTAprofile.h"
#include "ota.h"
#include "HAL.h"
#include "utils_ringbuff.h"
#include "utils_log.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* 外围蓝牙任务启动事件 */
#define MCAL_SBP_START_DEVICE_EVT       0x0001
/* 蓝牙参数更新事件 */
#define MCAL_SBP_PARAM_UPDATE_EVT       0x0008
/* 蓝牙数据发送事件 */
#define MCAL_BLE_DATA_SEND_EVT          0x0010
/* 蓝牙OTA Flash擦除事件 */
#define MCAL_OTA_FLASH_ERASE_EVT        0x0020
/* 蓝牙OTA超时处理事件  */
#define MCAL_OTA_TIMEOUT_EVT            0x0040
/* 蓝牙名更新事件 */
#define MCAL_BLE_NAME_UPDATE_EVT        0x0080
/* 延时事件 */
#define MCAL_BLE_DELAY_EVT              0x0100

/* 蓝牙发送缓冲区长度 */
#define MCAL_BLE_TX_BUFFER_LENGTH       2048

/* 蓝牙参数更新超时时间 */
#define MCAL_SBP_PARAM_UPDATE_DELAY     6400

/* 蓝牙广播间隔，单位625us */
#define MCAL_ADVERTISING_INTERVAL       160

/* 蓝牙广播可发现模式 */
#define MCAL_BLE_DISCOVERABLE_MODE      GAP_ADTYPE_FLAGS_GENERAL

/* 蓝牙最小连接间隔，单位1.25ms */
#define MCAL_BLE_DESIRED_MIN_CONN_INTERVAL  8
/* 蓝牙最大连接间隔，单位1.25ms */
#define MCAL_BLE_DESIRED_MAX_CONN_INTERVAL  20
/* 蓝牙连接延时 */
#define MCAL_BLE_DESIRED_SLAVE_LATENCY      0
/* 蓝牙连接超时时间，单位10ms */
#define MCAL_BLE_DESIRED_CONN_TIMEOUT       100
/* 蓝牙名最大长度 */
#define MCAL_MAX_LENGTH_OF_BLE_NAME         26
/* 蓝牙OTA超时时间 */
#define MCAL_OTA_TIMEOUE_MAX_SECOND         6

//#define MCAL_BLE_DEBUG
#ifdef MCAL_BLE_DEBUG
#define MCALBLE_DebugPrint  UTILS_LOG_DEBUG
#else
#define MCALBLE_DebugPrint(...)
#endif
#define MCALBLE_ErrorPrint UTILS_LOG_ERROR

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eBLESending = 1,
    eBLEAllocFailed,
    eBLESendFailed,
} eBLESendState_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    uint16_t usConnHandle;
    uint16_t usConnInterval;
    uint16_t usConnSlaveLatency;
    uint16_t usConnTimeout;
} xPeripheralConnItem_t;

typedef void (*DelayFun)( void );

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static uint8_t s_ucPeripheralTaskID = INVALID_TASK_ID;
static xRingBuffer_t s_xBLETxFifo;
static uint8_t s_ucBLESendBuffArray[MCAL_BLE_TX_BUFFER_LENGTH];
static uint8_t s_ucScanRspDataArray[31] = {
    /* Tx power level */
    /* length of this data */
    0x02,
    GAP_ADTYPE_POWER_LEVEL,
    /* 4dBm */
    4,

    /* complete name */
    /* length of this data */
    18,
    GAP_ADTYPE_LOCAL_NAME_COMPLETE,
    /* name */
    'M', 'D', '2', '-', 'E', '1', '-', 'T', 'Y', 'P', 'E', '-', 'E', 'R', 'R', 'O', 'R'
};
/* GAP - Advertisement data (max size = 31 bytes, though this is
   best kept short to conserve power while advertisting) */
static uint8_t s_ucAdvertDataArray[] = {
    /* Flags: this sets the device to use limited discoverable
     * mode (advertises for 30 seconds at a time) instead of general
     * discoverable mode (advertises indefinitely) */
    /* length of this data */
    0x02,
    GAP_ADTYPE_FLAGS,
    MCAL_BLE_DISCOVERABLE_MODE | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED,

    /* service UUID, to notify central devices what services are included in this peripheral */
    /* length of this data */
    0x11,
    /* some of the UUID's, but not all */
    GAP_ADTYPE_128BIT_MORE,
    CFG_DEVICE_BLE_UART_SERVICE_UUID
};
/* GAP GATT Attributes */
static uint8_t s_ucATTDeviceName[GAP_DEVICE_NAME_LEN];
/* Connection param item */
static xPeripheralConnItem_t s_xPeripheralParam;
static bool s_bBLEUartIsInit = false;
static bool s_bBLENameNeedUpdate = false;
static eBLESlaveState_e s_eBLEState = eBLESlaveUnconnect;
static BLECallBackRX s_BLERXCallBack;

/* OTA通讯的帧 */
static OTA_IAP_CMD_t s_xOtaFrame;
static uint32_t s_ulOtaFrameLen = 0;
static uint32_t s_ulOtaTargetAddr = 0;

/* Flash 擦除过程 */
/* 擦除地址 */
static uint32_t s_ulOtaEraseAddr = 0;
/* 需要擦除的块数 */
static uint32_t s_ulOtaEraseBlockNum = 0;
/* 擦除的块计数 */
static uint32_t s_ulOtaEraseBlockCnt = 0;

/* FLASH 校验过程 */
static uint8_t s_ucOtaVerifyStatus = 0;
/* OTA状态 */
static uint32_t s_ulOtaTimeoutCount = 0;
static eBLEOtaState_e s_eOtaState = eBLEOtaIinit;
static BLECallBackEndOta s_OTAEndCallBack;
static int32_t s_siOTAError = 0;

static uint32_t s_ulDelayCnt = 0;
static DelayFun s_xDelayFunPtr = NULL;

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static void McalBLE_StateNotificationCB( gapRole_States_t xNewState,  gapRoleEvent_t* pxEvent );
static void McalBLE_ParamUpdateCB( uint16_t usConnHandle, uint16_t usConnInterval, uint16_t usConnSlaveLatency, uint16_t usConnTimeout );
static void McalBLE_OTAReadDataComplete( uint8_t ucIndex );
static void McalBLE_OTAWriteData( uint8_t ucIndex, uint8_t* pucData,  uint8_t ucLen );
static void McalBLE_OTASendCMDDealSta( uint8_t ucStatus );

/* GAP Role Callbacks */
static gapRolesCBs_t s_xPeripheralGAPCallBack = {
    McalBLE_StateNotificationCB,
    NULL,
    McalBLE_ParamUpdateCB
};

/* Broadcast Callbacks */
static gapRolesBroadcasterCBs_t s_xBroadcasterCallBack = {
    /* Not used in peripheral role */
    NULL,
    /* Receive scan request callback */
    NULL
};

/* GAP Bond Manager Callbacks */
static gapBondCBs_t s_xBondManagerCallBack = {
    /* Pass code callback (not used by application) */
    NULL,
    /* Pairing / Bonding */
    NULL
};

/* Simple GATT Profile Callbacks */
static OTAProfileCBs_t s_xPeripheralOTACallBack = {
    /* Charactersitic value change callback */
    McalBLE_OTAReadDataComplete,
    McalBLE_OTAWriteData
};

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : McalBLE_LinkEstablished
Parameters(in)  : pxEvent:蓝牙事件指针
Parameters(out) : None
Return value    : None
Description     : 蓝牙透传连接处理
|******************************************************************************/
static void McalBLE_LinkEstablished( gapRoleEvent_t* pxEvent )
{
    gapEstLinkReqEvent_t *pxEventLink = (gapEstLinkReqEvent_t *)pxEvent;

    /* See if already connected */
    if( s_xPeripheralParam.usConnHandle != GAP_CONNHANDLE_INIT ) {
        GAPRole_TerminateLink( pxEvent->linkCmpl.connectionHandle );
        MCALBLE_DebugPrint( "Connection max..." );
    } else {
        McalBLE_SetConnectState( eBLESlaveConnected );
        s_xPeripheralParam.usConnHandle = pxEventLink->connectionHandle;
        s_xPeripheralParam.usConnInterval = pxEventLink->connInterval;
        s_xPeripheralParam.usConnSlaveLatency = pxEventLink->connLatency;
        s_xPeripheralParam.usConnTimeout = pxEventLink->connTimeout;

        /* Set timer for param update event */
        tmos_start_task( s_ucPeripheralTaskID, MCAL_SBP_PARAM_UPDATE_EVT, MCAL_SBP_PARAM_UPDATE_DELAY );

        MCALBLE_DebugPrint( "Conn %x - Int %x %x %x", pxEventLink->connectionHandle, pxEventLink->connInterval, pxEventLink->connLatency, pxEventLink->connTimeout );
    }
}

/*******************************************************************************
Name            : McalBLE_LinkTerminated
Parameters(in)  : pxEvent:蓝牙事件指针
Parameters(out) : None
Return value    : None
Description     : 蓝牙透传断连处理
|******************************************************************************/
static void McalBLE_LinkTerminated( gapRoleEvent_t* pxEvent )
{
    gapTerminateLinkEvent_t *pxEventLink = (gapTerminateLinkEvent_t *)pxEvent;
    uint8_t ucAdvertisingEnable = TRUE;
    int32_t siRet = 0;

    if( pxEventLink->connectionHandle == s_xPeripheralParam.usConnHandle ) {
        McalBLE_SetConnectState( eBLESlaveUnconnect );
        s_xPeripheralParam.usConnHandle = GAP_CONNHANDLE_INIT;
        s_xPeripheralParam.usConnInterval = 0;
        s_xPeripheralParam.usConnSlaveLatency = 0;
        s_xPeripheralParam.usConnTimeout = 0;

        /* Restart advertising */
        GAPRole_SetParameter( GAPROLE_ADVERT_ENABLED, sizeof( uint8_t ), &ucAdvertisingEnable );
        if ( s_bBLENameNeedUpdate ) {
            s_bBLENameNeedUpdate = false;
            siRet = tmos_start_task( s_ucPeripheralTaskID, MCAL_BLE_NAME_UPDATE_EVT, 500 );
            MCALBLE_DebugPrint( "Start update name %d", siRet );
        }
    } else {
        MCALBLE_ErrorPrint( "ERR.." );
    }
}

/*******************************************************************************
Name            : McalBLE_ParamUpdateCB
Parameters(in)  : usConnHandle:蓝牙连接句柄
                  usConnInterval:蓝牙连接间隔参数
                  usConnSlaveLatency:蓝牙连接延时参数
                  usConnTimeout:蓝牙连接超时参数
Parameters(out) : None
Return value    : None
Description     : 蓝牙透传通讯参数更新回调处理
|******************************************************************************/
static void McalBLE_ParamUpdateCB( uint16_t usConnHandle, uint16_t usConnInterval, uint16_t usConnSlaveLatency, uint16_t usConnTimeout )
{
    if( usConnHandle == s_xPeripheralParam.usConnHandle ) {
        s_xPeripheralParam.usConnInterval = usConnInterval;
        s_xPeripheralParam.usConnSlaveLatency = usConnSlaveLatency;
        s_xPeripheralParam.usConnTimeout = usConnTimeout;

        MCALBLE_DebugPrint( "Update %x - Int %x %x %x", usConnHandle, usConnInterval, usConnSlaveLatency, usConnTimeout );
    } else {
        MCALBLE_ErrorPrint( "BLEUart_ParamUpdateCB err..." );
    }
}

/*******************************************************************************
Name            : McalBLE_StateNotificationCB
Parameters(in)  : xNewState:蓝牙连接通知状态
                  pxEvent:蓝牙事件指针
Parameters(out) : None
Return value    : None
Description     : 蓝牙透传通讯连接通知回调处理
|******************************************************************************/
static void McalBLE_StateNotificationCB( gapRole_States_t xNewState,  gapRoleEvent_t* pxEvent )
{
    switch( xNewState & GAPROLE_STATE_ADV_MASK ) {
    case GAPROLE_STARTED: {
        MCALBLE_DebugPrint( "Initialized..." );
        break;
    }
    case GAPROLE_ADVERTISING: {
        if( pxEvent->gap.opcode == GAP_LINK_TERMINATED_EVENT ) {
            McalBLE_LinkTerminated( pxEvent );
        }
        MCALBLE_DebugPrint( "Advertising.." );
        break;
    }
    case GAPROLE_CONNECTED: {
        if( pxEvent->gap.opcode == GAP_LINK_ESTABLISHED_EVENT ) {
            McalBLE_LinkEstablished( pxEvent );
            MCALBLE_DebugPrint( "Connected.." );
        }
        break;
    }
    case GAPROLE_CONNECTED_ADV: {
        MCALBLE_DebugPrint( "Connected Advertising.." );
        break;
    }
    case GAPROLE_WAITING: {
        if( pxEvent->gap.opcode == GAP_END_DISCOVERABLE_DONE_EVENT ) {
            MCALBLE_DebugPrint( "Waiting for advertising.." );
        } else if( pxEvent->gap.opcode == GAP_LINK_TERMINATED_EVENT ) {
            McalBLE_LinkTerminated( pxEvent );
            MCALBLE_DebugPrint( "Disconnected.. Reason:%x", pxEvent->linkTerminate.reason );
        } else if( pxEvent->gap.opcode == GAP_LINK_ESTABLISHED_EVENT ) {
            if( pxEvent->gap.hdr.status != SUCCESS ) {
                MCALBLE_DebugPrint("Waiting for advertising..");
            } else {
                MCALBLE_ErrorPrint( "Error.." );
            }
        } else {
            MCALBLE_ErrorPrint( "Error..%x", pxEvent->gap.opcode );
        }
        break;
    }
    case GAPROLE_ERROR: {
        MCALBLE_ErrorPrint( "Error.." );
        break;
    }
    default: {
        break;
    }
    }
}

/*******************************************************************************
Name            : UserBLE_TXRXEvent
Parameters(in)  : usConnHandle:蓝牙连接句柄
                  pxEvent:蓝牙传输事件指针
Parameters(out) : None
Return value    : None
Description     : 蓝牙透传通讯回调函数
|******************************************************************************/
static void McalBLE_TXRXEvent( uint16_t usConnHandle, ble_uart_evt_t* pxEvent )
{
    switch( pxEvent->type ) {
    case BLE_UART_EVT_TX_NOTI_DISABLED: {
        MCALBLE_DebugPrint( "%02x:bleuart_EVT_TX_NOTI_DISABLED", usConnHandle );
        break;
    }
    case BLE_UART_EVT_TX_NOTI_ENABLED: {
        MCALBLE_DebugPrint( "%02x:bleuart_EVT_TX_NOTI_ENABLED", usConnHandle );
        break;
    }
    case BLE_UART_EVT_BLE_DATA_RECIEVED: {
        if ( s_BLERXCallBack ) {
            s_BLERXCallBack( (uint8_t*)pxEvent->data.p_data, pxEvent->data.length );
        }
        break;
    }
    default: {
        break;
    }
    }
}

/*******************************************************************************
Name            : McalBLE_OTASendData
Parameters(in)  : pucData:待蓝牙发送数据指针
                  ucDataLen:待蓝牙发送数据长度
Parameters(out) : None
Return value    : None
Description     : 蓝牙OTA通讯发送数据
|******************************************************************************/
static void McalBLE_OTASendData( uint8_t* pucData, uint8_t ucDataLen )
{
    OTAProfile_SendData( OTAPROFILE_CHAR, pucData, ucDataLen );
}

/*******************************************************************************
Name            : McalBLE_OTASendCMDDealSta
Parameters(in)  : ucStatus:蓝牙命令处理结果
Parameters(out) : None
Return value    : None
Description     : 蓝牙OTA通讯命令处理结果回复
|******************************************************************************/
static void McalBLE_OTASendCMDDealSta( uint8_t ucStatus )
{
    uint8_t ucTempBuffArray[2];

    ucTempBuffArray[0] = ucStatus;
    ucTempBuffArray[1] = 0;
    McalBLE_OTASendData( ucTempBuffArray, 2 );
}

/*******************************************************************************
Name            : McalBLE_OTAErrorDeal
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 蓝牙OTA通讯异常错误处理
|******************************************************************************/
static void McalBLE_OTAErrorDeal( void )
{
    McalBLE_OTASendCMDDealSta( 0xfe );
}

/*******************************************************************************
Name            : McalBLE_OTASwitchImageFlag
Parameters(in)  : ucNewFlag:蓝牙OTA启动标志
Parameters(out) : None
Return value    : None
Description     : 蓝牙OTA通讯更新切换启动标志
|******************************************************************************/
static void McalBLE_OTASwitchImageFlag( uint8_t ucNewFlag )
{
    /* flash的启动信息数据临时存储，用户信息区要8字节对齐访问 */
    static __attribute__((aligned(8))) uint8_t ucTempBuffArray[16];

    /* 读取启动信息 */
    EEPROM_READ( OTA_DATAFLASH_ADD, (uint32_t *)&ucTempBuffArray[0], 4 );

    /* 擦除启动信息 */
    EEPROM_ERASE( OTA_DATAFLASH_ADD, EEPROM_PAGE_SIZE );

    /* 更新启动信息 */
    ucTempBuffArray[0] = ucNewFlag;

    /* 写入启动信息，等待复位bootloader搬运新固件 */
    EEPROM_WRITE( OTA_DATAFLASH_ADD, (uint32_t *)&ucTempBuffArray[0], 4 );
}

/*******************************************************************************
Name            : McalBLE_OTADataDeal
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 蓝牙OTA通讯数据处理
|******************************************************************************/
static void McalBLE_OTADataDeal( void )
{
    uint8_t ucStatus;
    uint8_t ucTempBuffArray[20];

    switch( s_xOtaFrame.other.buf[0] ) {
    /* 编程,写固件到FLASH */
    case CMD_IAP_PROM: {
        s_ulOtaFrameLen = s_xOtaFrame.program.len;
        s_ulOtaTargetAddr = (uint32_t)s_xOtaFrame.program.addr[0];
        s_ulOtaTargetAddr |= ((uint32_t)( s_xOtaFrame.program.addr[1] ) << 8 );
        s_ulOtaTargetAddr = s_ulOtaTargetAddr * 16;
        s_ulOtaTargetAddr += IMAGE_A_SIZE;

        /* 当前是ImageA，直接编程 */
        s_siOTAError = FLASH_ROM_WRITE( s_ulOtaTargetAddr, s_xOtaFrame.program.buf, (uint16_t)s_ulOtaFrameLen );
        if( s_siOTAError ) {
            s_eOtaState = eBLEOtaError;
        }
        s_ulOtaTimeoutCount = 0;
        McalBLE_OTASendCMDDealSta( s_siOTAError );
        break;
    }
    /* 擦除FLASH，擦除在TMOS里进行 */
    case CMD_IAP_ERASE: {
        s_ulOtaTargetAddr = (uint32_t)(s_xOtaFrame.erase.addr[0]);
        s_ulOtaTargetAddr |= ((uint32_t)(s_xOtaFrame.erase.addr[1]) << 8);
        s_ulOtaTargetAddr = s_ulOtaTargetAddr * 16;
        s_ulOtaTargetAddr += IMAGE_A_SIZE;

        s_ulOtaEraseBlockNum = (uint32_t)(s_xOtaFrame.erase.block_num[0]);
        s_ulOtaEraseBlockNum |= ((uint32_t)(s_xOtaFrame.erase.block_num[1]) << 8);
        s_ulOtaEraseAddr = s_ulOtaTargetAddr;
        s_ulOtaEraseBlockCnt = 0;

        /* 检验就放在擦除里清0 */
        s_ucOtaVerifyStatus = 0;
        if(s_ulOtaEraseAddr < IMAGE_B_START_ADD || (s_ulOtaEraseAddr + (s_ulOtaEraseBlockNum - 1) * FLASH_BLOCK_SIZE) > (IMAGE_B_START_ADD + IMAGE_B_SIZE)) {
            McalBLE_OTASendCMDDealSta( 0xFF );
        } else {
            if ( s_eOtaState == eBLEOtaIinit ) {
                /* 进入OTA */
                s_eOtaState = eBLEOtaRunning;
                /* 启动擦除 */
                tmos_set_event( s_ucPeripheralTaskID, MCAL_OTA_FLASH_ERASE_EVT );
            } else {
                /* 本次上电OTA过，不能重复OTA */
                MCALBLE_ErrorPrint( "OTA can't again %d", s_eOtaState );
            }
        }
        break;
    }
    /* 校验FLASH，应该是使用直接对比法 */
    case CMD_IAP_VERIFY: {
        s_ulOtaFrameLen = s_xOtaFrame.verify.len;
        s_ulOtaTargetAddr = (uint32_t)(s_xOtaFrame.verify.addr[0]);
        s_ulOtaTargetAddr |= ((uint32_t)(s_xOtaFrame.verify.addr[1]) << 8);
        s_ulOtaTargetAddr = s_ulOtaTargetAddr * 16;
        s_ulOtaTargetAddr += IMAGE_A_SIZE;

        /* 当前是ImageA，直接读取ImageB校验 */
        ucStatus = FLASH_ROM_VERIFY( s_ulOtaTargetAddr, s_xOtaFrame.verify.buf, s_ulOtaFrameLen );
        if( ucStatus ) {
            s_eOtaState = eBLEOtaError;
            MCALBLE_ErrorPrint( "OTA verify error" );
        }
        s_ulOtaTimeoutCount = 0;
        s_ucOtaVerifyStatus |= ucStatus;
        McalBLE_OTASendCMDDealSta( s_ucOtaVerifyStatus );

        break;
    }
    /* 编程结束,新的固件已经写完到FLASH */
    case CMD_IAP_END: {
        if ( s_OTAEndCallBack ) {
            s_OTAEndCallBack();
        }

        /* 关闭当前所有使用中断，或者方便一点直接全部关闭 */
        SYS_DisableAllIrq( NULL );
        WWDG_ResetCfg( DISABLE );

        /* 修改启动标志，复位后bootloader根据启动信息搬运新固件到运行区 */
        McalBLE_OTASwitchImageFlag( IMAGE_IAP_FLAG );

        /* 等待log打印完 ，然后复位 */
        mDelaymS( 100 );
        SYS_ResetExecute();

        break;
    }
    case CMD_IAP_INFO: {
        /* IMAGE FLAG */
        ucTempBuffArray[0] = IMAGE_B_FLAG;

        /* IMAGE_SIZE */
        ucTempBuffArray[1] = (uint8_t)( IMAGE_SIZE & 0xff );
        ucTempBuffArray[2] = (uint8_t)( ( IMAGE_SIZE >> 8 ) & 0xff );
        ucTempBuffArray[3] = (uint8_t)( ( IMAGE_SIZE >> 16 ) & 0xff );
        ucTempBuffArray[4] = (uint8_t)( ( IMAGE_SIZE >> 24 ) & 0xff );

        /* BLOCK SIZE */
        ucTempBuffArray[5] = (uint8_t)( FLASH_BLOCK_SIZE & 0xff );
        ucTempBuffArray[6] = (uint8_t)( ( FLASH_BLOCK_SIZE >> 8 ) & 0xff );

        ucTempBuffArray[7] = CHIP_ID & 0xFF;
        ucTempBuffArray[8] = ( CHIP_ID >> 8 ) & 0xFF;
        /* 有需要再增加... */

        /* 发送信息 */
        McalBLE_OTASendData( ucTempBuffArray, 20 );

        break;
    }
    default: {
        McalBLE_OTAErrorDeal();
        break;
    }
    }
}

/*******************************************************************************
Name            : McalBLE_OTAReadDataComplete
Parameters(in)  : ucIndex:蓝牙数据通道号
Parameters(out) : None
Return value    : None
Description     : 蓝牙OTA通讯读数据处理
|******************************************************************************/
static void McalBLE_OTAReadDataComplete( uint8_t ucIndex )
{
    ( void )ucIndex;
    MCALBLE_DebugPrint( "OTA Send Complete" );
}

/*******************************************************************************
Name            : McalBLE_OTAWriteData
Parameters(in)  : ucIndex:蓝牙数据通道号
                  pucData:蓝牙传输数据
                  ucDataLen:蓝牙传输数据长度
Parameters(out) : None
Return value    : None
Description     : 蓝牙OTA通讯写数据处理
|******************************************************************************/
static void McalBLE_OTAWriteData(uint8_t ucIndex, uint8_t* pucData, uint8_t ucDataLen)
{
    ( void )ucIndex;
    tmos_memcpy( ( void * )&s_xOtaFrame, pucData, ucDataLen );
    McalBLE_OTADataDeal();
}

/*******************************************************************************
Name            : UserBLE_TXRXEvent
Parameters(in)  : usConnHandle:蓝牙连接句柄
                  pxEvent:蓝牙传输事件指针
Parameters(out) : None
Return value    : 未处理事件
Description     : 蓝牙透传通讯事件处理回调函数
|******************************************************************************/
static uint16_t McalBLE_ProcessEvent( uint8_t ucTaskID, uint16_t usEvent )
{
    static uint8_t s_ucBLETempBuffArray[BLE_BUFF_MAX_LEN];
    static eBLESendState_e s_eBLESendState = eBLESending;
    static attHandleValueNoti_t s_xNotifyData;
    static uint16_t usTempReadLen = 0;
    static uint32_t s_ulDelayFlashErase = 0;
    uint8_t* pucMsg;
    uint8_t ucResult = 0xFF;
    uint8_t ucOtaStatus;
    int32_t siRet;

    (void)ucTaskID;

    if( usEvent & SYS_EVENT_MSG ) {
        if( ( pucMsg = tmos_msg_receive( s_ucPeripheralTaskID ) ) != NULL ) {
            /* Release the TMOS message */
            tmos_msg_deallocate( pucMsg );
        }
        /* return unprocessed events */
        return ( usEvent ^ SYS_EVENT_MSG );
    }

    if( usEvent & MCAL_SBP_START_DEVICE_EVT ) {
        /* Start the Device */
        GAPRole_PeripheralStartDevice( s_ucPeripheralTaskID, &s_xBondManagerCallBack, &s_xPeripheralGAPCallBack );
        return ( usEvent ^ MCAL_SBP_START_DEVICE_EVT );
    }

    if( usEvent & MCAL_SBP_PARAM_UPDATE_EVT ) {
        /* Send connect param update request */
        GAPRole_PeripheralConnParamUpdateReq( s_xPeripheralParam.usConnHandle,
                                              MCAL_BLE_DESIRED_MIN_CONN_INTERVAL,
                                              MCAL_BLE_DESIRED_MAX_CONN_INTERVAL,
                                              MCAL_BLE_DESIRED_SLAVE_LATENCY,
                                              MCAL_BLE_DESIRED_CONN_TIMEOUT,
                                              s_ucPeripheralTaskID);

        return ( usEvent ^ MCAL_SBP_PARAM_UPDATE_EVT );
    }

    if( usEvent & MCAL_BLE_DATA_SEND_EVT ) {
        switch( s_eBLESendState ) {
        case eBLESending: {
            /* notify is not enabled */
            if( !ble_uart_notify_is_ready( s_xPeripheralParam.usConnHandle ) ) {
                if( s_xPeripheralParam.usConnHandle == GAP_CONNHANDLE_INIT ) {
                    /* connection lost, flush rx fifo here */
                    UtilsRingBuffer_Clean( &s_xBLETxFifo, s_xBLETxFifo.ulBufferSize );
                }
                break;
            }

            usTempReadLen = UtilsRingBuffer_Read( &s_xBLETxFifo, s_ucBLETempBuffArray, ATT_GetMTU( s_xPeripheralParam.usConnHandle ) - 3);
            if( usTempReadLen > 0 ) {
                s_xNotifyData.len = usTempReadLen;
                s_xNotifyData.pValue = GATT_bm_alloc( s_xPeripheralParam.usConnHandle, ATT_HANDLE_VALUE_NOTI, s_xNotifyData.len, NULL, 0 );
                if( s_xNotifyData.pValue != NULL ) {
                    tmos_memcpy( s_xNotifyData.pValue, s_ucBLETempBuffArray, s_xNotifyData.len );
                    ucResult = ble_uart_notify( s_xPeripheralParam.usConnHandle, &s_xNotifyData, 2 );
                    if( ucResult != SUCCESS ) {
                        MCALBLE_DebugPrint( "R1:%02x", ucResult );
                        s_eBLESendState = eBLESendFailed;
                        GATT_bm_free( ( gattMsg_t * )&s_xNotifyData, ATT_HANDLE_VALUE_NOTI );
                        tmos_start_task( s_ucPeripheralTaskID, MCAL_BLE_DATA_SEND_EVT, 2);
                    } else {
                        s_eBLESendState = eBLESending;
                        usTempReadLen = 0;
                        tmos_start_task( s_ucPeripheralTaskID, MCAL_BLE_DATA_SEND_EVT, 2);
                    }
                } else {
                    s_eBLESendState = eBLEAllocFailed;
                    tmos_start_task( s_ucPeripheralTaskID, MCAL_BLE_DATA_SEND_EVT, 2);
                }
            }
            break;
        }
        case eBLEAllocFailed:
        case eBLESendFailed: {
            s_xNotifyData.len = usTempReadLen;
            s_xNotifyData.pValue = GATT_bm_alloc( s_xPeripheralParam.usConnHandle, ATT_HANDLE_VALUE_NOTI, s_xNotifyData.len, NULL, 2 );
            if( s_xNotifyData.pValue != NULL ) {
                tmos_memcpy( s_xNotifyData.pValue, s_ucBLETempBuffArray, s_xNotifyData.len );
                ucResult = ble_uart_notify( s_xPeripheralParam.usConnHandle, &s_xNotifyData, 2);
                if( ucResult != SUCCESS ) {
                    MCALBLE_DebugPrint("R2:%02x", ucResult);
                    s_eBLESendState = eBLESendFailed;
                    GATT_bm_free( ( gattMsg_t * )&s_xNotifyData, ATT_HANDLE_VALUE_NOTI );
                    tmos_start_task( s_ucPeripheralTaskID, MCAL_BLE_DATA_SEND_EVT, 2);
                } else {
                    s_eBLESendState = eBLESending;
                    usTempReadLen = 0;
                    tmos_start_task( s_ucPeripheralTaskID, MCAL_BLE_DATA_SEND_EVT, 2);
                }
            } else {
                s_eBLESendState = eBLEAllocFailed;
                tmos_start_task( s_ucPeripheralTaskID, MCAL_BLE_DATA_SEND_EVT, 2);
            }
            break;
        }
        default: {
            break;
        }
        }
        return ( usEvent ^ MCAL_BLE_DATA_SEND_EVT );
    }

    /* OTA_FLASH_ERASE_EVT */
    if( usEvent & MCAL_OTA_FLASH_ERASE_EVT ) {
        /* 喂狗,擦flash太费时间，不喂狗会复位 */
        McalWdog_FeedDog();
        MCALBLE_DebugPrint( "ERASE:%08x num:%d", ( s_ulOtaEraseAddr + s_ulOtaEraseBlockCnt * FLASH_BLOCK_SIZE ), s_ulOtaEraseBlockCnt );
        ucOtaStatus = FLASH_ROM_ERASE( s_ulOtaEraseAddr + s_ulOtaEraseBlockCnt * FLASH_BLOCK_SIZE, FLASH_BLOCK_SIZE );
        /* 喂狗,前后都要喂 */
        McalWdog_FeedDog();

        /* 擦除失败 */
        if( ucOtaStatus != SUCCESS ) {
            s_eOtaState = eBLEOtaError;
            McalBLE_OTASendCMDDealSta( ucOtaStatus );
            return ( usEvent ^ MCAL_OTA_FLASH_ERASE_EVT );
        }

        s_ulOtaTimeoutCount = 0;
        s_ulOtaEraseBlockCnt++;

        /* 擦除结束 */
        if( s_ulOtaEraseBlockCnt >= s_ulOtaEraseBlockNum ) {
            MCALBLE_DebugPrint( "ERASE Complete" );
            McalBLE_OTASendCMDDealSta( ucOtaStatus );
            return ( usEvent ^ MCAL_OTA_FLASH_ERASE_EVT );
        }

        return usEvent;
    }

    if ( usEvent & MCAL_BLE_NAME_UPDATE_EVT ) {
        siRet = GAP_UpdateAdvertisingData( s_ucPeripheralTaskID, FALSE, sizeof( s_ucScanRspDataArray ), s_ucScanRspDataArray );
        if ( siRet != 0 ) {
            tmos_start_task( s_ucPeripheralTaskID, MCAL_BLE_NAME_UPDATE_EVT, 500 );
        }

        return ( usEvent ^ MCAL_BLE_NAME_UPDATE_EVT );
    }

    /* Discard unknown events */
    return 0;
}

/*******************************************************************************
Name            : McalBLE_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化低功耗蓝牙通讯
|******************************************************************************/
void McalBLE_Init( void )
{
    uint8_t ucAdvertisingEnable = TRUE;
    uint16_t usDesiredMinInterval = 6;
    uint16_t usDesiredMaxInterval = 1000;
    uint16_t usAdvInterval = MCAL_ADVERTISING_INTERVAL;
    /* passkey "000000" */
    uint32_t ulPassKey = 0;
    uint8_t ucPairMode = GAPBOND_PAIRING_MODE_WAIT_FOR_REQ;
    uint8_t ucMitm = TRUE;
    uint8_t ucBonding = TRUE;
    uint8_t ucIoCap = GAPBOND_IO_CAP_DISPLAY_ONLY;

    CH58x_BLEInit();
    HAL_Init();
    GAPRole_PeripheralInit();

    s_ucPeripheralTaskID = TMOS_ProcessEventRegister( McalBLE_ProcessEvent );

    /* Setup the GAP Peripheral Role Profile */
    /* Set the GAP Role Parameters */
    GAPRole_SetParameter( GAPROLE_ADVERT_ENABLED, sizeof( uint8_t ), &ucAdvertisingEnable );
    GAPRole_SetParameter( GAPROLE_SCAN_RSP_DATA, sizeof( s_ucScanRspDataArray ), s_ucScanRspDataArray );
    GAPRole_SetParameter( GAPROLE_ADVERT_DATA, sizeof( s_ucAdvertDataArray ), s_ucAdvertDataArray );
    GAPRole_SetParameter( GAPROLE_MIN_CONN_INTERVAL, sizeof( uint16_t ), &usDesiredMinInterval );
    GAPRole_SetParameter( GAPROLE_MAX_CONN_INTERVAL, sizeof( uint16_t ), &usDesiredMaxInterval );

    /* Set advertising interval */
    GAP_SetParamValue( TGAP_DISC_ADV_INT_MIN, usAdvInterval );
    GAP_SetParamValue( TGAP_DISC_ADV_INT_MAX, usAdvInterval );

    /* Setup the GAP Bond Manager */
    GAPBondMgr_SetParameter( GAPBOND_PERI_DEFAULT_PASSCODE, sizeof( uint32_t ), &ulPassKey );
    GAPBondMgr_SetParameter( GAPBOND_PERI_PAIRING_MODE, sizeof( uint8_t ), &ucPairMode );
    GAPBondMgr_SetParameter( GAPBOND_PERI_MITM_PROTECTION, sizeof( uint8_t ), &ucMitm );
    GAPBondMgr_SetParameter( GAPBOND_PERI_IO_CAPABILITIES, sizeof( uint8_t ), &ucIoCap );
    GAPBondMgr_SetParameter( GAPBOND_PERI_BONDING_ENABLED, sizeof( uint8_t ), &ucBonding );

    /* Initialize GATT attributes */
    GGS_AddService( GATT_ALL_SERVICES );
    GATTServApp_AddService( GATT_ALL_SERVICES );
    OTAProfile_AddService( GATT_ALL_SERVICES );
    ble_uart_add_service( McalBLE_TXRXEvent );

    /* Set the GAP Characteristics */
    GGS_SetParameter( GGS_DEVICE_NAME_ATT, GAP_DEVICE_NAME_LEN, s_ucATTDeviceName );

    /* Init Connection Param */
    s_xPeripheralParam.usConnHandle = GAP_CONNHANDLE_INIT;
    s_xPeripheralParam.usConnInterval = 0;
    s_xPeripheralParam.usConnSlaveLatency = 0;
    s_xPeripheralParam.usConnTimeout = 0;

    /* Register receive scan request callback */
    GAPRole_BroadcasterSetCB( &s_xBroadcasterCallBack );

    /* Register callback with OTAGATTprofile */
    OTAProfile_RegisterAppCBs( &s_xPeripheralOTACallBack );

    /* Setup a delayed profile startup */
    tmos_set_event( s_ucPeripheralTaskID, MCAL_SBP_START_DEVICE_EVT );

    s_bBLEUartIsInit = TRUE;

    UtilsRingBuffer_Init( &s_xBLETxFifo, s_ucBLESendBuffArray, MCAL_BLE_TX_BUFFER_LENGTH );
}

/*******************************************************************************
Name            : McalBLE_SetConnectState
Parameters(in)  : eNewState:蓝牙从机新状态
Parameters(out) : None
Return value    : None
Description     : 设置蓝牙从机状态
|******************************************************************************/
void McalBLE_SetConnectState( eBLESlaveState_e eNewState )
{
    s_eBLEState = eNewState;
}

/*******************************************************************************
Name            : McalBLE_GetConnectState
Parameters(in)  : None
Parameters(out) : None
Return value    : 蓝牙从机状态
Description     : 获取蓝牙从机状态
|******************************************************************************/
eBLESlaveState_e McalBLE_GetConnectState( void )
{
    return s_eBLEState;
}

/*******************************************************************************
Name            : McalBLE_Send
Parameters(in)  : pucData:待发送数据指针
                  usSendLen:待发送数据长度
Parameters(out) : None
Return value    : 0-success
                  othes-fail
Description     : 蓝牙透传通讯发送数据
|******************************************************************************/
int32_t McalBLE_Send( uint8_t* pucData, uint16_t usSendLen )
{
    int32_t siRet = 0;
    bool bTMOSRun = false;

    if ( usSendLen == UtilsRingBuffer_Write( &s_xBLETxFifo, pucData, usSendLen ) ) {
        bTMOSRun = tmos_start_task( s_ucPeripheralTaskID, MCAL_BLE_DATA_SEND_EVT, 2 );
        if ( bTMOSRun == FALSE ) {
            MCALBLE_ErrorPrint( "BLE send task fail" );
            siRet = -1;
        }
    } else {
        UtilsRingBuffer_Clean( &s_xBLETxFifo, s_xBLETxFifo.ulBufferSize );
        MCALBLE_ErrorPrint( "BLE send FIFO error" );
        siRet = -2;
    }

    return siRet;
}

/*******************************************************************************
Name            : McalBLE_SetAdvertising
Parameters(in)  : ucAble:蓝牙广播使能参数
                  usTimeCnt:广播设置延时
Parameters(out) : None
Return value    : 0-success
                  othes-fail
Description     : 蓝牙广播状态设置
|******************************************************************************/
int32_t McalBLE_SetAdvertising( uint8_t ucAble, uint16_t usTimeCnt )
{
    /*
     * 连接状态不能操作广播状态，连接断开后要隔一会去关广播，可能是开关广播有间隔要求，
     * 默认断开后会开广播，这里隔开500ms，用户无感
     */
    static uint8_t ucAdvertisingChangeCount = 0;
    uint8_t ucNowState = -1;
    uint8_t ucResult = 0;

    GAPRole_GetParameter( GAPROLE_ADVERT_ENABLED, &ucNowState );

    if ( ( s_eBLEState == eBLESlaveUnconnect ) && ( ucNowState != ucAble ) ) {
        if ( ++ucAdvertisingChangeCount < usTimeCnt ) {
            ucResult = -2;
        } else {
            ucAdvertisingChangeCount = 0;
            ucResult = GAPRole_SetParameter( GAPROLE_ADVERT_ENABLED, sizeof( uint8_t ), &ucAble );
        }
    } else {
        ucAdvertisingChangeCount = 0;
    }

    return ucResult;
}

/*******************************************************************************
Name            : McalBLE_SetDeviceName
Parameters(in)  : pucName:新蓝牙名指针地址
                  usNameLen:新蓝牙名长度
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 蓝牙广播名设置
|******************************************************************************/
int32_t McalBLE_SetDeviceName( uint8_t* pucName, uint16_t usNameLen )
{
    int32_t siRet = -1;

    if ( usNameLen <= MCAL_MAX_LENGTH_OF_BLE_NAME ) {
        siRet = 0;
        s_ucScanRspDataArray[3] = usNameLen + 1;
        tmos_memcpy( &s_ucScanRspDataArray[5], pucName, usNameLen );

        if ( s_bBLEUartIsInit && ( s_eBLEState == eBLESlaveUnconnect ) ) {
            siRet = GAP_UpdateAdvertisingData( s_ucPeripheralTaskID, FALSE, sizeof( s_ucScanRspDataArray ), s_ucScanRspDataArray );
        } else if ( s_eBLEState != eBLESlaveUnconnect ) {
            s_bBLENameNeedUpdate = true;
        }
    }

    return siRet;
}

/*******************************************************************************
Name            : McalBLE_OTATimeout
Parameters(in)  : None
Parameters(out) : None
Return value    : true:OTA超时
                  false:OTA未超时
Description     : 获取OTA超时状态
|******************************************************************************/
bool McalBLE_OTATimeout( void )
{
    bool bTimeoutFlag = false;

    if ( s_eOtaState == eBLEOtaRunning ) {
        s_ulOtaTimeoutCount++;

        if ( s_ulOtaTimeoutCount > ( MCAL_OTA_TIMEOUE_MAX_SECOND * 1000 / 100 ) ) {
            s_ulOtaTimeoutCount = 0;
            s_eOtaState = eBLEOtaTimeout;
            bTimeoutFlag = true;
        }
    }

    return bTimeoutFlag;
}

/*******************************************************************************
Name            : McalBLE_OTANowState
Parameters(in)  : None
Parameters(out) : None
Return value    : 当前OTA状态
Description     : 获取当前OTA状态
|******************************************************************************/
eBLEOtaState_e McalBLE_OTANowState( void )
{
    return s_eOtaState;
}

/*******************************************************************************
Name            : McalBLE_RXCallRegister
Parameters(in)  : pxCB:蓝牙接收数据回调函数
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 注册蓝牙接收数据回调函数
|******************************************************************************/
int32_t McalBLE_RXCallRegister( BLECallBackRX pxCB )
{
    s_BLERXCallBack = pxCB;

    return 0;
}

/*******************************************************************************
Name            : McalBLE_OTAEndCallRegister
Parameters(in)  : pxCB:蓝牙OTA结束回调函数
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 注册蓝牙OTA结束回调函数
|******************************************************************************/
int32_t McalBLE_OTAEndCallRegister( BLECallBackEndOta pxCB )
{
    s_OTAEndCallBack = pxCB;

    return 0;
}
