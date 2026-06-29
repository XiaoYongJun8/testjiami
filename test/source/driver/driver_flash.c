/*******************************************************************************
|  File Name:  driver_flash.c
|  Description:  Implementation of the on-chip flash driver interface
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
#include "driver_flash.h"
#include "mcal_flash.h"
#include "utils_log.h"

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
Name            : DriverFlash_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 驱动层FLASH初始化接口
|******************************************************************************/
void DriverFlash_Init( void )
{
    McalFlash_Init();
}

/*******************************************************************************
Name            : DriverFlash_Write
Parameters(in)  : ulStartAddr:FLASH写入起始地址
                  pucData:待写入数据地址指针
                  ulDataLen:待写入数据长度
Parameters(out) : None
Return value    : 成功写入数据长度
Description     : 驱动层FLASH写入接口
|******************************************************************************/
int32_t DriverFlash_Write( uint32_t ulStartAddr, const uint8_t* pucData, uint32_t ulDataLen )
{
    return McalFlash_Write( ulStartAddr, pucData, ulDataLen );
}

/*******************************************************************************
Name            : DriverFlash_Read
Parameters(in)  : ulStartAddr:FLASH读取起始地址
                  pucData:读取数据缓冲区地址指针
                  ulDataLen:预期读取数据长度
Parameters(out) : None
Return value    : 成功读取数据长度
Description     : 驱动层FLASH读取接口
|******************************************************************************/
int32_t DriverFlash_Read( uint32_t ulStartAddr, uint8_t* pucData, uint32_t ulDataLen )
{
    return McalFlash_Read( ulStartAddr, pucData, ulDataLen );
}

/*******************************************************************************
Name            : DriverFlash_Erase
Parameters(in)  : ulStartAddr:FLASH擦除起始地址
                  ulDataLen:预期擦除长度
Parameters(out) : None
Return value    : 0-success others-fail
Description     : 驱动层FLASH擦除接口
|******************************************************************************/
int32_t DriverFlash_Erase( uint32_t ulStartAddr, uint32_t ulEraseLen )
{
    return McalFlash_Erase( ulStartAddr, ulEraseLen );
}

/*******************************************************************************
Name            : DriverFlash_Erase
Parameters(in)  : ulStartAddr:FLASH校验起始地址
                  pucData:待校验数据地址指针
                  ulDataLen:预期校验长度
Parameters(out) : None
Return value    : 0-success others-fail
Description     : 驱动层FLASH校验接口
|******************************************************************************/
int32_t DriverFlash_Verify( uint32_t ulStartAddr, const uint8_t* pucData, uint32_t ulDataLen )
{
    return McalFlash_Verify( ulStartAddr, pucData, ulDataLen );
}
