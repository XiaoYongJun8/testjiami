#ifndef CHARGINGCASETEST_H
#define CHARGINGCASETEST_H

#include <QWidget>
#include <QList>
#include <QTimer>
#include <QBluetoothDeviceInfo>
#include <QBluetoothUuid>
#include <QLowEnergyCharacteristic>

#include "SystemService/otaprocess.h"
#include "SystemService/hexfileparser.h"

class CustomBlueTooth;

namespace Ui {
class ChargingCaseTest;
}

class ChargingCaseTest : public QWidget
{
    Q_OBJECT

public:
    explicit ChargingCaseTest(QWidget *parent = nullptr);
    ~ChargingCaseTest();

    static ChargingCaseTest* GetInstance();

    void InitUI();
    void initObjects();
    void initConnections();
    void AppendLogMessage(const QString &msg);

    QLowEnergyCharacteristic getwriteCharacteristic();

public slots:
    void slot_ShowChargingCaseTest();
    void on_minimumBtn_clicked();
    void on_closeBtn_clicked();

private slots:
    void on_finddev_pushButton_clicked();
    void on_disdev_pushButton_clicked();
    void on_comboBox_activated(int index);
    void on_btn_refreshStatus_clicked();
    void on_btn_commTest_clicked();
    void on_btn_readBattery_clicked();
    void on_btn_readFwVersion_clicked();
    void on_btn_clearLog_clicked();
    void on_checkBox_heartbeat_toggled(bool checked);
    void on_btn_heatStart_clicked();
    void on_btn_heatStop_clicked();
    void on_btn_disinfectStart_clicked();
    void on_btn_disinfectStop_clicked();
    void on_devwrite_comboBox_activated(int index);
    void on_devblockread_comboBox_activated(int index);
    void on_pushButton_switchhex_clicked();
    void on_pushButton_ota_ble_clicked();
    void on_pushButton_ota_mcu1_clicked();
    void on_pushButton_ota_mcu2_clicked();
    void on_pushButton_f9_test_clicked();
    void Slot_RecvOTaMessage(QByteArray data);
    void Slot_OtaLogMessage(QString msg);

    void SlotDeviceDiscovered(const QBluetoothDeviceInfo &info);
    void SlotFinishedDiscovered();
    void slot_DevConnStateChange(QString str);
    void SlotDevConnected();
    void SlotDevDisConnected();
    void SlotCharacteristicDiscovered(QLowEnergyCharacteristic ch);
    void SlotHeartTimeOut();
    void slot_analysisBleSlaveData(QByteArray data);

private:
    bool isSendT30() const;
    bool isRecvT30() const;
    bool ensureReadyToSend(const QString &action);
    void sendT30Heartbeat();
    void sendBleLargeFrame(const QByteArray &frame, const QString &tag);
    void sendReadFwVersion();
    QString formatT30MajorVersion(quint8 majorVer) const;
    QString formatT30FwVersion(quint8 majorVer, quint8 minorVer, quint8 buildVer) const;
    void sendT30CaseCtrl(quint8 cmd, quint8 startOrStop, const QString &actionName);
    void handleT30Frame(const QByteArray &frame);
    void handleOtaResponse(quint8 cmd, const QByteArray &data);
    void startOtaUpgrade(quint8 tarAddr, const QString &name);

    Ui::ChargingCaseTest *ui;
    CustomBlueTooth *m_CustomBlueTooth;
    QList<QBluetoothDeviceInfo> m_DeviceInfoList;
    QList<QLowEnergyCharacteristic> m_CharacteristicList;
    int m_CharacteristicListidx;
    QString m_Bledevstate;
    QByteArray m_recvBleBuffer;
    QTimer *m_heartTimer;
    otaprocess *m_otaprocess;
    HexFileParser *m_hexParser;
    bool m_sampleCollectActive;
};

#endif // CHARGINGCASETEST_H
