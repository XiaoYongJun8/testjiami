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
#include "std_sysm.h"
#include "UartComProtocol.h"
#include "platform_config.h"

#include "Mcal_Pwm.h"
#include "Mcal_Gpio.h"
#include "Mcal_adc.h"
#include "Mcal_Flash.h"

#include "AppBoot.h"
#include "AppUartCom.h"
#include "AppOS.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

#define  APP_OTA_RUN_TIME    10
#define  APP_OTA_OVER_TIME    60000


#define  APP_OTA_TEST   0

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
static uint32_t g_ulSeed = 0;
static uint32_t g_ulCalSeedGetKey = 0;
static uint32_t g_ulTotalSize = 0;
static uint16_t g_usBlock = 0;
static uint32_t g_ulCheckSumData = 0;

static xAppOtaStep_t g_xCurOtaStep;
static xAppOtaStep_t g_xLastOtaStep;

static uint16_t g_usCurBlock = 0;
static uint16_t g_usLastBlock = 0;
static int g_lWriteBlockResault = 0;
static uint16_t usOverTimer = 0;

static uint8_t ucEarseFlag = 0;

static uint8_t ucCheckSumFlag = 0;
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static uint32_t Decode_Key_Calculate(uint32_t u32Decode_Seed);
static int AppOta_CopaAppDataToAppBackupAddr(void);
static int  AppOta_CmpAppDataAndAppBackUpData(void);
static int AppOta_CopaAppBackupAddrToAppData(void);

static int AppOta_HaveAppProGram(void);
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
void AppOta_Init(void)
{
	g_xCurOtaStep = APP_OTA_IDLE;
	g_xLastOtaStep = APP_OTA_IDLE;
}
/***********************************************************************************************
* 函 数 名：uint32_t Decode_Key_Calculate(uint32_t u32Decode_Seed)
* 功能描述：秘钥计算函数，上位机和MCU端均是通过种子数据调用该函数计算秘钥，
*			主要是解密环节用于判断上位机和MCU是否解密机制一致
* 输入参数：u32Decode_Seed--种子数据
* 输出参数：wKey--秘钥
* 返回类型：uint32_t
* 作    者：HardWare_Department@Medlander
* 日    期：2021.10.12
***********************************************************************************************/
static uint32_t Decode_Key_Calculate(uint32_t u32Decode_Seed)
{
	uint8_t Seed[4];
	uint8_t Const[4];
	uint8_t Key1[4];
	uint8_t Key2[4];
	uint8_t Key[4];
	uint8_t i;
	uint8_t j = 3;
	uint32_t wKey;

	Seed[0] = (uint8_t)((u32Decode_Seed & 0xff000000) >> 24);		// Decode_Seed即32位种子数据
	Seed[1] = (uint8_t)((u32Decode_Seed & 0x00ff0000) >> 16);
	Seed[2] = (uint8_t)((u32Decode_Seed & 0x0000ff00) >> 8);
	Seed[3] = (uint8_t)( u32Decode_Seed & 0x000000ff);

	Const[3] = (uint8_t)((0x20130116& 0xff000000) >> 24);		
	Const[2] = (uint8_t)((0x20130116& 0x00ff0000) >> 16);
	Const[1] = (uint8_t)((0x20130116& 0x0000ff00) >> 8);
	Const[0] = (uint8_t)( 0x20130116& 0x000000ff);
	
	for(i = 0; i < 4; i++)
	{
		Key1[i] = Seed[i] ^ Const[i];
		Key2[i] = Seed[j] ^ Const[i];
		Key[i] = (uint8_t)(Key1[i] + Key2[i]);
		j--;
	}
	
	wKey = ((((uint32_t)Key[3])&0x000000ff)+((uint32_t)(Key[2] << 8)&0x0000ff00)
				+((uint32_t)(Key[1]<<16)&0x00ff0000)+((uint32_t)(Key[0]<<24)&0xff000000));        
	return wKey;	//返回秘钥
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 将app程序搬运到app备份区域，
Call By         : 
|******************************************************************************/
static int AppOta_CopaAppDataToAppBackupAddr(void)
{
	uint8_t *pSrcaddr ;
	uint32_t DestAddr = DEV_APPBACKUP_START_ADDR;
	uint16_t block  = DEV_APP_SIZE/DEV_FLASH_PAGE_SIZE;
	taskENTER_CRITICAL(); 
	
	
	/*擦除备份区域地址*/
	int ret  = Mcal_FlashErase(DEV_APPBACKUP_START_ADDR,DEV_APPBACKUP_START_ADDR+DEV_APPBACKUP_SIZE);
	
	pSrcaddr = (uint8_t *)DEV_APP_START_ADDR;	//程序目前存储的起始地址
	
	if(ret == 1){
		for (int Index=0; Index<block; Index++)	{
			ret = Mcal_FlashWrite(DestAddr+Index*DEV_FLASH_PAGE_SIZE,(pSrcaddr+Index*DEV_FLASH_PAGE_SIZE),DEV_FLASH_PAGE_SIZE);
			if(ret != 1){
				log_error("Mcal_FlashWriteAppBackUpPage[%d]Failed",Index);
				break;
			}
		}
		
	} else {
		log_error("Mcal_FlashEraseAppBackUpFailed");
	}
	
	
	
	
	taskEXIT_CRITICAL(); 
	
	
	return ret;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 检验备份区域和app数据是否相同
Call By         : 
|******************************************************************************/
static int  AppOta_CmpAppDataAndAppBackUpData(void)
{

	uint8_t*pAppAddr = (uint8_t*) DEV_APP_START_ADDR;
	uint8_t*pAppBackUpAddr = (uint8_t*) DEV_APPBACKUP_START_ADDR;
	int ret = 1;
    taskENTER_CRITICAL(); 
	for(int idx = 0; idx < DEV_APP_SIZE; idx++){
		if(*(pAppAddr++) != *(pAppBackUpAddr++) ){
			log_error("AppOta_CmpAppDataAndAppBackUpData[%d]Failed",idx);
			ret = 0;
			break;
		}
			
	}
	taskEXIT_CRITICAL(); 
	return ret;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 升级握手响应、执行该函数后从APP复位到BOOT
Call By         : 
|******************************************************************************/
void AppOta_ResponseHandShake(uint8_t* pdata,uint8_t len)
{
	uint8_t sendbuff[16];
	uint8_t sendlen = 0;
	int ret = 1;
	usOverTimer = 0;
	ret = AppOta_CopaAppDataToAppBackupAddr();
	if(ret == 1){
		ret = AppOta_CmpAppDataAndAppBackUpData();
	}
	/*是从app跳转到boot的*/
	
	if(SYSM_GetDevRole()== MCU_MASTER ){
		sendbuff[sendlen++] = ret;
		UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_HANDSHAKE_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_MasterResponseHandShakesucess");
	} else {
		sendbuff[sendlen++] = ret;
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_HANDSHAKE_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_MaterResponseHandShakesucess");
	}
	
	g_xCurOtaStep = APP_OTA_HAND_SHAKE;
	
	
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 响应是否跳转在boot程序中
Call By         : 
|******************************************************************************/
void AppOta_ResponseAppToBoot(uint8_t* pdata,uint8_t len)
{
	uint8_t sendbuff[16];
	uint8_t sendlen = 0;
	
	int ret = 1;
	
	#if APP_OTA_TEST ==1
	
	uint8_t bootflagbuff[8] = DEV_BOOT_FLAG;
	uint8_t appjumpbootbuff[8] = DEV_APP_JUMP_BOOT_FLAG;
	
	
		
	/*写入程序运行在boot程序的标志*/
	ret = Mcal_FlashErase(DEV_APPBOOT_FLAG_ADDR,DEV_APPBOOT_FLAG_ADDR+DEV_FLASH_PAGE_SIZE);
	if(ret == 1){
		ret = Mcal_FlashWrite(DEV_APPBOOT_FLAG_ADDR,bootflagbuff,4);
		
	}
	/*写入app跳转到boot的标志*/
	if(ret == 1){
	    ret = Mcal_FlashErase(DEV_APPBOOTJUMP_FLAG_ADDR,DEV_APPBOOTJUMP_FLAG_ADDR+DEV_FLASH_PAGE_SIZE);	
	}
	
	if(ret == 1){
		ret = Mcal_FlashWrite(DEV_APPBOOTJUMP_FLAG_ADDR,appjumpbootbuff,4);
	}
	
	
	if(ret == 1){
		g_xCurOtaStep = APP_OTA_APP_JUMP_BOOT;
	}
	
	#endif
	
	
	usOverTimer = 0;
	if(SYSM_GetDevRole()== MCU_MASTER ){
		sendbuff[sendlen++] = ret;
		UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_APPTOBOOT_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_MasterResponseAppToBoot");
	} else {
		sendbuff[sendlen++] = ret;
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_APPTOBOOT_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_SlaveResponseAppToBoot");
	}
	
	if(ret == 1){
		//NVIC_SystemReset();
	}
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 获取随机数用于密钥校验
Call By         : 
|******************************************************************************/
void AppOta_ResponseGetSeed(uint8_t* pdata,uint8_t len)
{
	uint8_t sendbuff[16];
	uint8_t sendlen = 0;
	usOverTimer = 0;
	g_ulSeed = rand();
	
	sendbuff[sendlen++] = (g_ulSeed>>24)&0xff;
	sendbuff[sendlen++] = (g_ulSeed>>16)&0xff;
	sendbuff[sendlen++] = (g_ulSeed>>8)&0xff;
	sendbuff[sendlen++] = (g_ulSeed)&0xff;
	
	g_xCurOtaStep = APP_OTA_GET_SEED;
	
	if(SYSM_GetDevRole()== MCU_MASTER ){
	
		UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_SEED_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_MasterResponseGetSeed[%x]",g_ulSeed);
	} else {
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_SEED_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_SlaveResponseGetSeed[%x]",g_ulSeed);
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 对比app和下位机的计算密钥结果
Call By         : 
|******************************************************************************/
void AppOta_ResponseCalKey(uint8_t* pdata,uint8_t len)
{
	uint8_t sendbuff[16];
	uint8_t sendlen = 0;
	uint32_t getkey = 0;
	
	usOverTimer = 0;
	g_ulCalSeedGetKey = Decode_Key_Calculate(g_ulSeed);
	
	getkey = (pdata[0]<<24)|(pdata[1]<<16)|(pdata[2]<<8)|(pdata[3]);
	
	if(g_ulCalSeedGetKey == getkey){
	  sendbuff[sendlen++] = 1;
	} else {
	  sendbuff[sendlen++] = 0;
	}
	
	g_xCurOtaStep = APP_OTA_CMP_KEY;

	
	if(SYSM_GetDevRole()== MCU_MASTER ){
	
		UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_CAL_KEY_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseCalKey[%x][%x]",getkey,g_ulCalSeedGetKey);
	} else {
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_CAL_KEY_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseCalKey[%x][%x]",getkey,g_ulCalSeedGetKey);
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 检验起始地址是否正确
Call By         : 
|******************************************************************************/
void AppOta_ResponseStartAddr(uint8_t* pdata,uint8_t len)
{
	uint8_t sendbuff[16];
	uint8_t sendlen = 0;
	uint32_t getstartaddr = 0;
	usOverTimer = 0;
	getstartaddr = (pdata[0]<<24)|(pdata[1]<<16)|(pdata[2]<<8)|(pdata[3]);
	
	if(DEV_APP_START_ADDR == getstartaddr){
	  sendbuff[sendlen++] = 1;
	} else {
	  sendbuff[sendlen++] = 0;
	}
	
	g_xCurOtaStep = APP_OTA_CMP_APP_START_ADDR;
	
	if(SYSM_GetDevRole()== MCU_MASTER ){
	
		UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_START_ADDR,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseStartAddr[%x]",getstartaddr);
	} else {
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_START_ADDR,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseStartAddr[%x]",getstartaddr);
	}
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 检验数据大小是否合理
Call By         : 
|******************************************************************************/
void AppOta_ResponseTotalSize(uint8_t* pdata,uint8_t len)
{
	uint8_t sendbuff[16];
	uint8_t sendlen = 0;
	
	usOverTimer = 0;
	g_ulTotalSize = (pdata[0]<<24)|(pdata[1]<<16)|(pdata[2]<<8)|(pdata[3]);
	
	if(g_ulTotalSize <= DEV_APP_SIZE){
	  sendbuff[sendlen++] = 1;
	} else {
	  sendbuff[sendlen++] = 0;
	}
	
	g_xCurOtaStep = APP_OTA_CMP_APP_SIZE;
	
	if(SYSM_GetDevRole()== MCU_MASTER ){
	
		UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_TOTAL_SIZE,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseTotalSize[%d]",g_ulTotalSize);
	} else {
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_TOTAL_SIZE,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseTotalSize[%d]",g_ulTotalSize);
	}
	

}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 擦除flash升级区域地址
Call By         : 
|******************************************************************************/
void AppOta_ResponseEarseFlash(uint8_t* pdata,uint8_t len)
{
	
	int ret = 1;
	uint8_t sendbuff[16];
	uint8_t sendlen = 0;
    usOverTimer = 0;
	taskENTER_CRITICAL(); 
	sendbuff[sendlen++] = 2;
	sendbuff[sendlen++] = 20;
	sendbuff[sendlen++] = 0xff;
	sendbuff[sendlen++] = 0xff;
	if(SYSM_GetDevRole()== MCU_MASTER ){
		UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_EARSE_FLASH_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseEarseFlashIng");
	} else {
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_EARSE_FLASH_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseEarseFlashIng");
	}
	if(ucEarseFlag == 0){
		ret = Mcal_FlashErase(DEV_APP_START_ADDR,DEV_APP_START_ADDR+DEV_APP_SIZE);
	}
	  
    
	taskEXIT_CRITICAL(); 
	ucEarseFlag = ret;
	g_xCurOtaStep = APP_OTA_EARSE_FLASH;
	sendbuff[0] = ret;
	if(SYSM_GetDevRole()== MCU_MASTER ){
	
		UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_EARSE_FLASH_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseEarseFlashResault[%d]",ret);
	} else {
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_EARSE_FLASH_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseEarseFlashResault[%d]",ret);
	}
	

	 
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 检验写入数据是否正确
Call By         : 
|******************************************************************************/
void AppOta_ResponseWriteData(uint8_t* pdata,uint8_t len)
{
	uint8_t sendbuff[16];
	uint8_t sendlen = 0;
	int ret = 0;
	usOverTimer = 0;
	g_usBlock = (pdata[0]<<8)|(pdata[1]);
	
	/*上次的结果已经写入成功了不能重复写入*/
	if((g_lWriteBlockResault == 1)&&(g_usBlock == g_usCurBlock)){
		ret = 1;
	} else {
		taskENTER_CRITICAL(); 
		ret = Mcal_FlashWrite(MCAL_FLASH_APP_START_ADDR+(g_usBlock-1)*128,&pdata[2],128);
		taskEXIT_CRITICAL();	
	}
	
	g_usCurBlock = g_usBlock;
	sendbuff[sendlen++] = (g_usBlock>>8)&0xff;
	sendbuff[sendlen++] = (g_usBlock)&0xff;
	sendbuff[sendlen++] = ret;
	
	g_xCurOtaStep = APP_OTA_WRITE_DATA;
	
	g_lWriteBlockResault = ret;
	
	ucEarseFlag = 0;/*表示擦除区域被写过*/
	
	/*还在传输数据表示还没有经过校验*/
	if(ret == 1){
		ucCheckSumFlag = 0;
	}
	
	
	
	if(SYSM_GetDevRole()== MCU_MASTER ){
	
		UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_WRITE_DATA_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseWriteDataBlock[%d] resault[%d]",g_usBlock,ret);
	} else {
		//taskENTER_CRITICAL(); 
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_WRITE_DATA_CMD,\
		sendbuff,sendlen);
		//taskEXIT_CRITICAL();
		
		log_info("AppOta_ResponseWriteDataBlock[%d] resault[%d]",g_usBlock,ret);
	}
	

}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 检验总的升级文件校验和是否正确
Call By         : 
|******************************************************************************/
void AppOta_ResponseCheckSumData(uint8_t* pdata,uint8_t len)
{
	uint8_t sendbuff[16];
	uint8_t sendlen = 0;
	uint32_t calcheckdatasum = 0;
	uint32_t * pAppStartAddr; 
	uint32_t addrData = 0;
	usOverTimer = 0;
	g_ulCheckSumData = (pdata[0]<<24)|(pdata[1]<<16)|(pdata[2]<<8)|(pdata[3]);
	

	for(int idx = 0; idx < g_ulTotalSize; idx+=4){
		
		pAppStartAddr = (uint32_t *)(DEV_APP_START_ADDR+idx);
		addrData = *pAppStartAddr;
		calcheckdatasum = calcheckdatasum + (addrData&0x000000FF) + ((addrData&0x0000FF00)>>8)
						+ ((addrData&0x00FF0000)>>16) + ((addrData&0xFF000000)>>24);	
	}
	

	
	
	if(calcheckdatasum == g_ulCheckSumData){
	  sendbuff[sendlen++] = 1;
	  ucCheckSumFlag = 1;
	} else {
	  sendbuff[sendlen++] = 0;
	  ucCheckSumFlag = 0;
	}
	g_xCurOtaStep = APP_OTA_CMP_APP_CHECK_SUM;

	if(SYSM_GetDevRole()== MCU_MASTER ){
	
		UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_CHECK_DATASUM_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseCheckSumData[%x][%x]",g_ulCheckSumData,calcheckdatasum);
	} else {
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_CHECK_DATASUM_CMD,\
		sendbuff,sendlen);
		log_info("AppOta_ResponseCheckSumData[%x][%x]",g_ulCheckSumData,calcheckdatasum);
	}
	

}


/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 响应boot跳转到app
Call By         : 
|******************************************************************************/
void AppOta_ResponseBootJumpApp(uint8_t* pdata,uint8_t len)
{
	uint8_t sendbuff[16];
	uint8_t sendlen = 0;
	uint8_t appflagbuf[8] = DEV_APP_FLAG;
//	uint8_t bootjumpappbuff[8] = DEV_BOOT_JUMP_APP_FLAG;
	int ret = 0;
    usOverTimer = 0;
	taskENTER_CRITICAL(); 
	
	
	/*写入程序运行在APP的标志*/
	
	if(ucCheckSumFlag == 1){
		ret = Mcal_FlashErase(DEV_APPBOOT_FLAG_ADDR,DEV_APPBOOT_FLAG_ADDR+DEV_FLASH_PAGE_SIZE);
		if(ret == 1){
			ret = Mcal_FlashWrite(DEV_APPBOOT_FLAG_ADDR,appflagbuf,4);
		}
    }
	
	/*写入升级完成标志*/
//	if(ret == 1){
//		ret = Mcal_FlashErase(DEV_APPBOOTJUMP_FLAG_ADDR,DEV_APPBOOTJUMP_FLAG_ADDR+DEV_FLASH_PAGE_SIZE);
//	}
//	
//	if(ret == 1){
//		ret = Mcal_FlashWrite(DEV_APPBOOTJUMP_FLAG_ADDR,bootjumpappbuff,4);
//	}
	
	sendbuff[sendlen++] = ret;
	
	if(SYSM_GetDevRole()== MCU_MASTER ){
	
	
		if(ret == 1){
		    if(ucCheckSumFlag == 1){
			
			UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_BOOTTOAPP_CMD,\
		    sendbuff,sendlen);
		   } else {
				sendbuff[0] = 0xff;
				UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_BOOTTOAPP_CMD,\
				sendbuff,sendlen);
		   }
			
		} else {
			UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_BOOTTOAPP_CMD,\
		    sendbuff,sendlen);
		}
		
		log_info("AppOta_ResponseBootJumpApp[%d] ",ret);
		
		
	} else {
		
		if(ret == 1){
		    if(ucCheckSumFlag == 1){
			
			
				UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_BOOTTOAPP_CMD,\
				sendbuff,sendlen);
		   } else {
				sendbuff[0] = 0xff;
		
		UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_BOOTTOAPP_CMD,\
		sendbuff,sendlen);
		   }
			
		} else {
				
			UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_OTA_GET_BOOTTOAPP_CMD,\
			sendbuff,sendlen);
		}
	


		
		log_info("AppOta_ResponseBootJumpApp[%d] ",ret);
	}
	
	g_xCurOtaStep = APP_OTA_BOOT_JUMP_APP;
	
	if(ret ==1){
		
		if(ucCheckSumFlag == 1){
			SYSM_BootJumpToApplication(DEV_APP_START_ADDR);
		}
		
	}
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 判断是否是APP跳转到BOOT中的，确认有APP程序
Call By         : 
|******************************************************************************/
static int AppOta_HaveAppProGram(void)
{
	 int ret = 0;
	 uint8_t rbuff[4];
	 //uint8_t cmpbuff[4] = DEV_BOOT_FLAG;
	 Mcal_FlashRead(DEV_APPBOOT_FLAG_ADDR,rbuff,4);
	 if((rbuff[0] == 0xBB)&&(rbuff[1] == 0xBB)&&(rbuff[2] == 0xBB)&&(rbuff[3] ==0xBB)){
		 ret = 1;
     } else if(rbuff[0] == 0xff){
		ret = 1;
	 }
	return ret;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 将app备份程序搬运到app区域，
Call By         : 
|******************************************************************************/
static int AppOta_CopaAppBackupAddrToAppData(void)
{
	taskENTER_CRITICAL(); 
#if 1	
	uint8_t *pSrcaddr ;
	uint32_t DestAddr = DEV_APP_START_ADDR;
	uint16_t block  = DEV_APP_SIZE/DEV_FLASH_PAGE_SIZE;
	
	/*擦除备份区域地址*/
	int ret  = Mcal_FlashErase(DEV_APP_START_ADDR,DEV_APP_START_ADDR+DEV_APP_SIZE);
	
	pSrcaddr = (uint8_t *)DEV_APPBACKUP_START_ADDR;	//程序目前存储的起始地址
	
	if(ret == 1){
		for (int Index=0; Index<block; Index++)	{
			ret = Mcal_FlashWrite(DestAddr+Index*DEV_FLASH_PAGE_SIZE,(pSrcaddr+Index*DEV_FLASH_PAGE_SIZE),DEV_FLASH_PAGE_SIZE);
			if(ret != 1){
				log_error("Mcal_FlashWriteAppPage[%d]Failed",Index);
				break;
			}
		}
		
	} else {
		log_error("Mcal_FlashEraseAppFailed");
	}
#else 

         uint16_t i, Index, u16Block, u16Word_Num;
		 uint32_t *pStart_Addr, u32Destination_Addr;
		 
      
		 int ret  = Mcal_FlashErase(DEV_APP_START_ADDR,DEV_APP_START_ADDR+DEV_APP_SIZE);
		 
		 Mcal_FlashUnlock();
		 
         u16Block = DEV_APP_SIZE/DEV_FLASH_PAGE_SIZE;  
		 u16Word_Num = DEV_FLASH_PAGE_SIZE/4;
		 
		 pStart_Addr = (uint32_t *)DEV_APPBACKUP_START_ADDR;	//程序目前存储的起始地址
	     u32Destination_Addr = DEV_APP_START_ADDR;	//程序需要搬迁的目的地地址
		 
		for (Index=0; Index<u16Block; Index++)				//每个扇区都需要将内部的程序读出来
		{
			for (i=0; i<u16Word_Num; i++)					//将FLASH中的数据以word的形式读出来
			{
				Mcal_FlashProgramWord(u32Destination_Addr, (*pStart_Addr++));//写数据到目的地地址
				u32Destination_Addr += 4;
			}
		}
		
		Mcal_FlashLock();

#endif
	
	
	
	taskEXIT_CRITICAL(); 
	
	
	return ret;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 如果中断中升级失败根据DF命令跳转
Call By         : 
|******************************************************************************/
void AppOta_JumpBecauseFailed(void)
{
	int ret;
	uint8_t sendbuff[16];
	uint8_t sendlen = 0;
	uint8_t appflagbuf[8] = DEV_APP_FLAG;
	static uint8_t jumpflag = 0;
	if((AppOta_HaveAppProGram() == 1)||(jumpflag ==1)){
	//if(0){
			log_error("AppOtaFailedOverTimer1");
		     jumpflag = 1;
			if(AppOta_CopaAppBackupAddrToAppData()== 1){
				
				/*写入程序运行在APP的标志*/
				taskENTER_CRITICAL();
				ret = Mcal_FlashErase(DEV_APPBOOT_FLAG_ADDR,DEV_APPBOOT_FLAG_ADDR+DEV_FLASH_PAGE_SIZE);
				if(ret == 1){
					ret = Mcal_FlashWrite(DEV_APPBOOT_FLAG_ADDR,appflagbuf,4);
				}
				taskEXIT_CRITICAL();
				if(ret == 1){
					SYSM_BootJumpToApplication(DEV_APP_START_ADDR);
				}
			} else {
				
			}
			
		} else {
			/*在BOOT中*/
			sendbuff[sendlen++] = 1; 
			if(SYSM_GetDevRole()== MCU_MASTER ){

				UartCom_Mcu1Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_MASTER,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_BLEANDGD_FINDBOOT_CMD,\
				sendbuff,sendlen);
				
			} else {
				UartCom_Mcu2Uart0SendData(UART_COM_DATA_FORM_ADDR_GD_SLAVE,UART_COM_DATA_FORM_ADDR_PHONE,APP_UART_BLEANDGD_FINDBOOT_CMD,\
				sendbuff,sendlen);
				
		   }	
		}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 判断升级是否超时
Call By         : 
|******************************************************************************/
void AppOta_10MainFunction(void)
{
	int ret;
	static uint8_t jumpflag = 0;
	uint8_t appflagbuf[8] = DEV_APP_FLAG;
//	uint8_t bootjumpappbuff[8] = DEV_BOOT_JUMP_APP_FLAG;
	
	/*在传输数据中*/
	if((g_xCurOtaStep != APP_OTA_WRITE_DATA)){//)&&(g_xCurOtaStep!= APP_OTA_IDLE)){
		
		if(g_xCurOtaStep == g_xLastOtaStep){
			/*同一个状态机中超过5S认为超时*/
			if(usOverTimer++>=(APP_OTA_OVER_TIME)/APP_OTA_RUN_TIME){
				if((AppOta_HaveAppProGram() == 1)|| (jumpflag == 1)){
					log_error("AppOtaFailedOverTimer1");
					jumpflag = 1;
					if(AppOta_CopaAppBackupAddrToAppData()== 1){
						
						/*写入程序运行在APP的标志*/
						taskENTER_CRITICAL(); 
						ret = Mcal_FlashErase(DEV_APPBOOT_FLAG_ADDR,DEV_APPBOOT_FLAG_ADDR+DEV_FLASH_PAGE_SIZE);
						if(ret == 1){
							ret = Mcal_FlashWrite(DEV_APPBOOT_FLAG_ADDR,appflagbuf,4);
						}
						taskEXIT_CRITICAL();
						if(ret == 1){
							SYSM_BootJumpToApplication(DEV_APP_START_ADDR);
						}
					} else {
						
					}
					
				} else {
					
				}
				usOverTimer = 0;
				
			} else {
				
			}
			
		} else {
			g_xLastOtaStep = g_xCurOtaStep;
			usOverTimer = 0;
		}
			
	} else if(g_xCurOtaStep == APP_OTA_WRITE_DATA){
		
		if(g_usCurBlock == g_usLastBlock){
			/*同一个状态机中超过5S认为超时*/
			if(usOverTimer++>=(APP_OTA_OVER_TIME)/APP_OTA_RUN_TIME){
				if((AppOta_HaveAppProGram() == 1)||(jumpflag == 1)){
					log_error("AppOtaFailedOverTimer2");
					jumpflag =1;
					if(AppOta_CopaAppBackupAddrToAppData()== 1){
						
						/*写入程序运行在APP的标志*/
						taskENTER_CRITICAL(); 
						ret = Mcal_FlashErase(DEV_APPBOOT_FLAG_ADDR,DEV_APPBOOT_FLAG_ADDR+DEV_FLASH_PAGE_SIZE);
						if(ret == 1){
							ret = Mcal_FlashWrite(DEV_APPBOOT_FLAG_ADDR,appflagbuf,4);
						}
						taskEXIT_CRITICAL();
						if(ret == 1){
							SYSM_BootJumpToApplication(DEV_APP_START_ADDR);
						}
						
					} else {
						
					}
				} else {
					
				}
				usOverTimer = 0;
				
			} else {
				
			}
			
		} else {
			g_usLastBlock = g_usCurBlock;
			usOverTimer = 0;
		}
				
	}
	
}




