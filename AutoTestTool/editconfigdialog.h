#ifndef EDITCONFIGDIALOG_H
#define EDITCONFIGDIALOG_H

#include <QDialog>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QTimer>
#include <QThread>

#include <QObject>
#include <QTimer>
#include <QByteArray>
#include <functional>

#include "network/CSerialPort.h"
#include "Network/AbsConnection.h"

#include "lysusbcanlib/lyscan.h"


//==================== 协议宏定义(完全保留原ISO15765规范) ====================
#define PCISingleFrame        (0x00)
#define PCIFirstFrame         (0x10)
#define PCIConsecutiveFrame   (0x20)
#define PCIFlowControl        (0x30)

#define FCContinueToSend      (0x00)
#define FCWait                (0x01)
#define FCOverflow            (0x02)

#define TwoU8ToU16(a,b)       (static_cast<uint16_t>((static_cast<uint16_t>(a) << 8) | (b)))

// 通道数量(上位机默认单通道，可扩展)
#define TP_CHANNEL_COUNT      1

#define CAN_ID        (0x00)



// 状态枚举原样迁移
enum RxStateETypeDef
{
    RxStateIdle = 0,
    RxStateWaitTxFC,
    RxStateTxFC,
    RxStateWaitRxCF,
    RxStateErr,
};

enum TxStateETypeDef
{
    TxStateIdle = 0,
    TxStateWaitTxSF = 1,
    TxStateTxSF = 2,
    TxStateWaitTxFF = 3,
    TxStateTxFF = 4,
    TxStateWaitRxFC = 5,
    TxStateWaitTxCF = 6,
    TxStateTxCF = 7,
    TxStateWaitTxCFOver = 8,
    TxStateTxCFOver = 9,
    TxStateErr = 10,
};

enum Tp_Result_ETypeDef
{
    TP_RESULT_OK = 0,
    TP_RESULT_TIMEOUT_A,
    TP_RESULT_TIMEOUT_Bs,
    TP_RESULT_TIMEOUT_Cr,
    TP_RESULT_WRONG_SN,
    TP_RESULT_INVALID_FS,
    TP_RESULT_UNEXP_PDU,
    TP_RESULT_WFT_OVRN,
    TP_RESULT_BUFFER_OVFLW,
    TP_RESULT_ERROR,
     N_SEND_SUCCESS,
     N_SEND_FAILED,
     N_RECEIVE_SUCCESS,
     N_RECEIVE_FAILED,
};

// 传输参数结构体
struct TpParamSTypeDef
{
    uint16_t TpArTimer;//R  time
    uint16_t TpBrTimer;//R  time
    uint16_t TpCrTimer;//R  time
    uint16_t TpAsTimer;//S  time
    uint16_t TpBsTimer;//S time
    uint16_t TpCsTimer;//S  time
    uint8_t  Bs;
    uint8_t  STmin;
};

// Tx/Rx状态控制结构体
struct TpTxStateSTypeDef
{
    uint16_t Timer;
    TxStateETypeDef TxState;
    uint8_t queued:1;
    uint8_t retransmit:1;
};

struct TpRxStateSTypeDef
{
    uint16_t Timer;
    RxStateETypeDef RxState;
    uint8_t queued:1;
    uint8_t retransmit:1;
};

struct TpTxCtrlSTypeDef
{
     uint8_t DataPtr[512];
    uint16_t DataIndex;
    uint16_t DataLength;
    uint8_t BlockSize;
    uint8_t STMin;
    uint8_t sn:4;
    uint8_t NoBSflag:1;
};

struct TpRxCtrlSTypeDef
{
    uint8_t DataPtr[512];
    uint16_t DataIndex;
    uint16_t DataLength;
    uint8_t BlockSize;
    uint8_t flowStatus;
    uint8_t STMin;
    uint8_t sn:4;
};

// 上层回调类型(替代原宏__TpReciveDataInd等)
using TpDataIndCb = std::function<void(uint8_t ch, const uint8_t* data, uint16_t len)>;
using TpTxConfirmCb = std::function<void(uint8_t ch, Tp_Result_ETypeDef res)>;
using TpRxConfirmCb = std::function<void(uint8_t ch, Tp_Result_ETypeDef res)>;


class CanTpManager : public QObject
{
    Q_OBJECT
public:
    explicit CanTpManager(QObject *parent = nullptr);
    ~CanTpManager();

    static CanTpManager *getInstance();

    uint8_t TpTransmit(uint8_t tpChannel, const uint8_t *pData, uint16_t dataLength);

private:

    // TP内部初始化
    void TpTxInit(uint8_t tpChannel, Tp_Result_ETypeDef errCode);
    void TpRxInit(uint8_t tpChannel, Tp_Result_ETypeDef errCode);

    void TpInit(uint8_t tpChannel, const TpParamSTypeDef* initParam);



    uint8_t TpTxPreCanTransmit(uint8_t tpChannel);

    bool canSendFrame(quint32 canId, const uint8_t* data, uint8_t len);
    uint8_t TpTxStateTask(uint8_t tpChannel);

    uint8_t TpRxStateTask(uint8_t tpChannel);

    uint8_t TpTxCFPrepare(uint8_t tpChannel);
    void TpRxPCISFProcess(uint8_t tpChannel, const uint8_t *data);
    void TpRxPCIFFProcess(uint8_t tpChannel, const uint8_t *data);
    void TpRxPCICFProcess(uint8_t tpChannel, const uint8_t *data);
    void TpRxPCIFCProcess(uint8_t tpChannel, const uint8_t *data);

    void timerTick();

    void TpRxDrvTxOKConfirm();
    void  TpTxDrvTxOKConfirm();

private slots:
    void solt_processCanRxFrame(quint32 id,QByteArray payload);
    // ===== 新增TP完整报文接收信号 =====
signals:
    // 参数1：tp通道号，参数2：完整TP报文字节数组
    void tpDataReceived(uint8_t ch, QByteArray data);

    void SignallogLineEditMessage(QString msg);

private:

    quint32 m_physCanId = CAN_ID;   // 物理寻址ID(可外部修改)
    quint32 m_funcCanId = 0x7DF;   // 功能寻址ID

    // 1ms系统节拍定时器
    QTimer m_sysTimer;

    // TP全局变量(完全对齐MCU结构体)
    TpTxStateSTypeDef tpTxState[TP_CHANNEL_COUNT];
    TpRxStateSTypeDef tpRxState[TP_CHANNEL_COUNT];
    TpTxCtrlSTypeDef  tpTxCtrl[TP_CHANNEL_COUNT];
    TpRxCtrlSTypeDef  tpRxCtrl[TP_CHANNEL_COUNT];
    TpParamSTypeDef tpParamDefault[TP_CHANNEL_COUNT];

    // 发送缓存(8字节CAN帧)
    uint8_t tpTxCanBuffer[TP_CHANNEL_COUNT][8];
    uint8_t tpRxCanFCBuffer[TP_CHANNEL_COUNT][8];

    // 接收大报文内存池(上位机开大缓冲区)
    QByteArray m_rxPool[TP_CHANNEL_COUNT];

    // 上层回调句柄
    TpDataIndCb m_dataIndCb;
    TpTxConfirmCb m_txConfirmCb;
    TpRxConfirmCb m_rxConfirmCb;

    // 发送锁标记(替代原硬件通道锁)
    bool m_txBusy[TP_CHANNEL_COUNT] = {false};
    bool m_fcBusy[TP_CHANNEL_COUNT] = {false};
};







namespace Ui {
class EditConfigDialog;
}




class QUserThread : public QThread
{

    Q_OBJECT  // 必须放在类内部最开头，这行是修复关键
public:
    QUserThread();
    ~QUserThread();
    //任务主体
    void run();
    //线程初始化

    //启动线程
    void threadStart(void);
    //停止线程
    void threadStop(void);
    void canRecAnalysis(LCAN_CAN_OBJ *objPtr, UINT len);

signals:
    void targetFrameRecved(quint32 canId,  QByteArray frameData);



};

class EditConfigDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditConfigDialog(QWidget *parent = nullptr);
    ~EditConfigDialog();


    void initObjects();
    void initUI();
    void initConnections();

    static EditConfigDialog *getInstance();

    int sendByteArr(QByteArray& byteArr);

    int can_senddata(uint32_t canid,QByteArray senddata);

    //friend int SendData(const QByteArray& data);

private slots:
    void on_buttonBox_accepted();
    void manual_serialPortReadyRead();
    void updateSerialPortList();

    void on_pushButton_OpenUart_clicked();
    void solt_sigStateChanged(int state);
    void solt_sigDataArrive(QString strIp,quint16 nPort,QByteArray byteArr);
    void on_pushButton_clicked();

signals:

    void SendRecvByteArr(QByteArray& byteArr);
    // 信号：匹配到目标帧时发射，参数1=帧ID，参数2=原始字节数据
   void SignallogLineEditMessage(QString msg);

private:
    Ui::EditConfigDialog *ui;

    QTimer *uartfind; // 定时发送-定时器
    QSerialPort *serialPort;//定义串口指针
    QStringList oldPortStringList;//端口名称
    QByteArray    uart0_recvArr;  //端口接收的数据

    CSerialPort* pCSerialPort;



public:
    //lib
    QLibrary *lyscanLib;
    //设备连接状态
    int m_devConnect;
    //设备类型
    int m_devType;
    //设备索引
    int m_devIndex;
    //通道索引
    int m_devChIndex;
    //工作模式
    int m_devWorkMode;
    //过滤器模式
    int m_devFliterMode;
    //是否是FD设备
    bool isFd;
    //是否工作于CAN模式
    bool workProIsCan;
    //CAN配置信息
    LCAN_INIT_CONFIG canInitCfgInfo;

    //thread
    QUserThread userThread;

    CanTpManager* pmCanTpManager;

};

#endif // EDITCONFIGDIALOG_H
