#include "SystemService/CustomBlueTooth.h "
#include "SystemService/logutil.h"
#include "mainwindow.h"

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :创建蓝牙对象
Call By         :
|******************************************************************************/
CustomBlueTooth::CustomBlueTooth(QObject *parent) :
    QObject(parent),
    m_attMtu(23),
    m_chunkActive(false),
    m_chunkOffset(0),
    m_chunkSize(20)
{
    m_agent = new QBluetoothDeviceDiscoveryAgent(this);



    /*m_agent对象找到蓝牙设备信息通过CustomBlueTooth对象的槽函数发送SignaldeviceDiscovered信号*/
    connect(m_agent, SIGNAL(deviceDiscovered(QBluetoothDeviceInfo)), this, SLOT(SlotDeviceDiscovered(QBluetoothDeviceInfo)));
    connect(m_agent, SIGNAL(error(QBluetoothDeviceDiscoveryAgent::Error)), this, SLOT(SlotError(QBluetoothDeviceDiscoveryAgent::Error)));
    connect(m_agent, SIGNAL(finished()), this, SLOT(SlotFinished()));
    connect(m_agent, SIGNAL(canceled()), this, SLOT(SlotCanceled()));


    //MainWindow::GetInstance()->AppendTextEditMessage(MainWindow::GetInstance()->FormatOutputMessage(1, QStringLiteral("开始查询UUID对应的特征值")));
}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :销毁蓝牙对象
Call By         :
|******************************************************************************/
CustomBlueTooth::~CustomBlueTooth()
{

}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :
Call By         :
|******************************************************************************/
CustomBlueTooth*  CustomBlueTooth::GetInstance()
{
    static CustomBlueTooth* ins = nullptr;
    if(ins == nullptr){
        ins = new CustomBlueTooth;
    }
    return ins;
}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :开始扫描周边蓝牙信息
Call By         :
|******************************************************************************/


void CustomBlueTooth::startScanDevic(uint32_t timeOut)
{
    if(m_agent)
    {
        m_agent->setLowEnergyDiscoveryTimeout(timeOut);

        //m_agent->stop();
        m_agent->start();

        if(m_agent->isActive())
        {
             emit SignallogLineEditMessage(QStringLiteral("开始扫描周边蓝牙信息"));
            
        }
        LogInfo("%s",QStringLiteral("开始扫描周边蓝牙信息"));
    }



}
//
void CustomBlueTooth::stopScanDevice()
{
    if(m_agent)
    {

        m_agent->stop();


    }
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备扫描结束
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotDeviceDiscovered(const QBluetoothDeviceInfo &info)
{
    emit SignaldeviceDiscovered(info);
    QString str = info.address().toString() + " - " + info.name();
    //LogInfo("%s",str.toUtf8().constData());
}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :错误
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotError(QBluetoothDeviceDiscoveryAgent::Error err)
{
    QString str;
    str = QString("Agent Error(%1):").arg(err);
    str += m_agent->errorString();
    //LogInfo("%s",str.toUtf8().toStdString());
    emit SignaldeviceDiscoveredError(str);

}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :扫描结束
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotFinished()
{
    emit SignalFinishedDiscovered();
    //LogInfo("Agent scan finished");
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :扫描取消
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotCanceled()
{
    emit SignalCanceledDiscovered();
    //LogInfo("Agent scan canceled");
}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :开始连接目标蓝牙
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotConnectDevice(QBluetoothDeviceInfo info)
{
# if 1
   // if(gm_controller)
   // {
    //    gm_controller->disconnectFromDevice();

   //     delete gm_controller;

   //     gm_controller = NULL;
   // }

    gm_controller = QLowEnergyController::createCentral(info);


    connect(gm_controller, SIGNAL(connected()), this, SLOT(SlotConnected()));
    connect(gm_controller, SIGNAL(disconnected()), this, SLOT(SlotDisconnected()));
    connect(gm_controller, SIGNAL(stateChanged(QLowEnergyController::ControllerState)), this, SLOT(SlotStateChanged(QLowEnergyController::ControllerState)));
    connect(gm_controller, SIGNAL(error(QLowEnergyController::Error)), this, SLOT(SlotConnError(QLowEnergyController::Error)));

    connect(gm_controller, SIGNAL(serviceDiscovered(QBluetoothUuid)), this, SLOT(SlotServiceDiscovered(QBluetoothUuid)));
    connect(gm_controller, SIGNAL(discoveryFinished()), this, SLOT(SoltDiscoveryFinished()));
    connect(gm_controller, SIGNAL(connectionUpdated(QLowEnergyConnectionParameters)), this, SLOT(SlotConnectionUpdated(QLowEnergyConnectionParameters)));
    m_attMtu = 23;

    gm_controller->connectToDevice();

        #endif


}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备连接成功
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotConnected()
{
    if(gm_controller)
    {
        //gm_controller->discoverServices();
        QTimer::singleShot(1000, this, [this](){
            gm_controller->discoverServices();
        });
        emit SignalDevConnected();
        //LogInfo("device connected");
    }
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备断连
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotDisconnected()
{
    //delete gm_controller;
     gm_controller->deleteLater();
    delete m_service;
    //LogInfo("device disconnected");
    emit SignalDevDisConnected();
}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotStateChanged(QLowEnergyController::ControllerState state)
{
    const QString stateString[] = {
        "UnconnectedState",
        "ConnectingState",
        "ConnectedStatez",
        "DiscoveringState",
        "DiscoveredState",
        "ClosingState",
        "AdvertisingState",
    };

    if(state < stateString->size())
    {
        //LogInfo("%s",stateString[state].toUtf8().constData());
        emit SignalDevConnStateChange(stateString[state]);
    }
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotConnError(QLowEnergyController::Error newError)
{
    if(gm_controller)
    {
        QString str;

        str = QString("Controller Error(%1):").arg(newError);
        str += gm_controller->errorString();
        //LogInfo("SlotConnError");
        emit SignalDevConnError(str);

    }
}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotServiceDiscovered(QBluetoothUuid serviceUUID)
{

    emit SignalserviceDiscovered(serviceUUID);
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
void CustomBlueTooth::SoltDiscoveryFinished()
{
    //LogInfo("service discovery finished");
    emit SignalDiscoveryFinished();
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/

void CustomBlueTooth::SlotConnectionUpdated(const QLowEnergyConnectionParameters &parameters)
{
    //LogInfo("controller connect updated");
    emit SiganlConnectionUpdated(parameters);
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
QLowEnergyService * CustomBlueTooth::CreateBlueService(QBluetoothUuid serviceUUID)
{
    if(gm_controller)
    {
        return gm_controller->createServiceObject(serviceUUID);
    }
    else
    {
        return NULL;
    }
}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
void CustomBlueTooth::ConnectService(QLowEnergyService * service)
{
    m_service = service;
    if(m_service)
    {
        if(m_service->state() == QLowEnergyService::ServiceDiscovered)
        {
            SlotServiceStateChanged(QLowEnergyService::ServiceDiscovered);
        }
        else
        {
            connect(m_service, SIGNAL(stateChanged(QLowEnergyService::ServiceState)), this, SLOT(SlotServiceStateChanged(QLowEnergyService::ServiceState)));
            connect(m_service, SIGNAL(characteristicChanged(QLowEnergyCharacteristic, QByteArray)), this, SLOT(SlotCharacteristicChanged(QLowEnergyCharacteristic, QByteArray)));
            connect(m_service, SIGNAL(characteristicRead(QLowEnergyCharacteristic, QByteArray)), this, SLOT(SlotCharacteristicRead(QLowEnergyCharacteristic, QByteArray)));
            connect(m_service, SIGNAL(characteristicWritten(QLowEnergyCharacteristic, QByteArray)), this, SLOT(SlotCharacteristicWritten(QLowEnergyCharacteristic, QByteArray)));
            //connect(m_service, SIGNAL(descriptorRead(QLowEnergyCharacteristic, QByteArray)), this, SLOT(SlotDescriptorRead(QLowEnergyCharacteristic, QByteArray)));
           // connect(m_service, SIGNAL(descriptorWritten(QLowEnergyCharacteristic, QByteArray)), this, SLOT(SlotDescriptorWritten(QLowEnergyCharacteristic, QByteArray)));
            connect(m_service, SIGNAL(error(QLowEnergyService::ServiceError)), this, SLOT(SlotServiceError(QLowEnergyService::ServiceError)));

            m_service->discoverDetails();
        }
    }
}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotServiceStateChanged(QLowEnergyService::ServiceState newState)
{
    if(m_service)
    {
        switch(newState)
        {
        case QLowEnergyService::DiscoveringServices:
        {
            //LogInfo("Discovering services...");
        }
        break;

        case QLowEnergyService::DiscoveryRequired:
        {
            //LogInfo("require discover services...");
        }
        break;

        case QLowEnergyService::ServiceDiscovered:
        {

            //LogInfo("Discovered services");
            QList<QLowEnergyCharacteristic> characteristics = m_service->characteristics();

            foreach(QLowEnergyCharacteristic ch, characteristics)
            {
                emit SignaldiscoveryCharacteristic(ch);
            }
        }
        break;

        default:
            break;
        }
    }
}


/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotCharacteristicChanged(const QLowEnergyCharacteristic &info, const QByteArray &value)
{
    //QString ch = info.uuid().toString() + " - Characteristic Changed:" + QString(value);
    //LogInfo("%s",ch.toUtf8().constData());

    const char *p = value.constData();
    for (int i = 0; i < value.size(); ++i) {
        quint8 srcAddr = static_cast<quint8>(value.at(i));
        //LogInfo("%0x",srcAddr);
    }
    //LogInfo("%d",value.size());
    emit SignalCharacteristicChanged(value);
    //SendMessage(ch);
}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotCharacteristicRead(const QLowEnergyCharacteristic &info, const QByteArray &value)
{
    QString ch = info.uuid().toString() + " - Characteristic read:" + QString(value);
    emit SignalCharacteristicRead(info,value);
   // SendMessage(ch);
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/

void CustomBlueTooth::SlotCharacteristicWritten(const QLowEnergyCharacteristic &info, const QByteArray &value)
{
    Q_UNUSED(info);
    emit SignalCharacteristicWritten(value);

    if (m_chunkActive) {
        if (m_chunkOffset >= m_chunkData.size()) {
            m_chunkActive = false;
            m_chunkData.clear();
            m_chunkChar = QLowEnergyCharacteristic();
        } else {
            writeNextChunk();
        }
    }
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/


void CustomBlueTooth::SlotDescriptorRead(const QLowEnergyDescriptor &info, const QByteArray &value)
{
    QString ch = info.uuid().toString() + " - descriptor read:" + QString(value);
    emit SignalDescriptorRead(info,value);
    //SendMessage(ch);
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/

void CustomBlueTooth::SlotDescriptorWritten(const QLowEnergyDescriptor &info, const QByteArray &value)
{
    QString ch = info.uuid().toString() + " - descriptor written:" + QString(value);
    emit SignalDescriptorWritten(info,value);
   // SendMessage(ch);
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
void CustomBlueTooth::SlotServiceError(QLowEnergyService::ServiceError error)
{

    m_chunkActive = false;
    m_chunkData.clear();

    const QString ServiceError[] {
        "NoError",
        "OperationError",
        "CharacteristicWriteError",
        "DescriptorWriteError",
        "UnknownError",
        "CharacteristicReadError",
        "DescriptorReadError"
    };

    if(error < ServiceError->size())
    {
        QString str;

        str = QString("service Error(%1):").arg(error);
        str += ServiceError[error];
        emit SignalServiceError(str);
        //SendMessage(str);
    }
}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
void CustomBlueTooth::OpenNotify(QLowEnergyCharacteristic ch, bool flag)
{
    if(m_service)
    {
        if(ch.isValid())
        {
            if(ch.properties() & QLowEnergyCharacteristic::Notify)
            {
                QLowEnergyDescriptor d = ch.descriptor(QBluetoothUuid::ClientCharacteristicConfiguration);
                if(d.isValid())
                {
                    if(true == flag)
                    {
                        m_service->writeDescriptor(d, QByteArray::fromHex("0100"));
                    }
                    else
                    {
                        m_service->writeDescriptor(d, QByteArray::fromHex("0000"));
                    }
                }
            }
        }
    }
}

/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
void CustomBlueTooth::ReadCharacteristic(QLowEnergyCharacteristic ch)
{
    if(m_service)
    {
        if(ch.isValid())
        {
            if(ch.properties() & QLowEnergyCharacteristic::Read)
            {
                m_service->readCharacteristic(ch);
            }
        }
    }
}
/*******************************************************************************
Name            :
Parameters(in)  :
Parameters(out) :
Return value    :
Description     :设备状态改变
Call By         :
|******************************************************************************/
void CustomBlueTooth::WriteCharacteristic(QLowEnergyCharacteristic ch, QByteArray arr)
{
    WriteCharacteristic(ch, arr, false);
}

void CustomBlueTooth::WriteCharacteristic(QLowEnergyCharacteristic ch, QByteArray arr, bool preferNoResponse)
{
    if (m_service == nullptr || !ch.isValid() || arr.isEmpty()) {
        return;
    }

    const bool canWrite = ch.properties() & QLowEnergyCharacteristic::Write;
    const bool canWriteNoResp = ch.properties() & QLowEnergyCharacteristic::WriteNoResponse;
    const bool canWriteSigned = ch.properties() & QLowEnergyCharacteristic::WriteSigned;

    // WriteWithoutResponse 单包上限 = ATT_MTU-3；超限会触发主机断连，从机也可能因残包复位
    const int maxNoRespPayload = qMax(20, m_attMtu - 3);
    const bool useNoResp = preferNoResponse && canWriteNoResp && (arr.size() <= maxNoRespPayload);

    if (useNoResp) {
        m_service->writeCharacteristic(ch, arr, QLowEnergyService::WriteWithoutResponse);
        return;
    }

    if (canWrite) {
        // 大包走带应答写；Windows 栈可走长写(Prepare Write)，与 L30 OTA 一致
        m_service->writeCharacteristic(ch, arr, QLowEnergyService::WriteWithResponse);
    } else if (canWriteNoResp) {
        if (arr.size() > maxNoRespPayload) {
            return;
        }
        m_service->writeCharacteristic(ch, arr, QLowEnergyService::WriteWithoutResponse);
    } else if (canWriteSigned) {
        m_service->writeCharacteristic(ch, arr, QLowEnergyService::WriteSigned);
    }
}





void CustomBlueTooth::writeNextChunk()
{
    if (!m_chunkActive || m_service == nullptr || !m_chunkChar.isValid()) {
        m_chunkActive = false;
        m_chunkData.clear();
        return;
    }

    const int remaining = m_chunkData.size() - m_chunkOffset;
    if (remaining <= 0) {
        return;
    }

    const int n = qMin(remaining, m_chunkSize);
    const QByteArray piece = m_chunkData.mid(m_chunkOffset, n);
    m_chunkOffset += n;

    const bool canWrite = m_chunkChar.properties() & QLowEnergyCharacteristic::Write;
    if (canWrite) {
        m_service->writeCharacteristic(m_chunkChar, piece, QLowEnergyService::WriteWithResponse);
    } else {
        m_chunkActive = false;
        m_chunkData.clear();
    }
}

void CustomBlueTooth::WriteCharacteristicChunked(QLowEnergyCharacteristic ch, QByteArray arr, int chunkSize)
{
    if (m_service == nullptr || !ch.isValid() || arr.isEmpty()) {
        return;
    }
    if (chunkSize <= 0) {
        chunkSize = qMax(20, m_attMtu - 3);
    }
    if (arr.size() <= chunkSize) {
        WriteCharacteristic(ch, arr, false);
        return;
    }

    m_chunkActive = true;
    m_chunkChar = ch;
    m_chunkData = arr;
    m_chunkOffset = 0;
    m_chunkSize = chunkSize;
    writeNextChunk();
}


void CustomBlueTooth::deletepointer()
{
    if(gm_controller){
       //delete gm_controller;
        gm_controller->deleteLater();
    }
    if(m_service){
      //  delete m_service;
        m_service->deleteLater();
    }


}

void CustomBlueTooth::disconnectble()
{
    if(gm_controller){
        gm_controller->disconnectFromDevice();
    }



}
