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
#include "stdio.h"
#include "Mcal_iic.h"
#include "nrf_drv_twi.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
//0:TWI0  1:TWI1
#define MCAL_TWI_INSTANCE_ID     1

//使用IIC通道个数
#define MCAL_IIC_CHANNEL_NUM     1

//IIC通道管教配置
#define MCAL_TWI_IIC1SCL_M                       22          
#define MCAL_TWI_IIC1SDA_M                       23          

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct xMcal_IICConfig{
	uint8_t ucInstanceId;
	nrf_drv_twi_t xNrfDrvTwi;
	nrf_drv_twi_config_t xNrfDrvTwiCfg;
}xMcal_IICConfig_t;
/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/
const xMcal_IICConfig_t  g_xMcalIICConfigTable[MCAL_IIC_CHANNEL_NUM] = 
{
	{
		MCAL_TWI_INSTANCE_ID,
		NRF_DRV_TWI_INSTANCE(MCAL_TWI_INSTANCE_ID),
		{
			MCAL_TWI_IIC1SCL_M,MCAL_TWI_IIC1SDA_M,NRF_DRV_TWI_FREQ_400K,APP_IRQ_PRIORITY_HIGH,0,0,
		},
	},

};
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static Local Functions Declaration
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
static int Mcal_ConfigIICInstance(const xMcal_IICConfig_t* xpInstatnce)
{
	    ret_code_t err_code;
		//初始化TWI
		err_code = nrf_drv_twi_init(&xpInstatnce->xNrfDrvTwi, &xpInstatnce->xNrfDrvTwiCfg, NULL, NULL);
		//检查返回的错误代码
		APP_ERROR_CHECK(err_code);
		//使能TWI
		nrf_drv_twi_enable(&xpInstatnce->xNrfDrvTwi);
		if(err_code == 0){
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
void Mcal_InitIIc(void)
{
	int ret = 0;
	for(int iterator = 0; iterator < MCAL_IIC_CHANNEL_NUM; iterator++){
		ret = Mcal_ConfigIICInstance(&g_xMcalIICConfigTable[iterator]);
		if(ret!=1){
			log_error("Mcal_InitIIc[%d]:[%s]",iterator,ret==1 ? "sucess":"failed");
		}
		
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
int Mcal_IICSendData(uint8_t channel,uint8_t devaddr,uint8_t* pData,uint8_t DataLen,bool NoStop)
{
	 ret_code_t err_code;
	 err_code = nrf_drv_twi_tx(&g_xMcalIICConfigTable[channel].xNrfDrvTwi, devaddr, pData, DataLen, NoStop);
	if (NRF_SUCCESS != err_code) {
        return 0;
    } else{
		return 1;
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
int Mcal_IICRecvData(uint8_t channel,uint8_t devaddr,uint8_t* pData,uint8_t DataLen)
{
	 ret_code_t err_code;
	 err_code = nrf_drv_twi_rx(&g_xMcalIICConfigTable[channel].xNrfDrvTwi, devaddr, pData, DataLen);
	if (NRF_SUCCESS != err_code) {
        return 0;
    } else{
		return 1;
	}
}


