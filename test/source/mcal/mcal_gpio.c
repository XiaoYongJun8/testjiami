/*******************************************************************************
|  File Name:  mcal_gpio.c
|  Description:  Implementation of the gpio management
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
#include "mcal_gpio.h"
#include "mcal_irq.h"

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
    uint32_t ulPin;
    uint32_t ulMode;
} xGpioConfig_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
/* GPIOA组配置 */
static xGpioConfig_t s_GpioAGroupArray[] = {
    /* 输入IO */
    {MCAL_GPIO_ADC_DEVICE_VERSION, GPIO_ModeIN_Floating},
    {MCAL_GPIO_ADC_EMG, GPIO_ModeIN_Floating},
    {MCAL_GPIO_ADC_BATTERY, GPIO_ModeIN_Floating},
    {MCAL_GPIO_ADC_NTC, GPIO_ModeIN_Floating},
    {MCAL_GPIO_ADC_REF, GPIO_ModeIN_Floating},
    {MCAL_GPIO_CHG_STATUS, GPIO_ModeIN_Floating},
    {MCAL_GPIO_BATTERY_FULL_STATUS, GPIO_ModeIN_Floating},
    /* 输出IO */
    {MCAL_GPIO_BATTERY_CHG_SET_CURRENT, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_BATTERY_CHG_EN, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_EMG_RELAY_CTRL, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_STIM_BOOST_CTRL, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_PWM_BOOST, GPIO_ModeOut_PP_5mA},
};
/* GPIOB组配置 */
static xGpioConfig_t s_GpioBGroupArray[] = {
    /* 输入IO */
    {MCAL_GPIO_PWR_KEY_DETECE, GPIO_ModeIN_Floating},
    {MCAL_GPIO_STIM_OFF_DET, GPIO_ModeIN_PD},
    /* 输出IO */
    {MCAL_GPIO_STIM_VOL_RELEASE, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_YELLOW_LED_CTRL, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_PWR_LDO_EN, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_EMG_5V_EN, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_MOTO_CTRL, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_HB_R_CTRL1_PWM, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_HB_R_CTRL2_PWM, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_HB_L_CTRL_PWM, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_CHG_LED_CTL, GPIO_ModeOut_PP_5mA},
    {MCAL_GPIO_PWM_STIM_OFF, GPIO_ModeOut_PP_5mA},
};

static GpioCBFun s_xCallBack = NULL;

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
Name            : McalGpio_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化GPIO
|******************************************************************************/
static void McalGpio_IRQHandle( void )
{

}

/*******************************************************************************
Name            : McalGpio_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 初始化GPIO
|******************************************************************************/
void McalGpio_Init( void )
{
    McalIrq_CallbackRegistered( eMcalGpioBIrq, McalGpio_IRQHandle);
    McalIrq_Config( eMcalGpioBIrq, true );
}

/*******************************************************************************
Name            : McalGpio_CallbackRegistered
Parameters(in)  : Fun:GPIO回调函数
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 注册GPIO回调函数
|******************************************************************************/
int32_t McalGpio_CallbackRegistered( GpioCBFun Fun )
{
    s_xCallBack = Fun;

    return 0;
}
