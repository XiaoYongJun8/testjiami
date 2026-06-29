/*******************************************************************************
|  File Name:  mcal_gpio.h
|  Description:  Head file of the gpio management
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

#ifndef _MCAL_GPIO_H_
#define _MCAL_GPIO_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/***************************** GPIO OUTPUT ************************************/
#define GPIOA_SetBits(x)
#define GPIOA_ResetBits(x)
#define GPIOA_InverseBits(x)
#define GPIOA_ReadPortPin(x) 0
#define GPIOB_SetBits(x)
#define GPIOB_ResetBits(x)
#define GPIOB_InverseBits(x)
#define GPIOB_ReadPortPin(x) 0

/////////////////////// GPIO //////////////////////////////////
// IO PB1 黄色灯控制
#define MCAL_GPIO_YELLOW_LED_CTRL                   0
#define MCAL_GPIO_APP_YELLOW_LEDOPEN() GPIOB_SetBits(MCAL_GPIO_YELLOW_LED_CTRL)
#define MCAL_GPIO_APP_YELLOW_LEDCLOSE() GPIOB_ResetBits(MCAL_GPIO_YELLOW_LED_CTRL)
#define MCAL_GPIO_APP_YELLOW_LEDTOGGLE() GPIOB_InverseBits(MCAL_GPIO_YELLOW_LED_CTRL)

// IO PB2 LDO使能管脚
#define MCAL_GPIO_PWR_LDO_EN                        0
#define MCAL_GPIO_APP_ENABLE_PWRLDO() GPIOB_SetBits(MCAL_GPIO_PWR_LDO_EN)
#define MCAL_GPIO_APP_DISABLE_PWRLDO() GPIOB_ResetBits(MCAL_GPIO_PWR_LDO_EN)

// IO PA4 充电使能
#define MCAL_GPIO_BATTERY_CHG_EN                    0
#define MCAL_GPIO_APP_ENABLE_CHG() GPIOA_ResetBits(MCAL_GPIO_BATTERY_CHG_EN)
#define MCAL_GPIO_APP_DISABLE_CHG() GPIOA_SetBits(MCAL_GPIO_BATTERY_CHG_EN)

// IO PB16 电刺激高压释放
#define MCAL_GPIO_STIM_VOL_RELEASE                  0
#define MCAL_GPIO_APP_OPEN_RELEASE_STIMVOL() GPIOB_SetBits(MCAL_GPIO_STIM_VOL_RELEASE)
#define MCAL_GPIO_APP_CLOSE_RELEASE_STIMVOL() GPIOB_ResetBits(MCAL_GPIO_STIM_VOL_RELEASE)

// IO PB21 马达控制
#define MCAL_GPIO_MOTO_CTRL                         0
#define MCAL_GPIO_APP_MOTO_ENABLE() GPIOB_SetBits(MCAL_GPIO_MOTO_CTRL)
#define MCAL_GPIO_APP_MOTO_DISABLE() GPIOB_ResetBits(MCAL_GPIO_MOTO_CTRL)

// IO PB17 电刺激和肌电采集5v使能
#define MCAL_GPIO_EMG_5V_EN                         0
#define MCAL_GPIO_APP_EMG_LDOOPEN() GPIOB_SetBits(MCAL_GPIO_EMG_5V_EN)
#define MCAL_GPIO_APP_EMG_LDOCLOSE() GPIOB_ResetBits(MCAL_GPIO_EMG_5V_EN)

// IO PA6 充电电流设定
#define MCAL_GPIO_BATTERY_CHG_SET_CURRENT           0
#define MCAL_GPIO_APP_SET_CHGUNLIMIT() GPIOA_SetBits(MCAL_GPIO_BATTERY_CHG_SET_CURRENT)
#define MCAL_GPIO_APP_SET_CHGLIMIT() GPIOA_ResetBits(MCAL_GPIO_BATTERY_CHG_SET_CURRENT)

// IO PA13 肌电采集/电刺激继电器
#define MCAL_GPIO_EMG_RELAY_CTRL                          0
#define MCAL_GPIO_APP_EMG_RELAYON() GPIOA_SetBits(MCAL_GPIO_EMG_RELAY_CTRL)
#define MCAL_GPIO_APP_STIM_RELAYON() GPIOA_ResetBits(MCAL_GPIO_EMG_RELAY_CTRL)

// IO PA12 电刺激Boost使能控制
#define MCAL_GPIO_STIM_BOOST_CTRL                   0
#define MCAL_GPIO_APP_STIM_BOOST_ENABLE() GPIOA_SetBits(MCAL_GPIO_STIM_BOOST_CTRL)
#define MCAL_GPIO_APP_STIM_BOOST_DISABLE() GPIOA_ResetBits(MCAL_GPIO_STIM_BOOST_CTRL)

#define MCAL_GPIO_APP_FAN_ENABLE()
#define MCAL_GPIO_APP_FAN_DISABLE()
#define MCAL_GPIO_APP_FAN_PWM_SET(x)

/////////////////////// PWM ///////////////////////////////////
// PWM PB4 右桥臂1 PWM
#define MCAL_GPIO_HB_R_CTRL1_PWM                    0

// PWM PB6 右桥臂2 PWM
#define MCAL_GPIO_HB_R_CTRL2_PWM                    0

// PWM PB0 左桥臂 PWM
#define MCAL_GPIO_HB_L_CTRL_PWM                     0

// Timer 1 PWM PB10 电池状态灯
#define MCAL_GPIO_CHG_LED_CTL                       0

// Timer 2 PWM PB11 脱落检测
#define MCAL_GPIO_PWM_STIM_OFF                      0

// Timer 3 PWM PA2 电刺激升压
#define MCAL_GPIO_PWM_BOOST                         0

/***************************** GPIO INPUT *************************************/
// ADC PA3  设备主从判断 ADC
#define MCAL_GPIO_ADC_DEVICE_VERSION                0

// ADC PA9  肌电采集 ADC
#define MCAL_GPIO_ADC_EMG                          0

// ADC PA1 电池电压 ADC
#define MCAL_GPIO_ADC_BATTERY                       0

// ADC PA7 NTC ADC
#define MCAL_GPIO_ADC_NTC                           0

// ADC PA8 REF ADC
#define MCAL_GPIO_ADC_REF                           0

// IO PB3 按键检测信息
#define MCAL_GPIO_PWR_KEY_DETECE                    0
#define IS_KEY_PRESS() (GPIOB_ReadPortPin(MCAL_GPIO_PWR_KEY_DETECE) == 0)

// IO PB7 电极脱落检测 interrupt rise edge
#define MCAL_GPIO_STIM_OFF_DET                      0

// IO PA0 充电器插入判断——0插入 1未插入
#define MCAL_GPIO_CHG_STATUS                        0
#define IS_CHARGING() (GPIOA_ReadPortPin(MCAL_GPIO_CHG_STATUS) == 0)

// IO PA5 充满电判断
#define MCAL_GPIO_BATTERY_FULL_STATUS               0
#define IS_CHARGE_FULL() GPIOA_ReadPortPin(MCAL_GPIO_BATTERY_FULL_STATUS)

#define READ_GPIOA_STATE(PIN) GPIOA_ReadPortPin(PIN)
#define READ_GPIOB_STATE(PIN) GPIOB_ReadPortPin(PIN)

#define GPIO_ModeIN_Floating 0
#define GPIO_ModeIN_PD 0
#define GPIO_ModeOut_PP_5mA 0

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void(*GpioCBFun)( void* );

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void McalGpio_Init( void );
int32_t McalGpio_CallbackRegistered( GpioCBFun Fun );

#ifdef __cplusplus
}
#endif

#endif /* _MCAL_GPIO_H_ */
