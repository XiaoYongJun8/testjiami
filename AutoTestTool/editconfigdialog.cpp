#include "editconfigdialog.h"
#include "ui_editconfigdialog.h"

#include "SystemService/logutil.h"

#include "SystemService/multichipbluetoothprotocol.h"
#include "global.h"

#include <QMessageBox>



/* 定义CANTP 时间参数 */
#define tTpTimerCycle    (5)
#define tTpArTimer   (1000/tTpTimerCycle)  ///<接收端确认发送FC报文超时
#define tTpBrTimer   (100/tTpTimerCycle)   ///<接收端等待发送FC报文超时
#define tTpCrTimer   (1000/tTpTimerCycle)   ///<接收端等待CF帧超时
#define tTpAsTimer   (1000/tTpTimerCycle)        ///<发送端确认发送CF，SF，FF报文超时
#define tTpBsTimer   (1000/tTpTimerCycle)       ///<发送端等待FC报文超时
#define tTpCsTimer   (1000/tTpTimerCycle)       ///<发送端发送CF帧超时
#define tBs         (0)
#define tSTmin      (0)   ///<连续帧间隔



EditConfigDialog::EditConfigDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::EditConfigDialog)
{

    #pragma execution_character_set("utf-8");

    ui->setupUi(this);

    initObjects();
    initUI();
    initConnections();


    m_devType =  LCAN_USBCAN2;
    m_devIndex = 0;
    m_devChIndex = 0;
    m_devWorkMode = 0;
    m_devFliterMode = 0;
    workProIsCan = 1;

    m_devConnect = 0;

#ifndef __linux__
    lyscanLib = nullptr;
    //lyscanLib = new QLibrary("lyscan.dll");
    //lyscanLib = new QLibrary("C:\\Users\\MEDO\\Desktop\\MD_WorkSpace\\QtArchite\\MtQtAutoTestTool\\AutoTestTool\\lysusbcanlib\\lyscan.dll");
    lyscanLib = new QLibrary(R"(C:\Users\MEDO\Desktop\MD_WorkSpace\QtArchite\MtQtAutoTestTool\AutoTestTool\lysusbcanlib\lyscan.dll)");
    if(true != lyscanLib->load())
    {
        //qDebug() << "错误:没有找到lyscan.dll文件!";
        //QMessageBox::information(this, "错误", "错误:没有找到lyscan.dll文件!",QMessageBox::Ok);

        QString err = lyscanLib->errorString();
        qDebug() << "DLL加载详细错误：" << err;
        QMessageBox::information(this, "加载失败", QString("lyscan.dll加载失败：\n%1").arg(err));
    } else {
        //QMessageBox::information(this, "正确", "正确:找到lyscan.dll文件!",QMessageBox::Ok);
        qDebug() << "正确:找到lyscan.dll文件!";
    }
#endif

      UINT Acc, Mask, Timing0, Timing1;

    Acc = 0x00000000;
    Mask = 0x00000000;

    if(ui->comboBox_canbaud->itemText(0) == "20K"){

    } else if(ui->comboBox_canbaud->itemText(1) == "50K"){

    }else if(ui->comboBox_canbaud->itemText(2) == "100K"){

    }else if(ui->comboBox_canbaud->itemText(3) == "125K"){

    }else if(ui->comboBox_canbaud->itemText(4) == "250K"){

    }else if(ui->comboBox_canbaud->itemText(5) == "500K"){
        Timing0 = 0x00;
        Timing1 = 0x1C;
    }else if(ui->comboBox_canbaud->itemText(6) == "1000K"){

    }

    canInitCfgInfo.accCode = Acc;
    canInitCfgInfo.accMask = Mask;
    canInitCfgInfo.timing0 = Timing0;
    canInitCfgInfo.timing1 = Timing1;
    canInitCfgInfo.filter = m_devFliterMode;
    canInitCfgInfo.mode = m_devWorkMode;




    pmCanTpManager = CanTpManager::getInstance();


    bool isConnected = connect(&userThread, SIGNAL(targetFrameRecved(quint32 ,  QByteArray)), pmCanTpManager, SLOT(solt_processCanRxFrame(quint32 ,QByteArray )));
    if (!isConnected) {
        LogInfo("Connect failed!");
    } else{
        LogInfo("Connect sucess!");
    }

    QByteArray payload;
    // 一次性预分配256字节内存，避免频繁扩容
    payload.reserve(256);
    for(int i = 0; i <= 255; i++)
    {
        payload.append(static_cast<char>(i));
    }

    QString payloadstring =  SYSCOMMONINTERFACE::ByteArrConvStr(payload);

    LogInfo("待发送的数据是[%s]",payloadstring.toUtf8().constData());

}

EditConfigDialog::~EditConfigDialog()
{
    delete ui;
}
 static EditConfigDialog* pInstance = nullptr;
EditConfigDialog *EditConfigDialog::getInstance()
{

    if(pInstance == nullptr){
        pInstance = new EditConfigDialog();
    }
    return pInstance;
}

void EditConfigDialog::on_buttonBox_accepted()
{
    this->hide();
}

void EditConfigDialog:: initObjects()
{
    //serialPort = new QSerialPort(this);
     uartfind = new QTimer;
     uartfind->start(1000);// 设置默认定时时长1000ms

     pCSerialPort = new CSerialPort(this);

}
void EditConfigDialog:: initUI()
{
    this->setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint);
    this->setWindowTitle("设置");

}
void EditConfigDialog:: initConnections()
{
# if 0
    bool Connected = connect(serialPort, &QSerialPort::readyRead, this, [this]() {
        manual_serialPortReadyRead();
    });
    if (!Connected) {
        LogInfo("Connect failed![%d]",Connected);
    } else{
        LogInfo("Connect sucess![%d]",Connected);
    }
#endif

    bool Connected = connect(uartfind, &QTimer::timeout, this, &EditConfigDialog::updateSerialPortList);

    if (!Connected) {
        LogInfo("Connect failed![%d]",Connected);
    } else{
        LogInfo("Connect sucess![%d]",Connected);
    }

    connect(pCSerialPort,&AbsConnection::sigStateChanged,this,&EditConfigDialog::solt_sigStateChanged);

    //connect(pCSerialPort,&AbsConnection::sigConnectChanged,this,&CConnectManager::sigConnectChanged);
    //connect(pCSerialPort,&AbsConnection::sigReadyRead,this,&CConnectManager::sigReadyRead);
    connect(pCSerialPort,&AbsConnection::sigDataArrive,this,&EditConfigDialog::solt_sigDataArrive);
    //connect(pCSerialPort,&AbsConnection::sigSend,this,&CConnectManager::sigSend);


}

void EditConfigDialog::solt_sigStateChanged(int state)
{


}

int EditConfigDialog::sendByteArr(QByteArray& byteArr)
{
    return pCSerialPort->sendAll(byteArr);
    //return 0;
}

void EditConfigDialog::solt_sigDataArrive(QString strIp,quint16 nPort,QByteArray byteArr)
{
    Q_UNUSED(strIp)
    Q_UNUSED(nPort)

    uart0_recvArr.append(byteArr);
    if (uart0_recvArr.length() > 5000)
    {
        uart0_recvArr.clear();
    }

    emit SendRecvByteArr(uart0_recvArr);
    //LogInfo("[%s]",byteArr.constData());

}

/*手动实现接收数据函数*/
void EditConfigDialog::manual_serialPortReadyRead()
{
    QByteArray oneDataAll = serialPort->readAll();
    uart0_recvArr.append(oneDataAll);
    if (uart0_recvArr.length() > 5000)
    {
        uart0_recvArr.clear();
    }
    LogInfo("[%s]",oneDataAll.constData());

}

/*每隔1000mS检测一下串口有没有更新*/
void EditConfigDialog::updateSerialPortList()
{
# if 1
    QStringList newPortStringList;
    const auto infos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : infos) {
        newPortStringList += info.portName();
    }

    if(newPortStringList.size() != oldPortStringList.size()) {
        ui->comboBox_UartPort->clear();
        oldPortStringList = newPortStringList;
        ui->comboBox_UartPort->addItems(oldPortStringList);

    }
#endif
}

int SendData(const QByteArray& data) {
    //return serialPort->write(data);
    return 0;
}

void EditConfigDialog::on_pushButton_OpenUart_clicked()
{
#if 0
    QSerialPort::BaudRate baudRate;
    QSerialPort::DataBits dataBits;
    QSerialPort::StopBits stopBits;
    QSerialPort::Parity checkBits;

    baudRate=QSerialPort::Baud115200;
    dataBits=QSerialPort::Data8;
    stopBits=QSerialPort::OneStop;
    checkBits = QSerialPort::NoParity;


    serialPort->setBaudRate(baudRate);
    serialPort->setDataBits(dataBits);
    serialPort->setStopBits(stopBits);
    serialPort->setParity(checkBits);
    serialPort->setPortName(ui->comboBox_UartPort->currentText());

    if(ui->pushButton_OpenUart->text() == tr("打开串口")){
        //LogInfo("on_openuart0_pushButton_clicked1");
        if(serialPort->open(QIODevice::ReadWrite) == true){

            ui->pushButton_OpenUart->setText(tr("关闭串口"));
            // 让端口号下拉框不可选，避免误操作（选择功能不可用，控件背景为灰色）
            ui->comboBox_UartPort->setEnabled(false);
        }else{
            QMessageBox::critical(this, "错误提示", "串口打开失败！！！\r\n该串口可能被占用\r\n请选择正确的串口");
        }
        //statusBar 状态栏显示端口状态
        QString sm = "%1 OPENED, %2, 8, NONE, 1";
        QString status = sm.arg(serialPort->portName()).arg(serialPort->baudRate());


    }else{
        //LogInfo("on_openuart0_pushButton_clicked2");
        serialPort->close();
        ui->pushButton_OpenUart->setText(tr("打开串口"));
        // 端口号下拉框恢复可选，避免误操作
        ui->comboBox_UartPort->setEnabled(true);
        //statusBar 状态栏显示端口状态
        QString sm = "%1 CLOSED";
        QString status = sm.arg(serialPort->portName());
    }

#endif

    StSerialInfo stData;
    stData.enmBaudRate = QSerialPort::Baud115200;
    stData.enmDataBits = QSerialPort::Data8;
    stData.enmStopBits = QSerialPort::OneStop;
    stData.enmParity = QSerialPort::NoParity;
    stData.enmFlowControl =  QSerialPort::NoFlowControl;
    stData.strPortName = ui->comboBox_UartPort->currentText();
    stData.bAutoSubpackage = 1;

    if(ui->pushButton_OpenUart->text() == tr("打开串口")){
        if(pCSerialPort->startConnection((void *)&stData)){

            ui->pushButton_OpenUart->setText(tr("关闭串口"));
            // 让端口号下拉框不可选，避免误操作（选择功能不可用，控件背景为灰色）
            ui->comboBox_UartPort->setEnabled(false);

            SYSCOMMONINTERFACE::Uart0ConnectStatus = 1;
        }else{
            QMessageBox::critical(this, "错误提示", "串口打开失败！！！\r\n该串口可能被占用\r\n请选择正确的串口");
        }

    }else{

        pCSerialPort->stopConnection();
        ui->pushButton_OpenUart->setText(tr("打开串口"));
        // 端口号下拉框恢复可选，避免误操作
        ui->comboBox_UartPort->setEnabled(true);

        SYSCOMMONINTERFACE::Uart0ConnectStatus = 0;
    }




}

int EditConfigDialog::can_senddata(uint32_t canid,QByteArray senddata)
{

    LCAN_CAN_OBJ frameinfo;
    memset((void*)&frameinfo, 0, sizeof(frameinfo));

    QByteArray  sData;


    sData.append(senddata);
    int payloadLen = sData.length();


    if (sData.size() > 8)
    {
        qDebug() << "错误:数据超过8个字节!";
        return -1;
    }

    frameinfo.dataLen = sData.size();
    frameinfo.remoteFlag = 0;
    frameinfo.externFlag = 0;
    frameinfo.id = canid;


    QString payloadstring =  SYSCOMMONINTERFACE::ByteArrConvStr(sData);


    emit SignallogLineEditMessage(
        QString("lyscan发送的数据是[%1]").arg(payloadstring)
        );

    #ifdef __linux__
        int ret = LCAN_Transmit(m_devType, m_devIndex, m_devChIndex, &frameinfo, 1);
    #else
        LCAN_Transmit devTransmit = (LCAN_Transmit)lyscanLib->resolve("LCAN_Transmit");
        int ret = devTransmit(m_devType, m_devIndex, m_devChIndex, &frameinfo, 1);
    #endif
        if (0 >= ret)
        {
            //发送失败
            qDebug() << "错误:can发送失败!";

            emit SignallogLineEditMessage(
                QString("can发送失败!")
                );
            return -2;
        } else {


        }


    return 0;

}





void EditConfigDialog::on_pushButton_clicked()
{
 qDebug() << "on_pushButton_clicked";

#ifndef __linux__
    LCAN_OpenDevice devOpenFun = (LCAN_OpenDevice)lyscanLib->resolve("LCAN_OpenDevice");
    LCAN_CloseDevice devCloseFun = (LCAN_CloseDevice)lyscanLib->resolve("LCAN_CloseDevice");
    LCAN_InitCAN devInitFun = (LCAN_InitCAN)lyscanLib->resolve("LCAN_InitCAN");
    LCAN_InitCANFD devInitFDFun = (LCAN_InitCANFD)lyscanLib->resolve("LCAN_InitCANFD");
#endif

    if (false == m_devConnect)
    {
#ifdef __linux__
        if (LCAN_OpenDevice(m_devType, m_devIndex) != LCAN_STATUS_OK)
#else
        if(nullptr == devOpenFun)
        {
            qDebug() << "错误:lyscan库里LCAN_OpenDevice函数为空!";
            QMessageBox::information(this, "错误","错误:lyscan库里LCAN_OpenDevice函数为空,请检查lyscan库位数",QMessageBox::Ok);
            return;
        } else {

            qDebug() << "devOpenFun sucess";
        }
        if (devOpenFun(m_devType, m_devIndex) != LCAN_STATUS_OK)
#endif
        {
            QMessageBox::information(this, "提示", "打开设备失败", QMessageBox::Ok);
            return;
        } else {

            qDebug() << "devOpenFun sucess";
        }



        //CAN2.0设备
        #ifdef __linux__
                if(0 >= LCAN_InitCAN(m_devType, m_devIndex, m_devChIndex, &canInitCfgInfo))
        #else
                if(0 >= devInitFun(m_devType, m_devIndex, m_devChIndex, &canInitCfgInfo))
        #endif
                {
                    //初始化失败
                    QMessageBox::information(this, "提示", "初始化设备失败", QMessageBox::Ok);
        #ifdef __linux__
                    LCAN_CloseDevice(m_devType, m_devIndex);
        #else
                    devCloseFun(m_devType, m_devIndex);
        #endif
                    return;
                } else {
                    qDebug() << "devInitFun sucess";

                }


    }

    m_devConnect = true;
    userThread.threadStart();
}







/**
 * @输入参数: 无
 * @输出参数: 无
 * @返 回 值: 无
 * @说    明:用户线程类 构造函数
 */
QUserThread::QUserThread()
{

}


/**
 * @输入参数: 无
 * @输出参数: 无
 * @返 回 值: 无
 * @说    明:用户线程类 析构函数
 */
QUserThread::~QUserThread()
{

}


/**
 * @输入参数: 无
 * @输出参数: 无
 * @返 回 值: 无
 * @说    明:用户线程类 任务
 */
void QUserThread::run()
{
    LCAN_CAN_OBJ frameinfo[32];
    LCAN_CANFD_OBJ frameFDinfo[32];
    UINT len,cnt = 0;

#ifdef __linux__

#else
    LCAN_GetReceiveNum devReceiveNum = (LCAN_GetReceiveNum)pInstance->lyscanLib->resolve("LCAN_GetReceiveNum");
    LCAN_Receive devReceive = (LCAN_Receive)pInstance->lyscanLib->resolve("LCAN_Receive");
    LCAN_ReceiveFD devReceiveFD = (LCAN_ReceiveFD)pInstance->lyscanLib->resolve("LCAN_ReceiveFD");
#endif

    while (true)
    {


        cnt = 0;
/////////////////////////////////////CAN接收/////////////////////////////////////////
#ifdef __linux__
        if(0 < LCAN_GetReceiveNum(mainWindowPtr->m_devType, mainWindowPtr->m_devIndex, mainWindowPtr->m_devChIndex, 0))
#else
        if(0 < devReceiveNum(pInstance->m_devType, pInstance->m_devIndex, pInstance->m_devChIndex, 0))
#endif
        {
#ifdef __linux__
            len = LCAN_Receive(pInstance->m_devType, pInstance->m_devIndex, mainWindowPtr->m_devChIndex, frameinfo, 32, 0);
#else
            len = devReceive(pInstance->m_devType, pInstance->m_devIndex, pInstance->m_devChIndex, frameinfo, 32, 0);
#endif
            if(0 < len)
            {
                cnt += len;
                canRecAnalysis(frameinfo, len);
            }
        }


        if (0 == cnt)
        {
            QThread::usleep(200);
            continue;
        }
    }


}

/**
 * @输入参数: 设备类型 设备索引 通道索引
 * @输出参数: 无
 * @返 回 值: 无
 * @说    明:用户线程类 初始化
 */




/**
 * @输入参数: 无
 * @输出参数: 无
 * @返 回 值: 无
 * @说    明:启动线程
 */
void QUserThread::threadStart(void)
{

    start();
}


/**
 * @输入参数: 无
 * @输出参数: 无
 * @返 回 值: 无
 * @说    明:停止线程
 */
void QUserThread::threadStop(void)
{

    QThread::usleep(200);

    if(isRunning())
    {
        quit();
    }
}

/**
 * @输入参数: 无
 * @输出参数: 无
 * @返 回 值: 无
 * @说    明:CAN帧解析
 */
void QUserThread::canRecAnalysis(LCAN_CAN_OBJ *objPtr, UINT len)
{


    UINT m_targetCanId = CAN_ID; // 待匹配的目标ID

    for (UINT i = 0; i < len; i++)
    {
        LCAN_CAN_OBJ& frame = objPtr[i];

        // 1. 匹配目标ID，跳过远程帧（远程帧无有效数据）
        if (frame.id == m_targetCanId && frame.remoteFlag == 0)
        {
            // 2. 将原始数据拷贝到QByteArray
            QByteArray byteData;
            byteData.resize(frame.dataLen);
            // 内存拷贝CAN原始data数组
            memcpy(byteData.data(), frame.data, frame.dataLen);

            QString payloadstring =  SYSCOMMONINTERFACE::ByteArrConvStr(byteData);

            LogInfo("lyscan接收的数据是[%s]",payloadstring.toUtf8().constData());



            // 3. 发射信号，把ID+字节数据推送出去
            //emit signal_targetcanFrameSend(frame.id, byteData);
            emit targetFrameRecved(frame.id, byteData);
        }
    }


}










static TpParamSTypeDef s_tpParamInit=
{
        tTpArTimer,
        tTpBrTimer,
        tTpCrTimer,
        tTpAsTimer,
        tTpBsTimer,
        tTpCsTimer,
        tBs,
        tSTmin
};



static CanTpManager* pcanInstance = nullptr;
CanTpManager* CanTpManager::getInstance()
{

    if(pcanInstance == nullptr){
        pcanInstance = new CanTpManager();
    }
    return pcanInstance;
}


CanTpManager::CanTpManager(QObject *parent)
    : QObject(parent)
{

    TpInit(0, &s_tpParamInit);
    // 1ms全局定时器，模拟MCU滴答时钟
    m_sysTimer.setInterval(tTpTimerCycle);
    connect(&m_sysTimer, &QTimer::timeout, this, &CanTpManager::timerTick);
    m_sysTimer.start();
}

CanTpManager::~CanTpManager()
{

}

void CanTpManager::TpTxInit(uint8_t tpChannel, Tp_Result_ETypeDef errCode)
{
    tpTxState[tpChannel].queued = 0;
    tpTxState[tpChannel].retransmit = 0;
    tpTxState[tpChannel].Timer = 0;
    tpTxState[tpChannel].TxState = TxStateIdle;

    tpTxCtrl[tpChannel].sn = 0;
    tpTxCtrl[tpChannel].BlockSize = 0;
    tpTxCtrl[tpChannel].DataIndex = 0;
    tpTxCtrl[tpChannel].DataLength = 0;
    //tpTxCtrl[tpChannel].DataPtr = {0};
    tpTxCtrl[tpChannel].NoBSflag = 0;

    m_txBusy[tpChannel] = false;

    // 上层发送结果回调
    if (m_txConfirmCb)
        m_txConfirmCb(tpChannel, errCode);
}

void CanTpManager::TpRxInit(uint8_t tpChannel, Tp_Result_ETypeDef errCode)
{
    tpRxState[tpChannel].queued = 0;
    tpRxState[tpChannel].retransmit = 0;
    tpRxState[tpChannel].Timer = 0;
    tpRxState[tpChannel].RxState = RxStateIdle;

    tpRxCtrl[tpChannel].DataIndex = 0;
    tpRxCtrl[tpChannel].DataLength = 0;
    //tpRxCtrl[tpChannel].DataPtr = nullptr;
    tpRxCtrl[tpChannel].flowStatus = 0;
    tpRxCtrl[tpChannel].sn = 0;

    m_fcBusy[tpChannel] = false;
    m_rxPool[tpChannel].clear();

    if (m_rxConfirmCb)
        m_rxConfirmCb(tpChannel, errCode);
}
void CanTpManager::TpInit(uint8_t tpChannel, const TpParamSTypeDef* initParam)
{
    if (tpChannel >= TP_CHANNEL_COUNT) return;

    if (!initParam)
    {
        // 默认参数和MCU保持一致
        tpParamDefault[tpChannel].Bs = 8;
        tpParamDefault[tpChannel].STmin = 20;
        tpParamDefault[tpChannel].TpArTimer = 1000;
        tpParamDefault[tpChannel].TpAsTimer = 1000;
        tpParamDefault[tpChannel].TpBrTimer = 2;
        tpParamDefault[tpChannel].TpBsTimer = 1000;
        tpParamDefault[tpChannel].TpCrTimer = 1000;
        tpParamDefault[tpChannel].TpCsTimer = 1000;
    }
    else
    {
        tpParamDefault[tpChannel] = *initParam;
    }

    m_txBusy[tpChannel] = false;
    m_fcBusy[tpChannel] = false;
    TpTxInit(tpChannel, TP_RESULT_OK);
    TpRxInit(tpChannel, TP_RESULT_OK);
}


uint8_t CanTpManager::TpTransmit(uint8_t tpChannel, const uint8_t *pData, uint16_t dataLength)
{
    if (tpChannel >= TP_CHANNEL_COUNT){
         return 1;
    }

    if(tpTxState[tpChannel].TxState != TxStateIdle){

        return 2;
    }


    if (dataLength <= 7)
        tpTxState[tpChannel].TxState = TxStateTxSF;
    else
        tpTxState[tpChannel].TxState = TxStateTxFF;

    tpTxState[tpChannel].Timer = tpParamDefault[tpChannel].TpAsTimer;
    memcpy(tpTxCtrl[tpChannel].DataPtr, pData,dataLength);
    tpTxCtrl[tpChannel].DataIndex = 0;
    tpTxCtrl[tpChannel].DataLength = dataLength;
    tpTxState[tpChannel].queued = 1;

    TpTxStateTask(tpChannel);
    return 0;
}


uint8_t CanTpManager::TpTxPreCanTransmit(uint8_t tpChannel)
{
    const uint8_t* source = &tpTxCtrl[tpChannel].DataPtr[tpTxCtrl[tpChannel].DataIndex];
    memset(tpTxCanBuffer[tpChannel], 0, 8);
    uint8_t* dest = nullptr;
    uint8_t dataLength = 0;

    switch (tpTxState[tpChannel].TxState)
    {
    case TxStateTxSF:
        tpTxCanBuffer[tpChannel][0] = PCISingleFrame | (tpTxCtrl[tpChannel].DataLength & 0x0F);
        dest = &tpTxCanBuffer[tpChannel][1];
        dataLength = static_cast<uint8_t>(tpTxCtrl[tpChannel].DataLength & 0x0F);
        break;
    case TxStateTxFF:
        tpTxCanBuffer[tpChannel][0] = PCIFirstFrame | ((tpTxCtrl[tpChannel].DataLength & 0x0F00) >> 8);
        tpTxCanBuffer[tpChannel][1] = (tpTxCtrl[tpChannel].DataLength & 0x00FF);
        dest = &tpTxCanBuffer[tpChannel][2];
        dataLength = 6;
        break;
    case TxStateTxCF:
    case TxStateTxCFOver:
        tpTxCanBuffer[tpChannel][0] = PCIConsecutiveFrame | (tpTxCtrl[tpChannel].sn & 0x0F);
        dest = &tpTxCanBuffer[tpChannel][1];
        if (TxStateTxCF == tpTxState[tpChannel].TxState)
            dataLength = 7;
        else
            dataLength = tpTxCtrl[tpChannel].DataLength - tpTxCtrl[tpChannel].DataIndex;
        break;
    default:
        return 1;
    }

    tpTxCtrl[tpChannel].DataIndex += dataLength;
    memcpy(dest, source, dataLength);
    return 0;
}



/*这里需要调用lysyusbcsn发送函数*/
bool CanTpManager::canSendFrame(quint32 canId, const uint8_t* data, uint8_t len)
{
    QByteArray senddata;

    for(int i = 0; i < len; i++)
    {
        senddata.append(data[i]);
    }

    int ret = EditConfigDialog ::getInstance()->can_senddata(canId, senddata);

    if(ret == 0){
        return 1;
    }

    return 0;
}


uint8_t CanTpManager::TpTxStateTask(uint8_t tpChannel)
{
    if (tpTxState[tpChannel].retransmit)
    {
        tpTxState[tpChannel].retransmit = 0;
        if (!canSendFrame(m_physCanId, tpTxCanBuffer[tpChannel], 8))
            tpTxState[tpChannel].retransmit = 1;
    }
    else
    {
        if (tpTxState[tpChannel].queued && !m_txBusy[tpChannel])
        {
            m_txBusy[tpChannel] = true;
            tpTxState[tpChannel].queued = 0;

            if (0 == TpTxPreCanTransmit(tpChannel))
            {
                if (!canSendFrame(m_physCanId, tpTxCanBuffer[tpChannel], 8))
                    tpTxState[tpChannel].retransmit = 1;
            }
        }
    }
    return 0;
}


uint8_t CanTpManager::TpRxStateTask(uint8_t tpChannel)
{
    if (tpRxState[tpChannel].retransmit)
    {
        tpRxState[tpChannel].retransmit = 0;
        if (!canSendFrame(m_physCanId, tpRxCanFCBuffer[tpChannel], 8))
            tpRxState[tpChannel].retransmit = 1;
    }
    else
    {
        if (tpRxState[tpChannel].queued && !m_fcBusy[tpChannel])
        {
            m_fcBusy[tpChannel] = true;
            tpRxState[tpChannel].queued = 0;

            memset(tpRxCanFCBuffer[tpChannel], 0, 8);
            tpRxCanFCBuffer[tpChannel][0] = PCIFlowControl | tpRxCtrl[tpChannel].flowStatus;
            tpRxCanFCBuffer[tpChannel][1] = tpRxCtrl[tpChannel].BlockSize;
            tpRxCanFCBuffer[tpChannel][2] = tpRxCtrl[tpChannel].STMin;

            if (!canSendFrame(m_physCanId, tpRxCanFCBuffer[tpChannel], 8))
                tpRxState[tpChannel].retransmit = 1;
        }
    }
    return 0;
}





uint8_t CanTpManager::TpTxCFPrepare(uint8_t tpChannel)
{
    tpTxCtrl[tpChannel].sn++;
    if (tpTxCtrl[tpChannel].DataIndex + 7 >= tpTxCtrl[tpChannel].DataLength)
        tpTxState[tpChannel].TxState = TxStateTxCFOver;
    else
        tpTxState[tpChannel].TxState = TxStateTxCF;

    tpTxState[tpChannel].Timer = tpParamDefault[tpChannel].TpAsTimer;
    tpTxState[tpChannel].queued = 1;
    TpTxStateTask(tpChannel);
    return 0;
}

void CanTpManager::TpRxPCISFProcess(uint8_t tpChannel, const uint8_t *data)
{
    if (RxStateIdle != tpRxState[tpChannel].RxState)
        return;

    uint8_t sfLen = data[0] & 0x0F;
    if (sfLen == 0 || sfLen >7) return;

    m_rxPool[tpChannel].resize(sfLen);
    //tpRxCtrl[tpChannel].DataPtr = reinterpret_cast<uint8_t*>(m_rxPool[tpChannel].data());
    memcpy(tpRxCtrl[tpChannel].DataPtr, &data[1], sfLen);
    tpRxCtrl[tpChannel].DataLength = sfLen;

    //if (m_dataIndCb)
    //    m_dataIndCb(tpChannel, tpRxCtrl[tpChannel].DataPtr, sfLen);

    // 把uint8_t原始数据指针+长度转为QByteArray，发送信号
    QByteArray recvData((char*)tpRxCtrl[tpChannel].DataPtr, sfLen);


    QString payloadstring =  SYSCOMMONINTERFACE::ByteArrConvStr(recvData);

    LogInfo("cantp接收的单帧数据是[%s]",payloadstring.toUtf8().constData());

    emit tpDataReceived(tpChannel, recvData);

    TpRxInit(tpChannel, TP_RESULT_OK);
}

void CanTpManager::TpRxPCIFFProcess(uint8_t tpChannel, const uint8_t *data)
{
    if (RxStateIdle != tpRxState[tpChannel].RxState)
        return;

    uint16_t ffLen = TwoU8ToU16(data[0]&0x0F, data[1]);
    if (ffLen <7) return;

    tpRxCtrl[tpChannel].DataIndex =0;
    if (ffLen >=4096)
    {
        tpRxCtrl[tpChannel].flowStatus = FCOverflow;
    }
    else
    {
        tpRxCtrl[tpChannel].flowStatus = FCContinueToSend;
        m_rxPool[tpChannel].resize(ffLen);
        //tpRxCtrl[tpChannel].DataPtr = reinterpret_cast<uint8_t*>(m_rxPool[tpChannel].data());
        tpRxCtrl[tpChannel].DataLength = ffLen;
        memcpy(tpRxCtrl[tpChannel].DataPtr, &data[2],6);
        tpRxCtrl[tpChannel].DataIndex +=6;
        tpRxCtrl[tpChannel].sn =1;
    }

    tpRxCtrl[tpChannel].BlockSize = tpParamDefault[tpChannel].Bs;
    tpRxCtrl[tpChannel].STMin = tpParamDefault[tpChannel].STmin;

    tpRxState[tpChannel].RxState = RxStateWaitTxFC;
    tpRxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBrTimer;
    tpRxState[tpChannel].queued =1;
    TpRxStateTask(tpChannel);
}

void CanTpManager::TpRxPCICFProcess(uint8_t tpChannel, const uint8_t *data)
{
    if (RxStateWaitRxCF != tpRxState[tpChannel].RxState)
        return;

    uint8_t rxSn = data[0] &0x0F;
    if (rxSn == tpRxCtrl[tpChannel].sn)
    {
        memcpy(&tpRxCtrl[tpChannel].DataPtr[tpRxCtrl[tpChannel].DataIndex], &data[1],7);
        tpRxCtrl[tpChannel].DataIndex +=7;

        if (tpRxCtrl[tpChannel].DataIndex >= tpRxCtrl[tpChannel].DataLength)
        {
            //if(m_dataIndCb)
            //    m_dataIndCb(tpChannel, tpRxCtrl[tpChannel].DataPtr, tpRxCtrl[tpChannel].DataLength);

            QByteArray recvData((char*)tpRxCtrl[tpChannel].DataPtr, tpRxCtrl[tpChannel].DataLength);

            QString payloadstring =  SYSCOMMONINTERFACE::ByteArrConvStr(recvData);

            LogInfo("cantp接收的连续帧数据是[%s]",payloadstring.toUtf8().constData());

            emit tpDataReceived(tpChannel, recvData);

            TpRxInit(tpChannel, TP_RESULT_OK);
            return;
        }

        tpRxCtrl[tpChannel].sn++;
        if (tpRxCtrl[tpChannel].BlockSize >0)
            tpRxCtrl[tpChannel].BlockSize--;

        if (0 == tpRxCtrl[tpChannel].BlockSize && tpParamDefault[tpChannel].Bs !=0)
        {
            tpRxCtrl[tpChannel].flowStatus = FCContinueToSend;
            tpRxCtrl[tpChannel].BlockSize = tpParamDefault[tpChannel].Bs;
            tpRxCtrl[tpChannel].STMin = tpParamDefault[tpChannel].STmin;

            tpRxState[tpChannel].RxState = RxStateWaitTxFC;
            tpRxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBrTimer;
            tpRxState[tpChannel].queued =1;
            TpRxStateTask(tpChannel);
        }
        else
        {
            tpRxState[tpChannel].RxState = RxStateWaitRxCF;
            tpRxState[tpChannel].Timer = tpParamDefault[tpChannel].TpCrTimer;
        }
    }
    else
    {
        TpRxInit(tpChannel, TP_RESULT_WRONG_SN);
    }
}

void CanTpManager::TpRxPCIFCProcess(uint8_t tpChannel, const uint8_t *data)
{
    if (TxStateWaitRxFC != tpTxState[tpChannel].TxState)
        return;

    uint8_t fs = data[0] &0x0F;
    switch(fs)
    {
    case FCContinueToSend:
        tpTxCtrl[tpChannel].BlockSize = data[1];
        tpTxCtrl[tpChannel].STMin = data[2]+1;
        tpTxState[tpChannel].Timer = tpTxCtrl[tpChannel].STMin;
        tpTxState[tpChannel].TxState = TxStateWaitTxCF;
        tpTxCtrl[tpChannel].NoBSflag = (tpTxCtrl[tpChannel].BlockSize ==0) ?1:0;
        break;
    case FCWait:
        tpTxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBsTimer;
        tpTxState[tpChannel].TxState = TxStateWaitRxFC;
        break;
    case FCOverflow:
        TpTxInit(tpChannel, TP_RESULT_BUFFER_OVFLW);
        break;
    default:
        TpTxInit(tpChannel, TP_RESULT_INVALID_FS);
        break;
    }
}

/*和lyscanrecv信号绑定*/
void CanTpManager::solt_processCanRxFrame(quint32 id,QByteArray payload)
{

    if (payload.size() <1 || payload.size()>8) return;

    uint8_t buf[8] = {0};
    memcpy(buf, payload.data(), payload.size());
    uint8_t pci = buf[0] &0xF0;

    // 只处理物理寻址7E0→7E1，功能寻址7DF
    if (id == (m_physCanId))
    {
        switch(pci)
        {
        case PCISingleFrame: TpRxPCISFProcess(0, buf); break;
        case PCIFirstFrame:  TpRxPCIFFProcess(0, buf); break;
        case PCIConsecutiveFrame: TpRxPCICFProcess(0, buf); break;
        case PCIFlowControl: TpRxPCIFCProcess(0, buf); break;
        }
    }
    else if (id == m_funcCanId)
    {
        #if 0
        // 功能寻址仅SF
        if (pci == PCISingleFrame && RxStateIdle == tpRxState[0].RxState)
        {
            uint8_t sfLen = buf[0]&0x0F;
            if(sfLen>0 && sfLen<=7)
            {
                m_rxPool[0].resize(sfLen);
                memcpy(m_rxPool[0].data(), &buf[1], sfLen);
                if(m_dataIndCb)
                    m_dataIndCb(0, reinterpret_cast<uint8_t*>(m_rxPool[0].data()), sfLen);
                TpRxInit(0, TP_RESULT_OK);
            }
        }

        #endif
    }

    TpRxDrvTxOKConfirm();
    TpTxDrvTxOKConfirm();
}






void CanTpManager::timerTick()
{
    // 1ms节拍，递减所有定时器(原TpTimerTask)
    for(uint8_t ch=0; ch<TP_CHANNEL_COUNT; ch++)
    {
        if(tpTxState[ch].Timer >0) tpTxState[ch].Timer--;
        if(tpRxState[ch].Timer >0) tpRxState[ch].Timer--;

        // Tx状态机调度(原TpTxTask)
        if(tpTxState[ch].Timer ==0)
        {
            switch(tpTxState[ch].TxState)
            {
            case TxStateWaitRxFC:
                TpTxInit(ch, TP_RESULT_TIMEOUT_Bs); break;
            case TxStateWaitTxCF:
            case TxStateWaitTxCFOver:
                TpTxCFPrepare(ch); break;
            case TxStateTxSF:
            case TxStateTxFF:
            case TxStateTxCF:
            case TxStateTxCFOver:
                TpTxInit(ch, TP_RESULT_TIMEOUT_A); break;
            default: break;
            }
        }
        else
        {
            TpTxStateTask(ch);
        }

        // Rx状态机调度(原TpRxTask)
        if(tpRxState[ch].Timer ==0)
        {
            switch(tpRxState[ch].RxState)
            {
            case RxStateWaitTxFC:
                tpRxState[ch].Timer = tpParamDefault[ch].TpArTimer;
                tpRxState[ch].RxState = RxStateTxFC;
                tpRxState[ch].queued =1;
                TpRxStateTask(ch);
                break;
            case RxStateTxFC:
                TpRxInit(ch, TP_RESULT_TIMEOUT_A); break;
            case RxStateWaitRxCF:
                TpRxInit(ch, TP_RESULT_TIMEOUT_Cr); break;
            default: break;
            }
        }
        else
        {
            TpRxStateTask(ch);
        }
    }
}








void CanTpManager:: TpRxDrvTxOKConfirm()// reciver  txok i
{
   uint8_t tpChannel = 0;
    switch (tpRxState[tpChannel].RxState)
    {
    case RxStateTxFC://wait  FC  TX OVER  isr
        if (FCWait == tpRxCtrl[tpChannel].flowStatus )
        {
            tpRxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBrTimer;
            tpRxState[tpChannel].RxState = RxStateWaitTxFC;
        }
        else
        {
            tpRxState[tpChannel].Timer = tpParamDefault[tpChannel].TpCrTimer;
            tpRxState[tpChannel].RxState = RxStateWaitRxCF;
        }
        break;
    default:
        return;
    }
    m_fcBusy[tpChannel] = false;
}





void CanTpManager:: TpTxDrvTxOKConfirm()//sender  txok i
{

    uint8_t tpChannel = 0;

    switch (tpTxState[tpChannel].TxState)
    {
    case TxStateTxSF://wait  SF  TX OVER  isr
        TpTxInit(tpChannel, N_SEND_SUCCESS);
        break;
    case TxStateTxFF:
        tpTxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBsTimer;
        tpTxState[tpChannel].TxState = TxStateWaitRxFC;
        break;
    case TxStateTxCF:
        if (tpTxCtrl[tpChannel].NoBSflag == 0)
        {
            if (tpTxCtrl[tpChannel].BlockSize > 0)
            {
                tpTxCtrl[tpChannel].BlockSize--;
            }
            if (0u == tpTxCtrl[tpChannel].BlockSize )
            {
                tpTxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBsTimer;
                tpTxState[tpChannel].TxState = TxStateWaitRxFC;
            }
            else
            {
                tpTxState[tpChannel].Timer = tpTxCtrl[tpChannel].STMin;
                tpTxState[tpChannel].TxState = TxStateWaitTxCF;
            }
        }
        else
        {
            tpTxState[tpChannel].Timer = tpTxCtrl[tpChannel].STMin;
            tpTxState[tpChannel].TxState = TxStateWaitTxCF;
        }
        break;
    case  TxStateTxCFOver:
        TpTxInit(tpChannel, N_SEND_SUCCESS);
        break;
    default:
        return;
    }
    m_txBusy[tpChannel] = false;
}











