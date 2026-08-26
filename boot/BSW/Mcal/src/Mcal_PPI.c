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
#include "Mcal_ppi.h"

#include "nrf_drv_ppi.h"
#include "nrfx_ppi.h"
#include "nrf_drv_timer.h"
#include "nrf_drv_saadc.h"
/*******************************************************************************
|    Macro Definition
|******************************************************************************/


/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct xMcal_PPIConfig{
    nrf_ppi_channel_t xPPIChannel;
    uint32_t (*pEventCB)(void);
    uint32_t (*pTaskCB)(void);
}xMcal_PPIConfig_t;
/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/



/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/
static uint32_t Mcal_PpiTableOneEvent(void);
static uint32_t Mcal_PpiTableOneTask(void);
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/
static xMcal_PPIConfig_t  g_pxMcalPpiConfigTabel[MCAL_PPI_CHANNEL_MAX]= 
{
    {(nrf_ppi_channel_t)0,Mcal_PpiTableOneEvent,Mcal_PpiTableOneTask},
};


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
static uint32_t Mcal_PpiTableOneEvent(void)
{
	static const nrfx_timer_t xTimerAdc = NRFX_TIMER_INSTANCE(3);
    return nrf_drv_timer_event_address_get(&xTimerAdc,NRF_TIMER_EVENT_COMPARE0);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static uint32_t Mcal_PpiTableOneTask(void)
{
    return nrf_drv_saadc_sample_task_get();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static int  Mcal_PpiConfig(xMcal_PPIConfig_t* pxPpiConfig)
{
	uint32_t err_code = NRF_SUCCESS;
	
    err_code = nrf_drv_ppi_channel_alloc(&pxPpiConfig->xPPIChannel);
    APP_ERROR_CHECK(err_code);
	if(err_code!=0){
		log_error("nrf_drv_ppi_channel_alloc:[%s]",err_code == NRF_SUCCESS ? "sucess" : "failed");
	}
    
    err_code = nrf_drv_ppi_channel_assign(pxPpiConfig->xPPIChannel,pxPpiConfig->pEventCB(),pxPpiConfig->pTaskCB());                              
    APP_ERROR_CHECK(err_code);
	if(err_code!=0){
		log_error("nrf_drv_ppi_channel_assign:[%s]",err_code == NRF_SUCCESS ? "sucess" : "failed");
	}
    
    err_code = nrf_drv_ppi_channel_enable(pxPpiConfig->xPPIChannel);
    APP_ERROR_CHECK(err_code);
	if(err_code!=0){
		log_error("nrf_drv_ppi_channel_enable:[%s]",err_code == NRF_SUCCESS ? "sucess" : "failed");
	}
    
    if(err_code == NRF_SUCCESS){
        return 1;
    } else {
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
int Mcal_PpiInit(void)
{
    int ret = 0;
	nrf_drv_ppi_init();
    for(int iterator = 0; iterator < MCAL_PPI_CHANNEL_MAX; iterator++){
        ret = Mcal_PpiConfig(&g_pxMcalPpiConfigTabel[iterator]);
		if(ret != 1 ){
			log_error("Mcal_PpiConfigChannel[%d]:[%s]",iterator,ret == 1 ? "sucess" : "failed");
		}
        
    }
    return ret;
}






