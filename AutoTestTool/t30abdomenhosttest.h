#ifndef T30ABDOMENHOSTTEST_H
#define T30ABDOMENHOSTTEST_H

#include <QWidget>
#include <QList>
#include <QTimer>
#include <QVector>
#include <QBluetoothDeviceInfo>
#include <QBluetoothUuid>
#include <QLowEnergyCharacteristic>

#include "SystemService/otaprocess.h"
#include "SystemService/hexfileparser.h"
#include "SystemService/EmgSignalProcessor.h"
#include "SystemService/T30EmgRawDataRecorder.h"

class CustomBlueTooth;

namespace Ui {
class T30AbdomenHostTest;
}

class T30AbdomenHostTest : public QWidget
{
    Q_OBJECT

public:
    explicit T30AbdomenHostTest(QWidget *parent = nullptr);
    ~T30AbdomenHostTest();

    static T30AbdomenHostTest* GetInstance();

    void InitUI();
    void initObjects();
    void initConnections();
    void AppendLogMessage(const QString &msg);

    QLowEnergyCharacteristic getwriteCharacteristic();

public slots:
    void slot_ShowT30AbdomenHostTest();
    void on_minimumBtn_clicked();
    void on_closeBtn_clicked();

private slots:
    void on_finddev_pushButton_clicked();
    void on_disdev_pushButton_clicked();
    void on_comboBox_activated(int index);
    void on_btn_readFwVersion_clicked();
    void on_btn_clearLog_clicked();
    void on_btn_emgSampleToggle_clicked();
    void on_btn_sendMotorFreq_clicked();
    void on_btn_sendMotorDuty_clicked();
    void on_horizontalSlider_motorFreq_valueChanged(int value);
    void on_spinBox_motorFreq_valueChanged(int value);
    void on_horizontalSlider_motorDuty_valueChanged(int value);
    void on_spinBox_motorDuty_valueChanged(int value);
    void on_checkBox_heartbeat_toggled(bool checked);
    void on_devwrite_comboBox_activated(int index);
    void on_devblockread_comboBox_activated(int index);
    void on_pushButton_switchhex_clicked();
    void on_pushButton_ota_ble_clicked();
    void on_pushButton_ota_mcu1_clicked();
    void on_pushButton_ota_mcu2_clicked();
    void Slot_RecvOTaMessage(QByteArray data);
    void Slot_OtaLogMessage(QString msg);

    void SlotDeviceDiscovered(const QBluetoothDeviceInfo &info);
    void SlotFinishedDiscovered();
    void slot_DevConnStateChange(QString str);
    void SlotDevConnected();
    void SlotDevDisConnected();
    void SlotCharacteristicDiscovered(QLowEnergyCharacteristic ch);
    void SlotHeartTimeOut();
    void SlotEmgRelayTick();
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
    void handleT30Frame(const QByteArray &frame);
    void handleOtaResponse(quint8 cmd, const QByteArray &data);
    bool loadHexFile(const QString &filePath);
    void startOtaUpgrade(quint8 tarAddr, const QString &name);
    void sendT30EmgSampleCtrl(quint8 startOrStop, const QString &actionName);
    void sendT30MotorFreq();
    void sendT30MotorDuty();
    void handleEmgAdcPayload(const QByteArray &data);
    void updateEmgResultDisplay(const EmgProcessResult &result);
    void initEmgRmsPlot();
    void resetEmgRmsPlot();
    void appendEmgRmsSample(uint16_t rmsUv);


    static constexpr int kEmgRmsAverageCount = 4;
    static constexpr double kEmgBatchIntervalSec = 0.008;
    static constexpr double kEmgPlotWindowSec = 10.0;

    QVector<double> m_emgRmsBuffer;
    double m_emgLogicalTimeSec = 0.0;
    double m_emgPlotWindowStart = 0.0;

    Ui::T30AbdomenHostTest *ui;
    CustomBlueTooth *m_CustomBlueTooth;
    QList<QBluetoothDeviceInfo> m_DeviceInfoList;
    QList<QLowEnergyCharacteristic> m_CharacteristicList;
    int m_CharacteristicListidx;
    QString m_Bledevstate;
    QByteArray m_recvBleBuffer;
    QTimer *m_heartTimer;
    QTimer *m_emgRelayTimer;
    otaprocess *m_otaprocess;
    HexFileParser *m_hexParser;
    EmgSignalProcessor m_emgProcessor;
    bool m_emgSampleActive;
    T30EmgRawDataRecorder m_emgRawRecorder;
};

#endif // T30ABDOMENHOSTTEST_H
