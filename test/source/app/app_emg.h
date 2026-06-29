/*******************************************************************************
|  File Name:  app_emg.h
|  Description:  Head file of the EMG data handle application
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

#ifndef _APP_EMG_H_
#define _APP_EMG_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define APP_EMG_CHNUM           1
#define APP_EMG_CHANNEL_1       0
#define APP_EMG_CHANNEL_2       1
#define APP_EMG_RELAY_TIME      400
#define APP_EMG_SAMPLE_FREQ     2048

#define APP_EMG_SAMP_TIMES      16
#define APP_EMG_ADC_VAL_SIZE    2

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    /* 肌电采集指令初始化 */
    eEmgCmdInit = 0,
    /* 肌电采集开始 */
    eEmgCmdStart,
    /* 肌电采集停止 */
    eEmgCmdStop
} eAppEmgCmd_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void AppEmg_Init( void );
void AppEmg_1MSFunction( void );
int32_t AppEmg_SetWorkCmd( eAppEmgCmd_e eCmd );
eAppEmgCmd_e AppEmg_GetWorkCmd( void );
void AppEmg_DataHandleFuntion( void );

#ifdef __cplusplus
}
#endif

#endif /* _APP_EMG_H_ */
