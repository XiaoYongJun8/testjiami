#ifndef SERIALPORTMANAGE_H
#define SERIALPORTMANAGE_H


#include <QThread>
#include <QMutex>
#include <QObject>
#include <QTimer>
#include <QSerialPort>
#include <QSerialPortInfo>

#include <QString>
#include <QDateTime>
#include <QVariant>


#define SERIALPORTMANAGE_USE_METHOD    0


struct SerialPortConfig {
    QString portName;           // 端口名称
    qint32 baudRate;           // 波特率
    QSerialPort::DataBits dataBits;     // 数据位
    QSerialPort::StopBits stopBits;     // 停止位
    QSerialPort::Parity parity;         // 校验位
    QSerialPort::FlowControl flowControl; // 流控制

    // 握手数据
    QByteArray handshakeSendData;      // 握手发送数据
    QByteArray handshakeReplyData;     // 握手回复数据
    int handshakeTimeout;              // 握手超时(ms)
    int retrytimes;              // 重发次数
    QByteArray    recvDataArr;

};
#if SERIALPORTMANAGE_USE_METHOD == 1
class SerialPortManage : public QThread
{
#else
class SerialPortManage : public QObject
{
#endif
    Q_OBJECT

public :

    SerialPortManage(QObject *parent = nullptr);
    ~SerialPortManage();

    static SerialPortManage*  GetInstance();

    QString GetDisConnectSerialport(int* com);
    int GetUnBindSerialport(int* port);
    int SetBindSerialportName(int idx,QString state);

    void autoDetectPortFunction();
    void StartAdAptCom(void);



    #if SERIALPORTMANAGE_USE_METHOD == 1

    #else
    void slot_findusbdev();
    #endif

    enum EnmSerialPortType{
        ENM_AUTOTEST = 0,
        ENM_PRESSTEST,
        ENM_MAXSERIALPORT_MUN,
    };

    enum EnmScanSerialPortStep{
        ENM_GET_DISCONNECT_SERIPORT = 0,/*根据SerialPorthashState 中的disconnect中去获取为连接的串口*/
        ENM_GET_DISCONNECT_SERIPORT_WAIT,/*没有disconnect状态的串口*/
        ENM_GET_UNBIND_SERIPORT,        /*获取未被实际绑定的串口*/
        ENM_GET_UNBIND_SERIPORT_WAIT,   /*以没有未被绑定的串口,当串口断开会重新解绑状态切换到ENM_GET_UNBIND_SERIPORT*/
        ENM_WRITE_CMD,
        ENM_WITE_RESPONSE,
        ENM_DELETE_OBJ,
        ENM_START_ADAPT,
    };

    int GetDevConnectStatus( enum EnmSerialPortType type);
    int sendByteArr(enum EnmSerialPortType type,QByteArray& byteArr);
private:

    QTimer* pScanSerialPortTimer ;
    QSerialPort * pSerialPort[ENM_MAXSERIALPORT_MUN] = {nullptr};

    QStringList SerialPortStatelist;

    int FindDisConnectIdx = 0;
    int FindBindIdx = 0;


    //QStringList newPortStringList;
    QStringList curPortStringList;
    QStringList LastPortStringList;


    QHash<QString,QString>SerialPorthashState;
    QHash<QString,QString>CurrentSerialPorthashState;


    enum EnmScanSerialPortStep   ScanSeriportStep   = ENM_START_ADAPT;

    struct SerialPortConfig SerialPortConfig[ENM_MAXSERIALPORT_MUN];

signals:

    void SendRecvByteArr(enum EnmSerialPortType type,QByteArray& byteArr);

private slots:
    void slot_RecvAutoTestByteArr();
    void slot_RecvPressTestByteArr();

protected:
    #if SERIALPORTMANAGE_USE_METHOD == 1
    void run() override;

    #else

    #endif
};




#endif // SERIALPORTMANAGE_H
