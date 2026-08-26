#ifndef DIFFPRODUCTTEST_H
#define DIFFPRODUCTTEST_H

#include <QWidget>
#include <QTime>
#include "SystemService/CustomBlueTooth.h "
#include "SystemService/ProtocolParser.h"
#include "SystemService/multichipbluetoothprotocol.h"
#include "SystemService/hexfileparser.h"
#include "SystemService/otaprocess.h "
#include "SystemService/SerialPortManage.h"
#include "SystemService/ScannerBarcodeManager.h"

#include "editconfigdialog.h"


#define diffProductTest_USB_USETYPE   1


#define  TEST_L3_STIME_RESCHECK   1



namespace Ui {
class diffProductTest;
}

class diffProductTest : public QWidget
{
    Q_OBJECT

public:
    explicit diffProductTest(QWidget *parent = nullptr);
    ~diffProductTest();

    static diffProductTest*  GetInstance();
    void InitUI();
    void initObjects();
    void initConnections();
    void InitComboxUI();

    void DisableUI();
    void enbleUI();
    void AppendTextEditMessage(QString msg);

    QBluetoothUuid findServiceWithFF12(const QList<QBluetoothUuid>& serviceList);
    QLowEnergyCharacteristic  getwriteCharacteristic();

public  slots:

    /*接收cantp数据报文*/
    void Slot_RecvCanTpData(uint8_t ch, QByteArray data);

    void slot_analysisAlluartData(enum EnmSerialPortType type,QByteArray& data);
    /*显示UI界面*/
    void slot_ShowDiffProductTest();
    /*最小化UI界面*/
    void on_minimumBtn_clicked();
    /*关闭UI界面*/
    void on_closeBtn_clicked();
    /*初始化曲线界面*/
    void InitGatherUI();
    /*日志输出槽函数*/
    void  Slot_logLineEditMessage(QString msg);
    /*发送查找从机蓝牙设备信息命令*/
    void on_finddev_pushButton_clicked();
    /*获取到从机设备蓝牙名称地址等信息*/
    void SlotDeviceDiscovered(const QBluetoothDeviceInfo &info);
    /*扫描周围从机设备蓝牙结束*/
    void SlotFinishedDiscovered();
    /*开始连接扫描到的从机设备蓝牙*/
    void on_comboBox_activated(int index);
    /*获取从机设备特定服务信息*/
    void SlotServiceDiscovered(QBluetoothUuid uuid);
    /*获取到从机设备特定服务信息并开始连接服务*/
    void SlotFinishedServiceuuid();
    /*绑定服务的特征值*/
    void SlotCharacteristicDiscovered(QLowEnergyCharacteristic ch);
    /*蓝牙连接状态变化*/
    void slot_DevConnStateChange(QString str);
    /*主机蓝牙主动断开设备*/
    void on_disdev_pushButton_clicked();
    /*自动化工装硬件DIO控制指令*/
    void on_diocmd_comboBox_activated(int index);
    /*解析自动化工装串口返回的数据*/
    void slot_analysisuartData(QByteArray& data);
    /*解析蓝牙从机设备返回的数据*/
    void  slot_analysisBleSlaveData(QByteArray data);
    /*处理自动化工装协议数据指令*/
    void HandleUartCmdData(QByteArray bufferByteArray);
    /*处理L3系列命令*/
    void HandleL3CmdData(QByteArray bufferByteArray);
    /*处理E1系列命令*/
    void HandleE1CmdData(QByteArray bufferByteArray);
    /*获取设备状态信息-心跳报文*/
    void on_getdevstatus_pushButton_clicked();
    /*设备握手指令触发*/
    void on_handshake_pushButton_clicked();
    /*读取固件版本号指令触发*/
    void on_readversion_pushButton_clicked();
    /*设置log日志级别指令触发*/
    void on_loglevel_comboBox_activated(int index);
    /*设置高通滤波值指令触发*/
    void on_targeaddr_comboBox_activated(int index);
    /*写蓝牙板eeprom指令触发*/
    void on_devwrite_comboBox_activated(int index);
    /*读蓝牙板eeprom指令触发*/
    void on_devblockread_comboBox_activated(int index);
    /*写加密电极指令触发*/
    void on_ecwrite_comboBox_activated(int index);
    /*读加密电极指令触发*/
    void on_ecblockread_comboBox_activated(int index);
    /*打开所有灯光指令触发*/
    void on_opencloseled_pushButton_clicked();
    /*灯语设置指令触发*/
    void on_ledstatus_comboBox_activated(int index);
    /*修改PWM灯光亮度触发*/
    void on_comboBox_Pwmled_activated(int index);
    /*修改芯片控制灯光亮度指令触发*/
    void on_ledbright_comboBox_activated(int index);
    /*治疗指令触发*/
    void on_curefanan_comboBox_activated(int index);
    /*心跳触发*/
    void Slot_DevHeartTimeOutHand();
    /*并发测试指令触发*/
    void on_binfa_pushButton_clicked();
    /*设备老化指令触发*/
    void on_pushButton_laohua_clicked();

    void Slot_RecvOTaMessage(QByteArray data);



    /*通道1开始采集命令触发*/
    void on_ch1gatherctrl_pushButton_clicked(bool checked);



    /*协议解析线程相关*/
    void SlotRecvParserByte(quint8 srcAddr, quint8 destAddr, quint8 cmd, const QByteArray &data);











    void on_ch1gatherctrl_pushButton_toggled(bool checked);











    void on_chabottop_pushButton_clicked();

    void on_ch2gatherctrl_pushButton_toggled(bool checked);

    void on_chbbottop_pushButton_clicked();

    void on_gatherctrl_pushButton_toggled(bool checked);









    void on_pushButton_laohua_read_clicked();

    /*气囊充气PWM频率设置*/
    void on_qiyafreq_pushButton_clicked();
    /*气囊充气PWM脉宽设置*/
    void on_qiyapw_pushButton_clicked();
    /*气压采集曲线范围设置*/
    void on_cqgathertopbot_pushButton_clicked();
    /*气囊充气速度设置*/
    void on_cqspeed_pushButton_clicked();
    /*气囊充气模式设置*/
    void on_cqmode_comboBox_activated(int index);
    /*气囊充气控制设置*/
    void on_cqctrl_comboBox_activated(int index);
    /*气囊压力采集控制*/
    void on_cqgather_pushButton_clicked(bool checked);

    /*自动化工装差模挡位调节*/
    void on_diffmode_comboBox_activated(int index);
    /*自动化工装电刺激脱落调节*/
    void on_stimoff_comboBox_activated(int index);
    /*自动化工装电刺激负载电阻调节*/
    void on_res_comboBox_activated(int index);
    /*自动化工装LED灯光调节*/
    void on_led_comboBox_activated(int index);


    void on_pushButton_switchhex_clicked();

    void on_pushButton_ota_mcu1_clicked();

    void on_pushButton_ota_mcu2_clicked();

    void on_uart0hand_pushButton_clicked();

    void on_stimstart_pushButton_clicked();

    void on_stimstop_pushButton_clicked();

    void on_currentadjust_pushButton_clicked();

private slots:
    void on_curadjust_doubleSpinBox_valueChanged(double arg1);

    void on_pushButton_senddata_clicked();

    void on_comboBox_conch_2_activated(int index);

    void on_comboBox_gzec_done_activated(int index);

private:
    Ui::diffProductTest *ui;


    SerialPortManage* pSerialPortManage;
    ScannerBarcodeManager* pScannerBarcodeManager;
    /*主机蓝牙相关变量*/
    CustomBlueTooth* m_CustomBlueTooth;
    QList<QBluetoothDeviceInfo> m_DeviceInfoList;
    QList<QBluetoothUuid> m_ServiceUuidList;
    QList<QLowEnergyCharacteristic> m_CharacteristicList;
    int CharacteristicListidx ;
    QString Bledevstate;
    QString LastBledevstate;

    /*蓝牙名称*/
    QStringList BleDevStringList;

    /*协议解析线程相关*/
    ProtocolParser* m_ProtocolParser;
    QByteArray testData ;
    QByteArray payload;
    QByteArray payloadBackup;
    QByteArray recvslaveBleData ;

    /*OTA升级相关内容*/
    HexFileParser* pHexFileParser;
    otaprocess* potaprocess;

    /*can相关*/
    CanTpManager* pmCanTpManager;

    /*曲线横坐标*/
    int movingAverageWindow = 0;

    double m_ch1gatherxAxisStart = 0.0;
    double ch1timestamp = 0.0;
    int ch1timesampflag;
    QTime m_ch1gathertime;
    QByteArray ch1gatherrms;
    double ch1gatherrmsval;
    double ch1gatherrmsfreq;
    QVector<double> ch1emgDataBuffer;


    double m_ch2gatherxAxisStart = 0.0;
    double ch2timestamp = 0.0;
    int ch2timesampflag;
    QTime m_ch2gathertime;
    QByteArray ch2gatherrms;
    double ch2gatherrmsval;
    double ch2gatherrmsfreq;
    QVector<double> ch2emgDataBuffer;



    double m_gatherxAxisStart = 0.0;
    double timestamp = 0.0;
    int timesampflag = 0;
    QTime m_gathertime;
    QByteArray pressbytearr;
    double gatherpressval;
    int pressmovingAverageWindow = 5;
    QVector<double> pressDataBuffer;

    /*故障码相关*/
    MDProductL3::xBleErrcode_t LastBleErrcode;
    MDProductL3::xGDMasterErrcode_t LastGdMasterErrcode;
    MDProductL3::xGDSlaveErrcode_t LastGdSlaveErrcode;

    MDProductL3::xBleErrcode_t curBleErrcode;
    MDProductL3::xGDMasterErrcode_t curGdMasterErrcode;
    MDProductL3::xGDSlaveErrcode_t curGdSlaveErrcode;

    /*心跳相关*/
    QTimer  *m_heartpTimer;
    quint8 curemin = 0;
    quint8 curesec = 0;
    quint8 curestate = 0;
    int limitheartlog = 0;

    /*串口解析相关*/
    EditConfigDialog* pEditConfigDialog;
    QByteArray uartData ;
    QList<QByteArray> analysisuartDataList;

    /*电刺激相关*/
    quint8 gd1tuoluores  = 0xff;
    quint8 gd2tuoluores  = 0xff;
    quint8 gd1stimstart = 0;
    quint8 gd2stimstart = 0;

    double gd1CurrentMax = 0;
    double gd2CurrentMax = 0;


    /*日志输出字符串相关*/
    QString hexStr ;
    QString formattedHex;

};

#endif // DIFFPRODUCTTEST_H
