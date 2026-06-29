/*******************************************************************************
|  File Name:  mcal_flash.c
|  Description:  Implementation of the on-chip flash management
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
#include "mcal_flash.h"
#include "utils_log.h"
#include "gd32f30x.h"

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
Name            : McalFlash_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 片上FLASH初始化接口
|******************************************************************************/
void McalFlash_Init( void )
{
    /* 解锁FLASH */
    fmc_unlock();		
    /* 清除FMC BANK0 完成标志位 */
    fmc_flag_clear( FMC_FLAG_BANK0_END );
    /* 清除FMC BANK0 写保护错误标志位 */
    fmc_flag_clear( FMC_FLAG_BANK0_WPERR );	
	/* 清除FMC BANK0 操作错误标志位 */
    fmc_flag_clear( FMC_FLAG_BANK0_PGERR );		
    /* 锁定FLASH */
    fmc_lock();			
}

/*******************************************************************************
Name            : McalFlash_Write
Parameters(in)  : ulStartAddr:FLASH写入起始地址
                  pucData:待写入数据地址指针
                  ulDataLen:待写入数据长度
Parameters(out) : None
Return value    : 成功写入数据长度
Description     : 片上FLASH写入接口
|******************************************************************************/
int32_t McalFlash_Write( uint32_t ulStartAddr, const uint8_t* pucData, uint32_t ulDataLen )
{
    int32_t siStatus = 0;
    uint32_t ulIndex = 0;
    
    fmc_unlock();

    /* 一次写入WORD类型，地址偏移4 */
    for( ulIndex = 0; ulIndex < ulDataLen; ulIndex += 4 ) {
        if( fmc_word_program( ( uint32_t )( ulStartAddr + ulIndex ), *( uint32_t* )( pucData + ulIndex ) ) == FMC_READY ) {
            if ( *(uint32_t*)( ulStartAddr + ulIndex ) != *(uint32_t*)( pucData +  ulIndex ) ) {
                siStatus = -2;
                break;
            }
        } else {
            siStatus = -1;
            break;
        }
    }

    fmc_lock();

    return siStatus;
}

/*******************************************************************************
Name            : DriverFlash_Read
Parameters(in)  : ulStartAddr:FLASH读取起始地址
                  pucData:读取数据缓冲区地址指针
                  ulDataLen:预期读取数据长度
Parameters(out) : None
Return value    : 成功读取数据长度
Description     : 片上FLASH读取接口
|******************************************************************************/
int32_t McalFlash_Read( uint32_t ulStartAddr, uint8_t* pucData, uint32_t ulDataLen )
{
    uint32_t ulIndex = 0;
    
    for(  ulIndex = 0; ulIndex < ulDataLen; ulIndex++ ) {
        pucData[ulIndex] = *( __IO uint8_t* )( ulStartAddr + ulIndex );
    }
    
    return 0;
}

/*******************************************************************************
Name            : DriverFlash_Erase
Parameters(in)  : ulStartAddr:FLASH擦除起始地址
                  ulDataLen:预期擦除长度
Parameters(out) : None
Return value    : 0-success others-fail
Description     : 片上FLASH擦除接口
|******************************************************************************/
int32_t McalFlash_Erase( uint32_t ulStartAddr, uint32_t ulEraseLen )
{
    fmc_state_enum eFmcState;
    int32_t siStatus = 0;
    uint32_t ulEraseCounter;
    /* 计算页的数量 */
    uint32_t ulPageNum = ulEraseLen / MCAL_FLASH_PAGE_SIZE + 1;	

    fmc_unlock();

    fmc_flag_clear( FMC_FLAG_BANK0_END );			/*清除FMC BANK0 完成标志位*/
    fmc_flag_clear( FMC_FLAG_BANK0_WPERR );		/*清除FMC BANK0 写保护错误标志位*/
    fmc_flag_clear( FMC_FLAG_BANK0_PGERR );		/*清除FMC BANK0 操作错误标志位*/

    /* 从 ulStartAddr 地址开始擦除 ulPageNum 页*/
    for( ulEraseCounter = 0; ulEraseCounter < ulPageNum; ulEraseCounter++ ) {
        eFmcState = fmc_page_erase( ulStartAddr + ( MCAL_FLASH_PAGE_SIZE * ulEraseCounter ) );
        fmc_flag_clear( FMC_FLAG_BANK0_END );
        fmc_flag_clear( FMC_FLAG_BANK0_WPERR );
        fmc_flag_clear( FMC_FLAG_BANK0_PGERR );
        if( eFmcState != FMC_READY ) {
            siStatus = -1;
            break;
        }
    }

    fmc_lock();

    return siStatus;
}

/*******************************************************************************
Name            : DriverFlash_Erase
Parameters(in)  : ulStartAddr:FLASH校验起始地址
                  pucData:待校验数据地址指针
                  ulDataLen:预期校验长度
Parameters(out) : None
Return value    : 0-success others-fail
Description     : 片上FLASH校验接口
|******************************************************************************/
int32_t McalFlash_Verify( uint32_t ulStartAddr, const uint8_t* pucData, uint32_t ulDataLen )
{
    uint32_t ulIndex = 0;
    int32_t siStatus = 0;
    
    for(  ulIndex = 0; ulIndex < ulDataLen; ulIndex++ ) {
        if ( pucData[ulIndex] != *( __IO uint8_t* )( ulStartAddr + ulIndex ) ) {
            siStatus = -1;
            break;
        }
    }
    
    return siStatus;
}
