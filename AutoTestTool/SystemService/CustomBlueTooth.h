#ifndef CUSTOMBLUETOOTH_H
#define CUSTOMBLUETOOTH_H


#include <QObject>
#include <QBluetoothDeviceDiscoveryAgent>
#include <QLowEnergyController>


class CustomBlueTooth : public QObject
{
    Q_OBJECT

public:
    CustomBlueTooth(QObject *parent = 0);
    ~CustomBlueTooth();

    static CustomBlueTooth* GetInstance();

    QLowEnergyService * CreateBlueService(QBluetoothUuid serviceUUID);
    void ConnectService(QLowEnergyService * service);

    void startScanDevic(uint32_t timeOut);
    void ConnectDevice(QBluetoothDeviceInfo info);
    void SlotConnectDevice(QBluetoothDeviceInfo info);
    void deletepointer();
    void disconnectble();
    void OpenNotify(QLowEnergyCharacteristic ch, bool flag);
    void ReadCharacteristic(QLowEnergyCharacteristic ch);
    void WriteCharacteristic(QLowEnergyCharacteristic ch, QByteArray arr);
    /* preferNoResponse=true: 整包无应答写（不拆包），避免大包写Flash时 ATT 应答超时断连 */
    void WriteCharacteristic(QLowEnergyCharacteristic ch, QByteArray arr, bool preferNoResponse);
    /* 按 ATT 默认载荷分片发送，每片 WriteWithResponse，仅充电盒大包使用 */
    void WriteCharacteristicChunked(QLowEnergyCharacteristic ch, QByteArray arr, int chunkSize = 20);

    void stopScanDevice();

private slots:
    void SlotDeviceDiscovered(const QBluetoothDeviceInfo &info);/*内部槽函数*/
    void SlotError(QBluetoothDeviceDiscoveryAgent::Error err);
    void SlotFinished();
    void SlotCanceled();

    void SlotConnected();
    void SlotDisconnected();
    void SlotStateChanged(QLowEnergyController::ControllerState state);
    void SlotConnError(QLowEnergyController::Error newError);
    void SlotServiceDiscovered(QBluetoothUuid serviceUUID);
    void SoltDiscoveryFinished();
    void SlotConnectionUpdated(const QLowEnergyConnectionParameters &parameters);

    void SlotServiceStateChanged(QLowEnergyService::ServiceState newState);
    void SlotCharacteristicChanged(const QLowEnergyCharacteristic &info, const QByteArray &value);
    void SlotCharacteristicRead(const QLowEnergyCharacteristic &info, const QByteArray &value);
    void SlotCharacteristicWritten(const QLowEnergyCharacteristic &info, const QByteArray &value);
    void SlotDescriptorRead(const QLowEnergyDescriptor &info, const QByteArray &value);
    void SlotDescriptorWritten(const QLowEnergyDescriptor &info, const QByteArray &value);
    void SlotServiceError(QLowEnergyService::ServiceError error);

    void writeNextChunk();

signals:
    void SignaldeviceDiscovered(const QBluetoothDeviceInfo &info);/*获取到从机蓝牙设备名称*/
    void SignaldeviceDiscoveredError( QString &info);/*其他对象关联该信号*/
    void SignalFinishedDiscovered();
    void SignalCanceledDiscovered();

    void SignalDevConnected();
    void SignalDevDisConnected();
    void SignalDevConnStateChange(QString str);
    void SignalDevConnError(QString str);
    void SignalserviceDiscovered(QBluetoothUuid serviceUUID);
    void SignalDiscoveryFinished();
    void SiganlConnectionUpdated(const QLowEnergyConnectionParameters &parameters);

    void SignaldiscoveryCharacteristic(QLowEnergyCharacteristic ch);
    void SignalCharacteristicChanged(const QByteArray &);
    void SignalCharacteristicRead(const QLowEnergyCharacteristic &info, const QByteArray &value);
    void SignalCharacteristicWritten(const QByteArray &value);
    void SignalDescriptorRead(const QLowEnergyDescriptor &info, const QByteArray &value);
    void SignalDescriptorWritten(const QLowEnergyDescriptor &info, const QByteArray &value);
    void SignalServiceError(QString);

    void SignallogLineEditMessage(QString msg);

public slots:
    //void SlotConnectDevice(QBluetoothDeviceInfo info);/*外部槽函数*/

private:
    QBluetoothDeviceDiscoveryAgent *m_agent;
    QLowEnergyController *gm_controller;
    QLowEnergyService * m_service;
    int m_attMtu;
    bool m_chunkActive;
    int m_chunkOffset;
    int m_chunkSize;
    QLowEnergyCharacteristic m_chunkChar;
    QByteArray m_chunkData;

};



#endif // CUSTOMBLUETOOTH_H
