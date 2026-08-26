/*******************************************************************************
|  File Name:  platform_config.h
|  Description:  Implementation of the Lib Config Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD
|     All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun              MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/

#if!defined (_APP_UART_COM_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define _APP_UART_COM_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "stdint.h"

/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */



/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum
{
    APP_UART_HANDSHAKE_CMD=0x01,				  // 开机握手指令
	APP_UART_EMG_SAMPLE_CMD=0x40,			      // 肌电采集指令
	APP_UART_EMG_RMS_RESPONSE_CMD=0x41,			  // 肌电数据上报
	APP_UART_SET_AIRPUMP_SPEED_CMD = 0x50,        //气泵速度设定
	APP_UART_SET_AIRPUMP_RUNPARA_CMD = 0x51,      //气泵运行参数设置 
	APP_UART_SET_AIRPUMP_ADJUST_CMD = 0x52,       //气泵压力控制命令-01:开启气泵充气到指定压力：02：暂停充气：03：停止充气并且泄气
	APP_UART_SET_AIRPRESS_GATHER_CMD = 0x53,      //气压采集命令
	APP_UART_SET_AIRPRESS_RESPONSE_CMD = 0x54,    //气压数据上报
	
	APP_UART_SET_LOWFREQ_STIMPARA_CMD = 0x30,        //低频电刺激参数设定
	APP_UART_SET_MIDFREQBURST_STIMPARA_CMD = 0x31,   //中频爆发电刺激参数设定
	APP_UART_SET_MIDFREQMODULATE_STIMPARA_CMD = 0x32,//中频调制参数设定
	APP_UART_ADJUST_STIM_RUN_CMD = 0x33,             //电刺激启动停止
	APP_UART_ADJUST_STIM_CURRENT_CMD = 0x34,         //电刺激电流调节
	
	
	/*BLE查询BGD是否在BOOT程序中*/
	APP_UART_BLEANDGD_FINDBOOT_CMD = 0xDF,
	
	APP_UART_OTA_HANDSHAKE_CMD = 0xF0,
	APP_UART_OTA_APPTOBOOT_CMD = 0xF1,
	APP_UART_OTA_GET_SEED_CMD =  0xF2,
	APP_UART_OTA_CAL_KEY_CMD =   0xF3,
	APP_UART_OTA_GET_START_ADDR =   0xF4,
	APP_UART_OTA_GET_TOTAL_SIZE =   0xF5,
	APP_UART_OTA_GET_EARSE_FLASH_CMD =   0xF6,
	APP_UART_OTA_GET_WRITE_DATA_CMD =   0xF7,
	APP_UART_OTA_GET_CHECK_DATASUM_CMD =   0xF8,
	APP_UART_OTA_GET_BOOTTOAPP_CMD =   0xF9,
	
	APP_UART_TEST_CMD=0x66,			              // 测试128数据传输命令
	
	
    APP_UART_READ_FW_CMD=0x02,				    // 读取固件版本号指令
    APP_UART_CHECK_STATE_CMD=0x03,			    // 查询设备状态
    APP_UART_READ_EEPROM_CMD=0x05,			    // 读取EEPROM指令
    APP_UART_WRITE_EEPROM_CMD=0x06,			    // 写EEPROM指令
    APP_UART_PROTOCOL_ERR_CMD=0x0F,             // 协议解析错误指令

   
    APP_UART_SET_PW_CMD=0x12,					    // 脉宽指令
    APP_UART_SET_FREQ_CMD=0x13,					    // 频率指令
    APP_UART_SET_TIME_CMD=0x14,					    // 电刺激时间指令
    APP_UART_STIM_CTL_CMD=0x15,				    // 电刺激控制指令
    APP_UART_CUR_ADJ_CMD=0x16,				    // 调节电流指令
    APP_UART_STIM_OFF_CMD=0x18,				    // 电极脱落反馈指令

    APP_UART_SCAN_CMD=0x30,				        // 扫描无线电极指令
    APP_UART_VIBRATE_CMD=0x31,                   // 震动控制指令

    APP_UART_EC_CTRL_CMD = 0x32,                 // 加密芯片控制指令
    APP_UART_READ_EC_CMD = 0x33,                 // 读加密芯片指令
    APP_UART_WRITE_EC_CMD = 0x34,                // 写加密芯片指令
    APP_UART_SET_EC_TIME_AND_COUNT_CMD = 0x35,   // 设置加密电极使用次数/时间指令
    APP_UART_READ_EC_TIME_AND_COUNT_CMD = 0x36,  // 读加密电极使用次数/时间指令
    APP_UART_APP_VERIFICATION_COMPLETED_CMD = 0x37,// App校验完成指令
    APP_UART_REPORT_APP_VERIFICATION_COMPLETED_CMD = 0x38, //返回开机前后电压
	APP_UART_OPERATOR_ALL_LIGHT = 0x3A,          //打开所有的灯光
	APP_UART_SET_HIGH_VALUE = 0x3B,          //打开所有的灯光
    APP_UART_CHANGE_BLE_NANE_CMD=0xE0,		    // 修改蓝牙广播名指令
    APP_UART_CARRIER_TEST_CMD=0xF0,			    // 载波测试指令
    APP_UART_RSSI_READ_CMD=0xF1,				    // RSSI读取指令

} AppUartCom_Cmd_e;


/* 协议解析错误代码 */
typedef enum
{
    APP_UART_ERR_NONE = 0x00,               // 无故障
    APP_UART_ERR_HEAD = 0x01,               // 帧头错误
    APP_UART_ERR_CMD = 0x02,                // 指令错误
    APP_UART_ERR_LEN = 0x03,                // 数据长度错误
    APP_UART_ERR_CRC = 0x04,                // 数据CRC错误
    APP_UART_BLOCK = 0x05,              // EEPROM Block错误
    APP_UART_WDOG = 0x06,               // 看门狗功能控制错误

    APP_UART_ERR_STIM_MODE = 0x10,          // 电刺激模式错误
    APP_UART_ERR_STIM_FREQ1 = 0x11,         // 电刺激频率1错误
    APP_UART_ERR_STIM_FREQ2 = 0x12,         // 电刺激频率2错误
    APP_UART_ERR_STIM_FREQ3 = 0x13,         // 电刺激频率3错误
    APP_UART_ERR_STIM_PW1 = 0x14,           // 电刺激脉宽1错误
    APP_UART_ERR_STIM_PW2 = 0x15,           // 电刺激脉宽2错误
    APP_UART_ERR_STIM_PW3 = 0x16,           // 电刺激脉宽3错误
    APP_UART_ERR_STIM_UP_TIME = 0x17,       // 电刺激上升时间错误
    APP_UART_ERR_STIM_DN_TIME = 0x18,       // 电刺激下降时间错误
    APP_UART_ERR_STIM_VARY_TIME = 0x19,     // 电刺激变频时间错误
    APP_UART_ERR_STIM_CURR = 0x1A,          // 电刺激电流参数错误
    APP_UART_ERR_STIM_CTRL = 0x1B,          // 电刺激启停控制错误
    APP_UART_ERR_STIM_OFF = 0x1C,           // 电刺激脱落检测控制错误

    APP_UART_ERR_EMG_CTRL = 0x20,           // 肌电采集启停控制错误

    APP_UART_ERR_SCAN_CTRL = 0x30,          // 无线电极扫描控制错误
    APP_UART_ERR_VIBRATE_CTRL = 0x31,       // 震动控制错误

   

}AppUartCom_ErrorCode_e;


typedef enum
{
    APP_UART_CURE_INIT=0x00,					// 治疗初始化
    APP_UART_APP_UART_CURE_START,						// 治疗开始
    APP_UART_CURE_PAUSE,						// 治疗暂停
    APP_UART_CURE_STOP						// 治疗结束
} AppUartCom_CureState_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {

uint8_t ucCmd;
void (*pHandleCmdFun)(uint8_t* pData,uint16_t datalen);
}AppUartCom_HandleCmd_t;







/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern void AppUartCom_RecvMcu1Uart0Frame5MsMainFunction(void);
extern void AppUartCom_RecvMcu1Uart2Frame5MsMainFunction(void);

extern void AppUartCom_ParserMcu1Uart0DataTask(uint32_t timeout);
extern void AppUartCom_ParserMcu1Uart2DataTask(uint32_t timeout);
extern void AppUartCom_ParserMcu2Uart0DataTask(uint32_t timeout);

extern void AppUartCom_HandleMcu1AirPress50MsResponse(void);

#endif
/*EOF*/
