/*******************************************************************************
|  File Name:  main.c
|  Description:  Implementation of the Os Task Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|	  All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun         MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/


/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "LogUtil.h"
#include "Mcal_Flash.h"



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
|    Static local variables Declaration
|******************************************************************************/
/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/


/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal_FlashInit(void)
{
	fmc_unlock();								/*解锁FLASH*/

    fmc_flag_clear( FMC_FLAG_BANK0_END );		/*清除FMC BANK0 完成标志位*/
    fmc_flag_clear( FMC_FLAG_BANK0_WPERR );		/*清除FMC BANK0 写保护错误标志位*/
    fmc_flag_clear( FMC_FLAG_BANK0_PGERR );		/*清除FMC BANK0 操作错误标志位*/

    fmc_lock();	
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static uint32_t Mcal_FlashGetPageAddr( uint32_t Addr )
{
    return	( Addr - FLASH_BASE ) / MCAL_FLASH_PAGE_SIZE;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
int  Mcal_FlashErase(uint32_t erasestartaddr,uint32_t erasestopaddr)
{
    fmc_state_enum fmc_state;
    uint32_t EraseCounter;
    uint32_t PageNum = Mcal_FlashGetPageAddr( erasestopaddr ) - Mcal_FlashGetPageAddr( erasestartaddr );	/*计算页的数量*/
    log_info("PageNum[%d]",PageNum);
    fmc_unlock();		/*解锁FLASH*/

    fmc_flag_clear( FMC_FLAG_BANK0_END );			/*清除FMC BANK0 完成标志位*/
    fmc_flag_clear( FMC_FLAG_BANK0_WPERR );		/*清除FMC BANK0 写保护错误标志位*/
    fmc_flag_clear( FMC_FLAG_BANK0_PGERR );		/*清除FMC BANK0 操作错误标志位*/

    /* 从 start_addr 地址开始擦除 page_num 页*/
    for( EraseCounter = 0; EraseCounter < PageNum; EraseCounter++ )
    {
        fmc_state = fmc_page_erase( erasestartaddr + ( MCAL_FLASH_PAGE_SIZE * EraseCounter ) );
        fmc_flag_clear( FMC_FLAG_BANK0_END );
        fmc_flag_clear( FMC_FLAG_BANK0_WPERR );
        fmc_flag_clear( FMC_FLAG_BANK0_PGERR );
        if( fmc_state != FMC_READY )
        {
            break;
        }
    }

    fmc_lock();			/*锁定FLASH*/
	
	if(fmc_state == 0){
		return 1;
	} else{
		return 0;
	}

}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
int Mcal_FlashWrite(uint32_t wraddr,uint8_t* pwdata,uint32_t wrlen)
{
	uint32_t status = FMC_READY;
    uint32_t i = 0;
	uint32_t data_word = 0;
    fmc_unlock();
	
	
    for( i = 0; i < wrlen; i += 4 )	/*一次写入WORD类型，地址偏移4*/
    {
		if ((wraddr + i) % 4 != 0) {
			status = 1; 
			break;
         }
		
        memcpy(&data_word, pwdata + i, sizeof(data_word)); // 避免直接类型转换
		 
        if( fmc_word_program( ( uint32_t )( wraddr + i ), data_word ) == FMC_READY )
        {
            if ( *( uint32_t* )( wraddr + i ) != data_word )
            {
                status = FMC_PGERR;
                break;
            }
        }
        else
        {
            status = FMC_PGERR;
            break;
        }
    }

    fmc_lock();

  	if(status == 0){
		return 1;
	} else{
		return 0;
	}

}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal_FlashRead(uint32_t readdr,uint8_t* prdata,uint32_t relen)
{

    for(uint32_t  i = 0; i < relen; i++ )
    {
        prdata[i] = *( __IO uint8_t* )( readdr + i );
    }
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal_FlashProgramWord(uint32_t Address, uint32_t Data)
{
    fmc_word_program(Address, Data);

    fmc_flag_clear(FMC_FLAG_BANK0_END);
    fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
    fmc_flag_clear(FMC_FLAG_BANK0_PGERR);
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void Mcal_FlashUnlock(void)
{
    //	unlock flash
    /* unlock the flash program/erase controller */
    fmc_unlock();

    //	clear all flash IT flag
    /* clear all pending flags */
    fmc_flag_clear(FMC_FLAG_BANK0_END);
    fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
    fmc_flag_clear(FMC_FLAG_BANK0_PGERR);

}
void Mcal_FlashLock(void)
{
    //	lock flash

    /* lock the main FMC after the erase operation */
    fmc_lock();

    /* clear all pending flags */
    fmc_flag_clear(FMC_FLAG_BANK0_END);
    fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
    fmc_flag_clear(FMC_FLAG_BANK0_PGERR);
}
