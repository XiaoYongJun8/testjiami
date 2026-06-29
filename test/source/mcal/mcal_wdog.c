/*******************************************************************************
|  File Name:  mcal_wdog.c
|  Description:  Implementation of the watch dog management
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
#include "mcal_wdog.h"
#include "gd32f30x.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define MCAL_WATCH_DOG_MAX_COUNT 0xFF

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static uint32_t s_ulWatchDogFrequency;
static uint32_t s_ulWatchDogCount;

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
Name            : McalWdog_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 看门狗初始化
|******************************************************************************/
void McalWdog_Init( void )
{
    rcu_osci_on( RCU_IRC40K );									/*使能内部IRC40K时钟 */
    while( SUCCESS != rcu_osci_stab_wait( RCU_IRC40K ) );   	/*等待40K时钟稳定*/
    McalWdog_SetTimeout( 5000 );
}

/*******************************************************************************
Name            : McalWdog_Enable
Parameters(in)  : bEnable:看门狗使能参数
Parameters(out) : None
Return value    : None
Description     : 看门狗启停设置
|******************************************************************************/
void McalWdog_Enable( bool bEnable )
{
    if ( bEnable ) {
        fwdgt_enable();
    } else {
        fwdgt_write_disable();
    }
}

/*******************************************************************************
Name            : McalWdog_SetTimeout
Parameters(in)  : ulTimeout:看门狗超时时间（ms）
Parameters(out) : None
Return value    : None
Description     : 看门狗超时时间设置
|******************************************************************************/
void McalWdog_SetTimeout( uint32_t ulTimeout )
{
    uint16_t usReloadValue;
    uint8_t ucPrescalerDiv;
    
    ucPrescalerDiv = 40000 * ulTimeout / 65535000;
    
    if ( ( 256 * 65536UL * 1000 / 40000 ) < ulTimeout ) {
        ucPrescalerDiv = FWDGT_PSC_DIV256;
        usReloadValue = 65535;
    } else if ( ( 128 * 65536UL * 1000 / 40000 ) < ulTimeout ) {
        ucPrescalerDiv = FWDGT_PSC_DIV256;
        usReloadValue = ulTimeout * 40000 / ( 256 * 1000 );
    } else if ( ( 64 * 65536UL * 1000 / 40000 ) < ulTimeout ) {
        ucPrescalerDiv = FWDGT_PSC_DIV128;
        usReloadValue = ulTimeout * 40000 / ( 128 * 1000 );
    } else if ( ( 32 * 65536UL * 1000 / 40000 ) < ulTimeout ) {
        ucPrescalerDiv = FWDGT_PSC_DIV64;
        usReloadValue = ulTimeout * 40000 / ( 64 * 1000 );
    } else if ( ( 16 * 65536UL * 1000 / 40000 ) < ulTimeout ) {
        ucPrescalerDiv = FWDGT_PSC_DIV32;
        usReloadValue = ulTimeout * 40000 / ( 32 * 1000 );
    } else if ( ( 8 * 65536UL * 1000 / 40000 ) < ulTimeout ) {
        ucPrescalerDiv = FWDGT_PSC_DIV16;
        usReloadValue = ulTimeout * 40000 / ( 16 * 1000 );
    } else if ( ( 4 * 65536UL * 1000 / 40000 ) < ulTimeout ) {
        ucPrescalerDiv = FWDGT_PSC_DIV8;
        usReloadValue = ulTimeout * 40000 / ( 8 * 1000 );
    } else {
        ucPrescalerDiv = FWDGT_PSC_DIV4;
        usReloadValue = ulTimeout * 40000 / ( 4 * 1000 );
    }
    
    fwdgt_write_enable();
    /* T = usReloadValue / 40000 * ucPrescalerDiv */
    fwdgt_config( usReloadValue, ucPrescalerDiv );
    fwdgt_write_disable();
}

/*******************************************************************************
Name            : McalWdog_FeedDog
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 看门狗喂狗
|******************************************************************************/
void McalWdog_FeedDog( void )
{
    fwdgt_write_enable();
    fwdgt_counter_reload();
}
