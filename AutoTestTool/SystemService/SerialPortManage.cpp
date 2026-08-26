#include "SystemService/SerialPortManage.h"
#include "SystemService/logutil.h"
#include "global.h"

#if SERIALPORTMANAGE_USE_METHOD == 1
SerialPortManage::SerialPortManage(QObject *parent) : QThread(parent)
{
#else

SerialPortManage::SerialPortManage(QObject *parent) : QObject(parent)
{
#endif


#if 0



    bool Connected = connect(pScanSerialPortTimer, &QTimer::timeout, this, &SerialPortManage::autoDetectPortFunction);

    if (!Connected) {
        LogInfo("Connect failed![%d]",Connected);
    } else{
        LogInfo("Connect sucess![%d]",Connected);
    }
#endif

    #if SERIALPORTMANAGE_USE_METHOD == 1

    #else
    pScanSerialPortTimer = new QTimer;

    bool Connected = connect(pScanSerialPortTimer, &QTimer::timeout, this, &SerialPortManage::slot_findusbdev);

    if (!Connected) {
        LogInfo("Connect failed![%d]",Connected);
    } else{
        LogInfo("Connect sucess![%d]",Connected);
    }
    //pScanSerialPortTimer->start(5);// 设置默认定时时长1000ms

   #endif






    /*初始化串口状态列表变量*/
    SerialPortStatelist << "DELETE" << "NOT_MATCH" << "DISCONNECT" << "CONNECTED";

    /*配置串口属性*/
    SerialPortConfig[ENM_AUTOTEST].portName = "DISCONNECT";  // Windows
    SerialPortConfig[ENM_AUTOTEST].baudRate = QSerialPort::Baud115200;
    SerialPortConfig[ENM_AUTOTEST].dataBits = QSerialPort::Data8;
    SerialPortConfig[ENM_AUTOTEST].stopBits = QSerialPort::OneStop;
    SerialPortConfig[ENM_AUTOTEST].parity = QSerialPort::NoParity;
    SerialPortConfig[ENM_AUTOTEST].flowControl = QSerialPort::NoFlowControl;
    SerialPortConfig[ENM_AUTOTEST].handshakeSendData = QByteArray::fromHex("BBCC021000700C");  // 温度查询命令
    SerialPortConfig[ENM_AUTOTEST].handshakeReplyData = QByteArray::fromHex("BBCC");   // 期望回复
    SerialPortConfig[ENM_AUTOTEST].handshakeTimeout = 2000;
    SerialPortConfig[ENM_AUTOTEST].retrytimes = 5;


    /*配置串口属性*/
    SerialPortConfig[ENM_PRESSTEST].portName = "DISCONNECT";  // Windows
    SerialPortConfig[ENM_PRESSTEST].baudRate = QSerialPort::Baud9600;
    SerialPortConfig[ENM_PRESSTEST].dataBits = QSerialPort::Data8;
    SerialPortConfig[ENM_PRESSTEST].stopBits = QSerialPort::OneStop;
    SerialPortConfig[ENM_PRESSTEST].parity = QSerialPort::NoParity;
    SerialPortConfig[ENM_PRESSTEST].flowControl = QSerialPort::NoFlowControl;
    SerialPortConfig[ENM_PRESSTEST].handshakeSendData = QByteArray::fromHex("3A303B");  // 温度查询命令
    SerialPortConfig[ENM_PRESSTEST].handshakeReplyData = QByteArray::fromHex("3A30");   // 期望回复
    SerialPortConfig[ENM_PRESSTEST].handshakeTimeout = 2000;
    SerialPortConfig[ENM_PRESSTEST].retrytimes = 5;



    //pSerialPort[0] = new QSerialPort ;
    #if SERIALPORTMANAGE_USE_METHOD == 1
        start();
    #else

    #endif



}

SerialPortManage::~SerialPortManage()
{



}

SerialPortManage*  SerialPortManage::GetInstance()
{
    static SerialPortManage* ins = nullptr;
    if(ins == nullptr){
        ins = new SerialPortManage;
    }
    return ins;
}

int SerialPortManage::GetDevConnectStatus( enum EnmSerialPortType type)
{

    if(SerialPortConfig[type].portName.contains("COM")){
        return 0;
    } else {
        return -1;
    }
}


int SerialPortManage::sendByteArr(enum EnmSerialPortType type,QByteArray& byteArr)
{
    return pSerialPort[type]->write(byteArr);

}

void SerialPortManage::slot_RecvAutoTestByteArr()
{
    SerialPortConfig[ENM_AUTOTEST].recvDataArr.append(pSerialPort[ENM_AUTOTEST]->readAll());
    emit SendRecvByteArr(ENM_AUTOTEST,SerialPortConfig[ENM_AUTOTEST].recvDataArr);
    SerialPortConfig[ENM_AUTOTEST].recvDataArr.clear();
}

void SerialPortManage::slot_RecvPressTestByteArr()
{
    SerialPortConfig[ENM_PRESSTEST].recvDataArr.append(pSerialPort[ENM_PRESSTEST]->readAll());
    emit SendRecvByteArr(ENM_PRESSTEST,SerialPortConfig[ENM_PRESSTEST].recvDataArr);
    SerialPortConfig[ENM_PRESSTEST].recvDataArr.clear();
}


int SerialPortManage::GetUnBindSerialport(int* port)
{
    int size  = sizeof(SerialPortConfig)/sizeof(struct SerialPortConfig);
    if(FindBindIdx < size){

        if(SerialPortConfig[FindBindIdx].portName == "DISCONNECT"){
            LogInfo("[%d] SerialPortConfig portName[%s]",FindBindIdx,SerialPortConfig[FindBindIdx].portName.toUtf8().constData());
            return FindBindIdx;
        } else {
            *port = FindBindIdx;
            FindBindIdx++;
            return -1;
        }

    } else {
        return -2;
       // LogInfo("Find SerialPortConfig size[%d] end",size);
    }



}
/*由*/
int SerialPortManage::SetBindSerialportName(int idx,QString state)
{
    int size  = sizeof(SerialPortConfig)/sizeof(struct SerialPortConfig);
    int i = 0;
    if(idx == -1){

        for( i = 0 ; i < size; i++){

            if(SerialPortConfig[i].portName == state){
               SerialPortConfig[i].portName = "DISCONNECT";
                if(i == 0){
                    disconnect(pSerialPort[i], &QSerialPort::readyRead, this, &SerialPortManage::slot_RecvAutoTestByteArr);
                } else if(i == 1){
                    disconnect(pSerialPort[i], &QSerialPort::readyRead, this, &SerialPortManage::slot_RecvPressTestByteArr);
                }

               pSerialPort[i]->close();
               LogInfo("[%d] SerialPortConfigport Unbind to state[%s]",i,SerialPortConfig[i].portName);

               break;
            }

            if(i == size) {
                LogInfo("[%s] port Never UnConnect",state.toUtf8().constData());
            }

        }
    } else {
        SerialPortConfig[idx].portName = state;
        //LogInfo("[%s] port ",state.toUtf8().constData());
        LogInfo("SerialPortConfigport [%d] bind to state [%s]",idx,SerialPortConfig[idx].portName.toUtf8().constData());

    }

    return 0;
}


QString SerialPortManage::GetDisConnectSerialport(int* com)
{
    QString key,val,ret;
    int size = SerialPorthashState.size();
    if(FindDisConnectIdx < size){

        QList<QString> allKeys = SerialPorthashState.keys();      // 获取所有键
        QList<QString> allValues = SerialPorthashState.values();  // 获取所有值
        key = allKeys.at(FindDisConnectIdx);
        val = allValues.at(FindDisConnectIdx);
        LogInfo("port[%s]state[%s]",key.toUtf8().constData(),val.toUtf8().constData());

        if(val == "DISCONNECT"){
            *com = FindDisConnectIdx;
            return key;
        } else {
            *com = FindDisConnectIdx;
            FindDisConnectIdx++;
            return nullptr;
        }

    } else{
        //LogInfo("Find SerialPorthashStates size[%d]end",size);
        *com = -2;
        return nullptr;
    }

}



void SerialPortManage::autoDetectPortFunction()
{

    QStringList  addStringList;
    QStringList  removeStringList;

    QString  hashval;
    QString  hashval1;

   // QSerialPort *testPort = new QSerialPort;

   // testPort->setBaudRate(QSerialPort::Baud115200);
   // testPort->setDataBits(QSerialPort::Data8);
    //testPort->setStopBits(QSerialPort::OneStop);
    //testPort->setParity(QSerialPort::NoParity);

     //if (testPort->open(QIODevice::ReadWrite)) {
        //testPort->
     //} else {

     //}

    //QStringList newPortStringList;
    //const auto infos = QSerialPortInfo::availablePorts();
    //for (const QSerialPortInfo &info : infos) {
    //    newPortStringList += info.portName();

   // }

    QStringList newPortStringList;
    const auto infos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : infos) {
        newPortStringList += info.portName();
        //LogInfo("[%s]",info.portName().toUtf8().constData());

    }
# if 1
    if(curPortStringList.size() != 0){

        if(curPortStringList.size() > newPortStringList.size()){
            /*删除列表*/
            removeStringList =  SYSCOMMONINTERFACE::compareAndGetDifferences(1,newPortStringList,curPortStringList);
            foreach (const QString &port, removeStringList) {
                SYSCOMMONINTERFACE::setHashValue(&SerialPorthashState,port,SerialPortStatelist.at(0));
                hashval = SYSCOMMONINTERFACE::getHashValue(&SerialPorthashState,port);
                LogInfo("port[%s]state[%s]",port.toUtf8().constData(),hashval.toUtf8().constData());
                SetBindSerialportName(-1,port);
                FindBindIdx = 0;
                FindDisConnectIdx = 0;
            }



        } else if(curPortStringList.size() < newPortStringList.size()){
            /*新增列表*/
            addStringList = SYSCOMMONINTERFACE::compareAndGetDifferences(0,newPortStringList,curPortStringList);
            foreach (const QString &port, addStringList) {
                SYSCOMMONINTERFACE::setHashValue(&SerialPorthashState,port,SerialPortStatelist.at(2));
                hashval = SYSCOMMONINTERFACE::getHashValue(&SerialPorthashState,port);
                LogInfo("port[%s]state[%s]",port.toUtf8().constData(),hashval.toUtf8().constData());
                FindBindIdx = 0;
                FindDisConnectIdx = 0;
            }

        }

    } else {
        /*新增列表*/
        addStringList = SYSCOMMONINTERFACE::compareAndGetDifferences(0,newPortStringList,curPortStringList);
        foreach (const QString &port, curPortStringList) {
            SYSCOMMONINTERFACE::setHashValue(&SerialPorthashState,port,SerialPortStatelist.at(2));
            hashval = SYSCOMMONINTERFACE::getHashValue(&SerialPorthashState,port);
            LogInfo("port[%s]state[%s]",port.toUtf8().constData(),hashval.toUtf8().constData());
            FindBindIdx = 0;
            FindDisConnectIdx = 0;
        }

    }

    #endif

}



#if SERIALPORTMANAGE_USE_METHOD == 1
void SerialPortManage::run()
{
    qint64 bytesWritten ;
    QByteArray readall;
    static QString targetPort;
    static QString LasttargetPort;
    static int com = 0;
    static int retrycnt = 0;
    int connectcom;
    while(1) {
        msleep(50);
        autoDetectPortFunction();

        switch(ScanSeriportStep){

        case ENM_GET_DISCONNECT_SERIPORT:

            targetPort.clear();
            targetPort = GetDisConnectSerialport(&connectcom);
            if(targetPort == nullptr){

                if(LasttargetPort != nullptr){
                    LasttargetPort.clear();
                    LasttargetPort = targetPort;
                    LogInfo("Not com PreConnect");
                }
                if(connectcom == -2){
                    //LogInfo("all com Loop done");
                } else {
                    QList<QString> allKeys = SerialPorthashState.keys();      // 获取所有键
                    QList<QString> allValues = SerialPorthashState.values();  // 获取所有值
                    QString key = allKeys.at(connectcom);
                    QString val = allValues.at(connectcom);
                    LogInfo("com[%s]state[%s]",key.toUtf8().constData(),val.toUtf8().constData());
                }

            }else {
                LasttargetPort.clear();
                LasttargetPort = targetPort;
                LogInfo("Start PreConnect[%s] ",targetPort.toUtf8().constData());
                ScanSeriportStep = ENM_GET_UNBIND_SERIPORT;

            }



            break;

        case ENM_GET_UNBIND_SERIPORT:
            com = -1;
            com = GetUnBindSerialport(&connectcom);
            //LogInfo("Pre Open[%d]Port",com);
            if(com >= 0){
                /*创建串口对象*/
                if(pSerialPort[com] == nullptr){
                    //pSerialPort[com] = new QSerialPort(this) ;
                    pSerialPort[com] = new QSerialPort;
                    //LogInfo("Pre Open[%p]Addr",pSerialPort[com]);
                }
                if( pSerialPort[com] != nullptr){

                    pSerialPort[com]->setPortName(targetPort);
                    pSerialPort[com]->setBaudRate(SerialPortConfig[com].baudRate);

                    pSerialPort[com]->setDataBits(SerialPortConfig[com].dataBits);
                    pSerialPort[com]->setParity(SerialPortConfig[com].parity);
                    pSerialPort[com]->setStopBits(SerialPortConfig[com].stopBits);
                    pSerialPort[com]->setFlowControl(SerialPortConfig[com].flowControl);

                    if (pSerialPort[com]->open(QIODevice::ReadWrite)) {
                         LogInfo("Open[%d]Port Sucess",com);
                        ScanSeriportStep = ENM_WRITE_CMD;
                    } else {
                         LogInfo("Open[%d]Port failed",com);
                         ScanSeriportStep = ENM_WRITE_CMD;
                         QString errorMsg = pSerialPort[com]->errorString();
                         QSerialPort::SerialPortError errorCode = pSerialPort[com]->error();

                         LogInfo("Open[%d]Port failed. Error: %s, Code: %d",
                                 com,
                                 errorMsg.toUtf8().constData(),
                                 static_cast<int>(errorCode));

                         // 打印更多调试信息
                         LogInfo("Port name: %s", pSerialPort[com]->portName().toUtf8().constData());
                         LogInfo("Is open before attempt: %d", pSerialPort[com]->isOpen());
                    }


                }
            } else {

                if(com == -1){
                    LogInfo("[%d] SerialPortConfig portName[%s] Connected",connectcom,SerialPortConfig[connectcom].portName.toUtf8().constData());
                } else if(com == -2){

                    ScanSeriportStep = ENM_GET_DISCONNECT_SERIPORT;
                    FindBindIdx = 0;
                    FindDisConnectIdx++;
                    LogInfo(" SerialPortConfig All Port Loop Done");
                }

            }

            break;

        case ENM_WRITE_CMD:

            qDebug() << "name:" << targetPort;
            qDebug() << "  BaudRate:" << pSerialPort[com]->baudRate();
            qDebug() << "  DataBits:" << pSerialPort[com]->dataBits();
            qDebug() << "  Parity:" << pSerialPort[com]->parity();
            qDebug() << "  StopBits:" << pSerialPort[com]->stopBits();
            qDebug() << "  FlowControl:" << pSerialPort[com]->flowControl();

             bytesWritten = pSerialPort[com]->write(SerialPortConfig[com].handshakeSendData);
            if (bytesWritten == -1) {
                LogInfo("Port write test failed");
                ScanSeriportStep = ENM_WITE_RESPONSE;
                //return false;
            } else {

                // 4. 等待数据实际发送
# if 1
                if (pSerialPort[com]->waitForBytesWritten(1000)) {
                    qDebug() << "data prepare uartdatabufer";
                } else {
                    qDebug() << "等待发送超时:" << pSerialPort[com]->errorString();
                }
# endif
                // 5. 强制刷新
                pSerialPort[com]->flush();

                // 6. 延迟一段时间，确保数据发送完成
//                QThread::msleep(100);


                 ScanSeriportStep = ENM_WITE_RESPONSE;
                 LogInfo("SerialPortConfig [%d] baud [%d] write %s Sucess",com,SerialPortConfig[com].baudRate, ByteArrConvStr(SerialPortConfig[com].handshakeSendData).toUtf8().constData());
            }

        break;

         case ENM_WITE_RESPONSE:
             readall.clear();

             readall = pSerialPort[com]->readAll();
             LogInfo("Response data [%s]",ByteArrConvStr(readall).toUtf8().constData());
             if(readall.contains(SerialPortConfig[com].handshakeReplyData)){
                 LogInfo("SerialPortConfig [%d] read test sucess",com);
                 ScanSeriportStep = ENM_GET_DISCONNECT_SERIPORT;
                 FindBindIdx++;
                 FindDisConnectIdx++;
                 SetBindSerialportName(com,targetPort);


             } else {
                 LogInfo("SerialPortConfig [%d] read test failed",com);;

                 if(retrycnt++>= SerialPortConfig[com].retrytimes){
                     retrycnt = 0;
                     pSerialPort[com]->close();

                     FindBindIdx++;
                     ScanSeriportStep = ENM_GET_UNBIND_SERIPORT;
                 } else {
                     ScanSeriportStep = ENM_WRITE_CMD;
                 }

             }

         break;






        }


        //LogInfo("run");
    }

}
#else

void SerialPortManage::StartAdAptCom(void)
{

    ScanSeriportStep   = ENM_GET_DISCONNECT_SERIPORT;
}


void SerialPortManage::slot_findusbdev(void)
{

    bool Connected ;
    qint64 bytesWritten ;
    QByteArray readall;
    static QString targetPort;
    static QString LasttargetPort;
    static int com = 0;
    static int retrycnt = 0;
    int connectcom;

        autoDetectPortFunction();

        switch(ScanSeriportStep){

        case ENM_GET_DISCONNECT_SERIPORT:

            targetPort.clear();
            targetPort = GetDisConnectSerialport(&connectcom);
            if(targetPort == nullptr){

                if(LasttargetPort != nullptr){
                    LasttargetPort.clear();
                    LasttargetPort = targetPort;
                    LogInfo("Not com PreConnect");
                }
                if(connectcom == -2){
                    //LogInfo("all com Loop done");
                } else {
                    QList<QString> allKeys = SerialPorthashState.keys();      // 获取所有键
                    QList<QString> allValues = SerialPorthashState.values();  // 获取所有值
                    QString key = allKeys.at(connectcom);
                    QString val = allValues.at(connectcom);
                    LogInfo("com[%s]state[%s]",key.toUtf8().constData(),val.toUtf8().constData());
                }

            }else {
                LasttargetPort.clear();
                LasttargetPort = targetPort;
                LogInfo("Start PreConnect[%s] ",targetPort.toUtf8().constData());
                ScanSeriportStep = ENM_GET_UNBIND_SERIPORT;

            }



            break;

        case ENM_GET_UNBIND_SERIPORT:
            com = -1;
            com = GetUnBindSerialport(&connectcom);
            //LogInfo("Pre Open[%d]Port",com);
            if(com >= 0){
                /*创建串口对象*/
                if(pSerialPort[com] == nullptr){
                    pSerialPort[com] = new QSerialPort(this) ;
                    //pSerialPort[com] = new QSerialPort;
                    //LogInfo("Pre Open[%p]Addr",pSerialPort[com]);
                }
                if( pSerialPort[com] != nullptr){

                    pSerialPort[com]->setPortName(targetPort);
                    pSerialPort[com]->setBaudRate(SerialPortConfig[com].baudRate);

                    pSerialPort[com]->setDataBits(SerialPortConfig[com].dataBits);
                    pSerialPort[com]->setParity(SerialPortConfig[com].parity);
                    pSerialPort[com]->setStopBits(SerialPortConfig[com].stopBits);
                    pSerialPort[com]->setFlowControl(SerialPortConfig[com].flowControl);

                    if (pSerialPort[com]->open(QIODevice::ReadWrite)) {
                        LogInfo("Open[%d]Port Sucess",com);
                        ScanSeriportStep = ENM_WRITE_CMD;
                    } else {
                        LogInfo("Open[%d]Port failed",com);
                        ScanSeriportStep = ENM_WRITE_CMD;
                        QString errorMsg = pSerialPort[com]->errorString();
                        QSerialPort::SerialPortError errorCode = pSerialPort[com]->error();

                        LogInfo("Open[%d]Port failed. Error: %s, Code: %d",
                                com,
                                errorMsg.toUtf8().constData(),
                                static_cast<int>(errorCode));

                        // 打印更多调试信息
                        LogInfo("Port name: %s", pSerialPort[com]->portName().toUtf8().constData());
                        LogInfo("Is open before attempt: %d", pSerialPort[com]->isOpen());
                    }


                }
            } else {

                if(com == -1){
                    LogInfo("[%d] SerialPortConfig portName[%s] Connected",connectcom,SerialPortConfig[connectcom].portName.toUtf8().constData());
                } else if(com == -2){

                    ScanSeriportStep = ENM_GET_DISCONNECT_SERIPORT;
                    FindBindIdx = 0;
                    FindDisConnectIdx++;
                    LogInfo(" SerialPortConfig All Port Loop Done");
                }

            }

            break;

        case ENM_WRITE_CMD:

            qDebug() << "name:" << targetPort;
            qDebug() << "  BaudRate:" << pSerialPort[com]->baudRate();
            qDebug() << "  DataBits:" << pSerialPort[com]->dataBits();
            qDebug() << "  Parity:" << pSerialPort[com]->parity();
            qDebug() << "  StopBits:" << pSerialPort[com]->stopBits();
            qDebug() << "  FlowControl:" << pSerialPort[com]->flowControl();

            bytesWritten = pSerialPort[com]->write(SerialPortConfig[com].handshakeSendData);
            if (bytesWritten == -1) {
                LogInfo("Port write test failed");
                ScanSeriportStep = ENM_WITE_RESPONSE;
                //return false;
            } else {

                    // 4. 等待数据实际发送
# if 0
                if (pSerialPort[com]->waitForBytesWritten(1000)) {
                    qDebug() << "data prepare uartdatabufer";
                } else {
                    qDebug() << "等待发送超时:" << pSerialPort[com]->errorString();
                }

    // 5. 强制刷新
                pSerialPort[com]->flush();

                // 6. 延迟一段时间，确保数据发送完成
                //
# endif

                ScanSeriportStep = ENM_WITE_RESPONSE;
                LogInfo("SerialPortConfig [%d] baud [%d] write %s Sucess",com,SerialPortConfig[com].baudRate, SYSCOMMONINTERFACE::ByteArrConvStr(SerialPortConfig[com].handshakeSendData).toUtf8().constData());
            }

            break;

        case ENM_WITE_RESPONSE:

            //QThread::msleep(100);
            readall.clear();

            readall = pSerialPort[com]->readAll();
            LogInfo("Response data [%s]",SYSCOMMONINTERFACE::ByteArrConvStr(readall).toUtf8().constData());
            if(readall.contains(SerialPortConfig[com].handshakeReplyData)){
                LogInfo("SerialPortConfig [%d] read test sucess",com);

                SetBindSerialportName(com,targetPort);
                if(FindBindIdx == 0){
                    Connected = connect(pSerialPort[com], &QSerialPort::readyRead, this, &SerialPortManage::slot_RecvAutoTestByteArr);
                    if(Connected){
                        LogInfo("Connect slot_RecvAutoTestByteArr Sucess");
                    } else {
                        LogInfo("Connect slot_RecvAutoTestByteArr failed");
                    }
                } else if(FindBindIdx == 1){
                    Connected = connect(pSerialPort[com], &QSerialPort::readyRead, this, &SerialPortManage::slot_RecvPressTestByteArr);
                    if(Connected){
                        LogInfo("Connect slot_RecvAutoTestByteArr Sucess");
                    } else {
                        LogInfo("Connect slot_RecvAutoTestByteArr failed");
                    }
                }


                ScanSeriportStep = ENM_GET_DISCONNECT_SERIPORT;
                FindBindIdx++;
                FindDisConnectIdx++;
            } else {
                LogInfo("SerialPortConfig [%d] read test failed",com);;

                if(retrycnt++>= SerialPortConfig[com].retrytimes){
                    retrycnt = 0;
                    pSerialPort[com]->close();

                    FindBindIdx++;
                    ScanSeriportStep = ENM_GET_UNBIND_SERIPORT;
                } else {
                    ScanSeriportStep = ENM_WRITE_CMD;
                }

            }

            break;






        }


        //LogInfo("run");


}


#endif


