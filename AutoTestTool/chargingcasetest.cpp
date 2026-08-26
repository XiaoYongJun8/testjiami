#include "chargingcasetest.h"
#include "ui_chargingcasetest.h"

#include "common_type.h"
#include "MyPushButton.h"
#include "global.h"
#include "SystemService/logutil.h"
#include "SystemService/CustomBlueTooth.h"
#include "SystemService/multichipbluetoothprotocol.h"

#include <QDateTime>
#include <QFileDialog>
#include <QMessageBox>
#include <QDir>
#include <QApplication>
#include <QCursor>
#include <QGuiApplication>
#include <QScreen>

ChargingCaseTest::ChargingCaseTest(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ChargingCaseTest)
    , m_CustomBlueTooth(nullptr)
    , m_CharacteristicListidx(0)
    , m_heartTimer(nullptr)
    , m_otaprocess(nullptr)
    , m_hexParser(nullptr)
    , m_sampleCollectActive(false)
{
    ui->setupUi(this);
    initObjects();
    InitUI();
    initConnections();
}

ChargingCaseTest::~ChargingCaseTest()
{
    if (m_heartTimer) {
        m_heartTimer->stop();
    }
    delete ui;
}

ChargingCaseTest* ChargingCaseTest::GetInstance()
{
    static ChargingCaseTest *ins = nullptr;
    if (ins == nullptr) {
        ins = new ChargingCaseTest;
    }
    return ins;
}

void ChargingCaseTest::initObjects()
{
    m_CustomBlueTooth = CustomBlueTooth::GetInstance();
    m_heartTimer = new QTimer(this);
    m_heartTimer->setInterval(1000);
    m_otaprocess = otaprocess::GetInstance();
    m_hexParser = HexFileParser::GetInstance();
    if (m_otaprocess) {
        m_otaprocess->startotaprocess();
    }
}

void ChargingCaseTest::InitUI()
{
    QString backgroundColor = "#E3F2FD";
    QString borderColor = "#90CAF9";
    QString textColor = "#1565C0";
    QString hoverColor = "rgba(144, 202, 249, 0.3)";

    this->setStyleSheet(QString("background-color: %1;").arg(backgroundColor));
    this->setWindowTitle(QStringLiteral("充电盒测试"));

    QString buttonStyle = QString(
                              "QPushButton {"
                              "    background-color: %1;"
                              "    border: 2px solid %2;"
                              "    border-radius: 6px;"
                              "    color: %3;"
                              "    padding: 5px 10px;"
                              "    min-height: 28px;"
                              "    font-weight: bold;"
                              "}"
                              "QPushButton:hover {"
                              "    background-color: %4;"
                              "    border: 2px solid %2;"
                              "}"
                              "QPushButton:pressed {"
                              "    background-color: %2;"
                              "    color: white;"
                              "}"
                              ).arg(backgroundColor, borderColor, textColor, hoverColor);

    QString comboxStyle = QString(
                              "QComboBox {"
                              "    background-color: %1;"
                              "    border: 2px solid %2;"
                              "    border-radius: 6px;"
                              "    color: %3;"
                              "    padding: 6px 30px 6px 12px;"
                              "    font-weight: bold;"
                              "}"
                              "QComboBox:hover {"
                              "    border: 2px solid %2;"
                              "    background-color: %4;"
                              "}"
                              "QComboBox::drop-down {"
                              "    border: none;"
                              "    width: 30px;"
                              "}"
                              ).arg(backgroundColor, borderColor, textColor, hoverColor);

    QString groupStyle = QString(
                             "QGroupBox {"
                             "    border: 2px solid %1;"
                             "    border-radius: 6px;"
                             "    margin-top: 10px;"
                             "    font-weight: bold;"
                             "    color: %2;"
                             "}"
                             "QGroupBox::title {"
                             "    subcontrol-origin: margin;"
                             "    left: 12px;"
                             "    padding: 0 6px;"
                             "}"
                             ).arg(borderColor, textColor);

    ui->finddev_pushButton->setStyleSheet(buttonStyle);
    ui->disdev_pushButton->setStyleSheet(buttonStyle);
    ui->btn_refreshStatus->setStyleSheet(buttonStyle);
    ui->btn_refreshStatus->setText(QStringLiteral("开机握手"));
    ui->btn_commTest->setStyleSheet(buttonStyle);
    ui->btn_readFwVersion->setStyleSheet(buttonStyle);
    ui->btn_readBattery->setStyleSheet(buttonStyle);
    ui->btn_clearLog->setStyleSheet(buttonStyle);
    ui->btn_heatStart->setStyleSheet(buttonStyle);
    ui->btn_heatStop->setStyleSheet(buttonStyle);
    ui->btn_disinfectStart->setStyleSheet(buttonStyle);
    ui->btn_disinfectStop->setStyleSheet(buttonStyle);
    ui->pushButton_switchhex->setStyleSheet(buttonStyle);
    ui->pushButton_ota_ble->setStyleSheet(buttonStyle);
    ui->pushButton_ota_mcu1->setStyleSheet(buttonStyle);
    ui->pushButton_ota_mcu2->setStyleSheet(buttonStyle);
    ui->comboBox->setStyleSheet(comboxStyle);
    ui->comboBox_sendProtocol->setStyleSheet(comboxStyle);
    ui->comboBox_recvProtocol->setStyleSheet(comboxStyle);
    ui->group_ble->setStyleSheet(groupStyle);
    ui->group_status->setStyleSheet(groupStyle);
    ui->group_ble_eep->setStyleSheet(groupStyle);
    ui->group_ota->setStyleSheet(groupStyle);
    ui->group_test->setStyleSheet(groupStyle);
    ui->dectype_comboBox->setStyleSheet(comboxStyle);
    ui->devwrite_comboBox->setStyleSheet(comboxStyle);
    ui->devblockread_comboBox->setStyleSheet(comboxStyle);
    ui->bleblockreadshow_comboBox->setStyleSheet(comboxStyle);
    ui->group_log->setStyleSheet(groupStyle);

    // 充电盒默认 T30：发送/接收协议均选 T30
    ui->comboBox_sendProtocol->setCurrentIndex(0);
    ui->comboBox_recvProtocol->setCurrentIndex(0);
    ui->checkBox_heartbeat->setChecked(false);
    ui->dectype_comboBox->clear();
    ui->dectype_comboBox->addItems(SYSCOMMONINTERFACE::T30DevtypeMap.values());
    if (ui->dectype_comboBox->count() > 0) {
        ui->dectype_comboBox->setCurrentIndex(0);
    }

    ui->titleLabel->setText(QStringLiteral("充电盒测试界面  %1").arg(SYSCOMMONINTERFACE::version));

    ui->minimumBtn->setMyIconType(FontType);
    ui->closeBtn->setMyIconType(FontType);
    ui->minimumBtn->setMyIconSource(QString(MINIMIZE_FONT_ICON));
    ui->closeBtn->setMyIconSource(QString(CLOSE_FONT_ICON));
    ui->minimumBtn->showIconContent();
    ui->closeBtn->showIconContent();

    ui->label_connState->setText(QStringLiteral("未连接"));
    ui->label_battery->setText(QStringLiteral("-- %"));
    ui->label_chargeState->setText(QStringLiteral("未知"));
    ui->label_fwVersion->setText(QStringLiteral("--"));
    ui->label_sn->setText(QStringLiteral("--"));

    ui->scrollArea_left->setWidgetResizable(true);
    ui->scrollArea_left->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->scrollArea_left->setFrameShape(QFrame::NoFrame);
    ui->horizontalLayout_content->setStretch(0, 3);
    ui->horizontalLayout_content->setStretch(1, 2);
    ui->group_log->setMinimumWidth(220);
    setMinimumSize(720, 480);

    setWindowFlags(this->windowFlags() | Qt::FramelessWindowHint | Qt::Dialog);
    setWindowModality(Qt::ApplicationModal);
}

void ChargingCaseTest::initConnections()
{
    if (m_CustomBlueTooth == nullptr) {
        return;
    }

    connect(m_CustomBlueTooth, SIGNAL(SignaldeviceDiscovered(QBluetoothDeviceInfo)),
            this, SLOT(SlotDeviceDiscovered(QBluetoothDeviceInfo)));
    connect(m_CustomBlueTooth, SIGNAL(SignalFinishedDiscovered()),
            this, SLOT(SlotFinishedDiscovered()));
    connect(m_CustomBlueTooth, SIGNAL(SignalDevConnStateChange(QString)),
            this, SLOT(slot_DevConnStateChange(QString)));
    connect(m_CustomBlueTooth, SIGNAL(SignalDevConnected()),
            this, SLOT(SlotDevConnected()));
    connect(m_CustomBlueTooth, SIGNAL(SignalDevDisConnected()),
            this, SLOT(SlotDevDisConnected()));
    connect(m_CustomBlueTooth, SIGNAL(SignallogLineEditMessage(QString)),
            this, SLOT(AppendLogMessage(QString)));
    connect(m_CustomBlueTooth, SIGNAL(SignaldiscoveryCharacteristic(QLowEnergyCharacteristic)),
            this, SLOT(SlotCharacteristicDiscovered(QLowEnergyCharacteristic)));
    connect(m_CustomBlueTooth, SIGNAL(SignalCharacteristicChanged(QByteArray)),
            this, SLOT(slot_analysisBleSlaveData(QByteArray)));
    connect(m_heartTimer, SIGNAL(timeout()), this, SLOT(SlotHeartTimeOut()));
    if (m_otaprocess) {
        connect(m_otaprocess, SIGNAL(SignallogLineEditMessage(QString)),
                this, SLOT(Slot_OtaLogMessage(QString)));
        connect(m_otaprocess, SIGNAL(SendOtaData(QByteArray)),
                this, SLOT(Slot_RecvOTaMessage(QByteArray)));
    }
    if (m_hexParser) {
        connect(m_hexParser, SIGNAL(SignallogLineEditMessage(QString)),
                this, SLOT(Slot_OtaLogMessage(QString)));
    }
}

bool ChargingCaseTest::isSendT30() const
{
    return ui->comboBox_sendProtocol->currentText().compare(QStringLiteral("T30"), Qt::CaseInsensitive) == 0;
}

bool ChargingCaseTest::isRecvT30() const
{
    return ui->comboBox_recvProtocol->currentText().compare(QStringLiteral("T30"), Qt::CaseInsensitive) == 0;
}

void ChargingCaseTest::AppendLogMessage(const QString &msg)
{
    const QString line = QString("[%1] %2")
                             .arg(QDateTime::currentDateTime().toString("hh:mm:ss.zzz"))
                             .arg(msg);
    ui->textEdit_log->append(line);
}

void ChargingCaseTest::slot_ShowChargingCaseTest()
{
    // 进入充电盒页：协议默认 T30（发送/接收）
    ui->comboBox_sendProtocol->setCurrentIndex(0);
    ui->comboBox_recvProtocol->setCurrentIndex(0);
    AppendLogMessage(QStringLiteral("进入充电盒测试界面（T30；加热0x40/消毒0x41，payload 01开始/00停止；可读固件版本0x02）"));
    QScreen *screen = nullptr;
    if (QWidget *anchor = QApplication::activeWindow()) {
        screen = anchor->screen();
    }
    if (!screen) {
        screen = QGuiApplication::screenAt(QCursor::pos());
    }
    if (screen) {
        move(screen->availableGeometry().topLeft());
    }
    show();
    showMaximized();
}

void ChargingCaseTest::on_minimumBtn_clicked()
{
    this->showMinimized();
}

void ChargingCaseTest::on_closeBtn_clicked()
{
    if (m_heartTimer) {
        m_heartTimer->stop();
    }
    this->hide();
}

void ChargingCaseTest::on_finddev_pushButton_clicked()
{
    m_DeviceInfoList.clear();
    ui->comboBox->clear();
    ui->label_connState->setText(QStringLiteral("扫描中..."));

    if (m_CustomBlueTooth == nullptr) {
        AppendLogMessage(QStringLiteral("蓝牙模块未初始化"));
        return;
    }

    const uint32_t timeoutMs = 10000;
    AppendLogMessage(QStringLiteral("开始扫描周围蓝牙设备（无名称过滤，超时 %1 ms）...").arg(timeoutMs));
    m_CustomBlueTooth->startScanDevic(timeoutMs);
}

void ChargingCaseTest::SlotDeviceDiscovered(const QBluetoothDeviceInfo &info)
{
    const QString addr = info.address().toString();
    for (const QBluetoothDeviceInfo &exist : m_DeviceInfoList) {
        if (exist.address().toString() == addr) {
            return;
        }
    }

    QString name = info.name().trimmed();
    if (name.isEmpty()) {
        name = QStringLiteral("(无名设备)");
    }

    m_DeviceInfoList.append(info);
    ui->comboBox->addItem(QString("%1 - %2").arg(addr, name));
    AppendLogMessage(QStringLiteral("发现设备: %1 [%2]").arg(name, addr));
}

void ChargingCaseTest::SlotFinishedDiscovered()
{
    if (m_DeviceInfoList.isEmpty()) {
        ui->label_connState->setText(QStringLiteral("未连接"));
        AppendLogMessage(QStringLiteral("扫描结束：未发现蓝牙设备"));
    } else {
        ui->label_connState->setText(QStringLiteral("扫描完成"));
        AppendLogMessage(QStringLiteral("扫描结束：共 %1 个设备，请在下拉框选择并连接").arg(m_DeviceInfoList.size()));
    }
}

void ChargingCaseTest::on_comboBox_activated(int index)
{
    if (index < 0 || index >= m_DeviceInfoList.size()) {
        return;
    }
    if (m_CustomBlueTooth == nullptr) {
        return;
    }

    m_CustomBlueTooth->stopScanDevice();
    m_CharacteristicList.clear();
    m_CharacteristicListidx = 0;

    const QBluetoothDeviceInfo &dev = m_DeviceInfoList.at(index);
    QString name = dev.name().trimmed();
    if (name.isEmpty()) {
        name = QStringLiteral("(无名设备)");
    }
    AppendLogMessage(QStringLiteral("正在连接: %1 [%2]").arg(name, dev.address().toString()));
    ui->label_connState->setText(QStringLiteral("连接中..."));
    m_CustomBlueTooth->SlotConnectDevice(dev);
}

void ChargingCaseTest::on_disdev_pushButton_clicked()
{
    if (m_heartTimer) {
        m_heartTimer->stop();
    }
    ui->checkBox_heartbeat->setChecked(false);

    if (m_CustomBlueTooth == nullptr) {
        return;
    }
    m_CustomBlueTooth->stopScanDevice();
    m_CustomBlueTooth->disconnectble();
    m_DeviceInfoList.clear();
    m_CharacteristicList.clear();
    m_CharacteristicListidx = 0;
    m_Bledevstate.clear();
    m_recvBleBuffer.clear();
    ui->comboBox->clear();
    ui->label_connState->setText(QStringLiteral("未连接"));
    AppendLogMessage(QStringLiteral("已断开蓝牙连接"));
}

void ChargingCaseTest::slot_DevConnStateChange(QString str)
{
    m_Bledevstate = str;
    ui->label_connState->setText(str);
    AppendLogMessage(QStringLiteral("连接状态: %1").arg(str));

    if (str == QLatin1String("DiscoveredState")) {
        if (ui->checkBox_heartbeat->isChecked() && m_heartTimer) {
            if (!m_heartTimer->isActive()) {
                m_heartTimer->start();
            }
            AppendLogMessage(QStringLiteral("服务就绪，心跳已启动（1s / T30），立即发送一次"));
            sendT30Heartbeat();
        }
    } else {
        if (m_heartTimer) {
            m_heartTimer->stop();
        }
    }
}

void ChargingCaseTest::SlotDevConnected()
{
    ui->label_connState->setText(QStringLiteral("已连接"));
    AppendLogMessage(QStringLiteral("充电盒蓝牙已连接（等待特征值发现）"));
}

void ChargingCaseTest::SlotDevDisConnected()
{
    if (m_heartTimer) {
        m_heartTimer->stop();
    }
    m_Bledevstate.clear();
    m_recvBleBuffer.clear();
    m_CharacteristicList.clear();
    m_CharacteristicListidx = 0;
    ui->label_connState->setText(QStringLiteral("未连接"));
    AppendLogMessage(QStringLiteral("充电盒蓝牙已断开"));
}

void ChargingCaseTest::SlotCharacteristicDiscovered(QLowEnergyCharacteristic ch)
{
    // 与 T30/L30 模组一致的通知/写特征 UUID；找不到则回退到可写特征
    const QString notifyUuid = QStringLiteral("5fc21d4ae340");
    const QString writeUuid = QStringLiteral("8653ff01");

    m_CharacteristicList.append(ch);

    const QString uuidStr = ch.uuid().toString();
    AppendLogMessage(QStringLiteral("发现特征值: %1 props=0x%2")
                         .arg(uuidStr)
                         .arg(static_cast<int>(ch.properties()), 0, 16));

    if (uuidStr.contains(notifyUuid, Qt::CaseInsensitive)) {
        m_CustomBlueTooth->OpenNotify(ch, true);
        AppendLogMessage(QStringLiteral("已开启通知特征值"));
    }

    bool writeReady = false;
    for (int i = 0; i < m_CharacteristicList.size(); ++i) {
        const QLowEnergyCharacteristic &c = m_CharacteristicList.at(i);
        if (c.uuid().toString().contains(writeUuid, Qt::CaseInsensitive)) {
            m_CharacteristicListidx = i;
            writeReady = true;
            break;
        }
    }
    if (!writeReady) {
        for (int i = 0; i < m_CharacteristicList.size(); ++i) {
            const QLowEnergyCharacteristic &c = m_CharacteristicList.at(i);
            const auto props = c.properties();
            if ((props & QLowEnergyCharacteristic::Write)
                || (props & QLowEnergyCharacteristic::WriteNoResponse)) {
                m_CharacteristicListidx = i;
                writeReady = true;
                AppendLogMessage(QStringLiteral("写特征UUID未匹配，回退使用可写特征: %1")
                                     .arg(c.uuid().toString()));
                break;
            }
        }
    }
    if (writeReady) {
        AppendLogMessage(QStringLiteral("写特征值就绪（T30 通信通道） idx=%1")
                             .arg(m_CharacteristicListidx));
    }
}

QLowEnergyCharacteristic ChargingCaseTest::getwriteCharacteristic()
{
    if (m_CharacteristicList.isEmpty()
        || m_CharacteristicListidx < 0
        || m_CharacteristicListidx >= m_CharacteristicList.size()) {
        return QLowEnergyCharacteristic();
    }
    return m_CharacteristicList.at(m_CharacteristicListidx);
}

void ChargingCaseTest::on_checkBox_heartbeat_toggled(bool checked)
{
    if (!m_heartTimer) {
        return;
    }
    if (checked) {
        if (m_Bledevstate == QLatin1String("DiscoveredState")) {
            m_heartTimer->start();
            AppendLogMessage(QStringLiteral("已开启心跳：立即发送一次，之后每 1s 发送 T30 心跳(0x03)"));
            sendT30Heartbeat();
        } else {
            AppendLogMessage(QStringLiteral("已勾选开启心跳，等待蓝牙服务就绪后自动发送"));
        }
    } else {
        m_heartTimer->stop();
        AppendLogMessage(QStringLiteral("已关闭心跳"));
    }
}

void ChargingCaseTest::SlotHeartTimeOut()
{
    if (!ui->checkBox_heartbeat->isChecked()) {
        return;
    }
    if (m_Bledevstate != QLatin1String("DiscoveredState")) {
        return;
    }
    sendT30Heartbeat();
}

void ChargingCaseTest::sendT30Heartbeat()
{
    if (!isSendT30()) {
        AppendLogMessage(QStringLiteral("发送协议非 T30，跳过心跳"));
        return;
    }
    if (m_CustomBlueTooth == nullptr) {
        AppendLogMessage(QStringLiteral("心跳发送失败：蓝牙未初始化"));
        return;
    }
    if (m_Bledevstate != QLatin1String("DiscoveredState")) {
        AppendLogMessage(QStringLiteral("心跳发送失败：设备未就绪(%1)").arg(m_Bledevstate));
        return;
    }

    QLowEnergyCharacteristic ch = getwriteCharacteristic();
    if (!ch.isValid()) {
        AppendLogMessage(QStringLiteral("心跳发送失败：写特征值无效，请确认已连接并发现写特征"));
        return;
    }

    QByteArray testData;
    QByteArray payload;

    // T30 0x03 查询设备状态（喂狗/心跳）
    const quint8 xianbosw = 0;
    const quint16 highfwave = 0;
    const quint16 lowfwave = 0;
    const quint8 wdog = 0x01; // 开启喂狗
    const quint8 curemin = 0;
    const quint8 curesec = 0;
    const quint8 curestate = 0;
    const quint8 appstate = 0; // App在前台
    const quint8 timedins = 0;

    payload.append(static_cast<char>(xianbosw));
    payload.append(static_cast<char>((highfwave >> 8) & 0xFF));
    payload.append(static_cast<char>(highfwave & 0xFF));
    payload.append(static_cast<char>((lowfwave >> 8) & 0xFF));
    payload.append(static_cast<char>(lowfwave & 0xFF));
    payload.append(static_cast<char>(wdog));
    payload.append(static_cast<char>(curemin));
    payload.append(static_cast<char>(curesec));
    payload.append(static_cast<char>(curestate));
    payload.append(static_cast<char>(appstate));
    payload.append(static_cast<char>(timedins));

    MDProductT30::packageData(testData,
                             MDProductT30::MDProductT30Cmd::eAppComCmdHeart,
                             payload);

    m_CustomBlueTooth->WriteCharacteristic(ch, testData);
    AppendLogMessage(QStringLiteral("发送T30心跳(0x03)[%1]")
                         .arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)));
}



void ChargingCaseTest::sendBleLargeFrame(const QByteArray &frame, const QString &tag)
{
    const int chunkLimit = qMax(20, m_CustomBlueTooth ? 20 : 20);
    if (frame.size() > chunkLimit) {
        m_CustomBlueTooth->WriteCharacteristicChunked(getwriteCharacteristic(), frame, chunkLimit);
        AppendLogMessage(QStringLiteral("%1: 分片发送 %2 字节 (每片≤%3, WriteWithResponse)")
                             .arg(tag)
                             .arg(frame.size())
                             .arg(chunkLimit));
    } else {
        m_CustomBlueTooth->WriteCharacteristic(getwriteCharacteristic(), frame, false);
        AppendLogMessage(QStringLiteral("%1: 发送 %2 字节")
                             .arg(tag)
                             .arg(frame.size()));
    }
}

bool ChargingCaseTest::ensureReadyToSend(const QString &action)
{
    if (!isSendT30()) {
        AppendLogMessage(QStringLiteral("%1失败：发送协议非 T30").arg(action));
        return false;
    }
    if (m_CustomBlueTooth == nullptr) {
        AppendLogMessage(QStringLiteral("%1失败：蓝牙未初始化").arg(action));
        return false;
    }
    if (m_Bledevstate != QLatin1String("DiscoveredState")) {
        AppendLogMessage(QStringLiteral("%1失败：设备未就绪").arg(action));
        return false;
    }
    if (!getwriteCharacteristic().isValid()) {
        AppendLogMessage(QStringLiteral("%1失败：写特征值未就绪").arg(action));
        return false;
    }
    return true;
}

void ChargingCaseTest::sendT30CaseCtrl(quint8 cmd, quint8 startOrStop, const QString &actionName)
{
    if (!ensureReadyToSend(actionName)) {
        return;
    }

    QByteArray testData;
    QByteArray payload;
    // T30短控制帧：控制字节 + 0xFF 填充
    payload.append(static_cast<char>(startOrStop));
    payload.append(static_cast<char>(static_cast<unsigned char>(0xFF)));

    MDProductT30::packageData(testData,
                             static_cast<MDProductT30::MDProductT30Cmd>(cmd),
                             payload);

    m_CustomBlueTooth->WriteCharacteristic(getwriteCharacteristic(), testData);
    AppendLogMessage(QStringLiteral("%1：cmd=0x%2 payload=%3 帧[%4]")
                         .arg(actionName)
                         .arg(cmd, 2, 16, QChar('0'))
                         .arg(startOrStop, 2, 16, QChar('0'))
                         .arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)));
}

void ChargingCaseTest::on_btn_heatStart_clicked()
{
    sendT30CaseCtrl(static_cast<quint8>(MDProductT30::eAppComCmdHeatCtrl),
                    0x01, QStringLiteral("加热开始"));
}

void ChargingCaseTest::on_btn_heatStop_clicked()
{
    sendT30CaseCtrl(static_cast<quint8>(MDProductT30::eAppComCmdHeatCtrl),
                    0x02, QStringLiteral("加热停止"));
}

void ChargingCaseTest::on_btn_disinfectStart_clicked()
{
    sendT30CaseCtrl(static_cast<quint8>(MDProductT30::eAppComCmdUvcCtrl),
                    0x01, QStringLiteral("消毒开始"));
}

void ChargingCaseTest::on_btn_disinfectStop_clicked()
{
    sendT30CaseCtrl(static_cast<quint8>(MDProductT30::eAppComCmdUvcCtrl),
                    0x02, QStringLiteral("消毒停止"));
}

void ChargingCaseTest::slot_analysisBleSlaveData(QByteArray data)
{
    if (!isRecvT30()) {
        AppendLogMessage(QStringLiteral("接收协议非 T30，原始数据: %1")
                             .arg(SYSCOMMONINTERFACE::ByteArrConvStr(data)));
        return;
    }

    m_recvBleBuffer.append(data);
    QList<QByteArray> frames;
    MDProductT30::HandleData(m_recvBleBuffer, frames);
    for (const QByteArray &frame : frames) {
        AppendLogMessage(QStringLiteral("T30收: %1")
                             .arg(SYSCOMMONINTERFACE::ByteArrConvStr(frame)));
        handleT30Frame(frame);
    }
}


QString ChargingCaseTest::formatT30MajorVersion(quint8 majorVer) const
{
    // 主版本：0x01-V1.0  0x02-V2.0  0x03-V2.1  0x04-V2.2
    switch (majorVer) {
    case 0x01: return QStringLiteral("1.0");
    case 0x02: return QStringLiteral("2.0");
    case 0x03: return QStringLiteral("2.1");
    case 0x04: return QStringLiteral("2.2");
    default:
        return QStringLiteral("0x%1").arg(majorVer, 2, 16, QChar('0'));
    }
}

QString ChargingCaseTest::formatT30FwVersion(quint8 majorVer, quint8 minorVer, quint8 buildVer) const
{
    return QStringLiteral("V%1.%2.%3")
        .arg(formatT30MajorVersion(majorVer))
        .arg(minorVer)
        .arg(buildVer);
}

void ChargingCaseTest::sendReadFwVersion()
{
    if (!ensureReadyToSend(QStringLiteral("读取固件版本"))) {
        return;
    }

    QByteArray testData;
    QByteArray payload; // 0x02 无 payload：AA A5 01 02 CRC
    MDProductT30::packageData(testData,
                             MDProductT30::MDProductT30Cmd::APP_UART_READ_FW_CMD,
                             payload);
    m_CustomBlueTooth->WriteCharacteristic(getwriteCharacteristic(), testData);
    AppendLogMessage(QStringLiteral("发送读取固件版本(0x02)[%1]")
                         .arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)));
}

void ChargingCaseTest::on_btn_readFwVersion_clicked()
{
    AppendLogMessage(QStringLiteral("读取固件版本号..."));
    sendReadFwVersion();
}

void ChargingCaseTest::on_btn_refreshStatus_clicked()
{
    const quint8 subCmd = m_sampleCollectActive ? 0x02 : 0x01;
    const QString action = m_sampleCollectActive ? QStringLiteral("采集暂停")
                                                 : QStringLiteral("采集开始");
    sendT30CaseCtrl(static_cast<quint8>(MDProductT30::APP_UART_HANDSHAKE_CMD),
                    subCmd, action);
    m_sampleCollectActive = !m_sampleCollectActive;
    //ui->btn_refreshStatus->setText(m_sampleCollectActive ? QStringLiteral("采集暂停")
    //                                                     : QStringLiteral("采集开始"));
}

void ChargingCaseTest::on_btn_commTest_clicked()
{
    AppendLogMessage(QStringLiteral("执行通信测试...（发送一次 T30 心跳）"));
    sendT30Heartbeat();
}

void ChargingCaseTest::on_btn_readBattery_clicked()
{
    AppendLogMessage(QStringLiteral("读取电量/充电状态...（发送 T30 状态查询 0x03）"));
    sendT30Heartbeat();
}

void ChargingCaseTest::on_btn_clearLog_clicked()
{
    ui->textEdit_log->clear();
}


void ChargingCaseTest::handleOtaResponse(quint8 cmd, const QByteArray &data)
{
    if (m_otaprocess == nullptr || data.isEmpty()) {
        return;
    }

    if (cmd == 0xF0) {
        const quint8 res = static_cast<quint8>(data.at(0));
        m_otaprocess->set_handshake_resault(res);
        AppendLogMessage(QStringLiteral("OTA握手结果: %1").arg(res));
    } else if (cmd == 0xF1) {
        const quint8 res = static_cast<quint8>(data.at(0));
        m_otaprocess->set_apptoboot_resault(res);
        AppendLogMessage(QStringLiteral("OTA APP跳转BOOT结果: %1").arg(res));
    } else if (cmd == 0xF2 && data.size() >= 4) {
        const quint32 seedres =
            (static_cast<quint8>(data.at(0)) << 24)
            | (static_cast<quint8>(data.at(1)) << 16)
            | (static_cast<quint8>(data.at(2)) << 8)
            | static_cast<quint8>(data.at(3));
        m_otaprocess->set_seed_res(static_cast<int>(seedres));
        AppendLogMessage(QStringLiteral("OTA获取种子结果: 0x%1").arg(seedres, 0, 16));
    } else if (cmd == 0xF3) {
        const quint8 res = static_cast<quint8>(data.at(0));
        m_otaprocess->set_keys_res(res);
        AppendLogMessage(QStringLiteral("OTA密钥比对结果: %1").arg(res));
    } else if (cmd == 0xF4) {
        const quint8 res = static_cast<quint8>(data.at(0));
        m_otaprocess->set_startaddr_res(res);
        AppendLogMessage(QStringLiteral("OTA写起始地址结果: %1").arg(res));
    } else if (cmd == 0xF5) {
        const quint8 res = static_cast<quint8>(data.at(0));
        m_otaprocess->set_totalbyte_res(res);
        AppendLogMessage(QStringLiteral("OTA写总长度结果: %1").arg(res));
    } else if (cmd == 0xF6) {
        const quint8 res = static_cast<quint8>(data.at(0));
        m_otaprocess->set_earseflash_res(res);
        AppendLogMessage(QStringLiteral("OTA擦除Flash结果: %1").arg(res));
    } else if (cmd == 0xF7 && data.size() >= 3) {
        const quint16 block = (static_cast<quint8>(data.at(0)) << 8) | static_cast<quint8>(data.at(1));
        const quint8 writeres = static_cast<quint8>(data.at(2));
        m_otaprocess->set_writeblock_res(block, writeres);
        AppendLogMessage(QStringLiteral("OTA写块[%1]结果: %2").arg(block).arg(writeres));
    } else if (cmd == 0xF8) {
        const quint8 res = static_cast<quint8>(data.at(0));
        m_otaprocess->set_checksum_res(res);
        AppendLogMessage(QStringLiteral("OTA校验和结果: %1").arg(res));
    } else if (cmd == 0xF9) {
        const quint8 res = static_cast<quint8>(data.at(0));
        m_otaprocess->set_boottoapp_res(res);
        AppendLogMessage(QStringLiteral("OTA BOOT跳转APP结果: %1").arg(res));
    }
}

void ChargingCaseTest::Slot_OtaLogMessage(QString msg)
{
    AppendLogMessage(msg);
}

void ChargingCaseTest::Slot_RecvOTaMessage(QByteArray data)
{
    // 仅在充电盒页可见且当前产品为充电盒时发送，避免与其它产品页重复写
    if (!isVisible()) {
        return;
    }
    if (SYSCOMMONINTERFACE::xPlatFormProductType != SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase) {
        return;
    }
    if (m_CustomBlueTooth == nullptr) {
        return;
    }
    if (!getwriteCharacteristic().isValid()) {
        AppendLogMessage(QStringLiteral("OTA发送失败：写特征值未就绪"));
        return;
    }

    // 充电盒 BLE 默认 ATT 载荷约 20B，整帧>20 需分片 WriteWithResponse；L30 路径不改
    sendBleLargeFrame(data, QStringLiteral("OTA BLE写"));
}

void ChargingCaseTest::on_pushButton_switchhex_clicked()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("选择 HEX 文件"),
        QDir::homePath(),
        QStringLiteral("HEX 文件 (*.hex *.txt)"));
    if (filePath.isEmpty()) {
        return;
    }
    if (m_hexParser == nullptr) {
        AppendLogMessage(QStringLiteral("Hex解析器未初始化"));
        return;
    }
    if (m_hexParser->parseFile(filePath)) {
        ui->lineEdit_hexPath->setText(filePath);
        QMessageBox::information(this, QStringLiteral("成功"), QStringLiteral("HEX 文件解析成功！"));
        AppendLogMessage(QStringLiteral("HEX解析成功: %1").arg(filePath));
    } else {
        ui->lineEdit_hexPath->clear();
        QMessageBox::critical(this, QStringLiteral("错误"), QStringLiteral("HEX 文件解析失败！"));
        AppendLogMessage(QStringLiteral("HEX解析失败: %1").arg(filePath));
    }
}

void ChargingCaseTest::startOtaUpgrade(quint8 tarAddr, const QString &name)
{
    if (!ensureReadyToSend(name)) {
        return;
    }
    if (m_otaprocess == nullptr) {
        AppendLogMessage(QStringLiteral("%1失败：OTA模块未初始化").arg(name));
        return;
    }
    if (ui->lineEdit_hexPath->text().trimmed().isEmpty()) {
        AppendLogMessage(QStringLiteral("%1失败：请先选择并解析HEX文件").arg(name));
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("请先选择HEX文件"));
        return;
    }

    // OTA期间关闭心跳，避免与F0~F9抢通道
    if (ui->checkBox_heartbeat->isChecked()) {
        ui->checkBox_heartbeat->setChecked(false);
    }
    if (m_heartTimer) {
        m_heartTimer->stop();
    }

    m_otaprocess->parainit();
    m_otaprocess->selecttaraddr(tarAddr);
    m_otaprocess->set_process_step(0);
    AppendLogMessage(QStringLiteral("%1开始（目标地址=0x%2，T30组帧）")
                         .arg(name)
                         .arg(tarAddr, 2, 16, QChar('0')));
}

void ChargingCaseTest::on_pushButton_ota_ble_clicked()
{
    // 充电盒主控为蓝牙芯片
    startOtaUpgrade(0x01, QStringLiteral("升级蓝牙MCU"));
}

void ChargingCaseTest::on_pushButton_ota_mcu1_clicked()
{
    startOtaUpgrade(0x02, QStringLiteral("升级MCU1"));
}

void ChargingCaseTest::on_pushButton_ota_mcu2_clicked()
{
    startOtaUpgrade(0x03, QStringLiteral("升级MCU2"));
}

void ChargingCaseTest::on_pushButton_f9_test_clicked()
{
    static const char kAction[] = "F9大包测试";
    if (!ensureReadyToSend(QString::fromUtf8(kAction))) {
        return;
    }

    QByteArray payload;
    payload.resize(128);
    for (int i = 0; i < payload.size(); ++i) {
        payload[i] = static_cast<char>(i & 0xFF);
    }

    QByteArray frame;
    MDProductT30::packageData(frame,
                             MDProductT30::MDProductT30Cmd::APP_UART_OTA_GET_BOOTTOAPP_CMD,
                             payload);

    sendBleLargeFrame(frame, QStringLiteral("F9大包测试"));
    AppendLogMessage(QStringLiteral("F9大包测试 payload=%1 整帧=%2 [%3]")
                         .arg(payload.size())
                         .arg(frame.size())
                         .arg(SYSCOMMONINTERFACE::ByteArrConvStr(frame)));
}





void ChargingCaseTest::handleT30Frame(const QByteArray &frame)
{
    // T30: BB A5 LEN CMD DATA... CRC16H CRC16L  -> CMD@3, DATA@4
    if (frame.size() < 6) {
        return;
    }
    const quint8 cmd = static_cast<quint8>(frame.at(3));
    const QByteArray data = frame.mid(4, frame.size() - 6); // 去掉末尾CRC

    if (cmd >= 0xF0 && cmd <= 0xF9) {
        handleOtaResponse(cmd, data);
        return;
    }

    if (cmd == static_cast<quint8>(MDProductT30::MDProductT30Cmd::APP_UART_HANDSHAKE_CMD)) {

        const quint8 module = static_cast<quint8>(data.at(0));
        const quint8 type = static_cast<quint8>(data.at(1));
        const quint8 heat = static_cast<quint8>(data.at(2));

        const quint8 appMajor = static_cast<quint8>(data.at(3));
        const quint8 appMinor = static_cast<quint8>(data.at(4));
        const quint8 appBuild = static_cast<quint8>(data.at(5));

        const quint8 firstpwr = static_cast<quint8>(data.at(6));
        const quint8 ch584 = static_cast<quint8>(data.at(7));

        const QString appVer = formatT30FwVersion(appMajor, appMinor, appBuild);

        AppendLogMessage(QStringLiteral("产品模块: %1").arg(module,0,16));
        AppendLogMessage(QStringLiteral("产品型号: %1").arg(type,0,16));
        AppendLogMessage(QStringLiteral("固件版本: %1").arg(appVer));
        AppendLogMessage(QStringLiteral("首次上电: %1").arg(firstpwr));

        if(ch584){
            AppendLogMessage(QStringLiteral("使用沁恒蓝牙CH584M"));
        } else {
            AppendLogMessage(QStringLiteral("使用nordric蓝牙NRF52832"));
        }

        return;
    }

    if (cmd == static_cast<quint8>(MDProductT30::MDProductT30Cmd::eAppComCmdHeart)) {

        const quint8 mcharing = static_cast<quint8>(data.at(0));
        const quint8 scharing = static_cast<quint8>(data.at(1));
        const quint8 heat = static_cast<quint8>(data.at(2));


        const quint8 uvc = static_cast<quint8>(data.at(3));
        const quint8 ntc = static_cast<quint8>(data.at(4));
        const quint8 mctime = static_cast<quint8>(data.at(5));
        const quint8 sctime = static_cast<quint8>(data.at(6));

        const quint8 mctime1 = static_cast<quint8>(data.at(7));
        const quint8 sctime1 = static_cast<quint8>(data.at(8));

        const quint8 workmin = static_cast<quint8>(data.at(9));
        const quint8 worksec = static_cast<quint8>(data.at(10));


        if(mcharing == 0){
            AppendLogMessage(QStringLiteral("盆底主机未在充电"));
        } else if(mcharing == 1){
            AppendLogMessage(QStringLiteral("盆底主机在充电中"));
        }

        if(scharing == 0){
            AppendLogMessage(QStringLiteral("体表主机未在充电"));
        } else if(scharing == 1){
            AppendLogMessage(QStringLiteral("体表主机在充电中"));
        }

        if(heat == 0){
            AppendLogMessage(QStringLiteral("盆底主机未在加热"));
        } else if(heat == 1){
            AppendLogMessage(QStringLiteral("盆底主机在加热中"));
        } else if(heat == 2){
            AppendLogMessage(QStringLiteral("盆底主机加热暂停中"));
        }

        if(uvc == 0){
            AppendLogMessage(QStringLiteral("盆底主机未在消毒"));
        } else if(uvc == 1){
            AppendLogMessage(QStringLiteral("盆底主机在消毒中"));
        } else if(uvc == 2){
            AppendLogMessage(QStringLiteral("盆底主机消毒暂停中"));
        }

        AppendLogMessage(QStringLiteral("加热线圈温度: %1").arg(ntc));

        quint16 mctotaltime = mctime << 8 | sctime;

        AppendLogMessage(QStringLiteral("盆底主机充电时长min: %1").arg(mctotaltime));

         mctotaltime = mctime1 << 8 | sctime1;

         AppendLogMessage(QStringLiteral("体表主机充电时长min: %1").arg(mctotaltime));

         if(heat != 0 ){

            AppendLogMessage(QStringLiteral("盆底主机加热时长【%1】min 【%2】sec ").arg(workmin).arg(worksec));
         } else if(uvc != 0){
             AppendLogMessage(QStringLiteral("盆底主机消毒时长【%1】min 【%2】sec ").arg(workmin).arg(worksec));

         } else {

         }

        return ;
    }


    if (cmd == static_cast<quint8>(MDProductT30::MDProductT30Cmd::APP_UART_READ_FW_CMD)) {
        // BB A5 07 02 [AppMajor AppMinor AppBuild BootMajor BootMinor BootBuild] CRC
        // 例: 01 00 02 01 00 00 -> App V1.0.0.2, Boot V1.0.0.0
        if (data.size() < 6) {
            AppendLogMessage(QStringLiteral("固件版本应答数据过短"));
            return;
        }
        const quint8 appMajor = static_cast<quint8>(data.at(0));
        const quint8 appMinor = static_cast<quint8>(data.at(1));
        const quint8 appBuild = static_cast<quint8>(data.at(2));
        const quint8 bootMajor = static_cast<quint8>(data.at(3));
        const quint8 bootMinor = static_cast<quint8>(data.at(4));
        const quint8 bootBuild = static_cast<quint8>(data.at(5));
        const QString appVer = formatT30FwVersion(appMajor, appMinor, appBuild);
        const QString bootVer = formatT30FwVersion(bootMajor, bootMinor, bootBuild);
        const QString text = QStringLiteral("App %1 / Boot %2").arg(appVer, bootVer);
        ui->label_fwVersion->setText(text);
        AppendLogMessage(QStringLiteral("固件版本: %1").arg(text));
        return;
    }

    if (cmd == static_cast<quint8>(MDProductT30::APP_UART_CASE_HEAT_CTRL_CMD)
        || cmd == static_cast<quint8>(MDProductT30::APP_UART_CASE_DISINFECT_CTRL_CMD)) {
        AppendLogMessage(QStringLiteral("加热/消毒应答 cmd=0x%1 data[%2]")
                             .arg(cmd, 2, 16, QChar('0'))
                             .arg(SYSCOMMONINTERFACE::ByteArrConvStr(data)));
        return;
    }

    if (cmd == static_cast<quint8>(MDProductT30::MDProductT30Cmd::APP_UART_CHECK_STATE_CMD)) {
        if (data.isEmpty()) {
            return;
        }
        const quint8 subtype = static_cast<quint8>(data.at(0));
        if (subtype == 0x01 && data.size() >= 4) {
            const quint8 batstatus = static_cast<quint8>(data.at(1));
            const quint16 batAd = (static_cast<quint8>(data.at(2)) << 8)
                                  | static_cast<quint8>(data.at(3));
            QString chargeText = QStringLiteral("未知");
            switch (batstatus) {
            case 0x01: chargeText = QStringLiteral("电池充满"); break;
            case 0x02: chargeText = QStringLiteral("电池欠电"); break;
            case 0x03: chargeText = QStringLiteral("电池充电中"); break;
            case 0x04: chargeText = QStringLiteral("电池放电中"); break;
            default: break;
            }
            ui->label_chargeState->setText(chargeText);
            ui->label_battery->setText(QStringLiteral("AD %1").arg(batAd));
            AppendLogMessage(QStringLiteral("状态上报: %1, 电池AD=%2").arg(chargeText).arg(batAd));
        } else if (subtype == 0x02) {
            AppendLogMessage(QStringLiteral("故障状态上报: %1")
                                 .arg(SYSCOMMONINTERFACE::ByteArrConvStr(data)));
        }
        return;
    }

    if (cmd == static_cast<quint8>(MDProductT30::MDProductT30Cmd::APP_UART_WRITE_EEPROM_CMD)) {
        if (data.size() < 2) {
            return;
        }
        const quint8 block = static_cast<quint8>(data.at(0));
        const quint8 blockres = static_cast<quint8>(data.at(1));
        if (blockres == 0) {
            AppendLogMessage(QStringLiteral("写蓝牙EEP块[%1]成功").arg(block));
        } else if (blockres == 1) {
            AppendLogMessage(QStringLiteral("写蓝牙EEP块[%1]失败：块号不符合要求").arg(block));
        } else if (blockres == 2) {
            AppendLogMessage(QStringLiteral("写蓝牙EEP块[%1]失败：擦除flash失败").arg(block));
        } else if (blockres == 3) {
            AppendLogMessage(QStringLiteral("写蓝牙EEP块[%1]失败：写flash失败").arg(block));
        } else {
            AppendLogMessage(QStringLiteral("写蓝牙EEP块[%1]应答: %2").arg(block).arg(blockres));
        }
        return;
    }

    if (cmd == static_cast<quint8>(MDProductT30::MDProductT30Cmd::APP_UART_PROTOCOL_ERR_CMD)) {
        if (!data.isEmpty()) {
            AppendLogMessage(QStringLiteral("协议错误应答: 0x%1")
                                 .arg(static_cast<quint8>(data.at(0)), 2, 16, QChar('0')));
        }
        return;
    }

    if (cmd == static_cast<quint8>(MDProductT30::MDProductT30Cmd::APP_UART_READ_EEPROM_CMD)) {
        if (data.isEmpty()) {
            return;
        }
        ui->bleblockreadshow_comboBox->clear();
        const quint8 block = static_cast<quint8>(data.at(0));
        // T30: Block + 8 bytes data (+ optional 0xFF)
        if (block == 0 && data.size() >= 7) {
            const quint8 type = static_cast<quint8>(data.at(1));
            const quint16 year = static_cast<quint8>(data.at(2)) + 2000;
            const quint8 month = static_cast<quint8>(data.at(3));
            const quint32 number = (static_cast<quint8>(data.at(4)) << 16)
                                   | (static_cast<quint8>(data.at(5)) << 8)
                                   | static_cast<quint8>(data.at(6));
            AppendLogMessage(QStringLiteral("读取蓝牙EEP块[%1] 类型=0x%2 年=%3 月=%4 序列号=%5")
                                 .arg(block)
                                 .arg(type, 2, 16, QChar('0'))
                                 .arg(year)
                                 .arg(month)
                                 .arg(number));
            QHash<QString, quint8> reverseTypeMap =
                SYSCOMMONINTERFACE::buildReverseMap(SYSCOMMONINTERFACE::T30DevtypeMap);
            QString displayText =
                SYSCOMMONINTERFACE::generateBleNameDisplayString(type, year, month, number, reverseTypeMap);
            displayText.prepend(QStringLiteral("MDC-"));
            SYSCOMMONINTERFACE::updateComboBox(ui->bleblockreadshow_comboBox, displayText);
            AppendLogMessage(QStringLiteral("充电盒蓝牙名称: %1").arg(displayText));
        } else if (block == 1 && data.size() >= 4) {
            const quint16 year = static_cast<quint8>(data.at(1)) + 2000;
            const quint8 month = static_cast<quint8>(data.at(2));
            const quint8 day = static_cast<quint8>(data.at(3));
            const QString displayText =
                SYSCOMMONINTERFACE::generatedevDisplayActiveDataString(year, month, day);
            SYSCOMMONINTERFACE::updateComboBox(ui->bleblockreadshow_comboBox, displayText);
            AppendLogMessage(QStringLiteral("读取激活日期: %1-%2-%3").arg(year).arg(month).arg(day));
        } else if (block == 6 && data.size() >= 2) {
            quint8 percent = static_cast<quint8>(data.at(1));
            if (percent == 3) {
                AppendLogMessage(QStringLiteral("没有存到寿命百分比"));
            } else {
                if (percent == 1) {
                    percent = 100;
                }
                AppendLogMessage(QStringLiteral("读取寿命百分比: %1").arg(percent));
            }
        } else {
            AppendLogMessage(QStringLiteral("读取EEP块[%1]: %2")
                                 .arg(block)
                                 .arg(SYSCOMMONINTERFACE::ByteArrConvStr(data)));
        }
    }
}

void ChargingCaseTest::on_devwrite_comboBox_activated(int index)
{
    if (!ensureReadyToSend(QStringLiteral("写入蓝牙EEP"))) {
        return;
    }

    QByteArray testData;
    QByteArray payload;
    bool ok = false;

    if (index == 0) {
        // 写入设备信息 = 写入蓝牙名称组成字段（块0）
        QHash<QString, quint8> reverseTypeMap =
            SYSCOMMONINTERFACE::buildReverseMap(SYSCOMMONINTERFACE::T30DevtypeMap);
        const QString text = ui->dectype_comboBox->currentText();
        const quint8 type = reverseTypeMap.value(text, 255);
        const int year = ui->devyear_lineEdit->text().toInt(&ok);
        const int month = ui->devmonth_lineEdit->text().toInt(&ok);
        const quint32 number = ui->devnum_lineEdit->text().toUInt(&ok);

        // T30写EEPROM: Block + 8字节数据 + 0xFF
        payload.append(static_cast<char>(0x00)); // block 0
        payload.append(static_cast<char>(type));
        payload.append(static_cast<char>(year & 0xFF));
        payload.append(static_cast<char>(month & 0xFF));
        payload.append(static_cast<char>((number >> 16) & 0xFF));
        payload.append(static_cast<char>((number >> 8) & 0xFF));
        payload.append(static_cast<char>(number & 0xFF));
        payload.append(static_cast<char>(0xFF)); // pad to 8 data bytes
        payload.append(static_cast<char>(0xFF)); // trailing FF

        QString preview =
            SYSCOMMONINTERFACE::generateBleNameDisplayString(
                type, static_cast<quint16>(year + 2000), static_cast<quint8>(month), number, reverseTypeMap);
        preview.prepend(QStringLiteral("MD2-"));
        AppendLogMessage(QStringLiteral("写入设备信息/蓝牙名称组成 -> %1").arg(preview));
    } else if (index == 1) {
        const int year = ui->devyear_lineEdit->text().toInt(&ok);
        const int month = ui->devmonth_lineEdit->text().toInt(&ok);
        const int day = ui->date_lineEdit->text().toInt(&ok);

        // T30写EEPROM: Block + 8字节数据 + 0xFF
        payload.append(static_cast<char>(0x01)); // block 1
        payload.append(static_cast<char>(year & 0xFF));
        payload.append(static_cast<char>(month & 0xFF));
        payload.append(static_cast<char>(day & 0xFF));
        payload.append(static_cast<char>(0xFF));
        payload.append(static_cast<char>(0xFF));
        payload.append(static_cast<char>(0xFF));
        payload.append(static_cast<char>(0xFF));
        payload.append(static_cast<char>(0xFF));
        payload.append(static_cast<char>(0xFF)); // trailing FF
        AppendLogMessage(QStringLiteral("写入激活日期: %1-%2-%3")
                             .arg(year + 2000).arg(month).arg(day));
    } else {
        return;
    }

    MDProductT30::packageData(testData,
                             MDProductT30::MDProductT30Cmd::APP_UART_WRITE_EEPROM_CMD,
                             payload);
    m_CustomBlueTooth->WriteCharacteristic(getwriteCharacteristic(), testData);
    AppendLogMessage(QStringLiteral("发送写蓝牙EEP指令[%1]")
                         .arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)));
}

void ChargingCaseTest::on_devblockread_comboBox_activated(int index)
{
    if (!ensureReadyToSend(QStringLiteral("读取蓝牙EEP"))) {
        return;
    }

    QByteArray testData;
    QByteArray payload;
    // index 0->block0 名称, 1->block1 激活日期, 2->block6 寿命
    quint8 block = 0;
    if (index == 0) {
        block = 0;
    } else if (index == 1) {
        block = 1;
    } else if (index == 2) {
        block = 6;
    } else {
        return;
    }
    // T30读EEPROM: Block_Num + 0xFF
    payload.append(static_cast<char>(block));
    payload.append(static_cast<char>(0xFF));

    MDProductT30::packageData(testData,
                             MDProductT30::MDProductT30Cmd::APP_UART_READ_EEPROM_CMD,
                             payload);
    m_CustomBlueTooth->WriteCharacteristic(getwriteCharacteristic(), testData);
    AppendLogMessage(QStringLiteral("发送读蓝牙EEP块[%1]指令[%2]")
                         .arg(block)
                         .arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)));
}

