/*******************************************************************************
|  File Name:  mcal_dac.c
|  Description:  Implementation of the digital to analog converter management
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
#include "mcal_dac.h"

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
typedef struct {
    uint8_t ucChannel;
    uint32_t ulAlign;
} xDacCtrl_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static xDacCtrl_t s_xDacHandle[eMcalDacChannelMax] = 
{
    {
        .ucChannel = DAC_OUT0,
        .ulAlign = DAC_ALIGN_12B_R
    },
    {
        .ucChannel = DAC_OUT1,
        .ulAlign = DAC_ALIGN_12B_R
    }
};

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
Name            : McalDac_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化dac
|******************************************************************************/
void McalDac_Init( void )
{
    rcu_periph_clock_enable( RCU_DAC );
    dac_deinit( DAC0 );
    dac_concurrent_disable( DAC0 );
    
    for( uint8_t ucIndex = 0; ucIndex < eMcalDacChannelMax; ucIndex++ ) {
        dac_trigger_disable( DAC0, s_xDacHandle[ucIndex].ucChannel );
        dac_output_buffer_enable( DAC0, s_xDacHandle[ucIndex].ucChannel );
        dac_enable( DAC0, s_xDacHandle[ucIndex].ucChannel );
        McalDac_SetOutputCode( (eMcalDacChannel_e)s_xDacHandle[ucIndex].ucChannel, 0 );
    }
}

/*******************************************************************************
Name            : McalDac_SetOutputCode
Parameters(in)  : eChannel:DAC通道号
                  usData:DAC输出值
Parameters(out) : 
Return value    : None
Description     : 设置DAC输出值
|******************************************************************************/
void McalDac_SetOutputCode( eMcalDacChannel_e eChannel, uint16_t usData )
{
    if ( eChannel >= eMcalDacChannelMax ) {
        return;
    }
    
    dac_data_set( DAC0, s_xDacHandle[eChannel].ucChannel, s_xDacHandle[eChannel].ulAlign, usData );
}
