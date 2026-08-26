#ifndef _FLASH_H
#define _FLASH_H

#include "gd32f30x.h"

#define GD_FLASH_PAGE_SIZE          0x800			/*FLASH 一页的大小*/
#define GD_FLASH_BASE_ADDRESS		0x8000000		/*芯片起始地址*/

/*|-----BootLoader------|---------ParaMeter----|--------APP-------|----------BKP---------|------ParaMeter------*/

#define IAP_BOOTLOADER_SIZE				10*1024						/*BOOTLOADER占的FLASH大小,需要能被2048整除（独占一个FLASH页），单位：字节*/
#define IAP_PARA_SIZE					2*1024						/*IAP参数占的FLASH大小,需要能被2048整除（独占一个FLASH页），单位：字节*/
#define IAP_APP_EXCUTE_SIZE				116*1024					/*运行APP占的FLASH大小,需要能被2048整除（独占一个FLASH页），单位：字节*/
#define IAP_APP_UPDATE_SIZE				116*1024					/*升级APP占的FLASH大小,需要能被2048整除（独占一个FLASH页），单位：字节*/

#define	IAP_BOOTLOADER_ADDRESS			GD_FLASH_BASE_ADDRESS																					/*BOOTLOADER地址*/																																							/*bootloader地址*/
#define IAP_PARA_ADDRESS				GD_FLASH_BASE_ADDRESS+IAP_BOOTLOADER_SIZE																/*IAP升级参数存储区地址*/
#define IAP_APP_EXCUTE_ADDRESS			GD_FLASH_BASE_ADDRESS+IAP_BOOTLOADER_SIZE+IAP_PARA_SIZE													/*APP运行区地址*/
#define IAP_APP_UPDATE_ADDRESS			GD_FLASH_BASE_ADDRESS+IAP_BOOTLOADER_SIZE+IAP_PARA_SIZE+IAP_APP_EXCUTE_SIZE								/*APP升级区地址*/
#define APP_PARA_ADDRESS				GD_FLASH_BASE_ADDRESS+IAP_BOOTLOADER_SIZE+IAP_PARA_SIZE+IAP_APP_EXCUTE_SIZE+IAP_APP_UPDATE_SIZE			/*APP参数存储区地址*/


void GD_FLASH_Init( void );
uint8_t GD_FLASH_Erase_Pages( uint32_t start_addr, uint32_t end_addr );
uint8_t GD_FLASH_Write( uint32_t addr, uint8_t * src, uint16_t size );
uint8_t GD_FLASH_ReadByte( uint32_t addr );
uint32_t GD_FLASH_ReadWord( uint32_t addr );
void GD_FLASH_ReadByteBuf( uint32_t addr, uint8_t * buff, uint16_t byte_size );
void GD_FLASH_ReadWordBuf( uint32_t addr, uint8_t * buff, uint16_t byte_size );
uint32_t Flash_Sum_Check(uint32_t add,uint32_t length);
#endif


