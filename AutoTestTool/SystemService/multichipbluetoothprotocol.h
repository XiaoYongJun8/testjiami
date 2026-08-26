#ifndef MULTICHIPBLUETOOTHPROTOCOL
#define MULTICHIPBLUETOOTHPROTOCOL

#include <QString>


/*L3交互协议命令码*/
namespace MDProductL3 {


    typedef union{

        struct{
            uint8_t ch1stimboostvolerr:1;
            uint8_t ch1stimvolerr:1;
            uint8_t ch1MosTemperr:1;
            uint8_t pumperr:1;
            uint8_t reserr:1;
            uint8_t reserve:3;
        }bits;
        uint8_t data;

    }xGDMasterErrcode_t;

    typedef union{

        struct{
            uint8_t ch2stimboostvolerr:1;
            uint8_t ch2stimvolerr:1;
            uint8_t ch2MosTemperr:1;
            uint8_t reserr:1;
            uint8_t reserve:4;
        }bits;
        uint8_t data;

    }xGDSlaveErrcode_t;


    typedef union{

        struct{
            uint8_t badcbaterr:1;
            uint8_t buarttxerr:1;
            uint8_t biicerr:1;
            uint8_t breserve:5;
        }bits;
        uint8_t data;

    }xBleErrcode_t;





    enum MultiChipTargetAddress {
        MOBILE = 0x00,
        BLE = 0x01,
        Master_GD = 0x02,
        SLave_GD = 0x03,
    };



    enum MDProductL3Cmd {
        APP_UART_HANDSHAKE_CMD=0x00,				// 开机握手指令
        APP_UART_READ_FW_CMD = 0x01,                //读取固件版本号
        APP_UART_CHECK_STATE_CMD=0x02,			    // 查询设备状态心跳
        APP_UART_ERR_CODE_CMD = 0x03,               //故障码命令
        APP_UART_SET_LOG_LEVEL_CMD = 0x0A,           //设置日志级别命令
        APP_UART_HIGH_FREQ_CMD = 0x0B,                //高通滤波参数
        APP_UART_SET_START_AGING_CMD = 0x0C,       //开始老化命令
        APP_UART_READ_AGING_RESAULT_CMD = 0x0D,    //读取老化结果

        APP_UART_WRITE_EEPROM_CMD=0x20,			    // 写EEPROM指令
        APP_UART_READ_EEPROM_CMD=0x21,			    // 读取EEPROM指令


        APP_UART_EMG_SAMPLE_CMD=0x40,			      // 肌电采集指令
        APP_UART_EMG_RMS_RESPONSE_CMD=0x41,			  // 肌电数据上报
        APP_UART_SET_AIRPUMP_SPEED_CMD = 0x50,        //气泵速度设定
        APP_UART_SET_AIRPUMP_RUNPARA_CMD = 0x51,      //气泵运行参数设置
        APP_UART_SET_AIRPUMP_ADJUST_CMD = 0x52,       //气泵压力控制命令-01:开启气泵充气到指定压力：02：暂停充气：03：停止充气并且泄气
        APP_UART_SET_AIRPRESS_GATHER_CMD = 0x53,      //气压采集命令
        APP_UART_SET_AIRPRESS_RESPONSE_CMD = 0x54,    //气压数据上报
        APP_UART_SET_AIRPUMP_PW_CMD = 0x5E,           //气泵脉宽设定
        APP_UART_SET_AIRPUMP_FREQ_CMD = 0x5F,		  //气泵频率设定

        APP_UART_SET_LOWFREQ_STIMPARA_CMD = 0x30,        //低频电刺激参数设定
        APP_UART_SET_MIDFREQBURST_STIMPARA_CMD = 0x31,   //中频爆发电刺激参数设定
        APP_UART_SET_MIDFREQMODULATE_STIMPARA_CMD = 0x32,//中频调制参数设定
        APP_UART_ADJUST_STIM_RUN_CMD = 0x33,             //电刺激启动停止
        APP_UART_ADJUST_STIM_CURRENT_CMD = 0x34,         //电刺激电流调节
        APP_UART_ADJUST_STIM_OFF_CMD = 0x35,             //电刺激脱落
        APP_UART_SET_EDIAG_STIMPARA_CMD = 0x36,         //电诊断参数设定


        APP_UART_REPORT_STIM_ADC_VALUE_CMD = 0x39,
        APP_UART_SET_STIM_MOSTEMP_CMD = 0x3A,              //mos温度阈值设置
        APP_UART_STIMOFF_TIMER_EN_CMD = 0x3C,
        APP_UART_COMPENSATION_STIM_DACFORM_CMD = 0x3D,     //直流增益补偿，内部测试。
        APP_UART_COMPENSATION_STIM_VOL_CMD = 0x3E,     //脉宽补偿命令，内部测试。
        APP_UART_COMPENSATION_STIM_PULSE_CMD = 0x3F,     //脉宽补偿命令，内部测试。



        APP_UART_WRIRE_EC_CMD=0x22,				    // 向加密电极写入信息
        APP_UART_READ_EC_CMD= 0x23,				    // 读取加密电极的信息
        APP_UART_CTRL_EC_CMD= 0x24,	                    //加密电极控制指令

        APP_UART_OPENALLLED_CMD = 0x71,
        APP_UART_SET_LED_BRIGHT_CMD = 0x70,

        APP_UART_SET_LED_STATUS_CMD = 0x72,

        APP_UART_SET_PWMLED_BRIGH_CMD = 0x77,

        APP_UART_OTA_HANDSHAKE_CMD = 0xF0,
        APP_UART_OTA_APPTOBOOT_CMD = 0xF1,
        APP_UART_OTA_GET_SEED_CMD =  0xF2,
        APP_UART_OTA_CAL_KEY_CMD =   0xF3,
        APP_UART_OTA_GET_START_ADDR_CMD =   0xF4,
        APP_UART_OTA_GET_TOTAL_SIZE_CMD =   0xF5,
        APP_UART_OTA_GET_EARSE_FLASH_CMD =   0xF6,
        APP_UART_OTA_GET_WRITE_DATA_CMD =   0xF7,
        APP_UART_OTA_GET_CHECK_DATASUM_CMD =   0xF8,
        APP_UART_OTA_GET_BOOTTOAPP_CMD =   0xF9,



        APP_UART_WRIRE_GZEC_CMD=0x90,				    // 向加密电极写入信息
        APP_UART_READ_GZEC_CMD= 0x91,				    // 读取加密电极的信息
        APP_UART_CTRL_GZEC_CMD= 0x92,	                //加密电极控制指令

        APP_UART_DELETE_GZEC_CMD= 0x9A,	                //删除指令


        /* charging case: heat/disinfect, payload 0x01=start 0x00=stop */
        APP_UART_CASE_HEAT_CTRL_CMD = 0xA0,
        APP_UART_CASE_DISINFECT_CTRL_CMD = 0xA1,







    };
    void handleData(QByteArray &buffByteArray, QList<QByteArray> &analysisDataList);
    void packageData(QByteArray &data, MultiChipTargetAddress src, MultiChipTargetAddress dst,
                     MDProductL3Cmd cmd, const QByteArray &payload);

}

/*T2交互协议命令码*/
namespace MDProductT2 {
    enum MDProductT2Cmd {


    };
}

/*E1交互协议命令码*/
namespace MDProductE1 {

enum MDProductE1Cmd {
    APP_UART_HANDSHAKE_CMD=0x01,				// 开机握手指令
    APP_UART_READ_FW_CMD=0x02,				    // 读取固件版本号指令
    APP_UART_CHECK_STATE_CMD=0x03,			    // 查询设备状态
    APP_UART_READ_EEPROM_CMD=0x05,			    // 读取EEPROM指令
    APP_UART_WRITE_EEPROM_CMD=0x06,			    // 写EEPROM指令
    APP_UART_PROTOCOL_ERR_CMD=0x0F,             // 协议解析错误指令

    APP_UART_EMG_SAMPLE_CMD=0x10,			    // 肌电采集指令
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

    APP_UART_OTA_HANDSHAKE_CMD = 0xF0,
    APP_UART_OTA_APPTOBOOT_CMD = 0xF1,
    APP_UART_OTA_GET_SEED_CMD =  0xF2,
    APP_UART_OTA_CAL_KEY_CMD =   0xF3,
    APP_UART_OTA_GET_START_ADDR_CMD =   0xF4,
    APP_UART_OTA_GET_TOTAL_SIZE_CMD =   0xF5,
    APP_UART_OTA_GET_EARSE_FLASH_CMD =   0xF6,
    APP_UART_OTA_GET_WRITE_DATA_CMD =   0xF7,
    APP_UART_OTA_GET_CHECK_DATASUM_CMD =   0xF8,
    APP_UART_OTA_GET_BOOTTOAPP_CMD =   0xF9,


};

void HandleData(QByteArray &m_buffByteArray, QList<QByteArray> &analysisDataList);
void packageData(QByteArray &data, MDProductE1Cmd cmd, const QByteArray &payload);

}

/* T30 充电盒协议（AA A5 / BB A5），独立于 E1 产品线维护 */
namespace MDProductT30 {

enum MDProductT30Cmd {
    APP_UART_HANDSHAKE_CMD = 0x01,
    APP_UART_READ_FW_CMD = 0x02,
    APP_UART_CHECK_STATE_CMD = 0x03,
    APP_UART_READ_EEPROM_CMD = 0x05,
    APP_UART_WRITE_EEPROM_CMD = 0x06,
    APP_UART_PROTOCOL_ERR_CMD = 0x0F,

    APP_UART_EMG_SAMPLE_CMD = 0x10,
    APP_UART_EMG_DATA_CMD = 0x11,


    eAppComCmdHeart = 0x80,
    eAppComCmdHeatCtrl = 0x81,
    eAppComCmdUvcCtrl = 0x82,

    APP_UART_MOTOR_FREQ_SET_CMD = 0x90,
    APP_UART_MOTOR_DUTY_SET_CMD = 0x91,

    APP_UART_CASE_HEAT_CTRL_CMD = 0x40,
    APP_UART_CASE_DISINFECT_CTRL_CMD = 0x41,

    APP_UART_OTA_HANDSHAKE_CMD = 0xF0,
    APP_UART_OTA_APPTOBOOT_CMD = 0xF1,
    APP_UART_OTA_GET_SEED_CMD = 0xF2,
    APP_UART_OTA_CAL_KEY_CMD = 0xF3,
    APP_UART_OTA_GET_START_ADDR_CMD = 0xF4,
    APP_UART_OTA_GET_TOTAL_SIZE_CMD = 0xF5,
    APP_UART_OTA_GET_EARSE_FLASH_CMD = 0xF6,
    APP_UART_OTA_GET_WRITE_DATA_CMD = 0xF7,
    APP_UART_OTA_GET_CHECK_DATASUM_CMD = 0xF8,
    APP_UART_OTA_GET_BOOTTOAPP_CMD = 0xF9,
};

void HandleData(QByteArray &m_buffByteArray, QList<QByteArray> &analysisDataList);
void packageData(QByteArray &data, MDProductT30Cmd cmd, const QByteArray &payload);

}

/*HA HD交互协议命令码*/
enum MDProductHADCmd {


};

uint16_t crcCheckData(const uint8_t *puchMsg, uint16_t usDataLen);
namespace AutoTestMaster {

    /*自动化工装交互协议命令码*/
    enum AutoTestMasterCmd {
        AUTOTEST_APP_UART_START_FIND_SLAVE_DEV = 0x01,
        AUTOTEST_APP_UART_START_CONNECT_SLAVE_DEV,
        AUTOTEST_APP_UART_START_DISCONNECT_SLAVE_DEV,
        AUTOTEST_APP_UART_REPORT_SLAVE_DEV = 0x0A,

        AUTOTEST_APP_UART_HANDSHAKE_CMD=0x00,
        AUTOTEST_APP_UART_DIFFMODE_CMD = 0x10,
        AUTOTEST_APP_UART_SYSMOISEMODE_CMD = 0x11,
        AUTOTEST_APP_UART_COMMMODE_CMD = 0x12,
        AUTOTEST_APP_UART_STIMMODE_CMD = 0x13,
        AUTOTEST_APP_UART_LED_CMD = 0x14,
        AUTOTEST_APP_UART_BUZZER_CMD = 0x15,
        AUTOTEST_APP_UART_PWRFREQ_CMD = 0x16,
        AUTOTEST_APP_UART_RESET_CMD = 0x17,

    };


    void HandleData(QByteArray &m_buffByteArray, QList<QByteArray> &analysisDataList);
    void packageData(QByteArray &data, AutoTestMasterCmd cmd, const QByteArray &payload);

}


#endif
