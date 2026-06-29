/*******************************************************************************
|  File Name:  driver_ble.c
|  Description:  Implementation of the BLE driver interface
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
#include "driver_ble.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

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
Name            : DriverBLE_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 驱动层BLE初始化接口
|******************************************************************************/
void DriverBLE_Init( void )
{
//    McalBLE_Init();
}

/*******************************************************************************
Name            : DriverBLE_SetConnectState
Parameters(in)  : eNewState:新的BLE连接状态
Parameters(out) : None
Return value    : None
Description     : 驱动层BLE连接状态设置接口
|******************************************************************************/
void DriverBLE_SetConnectState( eBLESlaveState_e eNewState )
{
//    McalBLE_SetConnectState( eNewState );
}

/*******************************************************************************
Name            : DriverBLE_GetConnectState
Parameters(in)  : None
Parameters(out) : None
Return value    : 当前BLE连接状态
Description     : 驱动层BLE获取BLE连接状态接口
|******************************************************************************/
eBLESlaveState_e DriverBLE_GetConnectState( void )
{
//    return McalBLE_GetConnectState();
    return 0;
}

/*******************************************************************************
Name            : DriverBLE_Send
Parameters(in)  : pucData:待发送数据指针
                  usSendLen:待发送数据长度
Parameters(out) : None
Return value    : 0-success
                  othes-fail
Description     : 驱动层BLE透传发送数据接口
|******************************************************************************/
int32_t DriverBLE_Send( uint8_t* pucData, uint16_t usSendLen )
{
//    return McalBLE_Send( pucData, usSendLen );
    return 0;
}

/*******************************************************************************
Name            : DriverBLE_SetAdvertising
Parameters(in)  : ucAble:蓝牙广播使能参数
                  usTimeCnt:广播设置延时
Parameters(out) : None
Return value    : 0-success
                  othes-fail
Description     : 驱动层BLE广播状态设置接口
|******************************************************************************/
int32_t DriverBLE_SetAdvertising( uint8_t ucAble, uint16_t usTimeCnt )
{
//    return McalBLE_SetAdvertising( ucAble, usTimeCnt );
    return 0;
}

/*******************************************************************************
Name            : DriverBLE_SetDeviceName
Parameters(in)  : pucName:新蓝牙名指针地址
                  usNameLen:新蓝牙名长度
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 驱动层BLE广播名设置接口
|******************************************************************************/
int32_t DriverBLE_SetDeviceName( uint8_t* pucName, uint16_t usNameLen )
{
//    return McalBLE_SetDeviceName( pucName, usNameLen );
    return 0;
}

/*******************************************************************************
Name            : DriverBLE_OTATimeout
Parameters(in)  : None
Parameters(out) : None
Return value    : true:OTA超时
                  false:OTA未超时
Description     : 驱动层BLE获取OTA超时状态接口
|******************************************************************************/
bool DriverBLE_OTATimeout( void )
{
//    return McalBLE_OTATimeout();
    return 0;
}

/*******************************************************************************
Name            : DriverBLE_OTANowState
Parameters(in)  : None
Parameters(out) : None
Return value    : 当前OTA状态
Description     : 驱动层BLE获取当前OTA状态接口
|******************************************************************************/
eBLEOtaState_e DriverBLE_OTANowState( void )
{
//    return McalBLE_OTANowState();
    return 0;
}

/*******************************************************************************
Name            : DriverBLE_RXCallRegister
Parameters(in)  : pxCB:蓝牙接收数据回调函数
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 驱动层BLE注册蓝牙接收数据回调函数接口
|******************************************************************************/
int32_t DriverBLE_RXCallRegister( BLECallBackRX pxCB )
{
//    return McalBLE_RXCallRegister( pxCB );
    return 0;
}

/*******************************************************************************
Name            : DriverBLE_OTAEndCallRegister
Parameters(in)  : pxCB:蓝牙OTA结束回调函数
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 驱动层BLE注册蓝牙OTA结束回调函数接口
|******************************************************************************/
int32_t DriverBLE_OTAEndCallRegister( BLECallBackEndOta pxCB )
{
//    return McalBLE_OTAEndCallRegister( pxCB );
    return 0;
}
