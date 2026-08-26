#include "diffproducttest.h"
#include "ui_diffproducttest.h"

#include "SystemService/logutil.h"
#include "SystemService/CustomBlueTooth.h "
#include "SystemService/multichipbluetoothprotocol.h"
#include <QBrush>

#include "global.h"
#include "common_type.h"

diffProductTest::diffProductTest(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::diffProductTest)
{
    #pragma execution_character_set("utf-8");
    ui->setupUi(this);
    InitUI();
    initObjects();
    initConnections();



}

  static diffProductTest* ins = nullptr;
diffProductTest*  diffProductTest::GetInstance()
{

    if(ins == nullptr){
        ins = new diffProductTest;
    }
    return ins;
}


diffProductTest::~diffProductTest()
{
    LogInfo("~diffProductTest");
    delete ui;
}

void diffProductTest::initObjects()
{
    m_CustomBlueTooth = CustomBlueTooth::GetInstance();

    //m_CustomBlueTooth = new CustomBlueTooth;
    m_ProtocolParser = ProtocolParser::GetInstance();

    potaprocess = otaprocess::GetInstance();

    /*开启协议解析线程*/
    m_ProtocolParser->startParser();

    /*心跳相关*/
    m_heartpTimer = new QTimer(0);
    m_heartpTimer->setInterval(1000);
    m_heartpTimer->start();


    /*串口解析相关*/

#if diffProductTest_USB_USETYPE == 1

#else

#endif
    pEditConfigDialog = EditConfigDialog::getInstance();

    pSerialPortManage =  SerialPortManage::GetInstance();

#if 0
    pScannerBarcodeManager = new ScannerBarcodeManager("HA");

    if (pScannerBarcodeManager->exec() != QDialog::Accepted)
    {
        return;
    }
#endif

    pmCanTpManager = CanTpManager::getInstance();


    connect(pmCanTpManager, SIGNAL(SignallogLineEditMessage(QString)), this, SLOT(Slot_logLineEditMessage( QString )),Qt::QueuedConnection);
    connect(pEditConfigDialog, SIGNAL(SignallogLineEditMessage(QString)), this, SLOT(Slot_logLineEditMessage( QString )),Qt::QueuedConnection);


    connect(pmCanTpManager, SIGNAL(tpDataReceived(uint8_t , QByteArray )), this, SLOT(Slot_RecvCanTpData(uint8_t ch, QByteArray data)),Qt::QueuedConnection);



    /*OTA升级相关*/
    pHexFileParser = HexFileParser :: GetInstance();
    

}

void diffProductTest::initConnections()
{
    bool isConnected;
    connect( m_heartpTimer, SIGNAL(timeout()), this, SLOT(Slot_DevHeartTimeOutHand()));
    //关联查询蓝牙设备名称的信号和槽函数
    connect(m_CustomBlueTooth,SIGNAL(SignaldeviceDiscovered(QBluetoothDeviceInfo)),this,SLOT(SlotDeviceDiscovered(QBluetoothDeviceInfo)));
    //关联查询对应蓝牙设备的UUID的信号和槽函数
    connect(m_CustomBlueTooth,SIGNAL(SignalserviceDiscovered(QBluetoothUuid)),this,SLOT(SlotServiceDiscovered(QBluetoothUuid)));

    connect(m_CustomBlueTooth,SIGNAL(SignalFinishedDiscovered()),this,SLOT(SlotFinishedDiscovered()));

    connect(m_CustomBlueTooth, SIGNAL(SignalDiscoveryFinished()), this, SLOT(SlotFinishedServiceuuid()));
    //关联对应UUID里面的读写服务并订阅指定的服务
    connect(m_CustomBlueTooth, SIGNAL(SignaldiscoveryCharacteristic(QLowEnergyCharacteristic)), this, SLOT(SlotCharacteristicDiscovered(QLowEnergyCharacteristic)));

    connect(m_CustomBlueTooth, SIGNAL(SignalDevConnStateChange(QString)), this, SLOT(slot_DevConnStateChange(QString)));

    //connect(m_CustomBlueTooth, SIGNAL(SignalCharacteristicChanged(QByteArray)), m_ProtocolParser, SLOT(SlotRecvBytearr(QByteArray)));
    //关联解析后的数据给主节目获取
    connect(m_ProtocolParser, SIGNAL(packetReceived(quint8 , quint8,quint8 ,QByteArray)), this, SLOT(SlotRecvParserByte(quint8 , quint8 , quint8 ,  QByteArray )));

    #if diffProductTest_USB_USETYPE == 1
        connect(pEditConfigDialog, SIGNAL(SendRecvByteArr(QByteArray&)), this, SLOT(slot_analysisuartData( QByteArray& )));
    #else

        isConnected = connect(pSerialPortManage, SIGNAL(SendRecvByteArr( EnmSerialPortType ,QByteArray&)), this, SLOT(slot_analysisAlluartData( EnmSerialPortType ,QByteArray& )));
        if (!isConnected) {
            LogInfo("Connect failed!");
        } else{
            LogInfo("Connect sucess!");
        }

    #endif


    connect(m_CustomBlueTooth, SIGNAL(SignalCharacteristicChanged(QByteArray)), this, SLOT(slot_analysisBleSlaveData(QByteArray)));


    connect(pHexFileParser, SIGNAL(SignallogLineEditMessage(QString)), this, SLOT(Slot_logLineEditMessage( QString )),Qt::QueuedConnection);

    isConnected = connect(potaprocess, SIGNAL(SignallogLineEditMessage(QString)), this, SLOT(Slot_logLineEditMessage(QString)));

    isConnected = connect(potaprocess, SIGNAL(SendOtaData(QByteArray)), this, SLOT(Slot_RecvOTaMessage(QByteArray)));


    /*开启ota升级线程*/
    potaprocess->startotaprocess();

}

void diffProductTest::InitComboxUI()
{
     //updateStrToComboBox(ui->devwrite_comboBox,L30_WriteEEPComBoxStr);
    if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_L3){

    }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_P3){

    }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T2){

    }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_H3){

    }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HE2){

    }
}

void diffProductTest::InitGatherUI()
{
     QSharedPointer<QCPAxisTickerTime> dateTicker(new QCPAxisTickerTime);
     dateTicker->setTimeFormat("%m:%s");

     m_ch1gatherxAxisStart = 0.0;
     ch1timesampflag = 1;

     // 定义颜色
     QString backgroundColor = "#E3F2FD";  // 页面背景色
     //QColor axisColor("#E3F2FD");          // 坐标轴颜色（同样的浅蓝色）

     // 只设置可见的坐标轴
     QColor axisColor = Qt::darkBlue;
     // 设置背景色
     ui->ch1_widget->setBackground(QColor(backgroundColor));
     ui->ch2_widget->setBackground(QColor(backgroundColor));
     ui->qiya_widget->setBackground(QColor(backgroundColor));
     // 底部X轴
     ui->ch1_widget->xAxis->setBasePen(QPen(axisColor, 1));
     ui->ch1_widget->xAxis->setTickPen(QPen(axisColor, 1));
     ui->ch1_widget->xAxis->setSubTickPen(QPen(axisColor, 1));
     ui->ch1_widget->xAxis->setTickLabelColor(axisColor);
     ui->ch1_widget->xAxis->setLabelColor(axisColor);

     // 顶部X轴
     ui->ch1_widget->xAxis2->setBasePen(QPen(axisColor, 1));
     ui->ch1_widget->xAxis2->setTickPen(QPen(axisColor, 1));
     ui->ch1_widget->xAxis2->setSubTickPen(QPen(axisColor, 1));
     ui->ch1_widget->xAxis2->setTickLabelColor(axisColor);
     ui->ch1_widget->xAxis2->setLabelColor(axisColor);

     // 左侧Y轴
     ui->ch1_widget->yAxis->setBasePen(QPen(axisColor, 1));
     ui->ch1_widget->yAxis->setTickPen(QPen(axisColor, 1));
     ui->ch1_widget->yAxis->setSubTickPen(QPen(axisColor, 1));
     ui->ch1_widget->yAxis->setTickLabelColor(axisColor);
     ui->ch1_widget->yAxis->setLabelColor(axisColor);

     // 右侧Y轴
     ui->ch1_widget->yAxis2->setBasePen(QPen(axisColor, 1));
     ui->ch1_widget->yAxis2->setTickPen(QPen(axisColor, 1));
     ui->ch1_widget->yAxis2->setSubTickPen(QPen(axisColor, 1));
     ui->ch1_widget->yAxis2->setTickLabelColor(axisColor);
     ui->ch1_widget->yAxis2->setLabelColor(axisColor);
     ui->ch1_widget->replot();


     // 底部X轴
     ui->ch2_widget->xAxis->setBasePen(QPen(axisColor, 1));
     ui->ch2_widget->xAxis->setTickPen(QPen(axisColor, 1));
     ui->ch2_widget->xAxis->setSubTickPen(QPen(axisColor, 1));
     ui->ch2_widget->xAxis->setTickLabelColor(axisColor);
     ui->ch2_widget->xAxis->setLabelColor(axisColor);

     // 顶部X轴
     ui->ch2_widget->xAxis2->setBasePen(QPen(axisColor, 1));
     ui->ch2_widget->xAxis2->setTickPen(QPen(axisColor, 1));
     ui->ch2_widget->xAxis2->setSubTickPen(QPen(axisColor, 1));
     ui->ch2_widget->xAxis2->setTickLabelColor(axisColor);
     ui->ch2_widget->xAxis2->setLabelColor(axisColor);

     // 左侧Y轴
     ui->ch2_widget->yAxis->setBasePen(QPen(axisColor, 1));
     ui->ch2_widget->yAxis->setTickPen(QPen(axisColor, 1));
     ui->ch2_widget->yAxis->setSubTickPen(QPen(axisColor, 1));
     ui->ch2_widget->yAxis->setTickLabelColor(axisColor);
     ui->ch2_widget->yAxis->setLabelColor(axisColor);

     // 右侧Y轴
     ui->ch2_widget->yAxis2->setBasePen(QPen(axisColor, 1));
     ui->ch2_widget->yAxis2->setTickPen(QPen(axisColor, 1));
     ui->ch2_widget->yAxis2->setSubTickPen(QPen(axisColor, 1));
     ui->ch2_widget->yAxis2->setTickLabelColor(axisColor);
     ui->ch2_widget->yAxis2->setLabelColor(axisColor);
     ui->ch2_widget->replot();


     // 底部X轴
     ui->qiya_widget->xAxis->setBasePen(QPen(axisColor, 1));
     ui->qiya_widget->xAxis->setTickPen(QPen(axisColor, 1));
     ui->qiya_widget->xAxis->setSubTickPen(QPen(axisColor, 1));
     ui->qiya_widget->xAxis->setTickLabelColor(axisColor);
     ui->qiya_widget->xAxis->setLabelColor(axisColor);

     // 顶部X轴
     ui->qiya_widget->xAxis2->setBasePen(QPen(axisColor, 1));
     ui->qiya_widget->xAxis2->setTickPen(QPen(axisColor, 1));
     ui->qiya_widget->xAxis2->setSubTickPen(QPen(axisColor, 1));
     ui->qiya_widget->xAxis2->setTickLabelColor(axisColor);
     ui->qiya_widget->xAxis2->setLabelColor(axisColor);

     // 左侧Y轴
     ui->qiya_widget->yAxis->setBasePen(QPen(axisColor, 1));
     ui->qiya_widget->yAxis->setTickPen(QPen(axisColor, 1));
     ui->qiya_widget->yAxis->setSubTickPen(QPen(axisColor, 1));
     ui->qiya_widget->yAxis->setTickLabelColor(axisColor);
     ui->qiya_widget->yAxis->setLabelColor(axisColor);

     // 右侧Y轴
     ui->qiya_widget->yAxis2->setBasePen(QPen(axisColor, 1));
     ui->qiya_widget->yAxis2->setTickPen(QPen(axisColor, 1));
     ui->qiya_widget->yAxis2->setSubTickPen(QPen(axisColor, 1));
     ui->qiya_widget->yAxis2->setTickLabelColor(axisColor);
     ui->qiya_widget->yAxis2->setLabelColor(axisColor);
     ui->qiya_widget->replot();




     ui->ch1_widget->xAxis->setTicker(dateTicker);
     ui->ch1_widget->xAxis->setRange(m_ch1gatherxAxisStart, m_ch1gatherxAxisStart+10);
     ui->ch1_widget->axisRect()->setupFullAxesBox();
     ui->ch1_widget->yAxis->setRange(0, 100);
     ui->ch1_widget->addGraph();
     ui->ch1_widget->graph(0)->setPen(QPen(QColor(40, 110, 255)));
     ui->ch1_widget->replot();


     m_ch2gatherxAxisStart = 0.0;
     ch2timesampflag = 1;
     ui->ch2_widget->xAxis->setTicker(dateTicker);
     ui->ch2_widget->xAxis->setRange(m_ch2gatherxAxisStart, m_ch2gatherxAxisStart+10);
     ui->ch2_widget->axisRect()->setupFullAxesBox();
     ui->ch2_widget->yAxis->setRange(0, 100);
     ui->ch2_widget->addGraph();
     ui->ch2_widget->graph(0)->setPen(QPen(QColor(40, 110, 255)));
     ui->ch2_widget->replot();

     /*压力采集*/
     m_gatherxAxisStart = 0.0;
     timesampflag = 1;
     ui->qiya_widget->xAxis->setTicker(dateTicker);
     ui->qiya_widget->xAxis->setRange(m_gatherxAxisStart, m_gatherxAxisStart+10);
     ui->qiya_widget->axisRect()->setupFullAxesBox();
     ui->qiya_widget->yAxis->setRange(0, 400);
     ui->qiya_widget->addGraph();
     ui->qiya_widget->graph(0)->setPen(QPen(QColor(40, 110, 255)));
     ui->qiya_widget->replot();


    LastBleErrcode.data = 0;
    LastGdMasterErrcode.data = 0;
    LastGdSlaveErrcode.data = 0;
    curBleErrcode.data = 0;
    curGdMasterErrcode.data = 0;
    curGdSlaveErrcode.data = 0;

}

void diffProductTest::InitUI()
{
    InitGatherUI();
    InitComboxUI();

    // 为每个页面设置不同的背景
    //ui->tabWidget->widget(0)->setStyleSheet("background-color: #E3F2FD;");
    //ui->tabWidget->widget(1)->setStyleSheet("background-color: #E3F2FD;");
    ui->tabWidget->widget(2)->setStyleSheet("background-color: #E3F2FD;");
    ui->tabWidget->widget(3)->setStyleSheet("background-color: #E3F2FD;");

    // 定义颜色变量
    QString backgroundColor = "#E3F2FD";      // 页面背景色
    QString borderColor = "#90CAF9";          // 边框色（比背景深一点）
    QString textColor = "#1565C0";            // 文字颜色
    QString hoverColor = "rgba(144, 202, 249, 0.3)";  // 悬停色


    // 获取第一页的widget
    QWidget *firstPage = ui->stackedWidget->widget(0);
    firstPage->setStyleSheet(
        QString("background-color: %1;").arg(backgroundColor)
        );



    // 设置第一页的背景色
    firstPage->setStyleSheet(QString(
                                 "QWidget {"
                                 "    background-color: %1;"  // 设置背景色
                                 "    border: none;"
                                 "}"
                                 ).arg(backgroundColor));

    // 设置页面背景
    ui->tabWidget->widget(0)->setStyleSheet(
        QString("background-color: %1;").arg(backgroundColor)
        );

    // 设置按钮样式
    QString buttonStyle = QString(
                              "QPushButton {"
                              "    background-color: %1;"           // 使用页面背景色
                              "    border: 2px solid %2;"
                              "    border-radius: 6px;"
                              "    color: %3;"
                              "    padding: 5px 10px;"
                              "    font-weight: bold;"
                              "}"
                              "QPushButton:hover {"
                              "    background-color: %2;"
                              "    border: 2px solid %2;"
                              "}"
                              "QPushButton:pressed {"
                              "    background-color: %2;"
                              "    color: white;"
                              "}"
                              ).arg(backgroundColor, borderColor, textColor, hoverColor);

    // 应用到所有按钮
    for (QPushButton *button : ui->tabWidget->widget(0)->findChildren<QPushButton*>()) {
        button->setStyleSheet(buttonStyle);
    }
    // 设置QComboBox样式（完整版）
    QString comboxStyle = QString(
                              "QComboBox {"
                              "    background-color: %1;"           // 背景色
                              "    border: 2px solid %2;"          // 边框色
                              "    border-radius: 6px;"            // 圆角
                              "    color: %3;"                     // 文字颜色
                              "    padding: 6px 30px 6px 12px;"    // 重要：右侧留出箭头空间
                              "    font-weight: bold;"
                              "    min-height: 16px;"              // 最小高度
                              "}"
                              "QComboBox:hover {"
                              "    background-color: %2;"
                              "    border: 2px solid %2;"
                              "}"
                              "QComboBox:on { /* 下拉时 */"
                              "    background-color: %1;"
                              "    border-bottom-left-radius: 0;"
                              "    border-bottom-right-radius: 0;"
                              "}"
                              "QComboBox::drop-down {"
                              "    subcontrol-origin: padding;"
                              "    subcontrol-position: top right;"
                              "    width: 30px;"                   // 下拉箭头宽度
                              "    border-left: 1px solid %2;"     // 箭头区域左边框
                              "    border-top-right-radius: 5px;"  // 右上角圆角
                              "    border-bottom-right-radius: 5px;" // 右下角圆角
                              "}"
                              "QComboBox::down-arrow:on { /* 下拉时箭头 */"
                              "    top: 12px;"
                              "    left: 12px;"
                              "}"
                              "QComboBox QAbstractItemView {"
                              "    background-color: white;"
                              "    border: 2px solid %2;"
                              "    border-radius: 6px;"
                              "    selection-background-color: %2;"
                              "    selection-color: white;"
                              "    outline: none;"                 // 移除焦点虚线框
                              "    min-width: 200px;"              // 下拉列表最小宽度
                              "}"
                              "QComboBox QAbstractItemView::item {"
                              "    min-height: 30px;"              // 下拉项最小高度
                              "    padding: 5px 10px;"
                              "}"
                              "QComboBox QAbstractItemView::item:hover {"
                              "    background-color: %4;"
                              "    color: %3;"
                              "}"
                              "QComboBox QAbstractItemView::item:selected {"
                              "    background-color: %2;"
                              "    color: %3;"
                              "}"
                              ).arg(backgroundColor, borderColor, textColor, hoverColor);

    // 应用到所有combox
    for (QComboBox *combo : ui->tabWidget->widget(0)->findChildren<QComboBox*>()) {
        combo->setStyleSheet(comboxStyle);
    }


    // 设置QLabel样式（与背景协调）
    QString labelStyle = QString(
                             "QLabel {"
                             "    background-color: %1;"  // 透明背景
                             "    border: 2px solid %2;"          // 边框色
                             "    border-radius: 6px;"            // 圆角
                             "    color: %3;"                      // 文字颜色
                             "    font-weight: bold;"
                             "    font-size: 15px;"
                             "    padding: 2px;"
                             "}"
                             "QLabel:hover {"
                             "    background-color: %2;"
                             "    border: 2px solid %2;"
                             "}"
                             ).arg(backgroundColor,borderColor,textColor, hoverColor);

    // 应用到所有label
    for (QLabel *label : ui->tabWidget->widget(0)->findChildren<QLabel*>()) {
        label->setStyleSheet(labelStyle);
    }

    // 设置QLineEdit样式（解决显示不全）

#if 1
    QString lineeditStyle = QString(
                                "QLineEdit {"
                                "    background-color: %1;"
                                "    border: 2px solid %2;"
                                "    border-radius: 6px;"
                                "    color: %3;"
                                "    padding: 3px 5px;"                         // 增加内边距
                                "    font-size: 14px;"                            // 增大字体
                                "    font-weight: 700;"
                                "    min-height: 16px;"                           // 设置最小高度
                                "    selection-background-color: %1;"
                                "    selection-color: blue;"
                                "}"
                                "QLineEdit:focus {"
                                "    border: 2px solid %3;"
                                "    background-color: %1;"
                                "    outline: none;"
                                "}"
                                "QLineEdit:hover {"
                                "    background-color: %2;"
                                "    border: 2px solid %2;"
                                "}"
                                "QLineEdit::placeholder {"
                                "    font-size: 14px;"                            // 占位符字体稍小
                                "    color: rgba(%2, 0.6);"
                                "}"
                                ).arg(backgroundColor,borderColor, textColor, hoverColor);
#else

    QString lineeditStyle = QString(
         "QLineEdit {"
         "    background-color: transparent;"
         "    border: 2px solid %1;"
         "    border-radius: 6px;"
         "    color: %2;"
         "    padding: 3px 5px;"                         // 增加内边距
         "    font-size: 14px;"                            // 增大字体
         "    font-weight: 700;"
         "    min-height: 16px;"                           // 设置最小高度
         "    selection-background-color: %1;"
         "    selection-color: white;"
         "}"
         "QLineEdit:focus {"
         "    border: 2px solid %3;"
         "    background-color: transparent;"
         "    outline: none;"
         "}"
         "QLineEdit:hover {"
         "    background-color: %4;"
         "    border: 2px solid %2;"
         "}"
         "QLineEdit:focus {"
         "    border: 2px solid %3;"
         "}"
         "QLineEdit:hover {"
         "    border: none;"
         "}"
         "QLineEdit::placeholder {"
         "    font-size: 14px;"                            // 占位符字体稍小
         "    color: rgba(%2, 0.6);"
         "}"
         ).arg(borderColor, textColor, hoverColor, backgroundColor);


#endif
    // 应用到所有QLineEdit
    for (QLineEdit *lineEdit : ui->tabWidget->widget(0)->findChildren<QLineEdit*>()) {
        lineEdit->setStyleSheet(lineeditStyle);
    }


    /*页面2*/
    // 设置页面背景
    ui->tabWidget->widget(1)->setStyleSheet(
        QString("background-color: %1;").arg(backgroundColor)
        );

    // 设置按钮样式
    QString buttonStyle1 = QString(
                              "QPushButton {"
                              "    background-color: %1;"           // 使用页面背景色
                              "    border: 2px solid %2;"
                              "    border-radius: 6px;"
                              "    color: %3;"
                              "    padding: 5px 10px;"
                              "    font-weight: bold;"
                              "}"
                              "QPushButton:hover {"
                              "    background-color: %2;"
                              "    color: %2;"
                              "}"
                              "QPushButton:pressed {"
                              "    background-color: %2;"
                              "    color: white;"
                              "}"
                              ).arg(backgroundColor, borderColor, textColor, hoverColor);

    // 应用到所有按钮
    for (QPushButton *button : ui->tabWidget->widget(1)->findChildren<QPushButton*>()) {
        button->setStyleSheet(buttonStyle);
    }
    // 设置QComboBox样式（完整版）
    QString comboxStyle1 = QString(
                              "QComboBox {"
                              "    background-color: %1;"           // 背景色
                              "    border: 2px solid %2;"          // 边框色
                              "    border-radius: 6px;"            // 圆角
                              "    color: %3;"                     // 文字颜色
                              "    padding: 6px 30px 6px 12px;"    // 重要：右侧留出箭头空间
                              "    font-weight: bold;"
                              "    min-height: 16px;"              // 最小高度
                              "}"
                              "QComboBox:hover {"
                              "    background-color: %2;"
                              "    border: 2px solid %2;"
                              "}"
                              "QComboBox:on { /* 下拉时 */"
                              "    background-color: %4;"
                              "    border-bottom-left-radius: 0;"
                              "    border-bottom-right-radius: 0;"
                              "}"
                              "QComboBox::drop-down {"
                              "    subcontrol-origin: padding;"
                              "    subcontrol-position: top right;"
                              "    width: 30px;"                   // 下拉箭头宽度
                              "    border-left: 1px solid %2;"     // 箭头区域左边框
                              "    border-top-right-radius: 5px;"  // 右上角圆角
                              "    border-bottom-right-radius: 5px;" // 右下角圆角
                              "}"
                              "QComboBox::down-arrow {"
                              "    image: url(:/icons/down_arrow.png);" // 自定义箭头图标
                              "    width: 12px;"
                              "    height: 12px;"
                              "}"
                              "QComboBox::down-arrow:on { /* 下拉时箭头 */"
                              "    top: 1px;"
                              "    left: 1px;"
                              "}"
                              "QComboBox QAbstractItemView {"
                              "    background-color: white;"
                              "    border: 2px solid %2;"
                              "    border-radius: 6px;"
                              "    selection-background-color: %2;"
                              "    selection-color: white;"
                              "    outline: none;"                 // 移除焦点虚线框
                              "    min-width: 200px;"              // 下拉列表最小宽度
                              "}"
                              "QComboBox QAbstractItemView::item {"
                              "    min-height: 30px;"              // 下拉项最小高度
                              "    padding: 5px 10px;"
                              "}"
                              "QComboBox QAbstractItemView::item:hover {"
                              "    background-color: %4;"
                              "    color: %3;"
                              "}"
                              "QComboBox QAbstractItemView::item:selected {"
                              "    background-color: %2;"
                              "    color: white;"
                              "}"
                              ).arg(backgroundColor, borderColor, textColor, hoverColor);

    // 应用到所有combox
    for (QComboBox *combo : ui->tabWidget->widget(1)->findChildren<QComboBox*>()) {
        combo->setStyleSheet(comboxStyle);
    }


    // 设置QLabel样式（与背景协调）
    QString labelStyle1 = QString(
                             "QLabel {"
                             "    background-color: %1;"  // 透明背景
                             "    color: %1;"                      // 文字颜色
                             "    font-weight: bold;"
                             "    font-size: 15px;"
                             "    padding: 2px;"
                             "}"
                             "QLabel:hover {"
                             "    background-color: %2;"
                             "    border: 2px solid %2;"
                             "}"
                             ).arg(backgroundColor, borderColor, textColor, hoverColor);

    // 应用到所有label
    for (QLabel *label : ui->tabWidget->widget(1)->findChildren<QLabel*>()) {
        label->setStyleSheet(labelStyle);
    }

    // 设置QLineEdit样式（解决显示不全）
    QString lineeditStyle1 = QString(
                                "QLineEdit {"
                                "    background-color: %1;"
                                "    border: 2px solid %1;"
                                "    border-radius: 6px;"
                                "    color: %2;"
                                "    padding: 3px 5px;"                         // 增加内边距
                                "    font-size: 14px;"                            // 增大字体
                                "    font-weight: 700;"
                                "    min-height: 16px;"                           // 设置最小高度
                                "    selection-background-color: %1;"
                                "    selection-color: blue;"
                                "}"
                                "QLineEdit:focus {"
                                "    border: 2px solid %3;"
                                "    background-color: transparent;"
                                "    outline: none;"
                                "}"
                                "QLineEdit:hover {"
                                "    background-color: %2;"
                                "    border: 2px solid %2;"
                                "}"
                                "QLineEdit::placeholder {"
                                "    font-size: 14px;"                            // 占位符字体稍小
                                "    color: rgba(%2, 0.6);"
                                "}"
                                ).arg(backgroundColor, borderColor, textColor, hoverColor);
    // 应用到所有QLineEdit
    for (QLineEdit *lineEdit : ui->tabWidget->widget(1)->findChildren<QLineEdit*>()) {
        lineEdit->setStyleSheet(lineeditStyle);
    }


    /*页面3*/
    // 设置页面背景
    ui->tabWidget->widget(2)->setStyleSheet(
        QString("background-color: %1;").arg(backgroundColor)
        );

    // 设置按钮样式
    QString buttonStyle2 = QString(
                               "QPushButton {"
                               "    background-color: %1;"           // 使用页面背景色
                               "    border: 2px solid %2;"
                               "    border-radius: 6px;"
                               "    color: %3;"
                               "    padding: 5px 10px;"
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

    // 应用到所有按钮
    for (QPushButton *button : ui->tabWidget->widget(2)->findChildren<QPushButton*>()) {
        button->setStyleSheet(buttonStyle);
    }
    // 设置QComboBox样式（完整版）
    QString comboxStyle2 = QString(
                               "QComboBox {"
                               "    background-color: %1;"           // 背景色
                               "    border: 2px solid %2;"          // 边框色
                               "    border-radius: 6px;"            // 圆角
                               "    color: %3;"                     // 文字颜色
                               "    padding: 6px 30px 6px 12px;"    // 重要：右侧留出箭头空间
                               "    font-weight: bold;"
                               "    min-height: 16px;"              // 最小高度
                               "}"
                               "QComboBox:hover {"
                               "    background-color: %4;"
                               "    border: 2px solid %2;"
                               "}"
                               "QComboBox:on { /* 下拉时 */"
                               "    background-color: %4;"
                               "    border-bottom-left-radius: 0;"
                               "    border-bottom-right-radius: 0;"
                               "}"
                               "QComboBox::drop-down {"
                               "    subcontrol-origin: padding;"
                               "    subcontrol-position: top right;"
                               "    width: 30px;"                   // 下拉箭头宽度
                               "    border-left: 1px solid %2;"     // 箭头区域左边框
                               "    border-top-right-radius: 5px;"  // 右上角圆角
                               "    border-bottom-right-radius: 5px;" // 右下角圆角
                               "}"
                               "QComboBox::down-arrow {"
                               "    image: url(:/icons/down_arrow.png);" // 自定义箭头图标
                               "    width: 12px;"
                               "    height: 12px;"
                               "}"
                               "QComboBox::down-arrow:on { /* 下拉时箭头 */"
                               "    top: 1px;"
                               "    left: 1px;"
                               "}"
                               "QComboBox QAbstractItemView {"
                               "    background-color: white;"
                               "    border: 2px solid %2;"
                               "    border-radius: 6px;"
                               "    selection-background-color: %2;"
                               "    selection-color: white;"
                               "    outline: none;"                 // 移除焦点虚线框
                               "    min-width: 200px;"              // 下拉列表最小宽度
                               "}"
                               "QComboBox QAbstractItemView::item {"
                               "    min-height: 30px;"              // 下拉项最小高度
                               "    padding: 5px 10px;"
                               "}"
                               "QComboBox QAbstractItemView::item:hover {"
                               "    background-color: %4;"
                               "    color: %3;"
                               "}"
                               "QComboBox QAbstractItemView::item:selected {"
                               "    background-color: %2;"
                               "    color: white;"
                               "}"
                               ).arg(backgroundColor, borderColor, textColor, hoverColor);

    // 应用到所有combox
    for (QComboBox *combo : ui->tabWidget->widget(2)->findChildren<QComboBox*>()) {
        combo->setStyleSheet(comboxStyle);
    }


    // 设置QLabel样式（与背景协调）
    QString labelStyle2 = QString(
                              "QLabel {"
                              "    background-color: transparent;"  // 透明背景
                              "    color: %1;"                      // 文字颜色
                              "    font-weight: bold;"
                              "    font-size: 15px;"
                              "    padding: 2px;"
                              "}"
                              "QLabel:hover {"
                              "    color: %2;"                      // 悬停时文字颜色
                              "}"
                              ).arg(textColor, borderColor);

    // 应用到所有label
    for (QLabel *label : ui->tabWidget->widget(2)->findChildren<QLabel*>()) {
        label->setStyleSheet(labelStyle);
    }

    // 设置QLineEdit样式（解决显示不全）
    QString lineeditStyle2 = QString(
                                 "QLineEdit {"
                                 "    background-color: transparent;"
                                 "    border: 2px solid %1;"
                                 "    border-radius: 6px;"
                                 "    color: %2;"
                                 "    padding: 3px 5px;"                         // 增加内边距
                                 "    font-size: 14px;"                            // 增大字体
                                 "    font-weight: 700;"
                                 "    min-height: 16px;"                           // 设置最小高度
                                 "    selection-background-color: %1;"
                                 "    selection-color: white;"
                                 "}"
                                 "QLineEdit:focus {"
                                 "    border: 2px solid %3;"
                                 "    background-color: transparent;"
                                 "    outline: none;"
                                 "}"
                                 "QLineEdit:hover {"
                                 "    border: 2px solid %3;"
                                 "}"
                                 "QLineEdit::placeholder {"
                                 "    font-size: 14px;"                            // 占位符字体稍小
                                 "    color: rgba(%2, 0.6);"
                                 "}"
                                 ).arg(borderColor, textColor, hoverColor);
    // 应用到所有QLineEdit
    for (QLineEdit *lineEdit : ui->tabWidget->widget(2)->findChildren<QLineEdit*>()) {
        lineEdit->setStyleSheet(lineeditStyle);
    }

    // QSpinBox样式
    QString spinboxStyle = QString(
                               "QSpinBox {"
                               "    background-color: %1;"  // 透明背景
                               "    border: 2px solid %2;"
                               "    border-radius: 6px;"
                               "    color: %3;"
                               "    padding: 3px 5px;"
                               "    font-size: 14px;"
                               "    font-weight: 700;"
                               "    min-height: 16px;"
                               "    selection-background-color: %1;"
                               "    selection-color: blue;"
                               "}"
                               "QSpinBox:focus {"
                               "    border: 2px solid %3;"
                               "    background-color: %1;"  // 焦点时也透明
                               "    outline: none;"
                               "}"
                               "QSpinBox:hover {"
                               "    background-color: %2;"
                               "    border: 2px solid %2;"
                               "}"
                               "QSpinBox::up-button:hover, QSpinBox::down-button:hover {"
                               "    background-color: %2;"
                               "    border: 2px solid %2;"
                               "}"


                               ).arg(backgroundColor,borderColor, textColor, hoverColor);

    // 应用到所有QSpinBox
    for (QSpinBox *spinBox : ui->tabWidget->widget(2)->findChildren<QSpinBox*>()) {
        spinBox->setStyleSheet(spinboxStyle);
    }



    /*页面4*/
    // 设置页面背景
    ui->tabWidget->widget(3)->setStyleSheet(
        QString("background-color: %1;").arg(backgroundColor)
        );

    // 设置按钮样式
    QString buttonStyle3 = QString(
                               "QPushButton {"
                               "    background-color: %1;"           // 使用页面背景色
                               "    border: 2px solid %2;"
                               "    border-radius: 6px;"
                               "    color: %3;"
                               "    padding: 5px 10px;"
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

    // 应用到所有按钮
    for (QPushButton *button : ui->tabWidget->widget(3)->findChildren<QPushButton*>()) {
        button->setStyleSheet(buttonStyle);
    }
    // 设置QComboBox样式（完整版）
    QString comboxStyle3 = QString(
                               "QComboBox {"
                               "    background-color: %1;"           // 背景色
                               "    border: 2px solid %2;"          // 边框色
                               "    border-radius: 6px;"            // 圆角
                               "    color: %3;"                     // 文字颜色
                               "    padding: 6px 30px 6px 12px;"    // 重要：右侧留出箭头空间
                               "    font-weight: bold;"
                               "    min-height: 16px;"              // 最小高度
                               "}"
                               "QComboBox:hover {"
                               "    background-color: %4;"
                               "    border: 2px solid %2;"
                               "}"
                               "QComboBox:on { /* 下拉时 */"
                               "    background-color: %4;"
                               "    border-bottom-left-radius: 0;"
                               "    border-bottom-right-radius: 0;"
                               "}"
                               "QComboBox::drop-down {"
                               "    subcontrol-origin: padding;"
                               "    subcontrol-position: top right;"
                               "    width: 30px;"                   // 下拉箭头宽度
                               "    border-left: 1px solid %2;"     // 箭头区域左边框
                               "    border-top-right-radius: 5px;"  // 右上角圆角
                               "    border-bottom-right-radius: 5px;" // 右下角圆角
                               "}"
                               "QComboBox::down-arrow {"
                               "    image: url(:/icons/down_arrow.png);" // 自定义箭头图标
                               "    width: 12px;"
                               "    height: 12px;"
                               "}"
                               "QComboBox::down-arrow:on { /* 下拉时箭头 */"
                               "    top: 1px;"
                               "    left: 1px;"
                               "}"
                               "QComboBox QAbstractItemView {"
                               "    background-color: white;"
                               "    border: 2px solid %2;"
                               "    border-radius: 6px;"
                               "    selection-background-color: %2;"
                               "    selection-color: white;"
                               "    outline: none;"                 // 移除焦点虚线框
                               "    min-width: 200px;"              // 下拉列表最小宽度
                               "}"
                               "QComboBox QAbstractItemView::item {"
                               "    min-height: 30px;"              // 下拉项最小高度
                               "    padding: 5px 10px;"
                               "}"
                               "QComboBox QAbstractItemView::item:hover {"
                               "    background-color: %4;"
                               "    color: %3;"
                               "}"
                               "QComboBox QAbstractItemView::item:selected {"
                               "    background-color: %2;"
                               "    color: white;"
                               "}"
                               ).arg(backgroundColor, borderColor, textColor, hoverColor);

    // 应用到所有combox
    for (QComboBox *combo : ui->tabWidget->widget(3)->findChildren<QComboBox*>()) {
        combo->setStyleSheet(comboxStyle);
    }


    // 设置QLabel样式（与背景协调）
    QString labelStyle3 = QString(
                              "QLabel {"
                              "    background-color: transparent;"  // 透明背景
                              "    color: %1;"                      // 文字颜色
                              "    font-weight: bold;"
                              "    font-size: 15px;"
                              "    padding: 2px;"
                              "}"
                              "QLabel:hover {"
                              "    color: %2;"                      // 悬停时文字颜色
                              "}"
                              ).arg(backgroundColor, borderColor, textColor, hoverColor);

    // 应用到所有label
    for (QLabel *label : ui->tabWidget->widget(3)->findChildren<QLabel*>()) {
        label->setStyleSheet(labelStyle);
    }

    // 设置QLineEdit样式（解决显示不全）
    QString lineeditStyle3 = QString(
                                 "QLineEdit {"
                                 "    background-color: transparent;"
                                 "    border: 2px solid %1;"
                                 "    border-radius: 6px;"
                                 "    color: %2;"
                                 "    padding: 3px 5px;"                         // 增加内边距
                                 "    font-size: 14px;"                            // 增大字体
                                 "    font-weight: 700;"
                                 "    min-height: 16px;"                           // 设置最小高度
                                 "    selection-background-color: %1;"
                                 "    selection-color: white;"
                                 "}"
                                 "QLineEdit:focus {"
                                 "    border: 2px solid %3;"
                                 "    background-color: transparent;"
                                 "    outline: none;"
                                 "}"
                                 "QLineEdit:hover {"
                                 "    border: 2px solid %3;"
                                 "}"
                                 "QLineEdit::placeholder {"
                                 "    font-size: 14px;"                            // 占位符字体稍小
                                 "    color: rgba(%2, 0.6);"
                                 "}"
                                 ).arg(borderColor, textColor, hoverColor);
    // 应用到所有QLineEdit
    for (QLineEdit *lineEdit : ui->tabWidget->widget(3)->findChildren<QLineEdit*>()) {
        lineEdit->setStyleSheet(lineeditStyle);
    }

    // QSpinBox样式
    QString spinboxStyle3 = QString(
                                "QSpinBox {"
                                "    background-color: transparent;"  // 透明背景
                                "    border: 2px solid %1;"
                                "    border-radius: 6px;"
                                "    color: %2;"
                                "    padding: 3px 5px;"
                                "    font-size: 14px;"
                                "    font-weight: 700;"
                                "    min-height: 16px;"
                                "    selection-background-color: %1;"
                                "    selection-color: white;"
                                "}"
                                "QSpinBox:focus {"
                                "    border: 2px solid %3;"
                                "    background-color: transparent;"  // 焦点时也透明
                                "    outline: none;"
                                "}"
                                "QSpinBox:hover {"
                                "    border: 2px solid %3;"
                                "}"
                                "QSpinBox::up-button, QSpinBox::down-button {"
                                "    background-color: transparent;"
                                "    border: none;"
                                "    width: 16px;"
                                "}"
                                "QSpinBox::up-button:hover, QSpinBox::down-button:hover {"
                                "    background-color: rgba(255, 255, 255, 0.1);"
                                "}"
                                "QSpinBox::up-arrow, QSpinBox::down-arrow {"
                                "    width: 8px;"
                                "    height: 8px;"
                                "}"
                                "QSpinBox::up-arrow {"
                                "    image: url(:/icons/up_arrow.svg);"  // 如果有自定义图标
                                "}"
                                "QSpinBox::down-arrow {"
                                "    image: url(:/icons/down_arrow.svg);"  // 如果有自定义图标
                                "}"
                                ).arg(borderColor, textColor, hoverColor);

    // 应用到所有QSpinBox
    for (QSpinBox *spinBox : ui->tabWidget->widget(3)->findChildren<QSpinBox*>()) {
        spinBox->setStyleSheet(spinboxStyle);
    }

    // QDoubleSpinBox样式
    QString doublespinboxStyle = QString(
                                "QDoubleSpinBox {"
                                "    background-color: %1;"  // 透明背景
                                "    border: 2px solid %2;"
                                "    border-radius: 6px;"
                                "    color: %3;"
                                "    padding: 3px 5px;"
                                "    font-size: 14px;"
                                "    font-weight: 700;"
                                "    min-height: 16px;"
                                "    selection-background-color: %1;"
                                "    selection-color: blue;"
                                "}"
                                "QDoubleSpinBox:focus {"
                                "    border: 2px solid %3;"
                                "    background-color: %1;"  // 焦点时也透明
                                "    outline: none;"
                                "}"
                                "QDoubleSpinBox:hover {"
                                "    background-color: %2;"
                                "    border: 2px solid %2;"
                                "}"
                                "QDoubleSpinBox::up-button:hover, QSpinBox::down-button:hover {"
                                "    background-color: %2;"
                                "    border: 1px solid %2;"
                                "}"
                                ).arg(backgroundColor,borderColor, textColor, hoverColor);

    // 应用到所有QSpinBox
    for (QDoubleSpinBox *spinBox : ui->tabWidget->widget(3)->findChildren<QDoubleSpinBox*>()) {
        spinBox->setStyleSheet(doublespinboxStyle);
    }

    // 设置页面背景
    ui->textEditMsg->setStyleSheet(
        QString("background-color: %1;").arg(backgroundColor)
        );

    // QTextEdit样式
    QString texteditStyle = QString(
                                "QTextEdit {"
                                "    background-color: transparent;"  // 透明背景
                                "    border: 2px solid %1;"
                                "    border-radius: 6px;"
                                "    color: black;"
                                "    padding: 5px;"
                                "    font-size: 14px;"
                                "    font-weight: 200;"
                                "    selection-background-color: %1;"
                                "    selection-color: white;"
                                "}"
                                "QTextEdit:focus {"
                                "    border: 2px solid %3;"
                                "    background-color: transparent;"  // 焦点时也透明
                                "    outline: none;"
                                "}"
                                "QTextEdit:hover {"
                                "    border: 2px solid %3;"
                                "}"
                                "QTextEdit::placeholder {"
                                "    font-size: 14px;"
                                "    color: rgba(%2, 0.6);"
                                "    font-style: italic;"
                                "}"
                                "QScrollBar:vertical {"
                                "    background-color: transparent;"
                                "    width: 10px;"
                                "    margin: 0px;"
                                "}"
                                "QScrollBar::handle:vertical {"
                                "    background-color: rgba(%2, 0.3);"
                                "    border-radius: 5px;"
                                "    min-height: 20px;"
                                "}"
                                "QScrollBar::handle:vertical:hover {"
                                "    background-color: rgba(%2, 0.5);"
                                "}"
                                "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {"
                                "    background-color: transparent;"
                                "    height: 0px;"
                                "}"
                                ).arg(borderColor, textColor, hoverColor);

    // 应用到所有QTextEdit
    //for (QTextEdit *textEdit : ui->textEditMsg->findChildren<QTextEdit*>()) {
      //ui->textEditMsg->setStyleSheet(texteditStyle);
    //}

        ui->textEditMsg->setGeometry(50, 750, 10, 10);


      // 设置工装groupBox及其所有子控件样式
      QString groupBoxStyle = QString(
                                  "QGroupBox {"
                                  "    background-color: transparent;"
                                  "    border: 1px solid %1;"
                                  "    border-radius: 6px;"
                                  "    margin-top: 6px;"
                                  "    padding-top: 6px;"
                                  "    font-weight: bold;"
                                  "    color: %2;"
                                  "}"
                                  "QGroupBox::title {"
                                  "    subcontrol-origin: margin;"
                                  "    subcontrol-position: top left;"
                                  "    padding: 0 5px;"
                                  "}"
                                  // 设置groupBox内所有控件的样式
                                  "QGroupBox QLabel {"
                                  "    background-color: transparent;"
                                  "    color: %2;"
                                  "    font-weight: normal;"
                                  "    font-size: 14px;"
                                  "}"
                                  "QGroupBox QLineEdit {"
                                  "    background-color: transparent;"
                                  "    border: 1px solid %1;"
                                  "    border-radius: 4px;"
                                  "    color: %2;"
                                  "    padding: 3px;"
                                  "}"
                                  "QGroupBox QSpinBox {"
                                  "    background-color: transparent;"
                                  "    border: 1px solid %1;"
                                  "    border-radius: 4px;"
                                  "    color: %2;"
                                  "    padding: 3px;"
                                  "}"
                                  "QGroupBox QTextEdit {"
                                  "    background-color: transparent;"
                                  "    border: 1px solid %1;"
                                  "    border-radius: 4px;"
                                  "    color: %2;"
                                  "    padding: 3px;"
                                  "}"
                                  "QGroupBox QPushButton {"
                                  "    background-color: transparent;"
                                  "    border: 1px solid %1;"
                                  "    border-radius: 4px;"
                                  "    color: %2;"
                                  "    padding: 2px 4px;"
                                  "    font-size: 15px;"  // 添加字体大小
                                  "    font-weight: normal;"  // 可以添加字体粗细
                                  "}"
                                  "QGroupBox QPushButton:hover {"
                                  "    background-color: rgba(255, 255, 255, 0.1);"
                                  "    border: 1px solid %3;"
                                  "}"
                                  "QGroupBox QComboBox {"
                                  "    background-color: transparent;"
                                  "    border: 1px solid %1;"
                                  "    border-radius: 4px;"
                                  "    color: %2;"
                                  "    padding: 3px;"
                                  "}"
                                  "QGroupBox QCheckBox {"
                                  "    background-color: transparent;"
                                  "    color: %2;"
                                  "    spacing: 5px;"
                                  "}"
                                  "QGroupBox QRadioButton {"
                                  "    background-color: transparent;"
                                  "    color: %2;"
                                  "    spacing: 5px;"
                                  "}"
                                  ).arg(borderColor, textColor, hoverColor);

      // 应用到所有groupBox
      //for (QGroupBox *groupBox : ui->tabWidget->widget(0)->findChildren<QGroupBox*>()) {
          ui->groupBox->setStyleSheet(groupBoxStyle);
          ui->diffmode_comboBox->setStyleSheet(comboxStyle);
          ui->diocmd_comboBox->setStyleSheet(comboxStyle);
          ui->led_comboBox->setStyleSheet(comboxStyle);
          ui->stimoff_comboBox->setStyleSheet(comboxStyle);
          ui->comboBox->setStyleSheet(comboxStyle);
          ui->res_comboBox->setStyleSheet(comboxStyle);

          ui->uart0hand_pushButton->setStyleSheet(buttonStyle);
          ui->finddev_pushButton->setStyleSheet(buttonStyle);
          ui->disdev_pushButton->setStyleSheet(buttonStyle);

          ui->time_lineEdit->setStyleSheet(lineeditStyle);
          ui->time_lineEdit_2->setStyleSheet(lineeditStyle);

          ui->label_277->setStyleSheet(labelStyle);
          ui->label_182->setStyleSheet(labelStyle);
          ui->label_278->setStyleSheet(labelStyle);
          ui->label_275->setStyleSheet(labelStyle);

          ui->label_276->setStyleSheet(labelStyle);
          ui->label_279->setStyleSheet(labelStyle);
          ui->label_280->setStyleSheet(labelStyle);
          ui->label->setStyleSheet(labelStyle);


      //}


          QString tabWidgetStyle = QString(
                                       "QTabWidget::pane {"
                                       "    border: 2px solid %2;"
                                       "    background-color: %1;"
                                       "}"
                                       "QTabBar::tab {"
                                       "    background-color: %1;"
                                       "    color: %2;"
                                       "    padding: 8px 16px;"  // 增加内边距：8px上下，16px左右
                                       "    margin-right: 2px;"
                                       "    border: 2px solid %2;"
                                       "    border-bottom: none;"
                                       "    border-top-left-radius: 4px;"
                                       "    border-top-right-radius: 4px;"
                                       "    font-size: 13px;"
                                       "    min-width: 120px;"    // 设置最小宽度
                                       "    min-height: 30px;"   // 设置最小高度
                                       "}"
                                       "QTabBar::tab:selected {"
                                       "    background-color: %2;"
                                       "    color: %3;"
                                       "    font-weight: bold;"
                                       "    border-bottom: 1px solid transparent;"
                                       "}"
                                       "QTabBar::tab:hover:!selected {"
                                       "    background-color: rgba(255, 255, 255, 0.05);"
                                       "    color: %3;"
                                       "}"
                                       "QTabBar::tab:disabled {"
                                       "    color: rgba(%2, 0.5);"
                                       "}"
                                       "QTabBar::close-button {"
                                       "    image: url(:/icons/close.png);"
                                       "}"
                                       "QTabBar::close-button:hover {"
                                       "    background-color: %2;"
                                       "    border: 2px solid %2;"
                                       "}"
                                       ).arg(backgroundColor,borderColor, textColor, hoverColor);


          ui->tabWidget->setStyleSheet(tabWidgetStyle);




          /*页面5*/
          // 设置页面背景
          ui->tabWidget->widget(4)->setStyleSheet(
              QString("background-color: %1;").arg(backgroundColor)
              );

          // 设置按钮样式
          QString buttonStyle4 = QString(
                                     "QPushButton {"
                                     "    background-color: %1;"           // 使用页面背景色
                                     "    border: 2px solid %2;"
                                     "    border-radius: 6px;"
                                     "    color: %3;"
                                     "    padding: 5px 10px;"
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

          // 应用到所有按钮
          for (QPushButton *button : ui->tabWidget->widget(4)->findChildren<QPushButton*>()) {
              button->setStyleSheet(buttonStyle);
          }




          // 设置QLineEdit样式（解决显示不全）
          QString lineeditStyle4 = QString(
                                       "QLineEdit {"
                                       "    background-color: transparent;"
                                       "    border: 2px solid %1;"
                                       "    border-radius: 6px;"
                                       "    color: %2;"
                                       "    padding: 3px 5px;"                         // 增加内边距
                                       "    font-size: 14px;"                            // 增大字体
                                       "    font-weight: 700;"
                                       "    min-height: 16px;"                           // 设置最小高度
                                       "    selection-background-color: %1;"
                                       "    selection-color: white;"
                                       "}"
                                       "QLineEdit:focus {"
                                       "    border: 2px solid %3;"
                                       "    background-color: transparent;"
                                       "    outline: none;"
                                       "}"
                                       "QLineEdit:hover {"
                                       "    border: 2px solid %3;"
                                       "}"
                                       "QLineEdit::placeholder {"
                                       "    font-size: 14px;"                            // 占位符字体稍小
                                       "    color: rgba(%2, 0.6);"
                                       "}"
                                       ).arg(borderColor, textColor, hoverColor);
          // 应用到所有QLineEdit
          for (QLineEdit *lineEdit : ui->tabWidget->widget(4)->findChildren<QLineEdit*>()) {
              lineEdit->setStyleSheet(lineeditStyle);
          }



          // 设置QComboBox样式（完整版）
          QString comboxStyle4 = QString(
                                     "QComboBox {"
                                     "    background-color: %1;"           // 背景色
                                     "    border: 2px solid %2;"          // 边框色
                                     "    border-radius: 6px;"            // 圆角
                                     "    color: %3;"                     // 文字颜色
                                     "    padding: 6px 30px 6px 12px;"    // 重要：右侧留出箭头空间
                                     "    font-weight: bold;"
                                     "    min-height: 16px;"              // 最小高度
                                     "}"
                                     "QComboBox:hover {"
                                     "    background-color: %4;"
                                     "    border: 2px solid %2;"
                                     "}"
                                     "QComboBox:on { /* 下拉时 */"
                                     "    background-color: %4;"
                                     "    border-bottom-left-radius: 0;"
                                     "    border-bottom-right-radius: 0;"
                                     "}"
                                     "QComboBox::drop-down {"
                                     "    subcontrol-origin: padding;"
                                     "    subcontrol-position: top right;"
                                     "    width: 30px;"                   // 下拉箭头宽度
                                     "    border-left: 1px solid %2;"     // 箭头区域左边框
                                     "    border-top-right-radius: 5px;"  // 右上角圆角
                                     "    border-bottom-right-radius: 5px;" // 右下角圆角
                                     "}"
                                     "QComboBox::down-arrow {"
                                     "    image: url(:/icons/down_arrow.png);" // 自定义箭头图标
                                     "    width: 12px;"
                                     "    height: 12px;"
                                     "}"
                                     "QComboBox::down-arrow:on { /* 下拉时箭头 */"
                                     "    top: 1px;"
                                     "    left: 1px;"
                                     "}"
                                     "QComboBox QAbstractItemView {"
                                     "    background-color: white;"
                                     "    border: 2px solid %2;"
                                     "    border-radius: 6px;"
                                     "    selection-background-color: %2;"
                                     "    selection-color: white;"
                                     "    outline: none;"                 // 移除焦点虚线框
                                     "    min-width: 200px;"              // 下拉列表最小宽度
                                     "}"
                                     "QComboBox QAbstractItemView::item {"
                                     "    min-height: 30px;"              // 下拉项最小高度
                                     "    padding: 5px 10px;"
                                     "}"
                                     "QComboBox QAbstractItemView::item:hover {"
                                     "    background-color: %4;"
                                     "    color: %3;"
                                     "}"
                                     "QComboBox QAbstractItemView::item:selected {"
                                     "    background-color: %2;"
                                     "    color: white;"
                                     "}"
                                     ).arg(backgroundColor, borderColor, textColor, hoverColor);

          // 应用到所有combox
          for (QComboBox *combo : ui->tabWidget->widget(4)->findChildren<QComboBox*>()) {
              combo->setStyleSheet(comboxStyle);
          }


          // 设置QLabel样式（与背景协调）
          QString labelStyle4 = QString(
                                    "QLabel {"
                                    "    background-color: transparent;"  // 透明背景
                                    "    color: %1;"                      // 文字颜色
                                    "    font-weight: bold;"
                                    "    font-size: 15px;"
                                    "    padding: 2px;"
                                    "}"
                                    "QLabel:hover {"
                                    "    color: %2;"                      // 悬停时文字颜色
                                    "}"
                                    ).arg(backgroundColor, borderColor, textColor, hoverColor);

          // 应用到所有label
          for (QLabel *label : ui->tabWidget->widget(4)->findChildren<QLabel*>()) {
              label->setStyleSheet(labelStyle);
          }



    ui->label_12->setText(QString("%1 %2").arg(ui->label_12->text()).arg(SYSCOMMONINTERFACE::version));

    ui->ch2gatherctrl_pushButton->setCheckable(true);
    ui->gatherctrl_pushButton->setCheckable(true);


    setWindowFlags(this->windowFlags() | Qt::FramelessWindowHint | Qt::Dialog);
    setWindowModality(Qt::ApplicationModal);
    setWindowTitle(QString("%1").arg("自动化测试"));

    ui->minimumBtn->setMyIconType(FontType);
    ui->closeBtn->setMyIconType(FontType);

    ui->minimumBtn->setMyIconSource(MINIMIZE_FONT_ICON);
    ui->closeBtn->setMyIconSource(CLOSE_FONT_ICON);

    ui->minimumBtn->showIconContent();
    ui->closeBtn->showIconContent();

    ui->minimumBtn->setBackgroundStyle(true, NULL);
    ui->closeBtn->setBackgroundStyle(true, NULL);

    ui->minimumBtn->setFontColor("white");
    ui->closeBtn->setFontColor("white");
    ui->minimumBtn->setHoverFontColor("gray");
    ui->closeBtn->setHoverFontColor("gray");

}

void diffProductTest::DisableUI()
{
    if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_L3){

    }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_P3){

    }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_T2){

    }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_H3){

    }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HE2){

    }

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

    } else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){
        ui->uart0hand_pushButton->setEnabled(false);
        ui->diocmd_comboBox->setEnabled(false);
    }

    ui->tabWidget->hide();
}

void diffProductTest::enbleUI()
{

}


void diffProductTest::slot_ShowDiffProductTest()
{

    DisableUI();
    this->show();
    this->showMaximized();

    if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_MAGGATHER){
         Bledevstate.clear();
         Bledevstate = "DiscoveredState";
         ui->tabWidget->show();
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("连接从机设备成功")));
    }
}

void diffProductTest::on_minimumBtn_clicked()
{
    this->showMinimized();
}


void diffProductTest::on_closeBtn_clicked()
{

    this->close();
}

void diffProductTest::Slot_DevHeartTimeOutHand()
{

    testData.clear();
    payload.clear();

    bool ok;
    int currentIndex  = ui->curefanan_comboBox->currentIndex();
    curemin =  ui->curemin_lineEdit->text().toInt(&ok);
    curesec= ui->curesec_lineEdit->text().toInt(&ok);
    curestate = currentIndex;

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

        quint8 xianbosw = 0;
        quint16 highfwave = 0;
        quint16 lowfwave = 0;
        quint8 wdog = 0;
        // quint8 min = 0;
        // quint8 sec = 0;
        // quint8 fananstate = 0;
        quint8 appstate = 0;
        quint8 timedins = 0;

        if(curestate == 1){

             limitheartlog = 1;
            if(curesec == 0){
                if(curemin == 0){
                    curestate = 3;
                } else {
                    curesec = 59;
                    curemin--;
                }

            } else {
                curesec--;
            }

            ui->curemin_lineEdit->setText(QString("%1").arg(curemin));
            ui->curesec_lineEdit->setText(QString("%1").arg(curesec));

            testData.clear();
            payload.clear();



            //int currentIndex = ui->curefanan_comboBox->currentIndex();

            //curestate = currentIndex;

            curemin =  ui->curemin_lineEdit->text().toInt(&ok);
            curesec= ui->curesec_lineEdit->text().toInt(&ok);

            if(curestate == 3){
                curemin = 0;
                curesec = 0;
            }

            if(curemin == 0 && curesec == 0 ){

                ui->curefanan_comboBox->setCurrentIndex(3);
            }

            payload.append(static_cast<quint8>(xianbosw));
            payload.append(static_cast<quint8>(highfwave >> 8));
            payload.append(static_cast<quint8>(highfwave));
            payload.append(static_cast<quint8>(lowfwave >> 8));
            payload.append(static_cast<quint8>(lowfwave));
            payload.append(static_cast<quint8>(wdog));
            payload.append(static_cast<quint8>(curemin));
            payload.append(static_cast<quint8>(curesec));
            payload.append(static_cast<quint8>(curestate));/*0x00:待机;0x01:方案开始;0x02:方案暂停;0x03:方案停止(治疗结束，需要发送一次0x03)；*/
            payload.append(static_cast<quint8>(appstate));
            payload.append(static_cast<quint8>(timedins));

            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_CHECK_STATE_CMD,payload);
            if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            if(Bledevstate == "DiscoveredState"){
                    m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                    //AppendTextEditMessage(FormatOutputMessage(1,     tr("发送心跳指令参数是[%1]").arg(ByteArrConvStr(testData))));
                }

            }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

#if diffProductTest_USB_USETYPE == 1

#else

#endif
                if(pEditConfigDialog->sendByteArr(testData)>0){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送心跳指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
                }
            }
        } else if(curestate == 2){
            limitheartlog = 1;
            bool ok;
            curemin =  ui->curemin_lineEdit->text().toInt(&ok);
            curesec= ui->curesec_lineEdit->text().toInt(&ok);

            payload.append(static_cast<quint8>(xianbosw));
            payload.append(static_cast<quint8>(highfwave >> 8));
            payload.append(static_cast<quint8>(highfwave));
            payload.append(static_cast<quint8>(lowfwave >> 8));
            payload.append(static_cast<quint8>(lowfwave));
            payload.append(static_cast<quint8>(wdog));
            payload.append(static_cast<quint8>(curemin));
            payload.append(static_cast<quint8>(curesec));
            payload.append(static_cast<quint8>(curestate));/*0x00:待机;0x01:方案开始;0x02:方案暂停;0x03:方案停止(治疗结束，需要发送一次0x03)；*/
            payload.append(static_cast<quint8>(appstate));
            payload.append(static_cast<quint8>(timedins));

            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_CHECK_STATE_CMD,payload);
            if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

                if(Bledevstate == "DiscoveredState"){
                    m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                    //AppendTextEditMessage(FormatOutputMessage(1,     tr("发送心跳指令参数是[%1]").arg(ByteArrConvStr(testData))));
                }

            }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

                    //if(pEditConfigDialog->sendByteArr(testData)>0){
                //AppendTextEditMessage(FormatOutputMessage(1,     tr("发送心跳指令参数是[%1]").arg(ByteArrConvStr(testData))));
                //}
            }
        }else if(curestate == 3){
            bool ok;
            curemin =  0;
            curesec= 0;

            payload.append(static_cast<quint8>(xianbosw));
            payload.append(static_cast<quint8>(highfwave >> 8));
            payload.append(static_cast<quint8>(highfwave));
            payload.append(static_cast<quint8>(lowfwave >> 8));
            payload.append(static_cast<quint8>(lowfwave));
            payload.append(static_cast<quint8>(wdog));
            payload.append(static_cast<quint8>(curemin));
            payload.append(static_cast<quint8>(curesec));
            payload.append(static_cast<quint8>(curestate));/*0x00:待机;0x01:方案开始;0x02:方案暂停;0x03:方案停止(治疗结束，需要发送一次0x03)；*/
            payload.append(static_cast<quint8>(appstate));
            payload.append(static_cast<quint8>(timedins));

            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_CHECK_STATE_CMD,payload);
            if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

                if(Bledevstate == "DiscoveredState"){
                    m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                    //AppendTextEditMessage(FormatOutputMessage(1,     tr("发送心跳指令参数是[%1]").arg(ByteArrConvStr(testData))));
                }

            }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

                    //if(pEditConfigDialog->sendByteArr(testData)>0){
                //AppendTextEditMessage(FormatOutputMessage(1,     tr("发送心跳指令参数是[%1]").arg(ByteArrConvStr(testData))));
                //}
            }
                limitheartlog = 0;
            ui->curefanan_comboBox->setCurrentIndex(0);
        }


    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        quint8 val = 0;

    testData.append(0xAA);
    testData.append(0xA5);
    testData.append(0x0D);
    testData.append(0x03);

    testData.append(0x01);
    testData.append(0x04);
    testData.append(0x0a);
    testData.append(0xe7);

    testData.append(0x46);
    testData.append(val);
    testData.append(0x03);
    testData.append(0xb6);

    testData.append(val);
    testData.append(val);
    testData.append(val);
    testData.append(val);

    testData.append(0xFC);
    testData.append(0x6C);




        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            if(Bledevstate == "DiscoveredState"){
                m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                //AppendTextEditMessage(FormatOutputMessage(1,     tr("发送心跳指令参数是[%1]").arg(ByteArrConvStr(testData))));
            }

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

                if(pEditConfigDialog->sendByteArr(testData)>0){
                     //AppendTextEditMessage(FormatOutputMessage(1,     tr("发送心跳指令参数是[%1]").arg(ByteArrConvStr(testData))));
                 }
#if diffProductTest_USB_USETYPE == 1

#else

#endif
        }
    }





}

/*查找从机蓝牙设备*/
void diffProductTest::on_finddev_pushButton_clicked()
{
    /*清空日志信息*/
    testData.clear();
    payload.clear();
    hexStr.clear();
    formattedHex.clear();

    /*清空蓝牙信息*/
    m_DeviceInfoList.clear();
    m_CharacteristicList.clear();
    CharacteristicListidx = 0;
    ui->comboBox->clear();

    int overtimr = SYSCOMMONINTERFACE::GetQLineEditIntVal(ui->time_lineEdit);

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest && SYSCOMMONINTERFACE::xPlatFormProductType != SYSCOMMONINTERFACE::PlatFormProductType_MAGGATHER){
        /*使用工装nrf52832蓝牙*/
        BleDevStringList.clear();
        ui->comboBox->clear();

        # if 1
        quint8 timeout = overtimr;
        payload.append(timeout);
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_START_FIND_SLAVE_DEV,payload);
        #else
        static quint8 cnt = 0;
        QString str = "MD2-L36-TYPE-ERR";
        quint8 rssi = -66+128;

        payload.append(cnt++);
        QByteArray nameData = str.toUtf8();
        if (nameData.size() > 32) {
            nameData = nameData.left(32);  // 截断超出的部分
        } else {
            nameData.append(QByteArray(32 - nameData.size(), 0));  // 不足补0
        }
        payload.append(nameData);
        payload.append(rssi);

        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_REPORT_SLAVE_DEV,payload);


        #endif

    } else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){
      /*使用电脑蓝牙*/
        if(m_CustomBlueTooth == nullptr){
           // m_CustomBlueTooth = new CustomBlueTooth;
        }
        m_CustomBlueTooth->startScanDevic(overtimr*1000);

    }else {
        /*使用电脑蓝牙*/
          if(m_CustomBlueTooth == nullptr){
             // m_CustomBlueTooth = new CustomBlueTooth;
          }
          m_CustomBlueTooth->startScanDevic(overtimr*1000);

      }


    if(pEditConfigDialog->sendByteArr(testData)>0){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送查找设备指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
    }
#if diffProductTest_USB_USETYPE == 1

#else

#endif

}


void diffProductTest::AppendTextEditMessage(QString msg)
{
    ui->textEditMsg->append(msg);
    QTextCursor cursor=ui->textEditMsg->textCursor();
    cursor.movePosition(QTextCursor::End);
    ui->textEditMsg->setTextCursor(cursor);
}

void diffProductTest::SlotDeviceDiscovered(const QBluetoothDeviceInfo &info)
{
    QString targetblename = "MD2-";  // 替换为你的目标 UUID

    QStringList blefilterlist = SYSCOMMONINTERFACE::getBleFilterNames(SYSCOMMONINTERFACE::xPlatFormProductType);

    // 1. 阻断信号
    //ui->comboBox->blockSignals(true);

    foreach (const QString &name, blefilterlist) {
        //LogInfo("  %s", name.toUtf8().constData());
        if (info.name().contains(name, Qt::CaseInsensitive)) {
            m_DeviceInfoList.append(info);
            ui->comboBox->addItem(info.address().toString() + " - " + info.name());

            QString deviceInfo = QString("%1:%2)")
                                     .arg(info.name())         // 设备名称
                                     .arg(info.address().toString());  // MAC 地址

            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("收索到的有效蓝牙信息如下")));
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, deviceInfo));
        }
    }

    for (const QBluetoothDeviceInfo &device : m_DeviceInfoList) {
        QString deviceInfo = QString("%1:%2)")
        .arg(device.name())         // 设备名称
            .arg(device.address().toString());  // MAC 地址
        if (device.name().contains(targetblename, Qt::CaseInsensitive)) {
            //AppendTextEditMessage(FormatOutputMessage(1, QStringLiteral("收索到的有效蓝牙信息如下")));
            //AppendTextEditMessage(FormatOutputMessage(1, deviceInfo));
        }
    }
}


void diffProductTest::SlotServiceDiscovered(QBluetoothUuid uuid)
{

    m_ServiceUuidList.append(uuid);

    // 检查是否包含FF12服务ID
    if(QString(uuid.toString()).contains("ff12", Qt::CaseInsensitive))  // 不区分大小写
    {
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("查询到需要的UUID是")+QString(uuid.toString())));
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("开始查询UUID对应的特征值")+QString(uuid.toString())));
    }
}


void diffProductTest::on_comboBox_activated(int index)
{
    /*清空日志信息*/
    testData.clear();
    payload.clear();
    hexStr.clear();
    formattedHex.clear();

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest  && SYSCOMMONINTERFACE::xPlatFormProductType != SYSCOMMONINTERFACE::PlatFormProductType_MAGGATHER ){

    #if 1
        payload.append(static_cast<quint8>(index));
    #else

    #endif

    AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_START_CONNECT_SLAVE_DEV,payload);
    if(pEditConfigDialog->sendByteArr(testData)>0){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送连接设备指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
    }
#if diffProductTest_USB_USETYPE == 1

#else

#endif

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){
        m_CustomBlueTooth->stopScanDevice();
        QString deviceInfo = QString("%1 ( %2)").arg(m_DeviceInfoList.at(index).name()).arg(m_DeviceInfoList.at(index).address().toString());
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("连接目标蓝牙的信息")+deviceInfo));
        m_CustomBlueTooth->SlotConnectDevice(m_DeviceInfoList.at(index));

    } else {
        m_CustomBlueTooth->stopScanDevice();
        QString deviceInfo = QString("%1 ( %2)").arg(m_DeviceInfoList.at(index).name()).arg(m_DeviceInfoList.at(index).address().toString());
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("连接目标蓝牙的信息")+deviceInfo));
        m_CustomBlueTooth->SlotConnectDevice(m_DeviceInfoList.at(index));

    }
}

QBluetoothUuid diffProductTest:: findServiceWithFF12(const QList<QBluetoothUuid>& serviceList)
{
    for (const QBluetoothUuid& uuid : serviceList) {
        QString uuidStr = uuid.toString();
        if (uuidStr.contains("ff12", Qt::CaseInsensitive)) {
            return uuid;  // 返回匹配的 UUID
        }
    }
    return QBluetoothUuid();  // 没找到，返回空 UUID
}

void diffProductTest:: SlotFinishedServiceuuid()
{

    QBluetoothUuid m_uuid = findServiceWithFF12(m_ServiceUuidList);

    if (m_uuid.isNull()) {
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("UUID为空")));
        return;
    }
    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("查询目标蓝牙的所有UUID服务结束")));

    QLowEnergyService *service = m_CustomBlueTooth->CreateBlueService(m_uuid);


    if(service != NULL){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("创建UUID对应的服务成功！！！")+QString(m_uuid.toString())));
        m_CustomBlueTooth->ConnectService(service);

    }
}


void diffProductTest::SlotCharacteristicDiscovered(QLowEnergyCharacteristic ch)
{
    QString targetUuid = "5fc21d4ae340";  // 替换为你的目标 UUID
    QLowEnergyCharacteristic targetCharacteristic;
    m_CharacteristicList.append(ch);

    //ui->comboBoxCharacteristic->addItem(ch.uuid().toString() + " - " + ch.name());

    for (const QLowEnergyCharacteristic &characteristic : m_CharacteristicList) {


        if (characteristic.uuid().toString().contains(targetUuid, Qt::CaseInsensitive)) {

            if(characteristic.uuid().toString().contains("8653ff01", Qt::CaseInsensitive)){

            }
#if 0
    //ui->comboBoxCharacteristic->addItem(ch.uuid().toString() + " - " + ch.name());
            qDebug() << "Characteristic UUID:" << characteristic.uuid().toString();
            qDebug() << "Name:" << characteristic.name();
            qDebug() << "Value:" << characteristic.value();
            qDebug() << "Properties:" << characteristic.properties();
            qDebug() << "Handle:" << characteristic.handle();
            qDebug() << "----------------------------------";
#endif

            targetCharacteristic = characteristic;

            //AppendTextEditMessage(FormatOutputMessage(1, QStringLiteral("订阅服务")+QString(characteristic.uuid().toString())));
            m_CustomBlueTooth->OpenNotify(targetCharacteristic, true);
        }

    }

    for (int i = 0; i < m_CharacteristicList.size(); ++i) {
        if (m_CharacteristicList[i].uuid().toString().contains("8653ff01", Qt::CaseInsensitive)) {
            CharacteristicListidx = i;
            //LogInfo("CharacteristicListidx[%d]",CharacteristicListidx);
            //m_otaprocess->set_process_step(20);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("订阅服务完成-可以正常和目标蓝牙通信")));
            break;
        }
    }
}

QLowEnergyCharacteristic diffProductTest:: getwriteCharacteristic()
{
    QLowEnergyCharacteristic characteristic ;
    characteristic = m_CharacteristicList.at(CharacteristicListidx);
    return characteristic;
}

void diffProductTest::slot_DevConnStateChange(QString str)
{
    Bledevstate.clear();
    Bledevstate = str;
    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙连接状态[%1]").arg(str)));
    //LogInfo("%s",devstate.toUtf8().constData());
    if(Bledevstate == "DiscoveredState"){

        ui->finddev_pushButton->setEnabled(false);
        ui->tabWidget->show();
    } else {
        ui->finddev_pushButton->setEnabled(true);
        ui->tabWidget->hide();

    }


    if(LastBledevstate != Bledevstate){
        if(LastBledevstate == "DiscoveredState"){
            ui->comboBox->clear();
        }
        LastBledevstate.clear();
        LastBledevstate = Bledevstate;

    }



}


void diffProductTest::on_disdev_pushButton_clicked()
{
    /*清空日志信息*/
    testData.clear();
    payload.clear();
    hexStr.clear();
    formattedHex.clear();
    quint8 ret = 0;
    if(Bledevstate == "DiscoveredState"){   
        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest) {

            # if 0

            #else
               payload.append(static_cast<quint8>(ret));
            #endif

            AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_START_DISCONNECT_SLAVE_DEV,payload);
            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送断连设备指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }

#if diffProductTest_USB_USETYPE == 1

#else

#endif

        } else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){
            m_CustomBlueTooth->stopScanDevice();
            m_CustomBlueTooth->disconnectble();
            m_DeviceInfoList.clear();
            m_CharacteristicList.clear();
            CharacteristicListidx = 0;
            ui->comboBox->clear();
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙以断开")));
        }
    } else {
        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest) {

            # if 0

            #else
            payload.append(static_cast<quint8>(ret));
            #endif

            AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_START_DISCONNECT_SLAVE_DEV,payload);
            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送断连设备指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }

        }
    }

}





void diffProductTest:: SlotFinishedDiscovered()
{
    QString targetblename = "MD";  // 替换为你的目标 UUID
    int flag = 0;
    for (const QBluetoothDeviceInfo &device : m_DeviceInfoList) {
        QString deviceInfo = QString("%1:%2)")
        .arg(device.name())         // 设备名称
            .arg(device.address().toString());  // MAC 地址
        if (device.name().contains(targetblename, Qt::CaseInsensitive)) {
            flag = 1;
        }
    }

    if(flag == 1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙扫描蓝牙结束,选择对应的蓝牙设备")));

    } else {
        m_DeviceInfoList.clear();
        ui->comboBox->clear();

        int overtimr = SYSCOMMONINTERFACE::GetQLineEditIntVal(ui->time_lineEdit);

        m_CustomBlueTooth->startScanDevic(overtimr*1000);

        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙扫描蓝牙结束,没有找到对应名称的蓝牙设备,从新开始扫描")));
    }

}

void diffProductTest::SlotRecvParserByte(quint8 srcAddr, quint8 destAddr, quint8 cmd, const QByteArray &data)
{
    LogInfo("src %0x tar %0x cmd %0x",srcAddr,destAddr,cmd);
}

void diffProductTest::on_getdevstatus_pushButton_clicked()
{
    testData.clear();

    quint8 xianbosw = 0;
    quint16 highfwave = 0;
    quint16 lowfwave = 0;
    quint8 wdog = 0;
    // quint8 min = 0;
    // quint8 sec = 0;
    // quint8 fananstate = 0;
    quint8 appstate = 0;
    quint8 timedins = 0;
    bool ok;
    int currentIndex  = ui->curefanan_comboBox->currentIndex();
    curemin =  ui->curemin_lineEdit->text().toInt(&ok);
    curesec= ui->curesec_lineEdit->text().toInt(&ok);
    curestate = currentIndex;

# if 0
    if(xPlatFormProductType <= PlatFormProductType_P3){

        if(xPlatFormMode == PlatForm_AutoTest){
            curestate = currentIndex;
            curemin =  ui->curemin_lineEdit->text().toInt(&ok);
            curesec= ui->curesec_lineEdit->text().toInt(&ok);

            payload.append(static_cast<quint8>(xianbosw));
            payload.append(static_cast<quint8>(highfwave >> 8));
            payload.append(static_cast<quint8>(highfwave));
            payload.append(static_cast<quint8>(lowfwave >> 8));
            payload.append(static_cast<quint8>(lowfwave));
            payload.append(static_cast<quint8>(wdog));
            payload.append(static_cast<quint8>(curemin));
            payload.append(static_cast<quint8>(curesec));
            payload.append(static_cast<quint8>(curestate));/*0x00:待机;0x01:方案开始;0x02:方案暂停;0x03:方案停止(治疗结束，需要发送一次0x03)；*/
            payload.append(static_cast<quint8>(appstate));
            payload.append(static_cast<quint8>(timedins));

            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MDProductL3Cmd::APP_UART_CHECK_STATE_CMD,payload);
            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(FormatOutputMessage(1,     tr("发送心跳指令参数是[%1]").arg(ByteArrConvStr(testData))));
            }

        } else {

            curestate = currentIndex;
            curemin =  ui->curemin_lineEdit->text().toInt(&ok);
            curesec= ui->curesec_lineEdit->text().toInt(&ok);

            testData.append(static_cast<quint8>(xianbosw));
            testData.append(static_cast<quint8>(highfwave >> 8));
            testData.append(static_cast<quint8>(highfwave));
            testData.append(static_cast<quint8>(lowfwave >> 8));
            testData.append(static_cast<quint8>(lowfwave));
            testData.append(static_cast<quint8>(wdog));
            testData.append(static_cast<quint8>(curemin));
            testData.append(static_cast<quint8>(curesec));
            testData.append(static_cast<quint8>(curestate));/*0x00:待机;0x01:方案开始;0x02:方案暂停;0x03:方案停止(治疗结束，需要发送一次0x03)；*/
            testData.append(static_cast<quint8>(appstate));
            testData.append(static_cast<quint8>(timedins));

            testData = ProtocolParser::GetInstance()->PacketParserData(0x00,0x01,0x02,testData);
            AppendTextEditMessage(FormatOutputMessage(1, tr("查询设备状态")));
            m_CustomBlueTooth->WriteCharacteristic(getwriteCharacteristic(),testData);
        }

    }
#else

    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(static_cast<quint8>(xianbosw));
        payload.append(static_cast<quint8>(highfwave >> 8));
        payload.append(static_cast<quint8>(highfwave));
        payload.append(static_cast<quint8>(lowfwave >> 8));
        payload.append(static_cast<quint8>(lowfwave));
        payload.append(static_cast<quint8>(wdog));
        payload.append(static_cast<quint8>(curemin));
        payload.append(static_cast<quint8>(curesec));
        payload.append(static_cast<quint8>(curestate));/*0x00:待机;0x01:方案开始;0x02:方案暂停;0x03:方案停止(治疗结束，需要发送一次0x03)；*/
        payload.append(static_cast<quint8>(appstate));
        payload.append(static_cast<quint8>(timedins));
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_CHECK_STATE_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }



    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送设备心跳指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送设备心跳指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }

#if diffProductTest_USB_USETYPE == 1

#else

#endif
    }

#endif

}

void diffProductTest::HandleE1CmdData(QByteArray bufferByteArray)
{
      quint8 cmd = bufferByteArray.at(3);
      QByteArray data = bufferByteArray.mid(4);



      if(cmd == MDProductE1::APP_UART_OTA_HANDSHAKE_CMD){
         quint8 handshakeres = static_cast<quint8>(data.at(0));
         potaprocess->set_handshake_resault(handshakeres);
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("升级握手结果是%1").arg(handshakeres)));

     }else if(cmd == MDProductE1::APP_UART_OTA_APPTOBOOT_CMD){
          quint8 apptobootres = static_cast<quint8>(data.at(0));
          potaprocess->set_apptoboot_resault(apptobootres);
          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("APP跳转到BOOT结果是%1").arg(apptobootres)));

      } else if(cmd == MDProductE1::APP_UART_OTA_GET_SEED_CMD){
          quint32 seedres  = 0;
          quint8 seedres0 = static_cast<quint8>(data.at(0));
          quint8 seedres1 = static_cast<quint8>(data.at(1));
          quint8 seedres2 = static_cast<quint8>(data.at(2));
          quint8 seedres3 = static_cast<quint8>(data.at(3));

          seedres = (seedres0<<24)|(seedres1<<16)|(seedres2<<8)|seedres3;

          potaprocess->set_seed_res(seedres);
          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("获取到的随机数是%1").arg(seedres,0,16).toUtf8()
                                                           .constData()));

      } else if(cmd == MDProductE1::APP_UART_OTA_CAL_KEY_CMD){

          quint8 getkeyres = static_cast<quint8>(data.at(0));


          potaprocess->set_keys_res(getkeyres);
          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("密钥比对结果是%1").arg(getkeyres)));

      }   else if(cmd == MDProductE1::APP_UART_OTA_GET_START_ADDR_CMD){

          quint8 getstartaddrres = static_cast<quint8>(data.at(0));


          potaprocess->set_startaddr_res(getstartaddrres);
          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入起始地址结果是%1").arg(getstartaddrres)));

      }   else if(cmd == MDProductE1::APP_UART_OTA_GET_TOTAL_SIZE_CMD){

          quint8 gettotalsize = static_cast<quint8>(data.at(0));


          potaprocess->set_totalbyte_res(gettotalsize);
          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入总的长度结果是%1").arg(gettotalsize)));

      }   else if(cmd == MDProductE1::APP_UART_OTA_GET_EARSE_FLASH_CMD){

          quint8 earseflashres = static_cast<quint8>(data.at(0));


          potaprocess->set_earseflash_res(earseflashres);
          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("擦除升级区域flash区域结果是%1").arg(earseflashres)));

      }  else if(cmd == MDProductE1::APP_UART_OTA_GET_WRITE_DATA_CMD){

          quint8 block0 = static_cast<quint8>(data.at(0));
          quint8 block1 = static_cast<quint8>(data.at(1));
          quint8 writeres = static_cast<quint8>(data.at(2));
          quint16 block = (block0<<8)|block1;

          potaprocess->set_writeblock_res(block,writeres);
          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入第[%1]块的结果是[%2]").arg(block).arg(writeres)));

      } else if(cmd == MDProductE1::APP_UART_OTA_GET_CHECK_DATASUM_CMD){


          quint8 checkres = static_cast<quint8>(data.at(0));
          potaprocess->set_checksum_res(checkres);

          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("升级文件校验和的结果是[%1]").arg(checkres)));

      }  else if(cmd == MDProductE1::APP_UART_OTA_GET_BOOTTOAPP_CMD){


          quint8 boottoappres = static_cast<quint8>(data.at(0));
          potaprocess->set_boottoapp_res(boottoappres);

          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("BOOT跳转到APP的结果是[%1]").arg(boottoappres)));

      }

}

void diffProductTest::HandleL3CmdData(QByteArray bufferByteArray)
{
    quint8 srcaddr =  bufferByteArray.at(3);
    quint8 targeaddr = bufferByteArray.at(4);
    quint8 cmd = bufferByteArray.at(5);

    QByteArray data = bufferByteArray.mid(6);


     if(cmd == 0xF0){
        quint8 handshakeres = static_cast<quint8>(data.at(0));
        potaprocess->set_handshake_resault(handshakeres);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("升级握手结果是%1").arg(handshakeres)));

    }else if(cmd == 0xF1){
         quint8 apptobootres = static_cast<quint8>(data.at(0));
         potaprocess->set_apptoboot_resault(apptobootres);
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("APP跳转到BOOT结果是%1").arg(apptobootres)));

     } else if(cmd == 0xF2){
         quint32 seedres  = 0;
         quint8 seedres0 = static_cast<quint8>(data.at(0));
         quint8 seedres1 = static_cast<quint8>(data.at(1));
         quint8 seedres2 = static_cast<quint8>(data.at(2));
         quint8 seedres3 = static_cast<quint8>(data.at(3));

         seedres = (seedres0<<24)|(seedres1<<16)|(seedres2<<8)|seedres3;

         potaprocess->set_seed_res(seedres);
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("获取到的随机数是%1").arg(seedres,0,16).toUtf8()
                                                          .constData()));

     } else if(cmd == 0xF3){

         quint8 getkeyres = static_cast<quint8>(data.at(0));


         potaprocess->set_keys_res(getkeyres);
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("密钥比对结果是%1").arg(getkeyres)));

     }   else if(cmd == 0xF4){

         quint8 getstartaddrres = static_cast<quint8>(data.at(0));


         potaprocess->set_startaddr_res(getstartaddrres);
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入起始地址结果是%1").arg(getstartaddrres)));

     }   else if(cmd == 0xF5){

         quint8 gettotalsize = static_cast<quint8>(data.at(0));


         potaprocess->set_totalbyte_res(gettotalsize);
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入总的长度结果是%1").arg(gettotalsize)));

     }   else if(cmd == 0xF6){

         quint8 earseflashres = static_cast<quint8>(data.at(0));


         potaprocess->set_earseflash_res(earseflashres);
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("擦除升级区域flash区域结果是%1").arg(earseflashres)));

     }  else if(cmd == 0xF7){

         quint8 block0 = static_cast<quint8>(data.at(0));
         quint8 block1 = static_cast<quint8>(data.at(1));
         quint8 writeres = static_cast<quint8>(data.at(2));
         quint16 block = (block0<<8)|block1;

         potaprocess->set_writeblock_res(block,writeres);
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入第[%1]块的结果是[%2]").arg(block).arg(writeres)));

     } else if(cmd == 0xF8){


         quint8 checkres = static_cast<quint8>(data.at(0));
         potaprocess->set_checksum_res(checkres);

         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("升级文件校验和的结果是[%1]").arg(checkres)));

     }  else if(cmd == 0xF9){


         quint8 boottoappres = static_cast<quint8>(data.at(0));
         potaprocess->set_boottoapp_res(boottoappres);

         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("BOOT跳转到APP的结果是[%1]").arg(boottoappres)));

     }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_CHECK_STATE_CMD){

      if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

          return;
      }

      if(limitheartlog == 1){
          return;
      }

    quint8 batstatus = static_cast<quint8>(data.at(0));//0x01为电池充满，0x02为电池欠电，0x03为电池充电中，0x04电池放电中, 0x05电池异常；

    quint8 batvol1 = static_cast<quint8>(data.at(1));
    quint8 batvol2 = static_cast<quint8>(data.at(2));
    quint8 batvol3 = static_cast<quint8>(data.at(3));
    quint8 batvol4 = static_cast<quint8>(data.at(4));

    float batvol = (batvol1<<24)|(batvol2<<16)|(batvol3<<8)|(batvol4<<0);
    batvol/=1000.0;

    quint8 bletemp = static_cast<quint8>(data.at(5));
    quint8 gd1temp = static_cast<quint8>(data.at(6));
    quint8 gd2temp = static_cast<quint8>(data.at(7));



    quint8 byte = static_cast<quint8>(data.at(8));

    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("工作状态是[%1]").arg(byte,0,16).toUtf8()));

    quint8 chastim  = (byte >> 1) & 0x01; // 第1位
    quint8 chbstim  = (byte >> 2) & 0x01; // 第2位

    quint8 chagather  =  (byte >> 3) & 0x01; // 第3位
    quint8 chbgather  =  (byte >> 4) & 0x01; // 第4位

    quint8 bengfa  = (byte >> 5) & 0x01; // 第5位


    quint8 pressgather  = (byte >> 6) & 0x01; // 第6位


    quint8 blexhaoh = static_cast<quint8>(data.at(9));
    quint8 blexhaol = static_cast<quint8>(data.at(10));

    quint8 ecstatus = static_cast<quint8>(data.at(11));

    if (ecstatus == 1) {
        ui->ecstatuslabel->setText(tr("已插入"));
        ui->ecstatuslabel->setProperty("class", "status-exist");
    } else {
        ui->ecstatuslabel->setText(tr("未插入"));
        ui->ecstatuslabel->setProperty("class", "status-none");
    }
    ui->ecstatuslabel->style()->unpolish(ui->ecstatuslabel);
    ui->ecstatuslabel->style()->polish(ui->ecstatuslabel);


    quint8 batpercent = static_cast<quint8>(data.at(12));

    quint8 byte1 = static_cast<quint8>(data.at(13));

    quint8 ledstatus = static_cast<quint8>(data.at(14));
    if(ledstatus == 0){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("设备上电灯语")));
    }else if(ledstatus == 1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("设备空闲灯语")));
    }else if(ledstatus == 2){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("设备开始治疗灯语")));
    }else if(ledstatus == 3){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("设备暂停治疗灯语")));
    }else if(ledstatus == 4){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("设备结束治疗灯语")));
    }else if(ledstatus == 5){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("设备OTA升级正常灯语")));
    }else if(ledstatus == 6){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("设备OTA升级异常灯语")));
    }else if(ledstatus == 7){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("设备充电中灯语")));
    }else if(ledstatus == 8){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("设备下电灯语")));
    }else if(ledstatus == 9){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("设备灯语初始化")));
    }

    quint8 cxu = static_cast<quint8>(data.at(15));
    if(cxu == 0xff){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("固件BOOT跳转失败")));
    } else if(cxu == 0x03){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD1固件BOOT跳转失败")));
    } else if(cxu == 0x02){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD2固件BOOT跳转失败")));
    } else if(cxu == 0) {
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("固件都在APP中")));
    }

    //AppendTextEditMessage(FormatOutputMessage(1, QStringLiteral("握手信息是[%1]").arg(byte1,0,16).toUtf8()));

    quint8 blegd1handshakeing      = (byte1 >> 0) & 0x01; // 第0位
    quint8 blegd1handshakeovertime = (byte1 >> 1) & 0x01; // 第1位
    quint8 blegd1handshakesucess   = (byte1 >> 2) & 0x01; // 第2位

    quint8 gd1gd2shakehanding      = (byte1 >> 3) & 0x01; // 第3位
    quint8 gd1gd2shakehandover     = (byte1 >> 4) & 0x01; // 第4位
    quint8 blegd1gd2shakehandsucess= (byte1 >> 5) & 0x01; // 第5位（注意用英文分号）

    //quint8 blegd1gd2shakehandsucess= (byte1 >> 6) & 0x01; // 第5位（注意用英文分号）

    if(blegd1gd2shakehandsucess == 1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙板和GD1以及GD2握手通信成功")));
    } else {

        if(gd1gd2shakehandover == 1){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD1和GD2握手超时")));
        } else if(gd1gd2shakehanding == 1){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD1和GD2握手中")));
        }else{
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD1和GD2握失败")));
        }

        if(blegd1handshakeovertime == 1){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙和GD1握手超时")));
        } else if(blegd1handshakeing == 1){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙和GD1握手中")));
        }else if(blegd1handshakesucess == 1){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙和GD1握手成功")));
        } else{
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙和GD1握失败")));
        }


    }



    if(ecstatus == 1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("加密电极存在")));
    } else {
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("加密电极不存在")));
    }
    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙板温度是[%1]GD1板温度是[%2]GD2板温度是[%3]").arg(bletemp).arg(gd1temp).arg(gd2temp)));
    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电池状态是[%1]电压是[%2V]电压百分比是[%3]").arg(batstatus).arg(batvol, 0, 'f', 3).arg(batpercent)));

    if(chastim && chbstim){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("双通道电刺激开启")));
    }else if(chastim == 1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道A电刺激开启")));
    }else if(chbstim == 1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道B电刺激开启")));
    }

    if(chagather && chbgather){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("双通道采集开启")));
    }else if(chagather == 1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道A采集开启")));
    }else if(chbgather == 1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道B采集开启")));
    }

    if(bengfa == 1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("泵阀开启")));
    }
    if(pressgather == 1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("P通道压力采集开启")));
    }

    if(byte == 0){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("工作空闲")));
    }



    } else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_EMG_RMS_RESPONSE_CMD){

        if(srcaddr == MDProductL3 :: MultiChipTargetAddress ::Master_GD){

            double smoothedValue = 0.0;
            ch1gatherrms.clear();
            ch1gatherrms.append(static_cast<quint8>(data.at(0)));
            ch1gatherrms.append(static_cast<quint8>(data.at(1)));
            ch1gatherrms.append(static_cast<quint8>(data.at(2)));
            ch1gatherrms.append(static_cast<quint8>(data.at(3)));
            ch1gatherrms.append(static_cast<quint8>(data.at(4)));
            ch1gatherrms.append(static_cast<quint8>(data.at(5)));
            ch1gatherrms.append(static_cast<quint8>(data.at(6)));
            ch1gatherrms.append(static_cast<quint8>(data.at(7)));
            ch1gatherrms.append(static_cast<quint8>(data.at(8)));
            ch1gatherrms.append(static_cast<quint8>(data.at(9)));

            quint16 val0 = static_cast<quint16>(ch1gatherrms.at(0))<<8;
            quint8  val1 = static_cast<quint8>(ch1gatherrms.at(1));

            quint16 val2 = static_cast<quint16>(ch1gatherrms.at(2))<<8;
            quint8  val3 = static_cast<quint8>(ch1gatherrms.at(3));

            quint16 val4 = static_cast<quint16>(ch1gatherrms.at(4))<<8;
            quint8  val5 = static_cast<quint8>(ch1gatherrms.at(5));

            quint16 val6 = static_cast<quint16>(ch1gatherrms.at(6))<<8;
            quint8  val7 = static_cast<quint8>(ch1gatherrms.at(7));

            quint16 val8 = static_cast<quint16>(ch1gatherrms.at(8))<<8;
            quint8  val9 = static_cast<quint8>(ch1gatherrms.at(9));

            ch1gatherrmsval = (val0|val1)+ (val2|val3)+ (val4|val5)+ (val6|val7);
            ch1gatherrmsfreq  = (val8|val9)/10.0;
            ch1gatherrmsval/=4.0;

#if 1
            movingAverageWindow = ui->pinhua_lineEdit->text().toInt();
            ch1emgDataBuffer.append(ch1gatherrmsval);

            if(ch1emgDataBuffer.size()>1024){
                ch1emgDataBuffer.clear();
            }

            if(ch1emgDataBuffer.size() > movingAverageWindow) {
                ch1emgDataBuffer.removeFirst();
            }

             smoothedValue = std::accumulate(ch1emgDataBuffer.begin(), ch1emgDataBuffer.end(), 0.0) / ch1emgDataBuffer.size();


            ui->chafreq_lineEdit->setText(QString::number(ch1gatherrmsfreq, 'f', 2));
            ui->chajd_lineEdit->setText(QString::number(smoothedValue, 'f', 2));
#endif


            if(ch1timesampflag == 1){
                ch1timesampflag = 0;
                m_ch1gathertime = QTime::currentTime();
            } else {

            }

           ch1timestamp =m_ch1gathertime.elapsed()/1000.0;

            if (ch1timestamp > m_ch1gatherxAxisStart + 10)
            {

                ui->ch1_widget->xAxis->setRange(m_ch1gatherxAxisStart + 10, m_ch1gatherxAxisStart + 20);
            }

            ui->ch1_widget->graph(0)->addData(ch1timestamp,smoothedValue );
            ui->ch1_widget->replot();
            if (ch1timestamp > m_ch1gatherxAxisStart + 10)
            {
                m_ch1gatherxAxisStart += 10;
            }


        } else if(srcaddr == MDProductL3 :: MultiChipTargetAddress ::SLave_GD){
            double smoothedValue = 0.0;
            ch2gatherrms.clear();
            ch2gatherrms.append(static_cast<quint8>(data.at(0)));
            ch2gatherrms.append(static_cast<quint8>(data.at(1)));
            ch2gatherrms.append(static_cast<quint8>(data.at(2)));
            ch2gatherrms.append(static_cast<quint8>(data.at(3)));
            ch2gatherrms.append(static_cast<quint8>(data.at(4)));
            ch2gatherrms.append(static_cast<quint8>(data.at(5)));
            ch2gatherrms.append(static_cast<quint8>(data.at(6)));
            ch2gatherrms.append(static_cast<quint8>(data.at(7)));
            ch2gatherrms.append(static_cast<quint8>(data.at(8)));
            ch2gatherrms.append(static_cast<quint8>(data.at(9)));

            quint16 val0 = static_cast<quint16>(ch2gatherrms.at(0))<<8;
            quint8  val1 = static_cast<quint8>(ch2gatherrms.at(1));

            quint16 val2 = static_cast<quint16>(ch2gatherrms.at(2))<<8;
            quint8  val3 = static_cast<quint8>(ch2gatherrms.at(3));

            quint16 val4 = static_cast<quint16>(ch2gatherrms.at(4))<<8;
            quint8  val5 = static_cast<quint8>(ch2gatherrms.at(5));

            quint16 val6 = static_cast<quint16>(ch2gatherrms.at(6))<<8;
            quint8  val7 = static_cast<quint8>(ch2gatherrms.at(7));

            quint16 val8 = static_cast<quint16>(ch2gatherrms.at(8))<<8;
            quint8  val9 = static_cast<quint8>(ch2gatherrms.at(9));

            ch2gatherrmsval = (val0|val1)+ (val2|val3)+ (val4|val5)+ (val6|val7);
            ch2gatherrmsfreq  = (val8|val9)/10.0;
            ch2gatherrmsval/=4.0;

#if 1
            movingAverageWindow = ui->pinhua_lineEdit->text().toInt();
            ch2emgDataBuffer.append(ch2gatherrmsval);

            if(ch2emgDataBuffer.size()>1024){
                ch2emgDataBuffer.clear();
            }

            if(ch2emgDataBuffer.size() > movingAverageWindow) {
                ch2emgDataBuffer.removeFirst();
            }

            smoothedValue = std::accumulate(ch2emgDataBuffer.begin(), ch2emgDataBuffer.end(), 0.0) / ch2emgDataBuffer.size();


            ui->chbfreq_lineEdit->setText(QString::number(ch2gatherrmsfreq, 'f', 2));
            ui->chbjd_lineEdit->setText(QString::number(smoothedValue, 'f', 2));
#endif

            if(ch2timesampflag == 1){
                ch2timesampflag = 0;
                m_ch2gathertime = QTime::currentTime();
            } else {

            }

            ch2timestamp =m_ch2gathertime.elapsed()/1000.0;

            if (ch2timestamp > m_ch2gatherxAxisStart + 10)
            {

                ui->ch2_widget->xAxis->setRange(m_ch2gatherxAxisStart + 10, m_ch2gatherxAxisStart + 20);
            }

            ui->ch2_widget->graph(0)->addData(ch2timestamp,smoothedValue );
            ui->ch2_widget->replot();
            if (ch2timestamp > m_ch2gatherxAxisStart + 10)
            {
                m_ch2gatherxAxisStart += 10;
            }

        }
    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_SET_AIRPRESS_RESPONSE_CMD){

        pressbytearr.clear();
        pressbytearr.append(static_cast<quint8>(data.at(0)));
        pressbytearr.append(static_cast<quint8>(data.at(1)));
        pressbytearr.append(static_cast<quint8>(data.at(2)));
        pressbytearr.append(static_cast<quint8>(data.at(3)));
        pressbytearr.append(static_cast<quint8>(data.at(4)));
        pressbytearr.append(static_cast<quint8>(data.at(5)));
        pressbytearr.append(static_cast<quint8>(data.at(6)));
        pressbytearr.append(static_cast<quint8>(data.at(7)));


        quint16 val0 = static_cast<quint16>(pressbytearr.at(0))<<8;
        quint8  val1 = static_cast<quint8>(pressbytearr.at(1));

        quint16 val2 = static_cast<quint16>(pressbytearr.at(2))<<8;
        quint8  val3 = static_cast<quint8>(pressbytearr.at(3));

        quint16 val4 = static_cast<quint16>(pressbytearr.at(4))<<8;
        quint8  val5 = static_cast<quint8>(pressbytearr.at(5));

        quint16 val6 = static_cast<quint16>(pressbytearr.at(6))<<8;
        quint8  val7 = static_cast<quint8>(pressbytearr.at(7));

        gatherpressval = (val0|val1)+ (val2|val3)+ (val4|val5)+ (val6|val7);

        gatherpressval/=4.0;

        gatherpressval/=10;

        if(timesampflag == 1){
            timesampflag = 0;
            m_gathertime = QTime::currentTime();

        } else {

        }

        pressmovingAverageWindow = ui->presspinhua_lineEdit->text().toInt();
        // 在数据处理部分

        if(pressDataBuffer.size()>1024){
            pressDataBuffer.clear();
        }

        pressDataBuffer.append(gatherpressval);
        if(pressDataBuffer.size() > pressmovingAverageWindow) {
            pressDataBuffer.removeFirst();
        }

        double smoothedValue = std::accumulate(pressDataBuffer.begin(), pressDataBuffer.end(), 0.0) / pressDataBuffer.size();

        timestamp = m_gathertime.elapsed()/1000.0;

        if (timestamp > m_gatherxAxisStart + 10)
        {

            ui->qiya_widget->xAxis->setRange(m_gatherxAxisStart + 10, m_gatherxAxisStart + 20);
        }

        ui->cqgather_lineEdit->setText(QString::number(smoothedValue, 'f', 2));

        ui->qiya_widget->graph(0)->addData(timestamp, smoothedValue);


        ui->qiya_widget->replot();

        if (timestamp > m_gatherxAxisStart + 10)
        {
            m_gatherxAxisStart += 10;
        }



    } else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_READ_FW_CMD){

        quint8 bleverh = static_cast<quint8>(data.at(0));
        quint8 bleverm = static_cast<quint8>(data.at(1));
        quint8 bleverl = static_cast<quint8>(data.at(2));

        quint8 gd1verh = static_cast<quint8>(data.at(3));
        quint8 gd1verm = static_cast<quint8>(data.at(4));
        quint8 gd1verl = static_cast<quint8>(data.at(5));

        quint8 gd2verh = static_cast<quint8>(data.at(6));
        quint8 gd2verm = static_cast<quint8>(data.at(7));
        quint8 gd2verl = static_cast<quint8>(data.at(8));


        QString blever = SYSCOMMONINTERFACE::generateVersionString(bleverh,bleverm,bleverl);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙板固件版本号是[%1]").arg(blever)));

        QString gd1qver = SYSCOMMONINTERFACE::generateVersionString(gd1verh,gd1verm,gd1verl);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD1板固件版本号是[%1]").arg(gd1qver)));

        QString gd2qver = SYSCOMMONINTERFACE::generateVersionString(gd2verh,gd2verm,gd2verl);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD2板固件版本号是[%1]").arg(gd2qver)));
    } else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_HANDSHAKE_CMD){

        quint8 series = static_cast<quint8>(data.at(0));
        quint8 type = static_cast<quint8>(data.at(1));
        quint8 bleyj = static_cast<quint8>(data.at(2));
        quint8 gdyj = static_cast<quint8>(data.at(3));

        quint8 bleverh = static_cast<quint8>(data.at(4));
        quint8 bleverm = static_cast<quint8>(data.at(5));
        quint8 bleverl = static_cast<quint8>(data.at(6));

        quint8 gd1verh = static_cast<quint8>(data.at(7));
        quint8 gd1verm = static_cast<quint8>(data.at(8));
        quint8 gd1verl = static_cast<quint8>(data.at(9));

        quint8 gd2verh = static_cast<quint8>(data.at(10));
        quint8 gd2verm = static_cast<quint8>(data.at(11));
        quint8 gd2verl = static_cast<quint8>(data.at(12));

        quint8 firstpwr = static_cast<quint8>(data.at(13));

        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("产品系列号是[0x%1]设备类型是[0x%2]").arg(series,0,16).arg(type,0,16)));
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("系统板硬件版本号是[%1]功能板硬件版本号是[%2]").arg(bleyj).arg(gdyj)));

        QString blever = SYSCOMMONINTERFACE::generateVersionString(bleverh,bleverm,bleverl);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("蓝牙板固件版本号是[%1]").arg(blever)));

        QString gd1qver = SYSCOMMONINTERFACE::generateVersionString(gd1verh,gd1verm,gd1verl);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD1板固件版本号是[%1]").arg(gd1qver)));

        QString gd2qver = SYSCOMMONINTERFACE::generateVersionString(gd2verh,gd2verm,gd2verl);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD2板固件版本号是[%1]").arg(gd2qver)));

        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("首次上电标志是[%1]").arg(firstpwr)));
    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_WRITE_EEPROM_CMD){

        quint8 block = static_cast<quint8>(data.at(0));
        quint8 blockres = static_cast<quint8>(data.at(1));

        if(blockres == 0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入蓝牙第[%1]块成功").arg(block)));
        } else if(blockres == 1){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入蓝牙第[%1]块失败由于块号不符合要求").arg(block)));
        }else if(blockres == 2){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入蓝牙第[%1]块失败由于擦除flash失败").arg(block)));
        }else if(blockres == 3){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入蓝牙第[%1]块失败由于写入flash失败").arg(block)));
        } else {

        }

    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_READ_EEPROM_CMD){

        ui->bleblockreadshow_comboBox->clear();
        quint8 block  =   static_cast<quint8>(data.at(0));

        if(block == 0){
            quint8 type  =   static_cast<quint8>(data.at(1));
            quint16 year  =   static_cast<quint8>(data.at(2))+2000;
            quint8 month  =   static_cast<quint8>(data.at(3));

            quint8 byte4 = static_cast<quint8>(data.at(4));
            quint8 byte5 = static_cast<quint8>(data.at(5));
            quint8 byte6 = static_cast<quint8>(data.at(6));
            quint32 number = (byte4 << 16) | (byte5 << 8) | byte6;
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("读取蓝牙第[%1]块类型是[%2]年份是[%3]月份是[%4]序列号是[%5]").arg(block).arg(type,2,16).arg(year).arg(month).arg(number)));

            // 生成显示字符串
            QHash<QString, quint8> reverseTypeMap = SYSCOMMONINTERFACE::buildReverseMap(SYSCOMMONINTERFACE::L3DevtypeMap);
            QString displayText = SYSCOMMONINTERFACE::generateBleNameDisplayString(type, year, month, number,reverseTypeMap);
            displayText.prepend("MD2-");
            // 更新 QComboBox
            SYSCOMMONINTERFACE::updateComboBox(ui->bleblockreadshow_comboBox, displayText);
        } else if(block == 1){

            quint16 year  =   static_cast<quint8>(data.at(1))+2000;
            quint8 month  =   static_cast<quint8>(data.at(2));
            quint8 day =   static_cast<quint8>(data.at(3));

            QString displayText = SYSCOMMONINTERFACE::generatedevDisplayActiveDataString(year,month,day);
            SYSCOMMONINTERFACE::updateComboBox(ui->bleblockreadshow_comboBox, displayText);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("读取蓝牙第[%1]块年份是[%3]月份是[%4]日期[%5]").arg(block).arg(year).arg(month).arg(day)));
        }else if(block == 6){
            quint8 percent   =   static_cast<quint8>(data.at(1));
            if(percent == 3){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("没有存到电量百分比")));
            } else if(percent == 1){
                percent = 100;
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("读取蓝牙第[%1]块电量百分比是[%2]").arg(block).arg(percent)));
            } else {
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("读取蓝牙第[%1]块电量百分比是[%2]").arg(block).arg(percent)));
            }

        }


    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_READ_AGING_RESAULT_CMD){

        quint8 reslaohua = static_cast<quint8>(data.at(0));
        quint8 month = static_cast<quint8>(data.at(1));
        quint8 day = static_cast<quint8>(data.at(2));
        quint8 hour = static_cast<quint8>(data.at(3));
        quint8 min = static_cast<quint8>(data.at(4));

        if(srcaddr ==2 ){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD1返回老化[%1]月[%2]日[%3]时[%4]分结果是[%5]").arg(month).arg(day).arg(hour).arg(min).arg(reslaohua)));
        } else if(srcaddr == 3){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD2返回老化[%1]月[%2]日[%3]时[%4]分结果是[%5]").arg(month).arg(day).arg(hour).arg(min).arg(reslaohua)));
        }

    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_SET_START_AGING_CMD){

        quint8 resstim = static_cast<quint8>(data.at(0));
        if(resstim == 0){
            if(srcaddr == 0x02){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道A老化开始失败")));
            } else if(srcaddr == 0x03){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道B老化开始失败")));
            }

        } else if(resstim ==1){
            if(srcaddr == 0x02){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道A老化开始成功")));
            } else if(srcaddr == 0x03){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道B老化开始成功")));
            }
        }

    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_HIGH_FREQ_CMD){

        quint8 res = static_cast<quint8>(data.at(0));
        if(srcaddr ==2 ){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD1返回设置高通滤波参数是[%1]").arg(res)));
        } else if(srcaddr == 3){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD2返回设置高通滤波参数是[%1]").arg(res)));
        }
    } else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_ERR_CODE_CMD){

         quint8 byte0 = static_cast<quint8>(data.at(0));

        if(srcaddr ==1 ){
            curBleErrcode.data = byte0;
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("BLE故障数据[%1]").arg(byte0)));
            if(curBleErrcode.bits.badcbaterr != LastBleErrcode.bits.badcbaterr){
                if(curBleErrcode.bits.badcbaterr){
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("BLEADC异常")));
                }else {
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("BLEADC异常恢复")));
                }

            }
            if(curBleErrcode.bits.buarttxerr != LastBleErrcode.bits.buarttxerr){
                if(curBleErrcode.bits.buarttxerr){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("BLE串口异常")));
                }else {
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("BLE串口异常恢复")));
                }
            }

            if(curBleErrcode.bits.biicerr != LastBleErrcode.bits.biicerr){
                if(curBleErrcode.bits.biicerr){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("BLEIIC异常")));
                }else {
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("BLEIIC异常恢复")));
                }

            }

            LastBleErrcode.data = curBleErrcode.data;




        }else if(srcaddr == 2){

             curGdMasterErrcode.data = byte0;
              AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD1故障数据[%1]").arg(byte0)));

             if(LastGdMasterErrcode.bits.ch1MosTemperr != curGdMasterErrcode.bits.ch1MosTemperr){
                 if(curGdMasterErrcode.bits.ch1MosTemperr){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道AMOS过温")));
                 } else {
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道AMOS温度恢复正常")));
                 }
             }

            if(LastGdMasterErrcode.bits.ch1stimboostvolerr != curGdMasterErrcode.bits.ch1stimboostvolerr){
                if(curGdMasterErrcode.bits.ch1stimboostvolerr){
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道ABOOST升压异常")));
                 } else {
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道ABOOST升压恢复正常")));
                 }
            }

             if(LastGdMasterErrcode.bits.pumperr != curGdMasterErrcode.bits.pumperr){
                 if(curGdMasterErrcode.bits.pumperr){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("充电泵发生故障")));
                 } else {
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("充电泵故障恢复")));
                 }
             }

             if(LastGdMasterErrcode.bits.reserr != curGdMasterErrcode.bits.reserr){

                 if(curGdMasterErrcode.bits.reserr == 1){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道1发生人体阻抗过大故障")));
                    QMessageBox::critical(this, "电流限制提示",
                        tr("通道一最大可调电流值是[%1]MA，请调整姿势或者更换电极片")
                        .arg(gd1CurrentMax));
                 } else {
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道1人体阻抗过大故障恢复")));
                 }
                 LastGdMasterErrcode.bits.reserr = curGdMasterErrcode.bits.reserr;
             }



             //LastGdMasterErrcode.data = curGdMasterErrcode.data;
        }else if(srcaddr == 3){


            curGdSlaveErrcode.data = byte0;
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("GD2故障数据[%1]").arg(byte0)));

            if(curGdSlaveErrcode.bits.ch2MosTemperr != LastGdSlaveErrcode.bits.ch2MosTemperr){
                if(curGdSlaveErrcode.bits.ch2MosTemperr){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道BMOS过温")));
                } else {
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道BMOS温度恢复正常")));
                }
             }

            if(curGdSlaveErrcode.bits.ch2stimboostvolerr != LastGdSlaveErrcode.bits.ch2stimboostvolerr){
                if(curGdSlaveErrcode.bits.ch2stimboostvolerr){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道BBOOST升压异常")));
                } else {
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道BBOOST升压恢复正常")));
                }
            }

            if(curGdSlaveErrcode.bits.reserr != LastGdSlaveErrcode.bits.reserr){

                if(curGdSlaveErrcode.bits.reserr == 1){
                   AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道二最大可调电流值是[%1]MA，请调整姿势或者更换电极片").arg(gd2CurrentMax)));
# if 1
                   QMessageBox::critical(this, "电流限制提示",
                       tr("通道二最大可调电流值是[%1]MA，请调整姿势或者更换电极片")
                       .arg(gd2CurrentMax));
# endif

                } else {
                   AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("通道二人体阻抗过大故障恢复")));
                }
                //LastGdSlaveErrcode.bits.reserr = curGdSlaveErrcode.bits.reserr;
            }

            LastGdSlaveErrcode.data = curGdSlaveErrcode.data;

        }
    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_SET_STIM_MOSTEMP_CMD){

        quint8 res = static_cast<quint8>(data.at(0));

        if(res == 0x01){

            if(srcaddr == 0x02){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道AMOS温度阈值设置成功")));
            }else if(srcaddr == 0x03){

                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道BMOS温度阈值设置成功]")));
            }

        } else if(res == 0x00){
            if(srcaddr == 0x02){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道AMOS温度阈值设置失败")));
            }else if(srcaddr == 0x03){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道BMOS温度阈值设置失败")));
            }
        } else {

        }
    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_SET_LOWFREQ_STIMPARA_CMD){

         quint8 res  =   static_cast<quint8>(data.at(0));
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激低频参数设置的返回结果是[%1]").arg(res)));

         QString resstring =  SYSCOMMONINTERFACE::getstimerrcode(res);

        if(srcaddr == 0x02){
              AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道A低频参数设置的返回结果是[%1]").arg(resstring)));
        }else if(srcaddr == 0x03){
              AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道B低频参数设置的返回结果是[%1]").arg(resstring)));
        }else{

        }

    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_SET_MIDFREQMODULATE_STIMPARA_CMD){
         quint8 res  =   static_cast<quint8>(data.at(0));
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激中频调制参数设置的返回结果是[%1]").arg(res)));

         QString resstring =  SYSCOMMONINTERFACE::getstimerrcode(res);

        if(srcaddr == 0x02){
              AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道A中频调制参数设置的返回结果是[%1]").arg(resstring)));
        }else if(srcaddr == 0x03){
              AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道B中频调制参数设置的返回结果是[%1]").arg(resstring)));
        }else{

        }

    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_SET_MIDFREQBURST_STIMPARA_CMD){

         quint8 res  =   static_cast<quint8>(data.at(0));
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激中频爆发参数设置的返回结果是[%1]").arg(res)));

         QString resstring =  SYSCOMMONINTERFACE::getstimerrcode(res);

        if(srcaddr == 0x02){
              AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道A中频爆发参数设置的返回结果是[%1]").arg(resstring)));
        }else if(srcaddr == 0x03){
              AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道B中频爆发参数设置的返回结果是[%1]").arg(resstring)));
        }else{

        }
    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_SET_EDIAG_STIMPARA_CMD){

         quint8 res  =   static_cast<quint8>(data.at(0));
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激电诊断参数设置的返回结果是[%1]").arg(res)));

         QString resstring =  SYSCOMMONINTERFACE::getstimerrcode(res);

        if(srcaddr == 0x02){
              AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道A电诊断参数设置的返回结果是[%1]").arg(resstring)));
        }else if(srcaddr == 0x03){
              AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道B电诊断参数设置的返回结果是[%1]").arg(resstring)));
        }else{

        }
    }
     else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD){
         quint8 resstim = static_cast<quint8>(data.at(0));
               if(resstim == 0){
                   if(srcaddr == 0x02){
                     if( gd1stimstart == 0){
                          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道A停止失败")));
                     } else if( gd1stimstart == 1){
                          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道A开启失败")));
                     }




                   } else if(srcaddr == 0x03){
                       if( gd2stimstart == 0){
                            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道B停止失败")));
                       } else if( gd2stimstart == 1){
                            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道B开启失败")));
                       }
                   }

               } else if(resstim == 1){
                   if(srcaddr == 0x02){
                       if( gd1stimstart == 0){
                            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道A停止成功")));
                       } else if( gd1stimstart == 1){
                            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道A开启成功")));
                       }


                   } else if(srcaddr == 0x03){
                       if( gd1stimstart == 0){
                            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道B停止成功")));
                       } else if( gd1stimstart == 1){
                            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道B开启成功")));
                       }

                   }
               }


    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_ADJUST_STIM_CURRENT_CMD){

         quint8 curcent_h = static_cast<quint8>(data.at(0));
         quint8 curcent_l = static_cast<quint8>(data.at(1));
         double current = ((curcent_h<<8)|curcent_l)*0.1;

         if(srcaddr == 0x02){
            ui->getch1cur_lineEdit->setText(QString::number(current, 'f', 2));  // 显示为"12.35"
            gd1CurrentMax = current;
         } else if(srcaddr == 0x03){
            ui->getch2cur_lineEdit->setText(QString::number(current, 'f', 2));  // 显示为"12.35"
            gd2CurrentMax = current;
         }

    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_ADJUST_STIM_OFF_CMD){
         quint8 tuoluo = static_cast<quint8>(data.at(0));
         if(srcaddr == 0x02){
             if(tuoluo != gd1tuoluores){
                 gd1tuoluores = tuoluo;
                 if(gd1tuoluores == 0){
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道A电极未脱落")));
                 } else if(gd1tuoluores == 1){
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道A电极已脱落")));
                 }

             }


         }else if(srcaddr == 0x03){
             if(tuoluo != gd2tuoluores){
                 gd2tuoluores = tuoluo;
                 if(gd2tuoluores == 0){
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道B电极未脱落")));
                 } else if(gd2tuoluores == 1){
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("电刺激通道B电极已脱落")));
                 }

             }
         }

    }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_WRIRE_EC_CMD){

        quint8 block = static_cast<quint8>(data.at(0));
        quint8 res = static_cast<quint8>(data.at(1));

        if(block == 0){
            if(res == 0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入加密电极型号成功")));
            } else {
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入加密电极型号失败")));
            }

        } else if(block == 1){
            if(res == 0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入加密电极序列号成功")));
            } else {
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入加密电极序列号失败")));
            }

        }

     }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_READ_EC_CMD){

         quint8 block = static_cast<quint8>(data.at(0));
         quint8 res = static_cast<quint8>(data.at(1));

         if(block == 0){

             ui->ecblockreadshow_comboBox->clear();
             if(res >= 0x40){
                 AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("读取L3加密电极型号成功[%1]").arg(res,2,16)));
             } else {
                 AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("读取L3加密电极型号失败[%1]").arg(res,2,16)));
             }

             // 生成显示字符串
             QHash<QString, quint8> reverseTypeMap = SYSCOMMONINTERFACE::buildReverseMap(SYSCOMMONINTERFACE::L3ectypeMap);
             QString displayText = SYSCOMMONINTERFACE::generateBleNameDisplayString(res, 0xff, 0xff, 0xff,reverseTypeMap);
             displayText.prepend("MD2-");
             // 更新 QComboBox
             SYSCOMMONINTERFACE::updateComboBox(ui->ecblockreadshow_comboBox, displayText);

         } else if(block == 1){

            ui->ecblockreadshow_comboBox->clear();
             quint16 year  =   static_cast<quint8>(data.at(1))+2000;
             quint8 month  =   static_cast<quint8>(data.at(2));

             quint8 byte4 = static_cast<quint8>(data.at(3));
             quint8 byte5 = static_cast<quint8>(data.at(4));
             quint8 byte6 = static_cast<quint8>(data.at(5));
             quint32 number = (byte4 << 16) | (byte5 << 8) | byte6;

             // 生成显示字符串
             QHash<QString, quint8> reverseTypeMap = SYSCOMMONINTERFACE::buildReverseMap(SYSCOMMONINTERFACE::L3ectypeMap);
             QString displayText = SYSCOMMONINTERFACE::generateBleNameDisplayString(0xff, year, month, number,reverseTypeMap);
             displayText.prepend("MD2-");
             // 更新 QComboBox
             SYSCOMMONINTERFACE::updateComboBox(ui->ecblockreadshow_comboBox, displayText);

         }

      }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_CTRL_EC_CMD){

         quint8 type  =   static_cast<quint8>(data.at(1));
         quint16 year  =   static_cast<quint8>(data.at(2))+2000;
         quint8 month  =   static_cast<quint8>(data.at(3));

         quint8 byte4 = static_cast<quint8>(data.at(4));
         quint8 byte5 = static_cast<quint8>(data.at(5));
         quint8 byte6 = static_cast<quint8>(data.at(6));
         quint32 number = (byte4 << 16) | (byte5 << 8) | byte6;

         ui->ecblockreadshow_comboBox->clear();
         // 生成显示字符串
         QHash<QString, quint8> reverseTypeMap = SYSCOMMONINTERFACE::buildReverseMap(SYSCOMMONINTERFACE::L3ectypeMap);
         QString displayText = SYSCOMMONINTERFACE::generateBleNameDisplayString(type, year, month, number,reverseTypeMap);
         displayText.prepend("MD2-");
         // 更新 QComboBox
         SYSCOMMONINTERFACE::updateComboBox(ui->ecblockreadshow_comboBox, displayText);

     }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_DELETE_GZEC_CMD){

         quint8 block = static_cast<quint8>(data.at(0));
         quint8 res = static_cast<quint8>(data.at(1));

         if(block == 0){
             if(res == 0){
                  AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("删除加密电极第一块区域成功[%1]").arg(res,2,16)));
             } else {
                 AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("删除加密电极第一块区域失败[%1]").arg(res,2,16)));
             }

         } else if(block == 1){
             if(res == 0){
                 AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("删除加密电极第二块区域成功[%1]").arg(res,2,16)));
             } else {
                  AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("删除加密电极第二块区域失败[%1]").arg(res,2,16)));
             }
         }

     }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_WRIRE_GZEC_CMD){

         quint8 block = static_cast<quint8>(data.at(0));
         quint8 res = static_cast<quint8>(data.at(1));

         if(block == 0){
             if(res == 0){
                 AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入加密电极型号成功")));
             } else {
                 if(res != 0xff){
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入加密电极型号失败")));
                 } else {
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("已有加密电极型号")));
                     QMessageBox::information(this, "提示", "已有加密电极型号、禁止重复写入");
                 }

             }

         } else if(block == 1){
             if(res == 0){
                 AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入加密电极序列号成功")));
             } else {
                 if(res != 0xff){
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("写入加密电极序列号失败")));
                 } else {
                     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("已有加密电极序列号")));
                     QMessageBox::information(this, "提示", "已有加密电极序列号、禁止重复写入");
                 }
             }

         }

      }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_READ_GZEC_CMD){

         quint8 block = static_cast<quint8>(data.at(0));
         quint8 res = static_cast<quint8>(data.at(1));

         if(block == 0){



            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("读取加密电极型号成功[%1]").arg(res,2,16)));




         } else if(block == 1){


             quint16 year  =   static_cast<quint8>(data.at(1))+2000;
             quint8 month  =   static_cast<quint8>(data.at(2));

             quint8 byte4 = static_cast<quint8>(data.at(3));
             quint8 byte5 = static_cast<quint8>(data.at(4));
             quint8 byte6 = static_cast<quint8>(data.at(5));
             quint32 number = (byte4 << 16) | (byte5 << 8) | byte6;

            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("读取加密电极序列号成功[%1][%2][%3]").arg(year).arg(month).arg(number)));



         }

      }else if(cmd == MDProductL3 :: MDProductL3Cmd::APP_UART_CTRL_GZEC_CMD){

         quint8 type  =   static_cast<quint8>(data.at(1));
         quint16 year  =   static_cast<quint8>(data.at(2))+2000;
         quint8 month  =   static_cast<quint8>(data.at(3));

         quint8 byte4 = static_cast<quint8>(data.at(4));
         quint8 byte5 = static_cast<quint8>(data.at(5));
         quint8 byte6 = static_cast<quint8>(data.at(6));
         quint32 number = (byte4 << 16) | (byte5 << 8) | byte6;

         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("读取加密电极型号成功[%1]").arg(type,2,16)));
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("读取加密电极序列号成功[%1][%2][%3]").arg(year).arg(month).arg(number)));
     }





}


/*自动化工装串口协议解析*/

void diffProductTest::HandleUartCmdData(QByteArray bufferByteArray)
{
    quint8 ret ;
    quint8 devcnt;
    QString blename;
    qint8  rssi;
    quint8 cmd  = bufferByteArray[3];
    switch(cmd){


    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_HANDSHAKE_CMD:

        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("工装握手成功")));

        break;

    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_START_FIND_SLAVE_DEV:
        ret  = bufferByteArray[4];
        if(ret == 0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("设置开始搜索从机蓝牙命令返回成功")));
        } else {
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,   tr("开始搜索从机蓝牙失败返回码是[%1]").arg(ret)));
        }

    break;

    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_REPORT_SLAVE_DEV:
        devcnt =  static_cast<quint8>(bufferByteArray.at(4));
        blename = QString::fromLocal8Bit(bufferByteArray.mid(5, bufferByteArray[2]-2)).trimmed();
        BleDevStringList+=blename;

        ui->comboBox->clear();
        ui->comboBox->addItems(BleDevStringList);
        rssi = static_cast<quint8>(bufferByteArray.at(37))-128;
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("第[%1]个设备[%2]的信号强度是[%3]").arg(devcnt).arg(blename).arg(rssi)));

    break;

    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_START_CONNECT_SLAVE_DEV:
         ret  = bufferByteArray[4];
        if(ret == 0){
            Bledevstate.clear();
            Bledevstate = "DiscoveredState";
            ui->tabWidget->show();
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("连接从机设备成功")));
        } else if(ret == 1) {
            Bledevstate.clear();
            Bledevstate = "ConnectingState";
           ui->tabWidget->hide();
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("正在连接从机设备")));
        } else {
            ui->tabWidget->hide();
            BleDevStringList.clear();
            Bledevstate.clear();
            Bledevstate = "UnconnectState";
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,   tr("连接从机设备失败返回码是[%1]").arg(ret)));
        }
    break;


    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_START_DISCONNECT_SLAVE_DEV:
        ret  = bufferByteArray[4];
        if(ret == 0){
            ui->tabWidget->hide();
            BleDevStringList.clear();
            Bledevstate.clear();
            Bledevstate = "UnconnectState";
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("断开从机设备成功")));
        } else if(ret == 1) {
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("正在断开从机设备")));
        } else {
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,   tr("断开从机设备失败返回码是[%1]").arg(ret)));
        }
        break;

    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_DIFFMODE_CMD:
        ret  = bufferByteArray[4];
        if(ret == 0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("设置差模输入阻抗成功")));
        } else {
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,   tr("设置差模输入阻抗失败返回码是[%1]").arg(ret)));
        }
        break;

    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_SYSMOISEMODE_CMD:
        ret  = bufferByteArray[4];
        if(ret == 0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("设置系统噪声成功")));
        } else {
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,   tr("设置系统噪声失败返回码是[%1]").arg(ret)));
        }
        break;

    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_COMMMODE_CMD:
        ret  = bufferByteArray[4];
        if(ret == 0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("设置共模抑制比成功")));
        } else {
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,   tr("设置共模抑制比失败返回码是[%1]").arg(ret)));
        }
        break;

    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_STIMMODE_CMD:
        ret  = bufferByteArray[4];
        if(ret == 0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("设置电刺激继电器成功")));
        } else {
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,   tr("设置电刺激继电器失败返回码是[%1]").arg(ret)));
        }
        break;

    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_LED_CMD:
        ret  = bufferByteArray[4];
        if(ret == 0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("设置灯语成功")));
        } else {
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,   tr("设置灯语失败返回码是[%1]").arg(ret)));
        }
        break;

    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_BUZZER_CMD:
        ret  = bufferByteArray[4];
        if(ret == 0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("设置蜂鸣器成功")));
        } else {
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,   tr("设置蜂鸣器失败返回码是[%1]").arg(ret)));
        }
        break;

    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_PWRFREQ_CMD:
        ret  = bufferByteArray[4];
        if(ret == 0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("设置工频噪声抑制成功")));
        } else {
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,   tr("设置工频噪声抑制失败返回码是[%1]").arg(ret)));
        }
        break;

    case AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_RESET_CMD:
        ret  = bufferByteArray[4];
        if(ret == 0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("设置继电器复位指令成功")));
        } else {
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,   tr("设置继电器复位指令失败返回码是[%1]").arg(ret)));
        }
        break;


    }

}

void diffProductTest:: slot_analysisBleSlaveData(QByteArray data)
{
    recvslaveBleData.append(data);

    if(recvslaveBleData.size() > 5000){
        recvslaveBleData.clear();
    }

    if(limitheartlog == 0){
        //AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("蓝牙接收参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(recvslaveBleData))));
    }
     if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        MDProductL3::handleData(recvslaveBleData,analysisuartDataList);

        foreach (QByteArray bytes, analysisuartDataList)
        {
            HandleL3CmdData(bytes);
        }

        analysisuartDataList.clear();

     } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

         MDProductE1::HandleData(recvslaveBleData,analysisuartDataList);

         foreach (QByteArray bytes, analysisuartDataList)
         {
             HandleE1CmdData(bytes);
         }

         analysisuartDataList.clear();

     } else {
         recvslaveBleData.clear();

     }


}

void diffProductTest:: slot_analysisAlluartData(enum EnmSerialPortType type,QByteArray& data)
{
   //AppendTextEditMessage(FormatOutputMessage(1,    tr("串口接收参数是[%1]").arg(ByteArrConvStr(data))));
    if(type == SerialPortManage ::ENM_AUTOTEST){

     AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("串口接收参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(data))));


#if 1
        AutoTestMaster::HandleData(data,analysisuartDataList);

        foreach (QByteArray bytes, analysisuartDataList)
        {
            HandleUartCmdData(bytes);
        }
        analysisuartDataList.clear();


        MDProductL3::handleData(data,analysisuartDataList);

        foreach (QByteArray bytes, analysisuartDataList)
        {
            HandleL3CmdData(bytes);
        }

        analysisuartDataList.clear();
#endif

    } else if(type == SerialPortManage ::ENM_PRESSTEST){

        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("压力计接收参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrToAsciiStr(data))));
        float press = SYSCOMMONINTERFACE::extractValue(SYSCOMMONINTERFACE::ByteArrToAsciiStr(data));
        LogInfo("[%s][%.2f]",SYSCOMMONINTERFACE::ByteArrToAsciiStr(data).toUtf8().constData(),press);

    }

}

void diffProductTest:: slot_analysisuartData(QByteArray& data)
{

    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,    tr("串口接收参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(data))));

#if 1
    AutoTestMaster::HandleData(data,analysisuartDataList);

    foreach (QByteArray bytes, analysisuartDataList)
    {
        HandleUartCmdData(bytes);
    }
    analysisuartDataList.clear();
    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

        MDProductL3::handleData(data,analysisuartDataList);

        foreach (QByteArray bytes, analysisuartDataList)
        {
            HandleL3CmdData(bytes);
        }

    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_MAGGATHER){

        MDProductL3::handleData(data,analysisuartDataList);

        foreach (QByteArray bytes, analysisuartDataList)
        {
            HandleL3CmdData(bytes);
        }

    }

    data.clear();
    analysisuartDataList.clear();
#endif

}



void diffProductTest::on_diocmd_comboBox_activated(int index)
{
    /*清空日志信息*/
    testData.clear();
    payload.clear();
    hexStr.clear();
    formattedHex.clear();

    quint8 cmd = index + 0x10;
    quint8 ch = index;




    if(ch == 6 || ch ==7){
        cmd = AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_PWRFREQ_CMD;
    }

    if(ch == 8){
        cmd = AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_RESET_CMD;
    }



#if 0
    payload.append(ch);
    if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_DIFFMODE_CMD){

        quint8 diffv = ui->diffmode_comboBox->currentIndex();
        payload.append(diffv);
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_DIFFMODE_CMD,payload);

    } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_SYSMOISEMODE_CMD){

        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_SYSMOISEMODE_CMD,payload);

    } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_COMMMODE_CMD){

        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_COMMMODE_CMD,payload);

    } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_STIMMODE_CMD){

        quint8 stimoff = ui->stimoff_comboBox->currentIndex();
        quint8 resval = ui->res_comboBox->currentIndex();
        payload.append(stimoff);
        payload.append(resval);
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_STIMMODE_CMD,payload);

    } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_LED_CMD){

        quint8 led = ui->led_comboBox->currentIndex();
        payload.append(led);
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_LED_CMD,payload);

    } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_BUZZER_CMD){

        quint8 fmq = GetQLineEditIntVal(ui->time_lineEdit_2);
        payload.append(fmq);
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_BUZZER_CMD,payload);

    }
#else
    //quint8 ret = 0;
    //payload.append(ret);

    if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_DIFFMODE_CMD){
        quint8 diffv = ui->diffmode_comboBox->currentIndex();
        payload.append(diffv);
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_DIFFMODE_CMD,payload);
    } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_SYSMOISEMODE_CMD){
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_SYSMOISEMODE_CMD,payload);
    } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_COMMMODE_CMD){
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_COMMMODE_CMD,payload);
    } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_STIMMODE_CMD){
        quint8 stimoff = ui->stimoff_comboBox->currentIndex();
        quint8 resval = ui->res_comboBox->currentIndex();
        payload.append(stimoff);
        payload.append(resval);
         AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_STIMMODE_CMD,payload);
    } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_LED_CMD){
         quint8 led = ui->led_comboBox->currentIndex();
         payload.append(led);
         AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_LED_CMD,payload);
    } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_BUZZER_CMD){
        quint8 fmq = SYSCOMMONINTERFACE::GetQLineEditIntVal(ui->time_lineEdit_2);
        payload.append(fmq);
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_BUZZER_CMD,payload);
    }else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_PWRFREQ_CMD){
        quint8 fmq = 0;
        if(index == 7){
            fmq= 1;
        }
        payload.append(fmq);
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_PWRFREQ_CMD,payload);
    }else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_RESET_CMD){
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_RESET_CMD,payload);
    }

#endif


#if diffProductTest_USB_USETYPE == 1
    if(pEditConfigDialog->sendByteArr(testData)>0){
        if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_DIFFMODE_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送差模模式指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_SYSMOISEMODE_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送系统噪声指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_COMMMODE_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送共模抑制比指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_STIMMODE_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_LED_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送灯语指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_BUZZER_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送蜂鸣器指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_PWRFREQ_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送工频噪声抑制指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_RESET_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送继电器复位指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }

    }
#else

    if(pSerialPortManage->sendByteArr(SerialPortManage::ENM_AUTOTEST,testData)>0){
        if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_DIFFMODE_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送差模模式指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_SYSMOISEMODE_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送系统噪声指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_COMMMODE_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送共模抑制比指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_STIMMODE_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_LED_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送灯语指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_BUZZER_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送蜂鸣器指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        } else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_PWRFREQ_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送工频噪声抑制指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }else if(cmd == AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_RESET_CMD){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送继电器复位指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }

    }


#endif


}


void diffProductTest::on_handshake_pushButton_clicked()
{
    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_HANDSHAKE_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送设备握手指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送设备握手指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_ch1gatherctrl_pushButton_clicked(bool checked)
{
    static int checked1 = 1;
    if(checked1 == 1){
#if 0
        checked1 = 0;
        testData.clear();
        testData.append(0x01);
        testData = ProtocolParser::GetInstance()->PacketParserData(0,0x02,0x40,testData);
        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);

        ui->ch1gatherctrl_pushButton->setText(tr("A暂停采集"));


        m_ch1gatherxAxisStart = 0;
        ui->ch1_widget->removeGraph(0);
        ui->ch1_widget->xAxis->setRange(m_ch1gatherxAxisStart, m_ch1gatherxAxisStart + 10);
        ui->ch1_widget->addGraph();
        ui->ch1_widget->graph(0)->setPen(QPen(QColor(40, 110, 255)));
        ch1timesampflag = 1;
        ui->ch1_widget->replot();
#else
        checked1 = 0;
        ui->ch1gatherctrl_pushButton->setText(tr("A暂停采集"));
        m_ch1gatherxAxisStart = 0;
        ui->ch1_widget->removeGraph(0);
        ui->ch1_widget->xAxis->setRange(m_ch1gatherxAxisStart, m_ch1gatherxAxisStart + 10);
        ui->ch1_widget->addGraph();
        ui->ch1_widget->graph(0)->setPen(QPen(QColor(40, 110, 255)));
        ch1timesampflag = 1;
        ui->ch1_widget->replot();


        testData.clear();
        payload.clear();

        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            payload.append(0x01);
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){
            testData.append(0xAA);
            testData.append(0xA5);
            testData.append(0x03);
            testData.append(0x10);
            testData.append(0x01);
            testData.append(0x01);
            testData.append(0x55);
            testData.append(0xB0);

        }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_MAGGATHER){
            payload.append(0x01);
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
        }

#if 0
        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A开始采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A开始采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }
#else
        // 返回 int，未选中时返回 -1
            int index = ui->comboBox_conch->currentIndex();//0是蓝牙，1是串口，2是can
        if(index == 0){

                m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("蓝牙发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));

            }else if(index == 1){

                if(pEditConfigDialog->sendByteArr(testData)>0){
                   AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("串口发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
                }
            } else if(index == 2){

                pmCanTpManager->TpTransmit(0,(const uint8_t*)testData.constData(),testData.size());
                QString payloadstring =  SYSCOMMONINTERFACE::ByteArrConvStr(testData);
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("cantp发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
            }

#endif



#endif
    } else {
#if 0
        checked1 = 1;
        testData.clear();
        testData.append(0x02);
        testData = ProtocolParser::GetInstance()->PacketParserData(0,0x02,0x40,testData);
        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        ui->ch1gatherctrl_pushButton->setText(tr("A开始采集"));
#else
        checked1 = 1;
        ui->ch1gatherctrl_pushButton->setText(tr("A开始采集"));


        testData.clear();
        payload.clear();
        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            payload.append(0x02);
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        }else if(SYSCOMMONINTERFACE::xPlatFormProductType ==SYSCOMMONINTERFACE:: PlatFormProductType_MAGGATHER){

            payload.append(0x02);
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
        }



#if 0
        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A开始采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A开始采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }
#else

        // 返回 int，未选中时返回 -1
            int index = ui->comboBox_conch->currentIndex();//0是蓝牙，1是串口，2是can
            LogInfo("index:%d",index);
        if(index == 0){

                m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("蓝牙发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));

            }else if(index == 1){
                 int ret = pEditConfigDialog->sendByteArr(testData);
                 LogInfo("ret:%d",ret);
                if(ret>0){
                   AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("串口发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
                }
            } else if(index == 2){

                pmCanTpManager->TpTransmit(0,(const uint8_t*)testData.constData(),testData.size());
                QString payloadstring =  SYSCOMMONINTERFACE::ByteArrConvStr(testData);
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("cantp发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
            }

#endif

#endif
    }

}


void diffProductTest::on_ch1gatherctrl_pushButton_toggled(bool checked)
{
# if 0
    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(0x01);
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){


    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }

#if 0
    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
#else

        int index = ui->comboBox_conch->currentIndex();//0是蓝牙，1是串口，2是can
        if(index == 0){

                m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("蓝牙发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));

            }else if(index == 1){

                if(pEditConfigDialog->sendByteArr(testData)>0){
                   AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("串口发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
                }
            } else if(index == 2){

                pmCanTpManager->TpTransmit(0,(const uint8_t*)testData.constData(),testData.size());
                QString payloadstring =  SYSCOMMONINTERFACE::ByteArrConvStr(testData);
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("cantp发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
            }

#endif


#endif





}


void diffProductTest::on_readversion_pushButton_clicked()
{
    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_READ_FW_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送读取固件版本号指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送读取固件版本号指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_targeaddr_comboBox_activated(int index)
{
    testData.clear();
    payload.clear();



    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        if(index == 0 ){

        }else if(index == 1){

        }else if(index == 2){
            int highfreq =SYSCOMMONINTERFACE::GetQLineEditIntVal(ui->highfreq_lineEdit);
            payload.append(static_cast<quint8>(highfreq));
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_HIGH_FREQ_CMD,payload);
        }else if(index == 3){
            int tempa =SYSCOMMONINTERFACE::GetQLineEditIntVal(ui->highfreq_lineEdit);
            payload.append(static_cast<quint8>(tempa));
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_STIM_MOSTEMP_CMD,payload);
        }else if(index == 4){
            int tempb = SYSCOMMONINTERFACE::GetQLineEditIntVal(ui->highfreq_lineEdit);
            payload.append(static_cast<quint8>(tempb));
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_STIM_MOSTEMP_CMD,payload);
        }

    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);


        if(index == 0 ){
          AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送蓝牙板日志级别指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }else if(index == 1){

        }else if(index == 2){
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送B通道高通滤波指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }else if(index == 3){
         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送A通道温度阈值指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }else if(index == 4){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送B通道温度阈值指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            if(index == 0 ){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送蓝牙板日志级别指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }else if(index == 1){

            }else if(index == 2){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送B通道高通滤波指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }else if(index == 3){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送A通道温度阈值指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }else if(index == 4){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送B通道温度阈值指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }
    }
}


void diffProductTest::on_devwrite_comboBox_activated(int index)
{
    testData.clear();
    payload.clear();
    quint8 block = index;
     bool ok;
    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        if(index == 0){

            // 初始化反向映射
            QHash<QString, quint8> reverseTypeMap = SYSCOMMONINTERFACE::buildReverseMap(SYSCOMMONINTERFACE::L3DevtypeMap);
            int currentIndex = ui->dectype_comboBox->currentIndex();
            QString text = ui->dectype_comboBox->itemText(currentIndex);


            quint8 type = reverseTypeMap.value(text, 255); // 255 为默认错误值
            int year =  ui->devyear_lineEdit->text().toInt(&ok);
            int month = ui->devmonth_lineEdit->text().toInt(&ok);
            quint32 number = ui->devnum_lineEdit->text().toInt(&ok);

            payload.append(static_cast<quint8>(block));
            payload.append(static_cast<quint8>(type)); // 长度
            payload.append(static_cast<quint8>(year));
            payload.append(static_cast<quint8>(month));
            payload.append(static_cast<quint8>((number>>16)&0xff));
            payload.append(static_cast<quint8>((number>>8)&0xff));
            payload.append(static_cast<quint8>((number>>0)&0xff));

            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("写入设备类型编号是[%1]年份是[%2]月份是[%3]序列号是[%4]")
                                                             .arg(type, 0, 16).arg(year+2000, 0, 10).arg(month, 0, 10).arg(number, 0, 10)
                                                             .toUtf8()
                                                             .constData()));


        } else if(index == 1){

            //QDate currentDate = QDate::currentDate();
            int year =  ui->devyear_lineEdit->text().toInt(&ok);
            int month = ui->devmonth_lineEdit->text().toInt(&ok);
            int day   = ui->date_lineEdit->text().toInt(&ok);

            payload.append(static_cast<quint8>(0x01));
            payload.append(static_cast<quint8>(year));
            payload.append(static_cast<quint8>(month)); // 长度
            payload.append(static_cast<quint8>(day));
            payload.append(static_cast<quint8>(0xff));
            payload.append(static_cast<quint8>(0xff));
            payload.append(static_cast<quint8>(0xff));
            payload.append(static_cast<quint8>(0xff));
            payload.append(static_cast<quint8>(0xff));

            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("写入设备激活-年份是[%1]月份是[%2]日期是[%3]")
                                                             .arg(year+2000, 0, 10).arg(month, 0, 10).arg(day, 0, 10)
                                                             .toUtf8()
                                                             .constData()));

        }

    MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_WRITE_EEPROM_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送写蓝牙eeprom指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送写蓝牙eeprom指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_devblockread_comboBox_activated(int index)
{
    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(static_cast<quint8>(index));
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_READ_EEPROM_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送读取蓝牙eeprom指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送读取蓝牙eeprom指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_ecwrite_comboBox_activated(int index)
{
    testData.clear();
    payload.clear();
    quint8 block = index;
     bool ok;
    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        if(index == 0){


            // 初始化反向映射
            QHash<QString, quint8> reverseTypeMap = SYSCOMMONINTERFACE::buildReverseMap(SYSCOMMONINTERFACE::L3ectypeMap);

            int currentIndex = ui->ectype_comboBox->currentIndex();
            QString text = ui->ectype_comboBox->itemText(currentIndex);
            quint8 type = reverseTypeMap.value(text, 255); // 255 为默认错误值

            payload.append(static_cast<quint8>(block));
            payload.append(static_cast<quint8>(type)); // 长度
            payload.append(static_cast<quint8>(0xff));
            payload.append(static_cast<quint8>(0xff));
            payload.append(static_cast<quint8>(0xff));
            payload.append(static_cast<quint8>(0xff));
            payload.append(static_cast<quint8>(0xff));
            payload.append(static_cast<quint8>(0xff));

        } else if(index == 1) {

            int year =  ui->ecyearlineEdit->text().toInt(&ok);
            int month = ui->ecmonthlineEdit->text().toInt(&ok);
            int number   = ui->ecnumlineEdit->text().toInt(&ok);

            payload.append(static_cast<quint8>(block));

            payload.append(static_cast<quint8>(year)); // 长度
            payload.append(static_cast<quint8>(month));
            payload.append(static_cast<quint8>((number>>16)&0xff));
            payload.append(static_cast<quint8>((number>>8)&0xff));
            payload.append(static_cast<quint8>((number>>0)&0xff));
            payload.append(static_cast<quint8>(0xff));
            payload.append(static_cast<quint8>(0xff));
            payload.append(static_cast<quint8>(0xff));

            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("写入加密电极设备激活-年份是[%1]月份是[%2]日期是[%3]")
                                                             .arg(year+2000, 0, 10).arg(month, 0, 10).arg(number, 0, 10)
                                                             .toUtf8()
                                                             .constData()));
        }

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_WRIRE_EC_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送写入加密电极指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_ecblockread_comboBox_activated(int index)
{
    testData.clear();
    payload.clear();

    quint8 block = index;
    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

        if(block !=2 ){

            payload.append(static_cast<quint8>(block));
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_READ_EC_CMD,payload);
        } else {

          block = 0;
          payload.append(static_cast<quint8>(block));
          MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_CTRL_EC_CMD,payload);

        }



    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("读取加密电极指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_opencloseled_pushButton_clicked()
{
    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(0x01);
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_OPENALLLED_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送打开所有灯光指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送打开所有灯光指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_ledstatus_comboBox_activated(int index)
{
    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(static_cast<quint8>(index));
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_SET_LED_STATUS_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送调节设备灯语指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送调节设备灯语指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_curefanan_comboBox_activated(int index)
{
    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

        curestate = index;
        //payload.append(0x01);
        //MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){


    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){


    }
}


void diffProductTest::on_binfa_pushButton_clicked()
{
    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(0x01);
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_chabottop_pushButton_clicked()
{
    // 获取文本内容
    QString inputText;

    inputText = ui->chatop_lineEdit->text();
    double y1topval= inputText.toDouble();

    inputText = ui->chabot_lineEdit->text();
    double y1bottomval= inputText.toDouble();

    ui->ch1_widget->graph(0)->valueAxis()->setRange(y1bottomval, y1topval);
    ui->ch1_widget->replot();
}


void diffProductTest::on_ch2gatherctrl_pushButton_toggled(bool checked)
{
    //LogInfo("on_ch2gatherctrl_pushButton_toggled");
    if(checked == 1){

        ui->ch2gatherctrl_pushButton->setText(tr("B暂停采集"));
        m_ch2gatherxAxisStart = 0;
        ui->ch2_widget->removeGraph(0);
        ui->ch2_widget->xAxis->setRange(m_ch2gatherxAxisStart, m_ch2gatherxAxisStart + 10);
        ui->ch2_widget->addGraph();
        ui->ch2_widget->graph(0)->setPen(QPen(QColor(40, 110, 255)));
        ch2timesampflag = 1;
        ui->ch2_widget->replot();

        testData.clear();
        payload.clear();

        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            payload.append(0x01);
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }

    } else {

        ui->ch2gatherctrl_pushButton->setText(tr("B开始采集"));


        testData.clear();
        payload.clear();

        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            payload.append(0x02);
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        }

        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }
    }
}


void diffProductTest::on_chbbottop_pushButton_clicked()
{
    QString inputText;

    inputText = ui->chbtop_lineEdit->text();
    double y2topval= inputText.toDouble();

    inputText = ui->chbbot_lineEdit->text();
    double y2bottomval= inputText.toDouble();

    ui->ch2_widget->graph(0)->valueAxis()->setRange(y2bottomval, y2topval);
    ui->ch2_widget->replot();
}


void diffProductTest::on_gatherctrl_pushButton_toggled(bool checked)
{
    if(checked == 1){

        ui->ch2gatherctrl_pushButton->setText(tr("B暂停采集"));
        m_ch2gatherxAxisStart = 0;
        ui->ch2_widget->removeGraph(0);
        ui->ch2_widget->xAxis->setRange(m_ch2gatherxAxisStart, m_ch2gatherxAxisStart + 10);
        ui->ch2_widget->addGraph();
        ui->ch2_widget->graph(0)->setPen(QPen(QColor(40, 110, 255)));
        ch2timesampflag = 1;
        ui->ch2_widget->replot();

        ui->ch1gatherctrl_pushButton->setText(tr("A暂停采集"));
        m_ch1gatherxAxisStart = 0;
        ui->ch1_widget->removeGraph(0);
        ui->ch1_widget->xAxis->setRange(m_ch1gatherxAxisStart, m_ch1gatherxAxisStart + 10);
        ui->ch1_widget->addGraph();
        ui->ch1_widget->graph(0)->setPen(QPen(QColor(40, 110, 255)));
        ch1timesampflag = 1;
        ui->ch1_widget->replot();




        testData.clear();
        payload.clear();

        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            payload.append(0x01);
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){
            payload.append(0x01);
            MDProductE1::packageData(testData,MDProductE1::MDProductE1Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }


        testData.clear();
        payload.clear();

        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            payload.append(0x01);
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }
    } else {

        ui->ch1gatherctrl_pushButton->setText(tr("A开始采集"));
        ui->ch2gatherctrl_pushButton->setText(tr("B开始采集"));


        testData.clear();
        payload.clear();

        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            payload.append(0x02);
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){
            payload.append(0x02);
            MDProductE1::packageData(testData,MDProductE1::MDProductE1Cmd::APP_UART_EMG_SAMPLE_CMD,payload);

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }


        testData.clear();
        payload.clear();

        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            payload.append(0x02);
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B采集指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }
    }
}


void diffProductTest::on_loglevel_comboBox_activated(int index)
{
    testData.clear();
    payload.clear();
    int currentIndex = ui->loglevel_comboBox->currentIndex();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(static_cast<quint8>(currentIndex));
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_SET_LOG_LEVEL_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送设置日志级别指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送设置日志级别指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_ledbright_comboBox_activated(int index)
{
    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(static_cast<quint8>(index));
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_SET_LED_BRIGHT_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送灯光亮度指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送灯光亮度指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_comboBox_Pwmled_activated(int index)
{
    testData.clear();
    payload.clear();
    quint8 ledbright = 0;
    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(static_cast<quint8>(index));
        ledbright = SYSCOMMONINTERFACE::GetQLineEditIntVal(ui->lineEdit_PwmBrigh);
        payload.append(static_cast<quint8>(ledbright));
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::BLE,MDProductL3::MDProductL3Cmd::APP_UART_SET_PWMLED_BRIGH_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送PWM灯光亮度指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送PWM灯光亮度指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_pushButton_laohua_clicked()
{
    testData.clear();
    payload.clear();

    // 获取当前时间
    QDateTime current = QDateTime::currentDateTime();
    // 转换为quint8类型
    quint8 currentMonth = static_cast<quint8>(current.date().month());
    quint8 currentDay = static_cast<quint8>(current.date().day());
    quint8 currentHour = static_cast<quint8>(current.time().hour());
    quint8 currentMinute = static_cast<quint8>(current.time().minute());

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(static_cast<quint8>(currentMonth));
        payload.append(static_cast<quint8>(currentDay));
        payload.append(static_cast<quint8>(currentHour));
        payload.append(static_cast<quint8>(currentMinute));

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_START_AGING_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }



    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送设备老化指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送设备老化指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }


    // 添加延时
    QThread::msleep(100); // 延时100毫秒

    testData.clear();
    payload.clear();
    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(static_cast<quint8>(currentMonth));
        payload.append(static_cast<quint8>(currentDay));
        payload.append(static_cast<quint8>(currentHour));
        payload.append(static_cast<quint8>(currentMinute));

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_START_AGING_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }



    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送设备老化指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送设备老化指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }


}


void diffProductTest::on_pushButton_laohua_read_clicked()
{
    testData.clear();
    payload.clear();


    // 转换为quint8类型
    quint8 currentMonth = 0;


    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(static_cast<quint8>(currentMonth));

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_READ_AGING_RESAULT_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }



    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送读取设备老化指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送读取设备老化指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }


    // 添加延时
    QThread::msleep(100); // 延时100毫秒

    testData.clear();
    payload.clear();
    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(static_cast<quint8>(currentMonth));
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_READ_AGING_RESAULT_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }



    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送读取设备老化指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送读取设备老化指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_qiyafreq_pushButton_clicked()
{
    testData.clear();
    payload.clear();
    bool ok;
    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        quint16 freq= ui->qiyafreq_spinBox->text().toInt(&ok, 10) ;
        quint8 freqh = (freq>>8)&0xff;
        quint8 freql = (freq)&0xff;
        payload.append(static_cast<quint8>(freqh));
        payload.append(static_cast<quint8>(freql));
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_AIRPUMP_FREQ_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送泵的充气频率参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送泵的充气频率参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_qiyapw_pushButton_clicked()
{
    testData.clear();
    payload.clear();
    bool ok;
    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        quint32 pw= ui->qiyapw_spinBox->text().toInt(&ok, 10) ;
        quint8 pw1 = (pw>>24)&0xff;
        quint8 pw2 = (pw>>18)&0xff;
        quint8 pw3 = (pw>>8)&0xff;
        quint8 pw4 = (pw)&0xff;

        payload.append(static_cast<quint8>(pw1));
        payload.append(static_cast<quint8>(pw2));
        payload.append(static_cast<quint8>(pw3));
        payload.append(static_cast<quint8>(pw4));
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_AIRPUMP_PW_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送泵的充气脉宽参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送泵的充气脉宽参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_cqgathertopbot_pushButton_clicked()
{
    QString inputText;

    inputText = ui->cagathertop_lineEdit->text();
    double ytop= inputText.toDouble();

    inputText = ui->cqgatherbot_lineEdit->text();
    double ybot= inputText.toDouble();

    ui->qiya_widget->graph(0)->valueAxis()->setRange(ybot, ytop);

    ui->qiya_widget->replot();
}


void diffProductTest::on_cqspeed_pushButton_clicked()
{
    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        quint8 speed ;
        QString inputText;
        inputText = ui->cqspeed_lineEdit->text();
        speed= inputText.toInt();
        payload.append(speed);

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_AIRPUMP_SPEED_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("设置的充气速度是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("设置的充气速度是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_cqmode_comboBox_activated(int index)
{

    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        quint8 mode ;
        quint16 tarpressval ;
        quint16 tartime ;

        QString inputText;

        inputText = ui->cqtime_lineEdit->text();
        tartime= inputText.toInt();

        inputText = ui->cqpress_lineEdit->text();
        tarpressval= inputText.toInt();


        if(index == 0){
            mode = 0x01;
        } else if(index == 1) {
            mode = 0x02;
        } else{

        }

        payload.append(static_cast<quint8>(mode));
        payload.append(static_cast<quint8>((tarpressval>>8)&0xff));
        payload.append(static_cast<quint8>((tarpressval)&0xff));
        payload.append(static_cast<quint8>((tartime>>8)&0xff));
        payload.append(static_cast<quint8>((tartime)&0xff));

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_AIRPUMP_RUNPARA_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("设置充气模式参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("设置充气模式参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_cqctrl_comboBox_activated(int index)
{

    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        if(index == 1){
            payload.append(0x01);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("开启充气到指定气压值")));
        }else if(index ==2){
            payload.append(0x02);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("暂停充气不泄气")));
        }else if(index ==3){
            payload.append(0x03);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("暂停充气并泄气")));
        }else  if(index == 0){
            quint8 byte = 0x00;
            payload.append(byte);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("关闭泄气阀")));
        }

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_AIRPUMP_ADJUST_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("设置充气控制参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("设置充气控制参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_cqgather_pushButton_clicked(bool checked)
{
    static int icheck = 1;
    testData.clear();
    payload.clear();

    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){


        if(icheck == 1){
            payload.append(0x01);
            ui->cqgather_pushButton->setText(tr("暂停采集"));
            icheck = 0;
            timesampflag = 1;
            m_gatherxAxisStart = 0;
            ui->qiya_widget->removeGraph(0);
            ui->qiya_widget->xAxis->setRange(m_gatherxAxisStart, m_gatherxAxisStart + 10);

            ui->qiya_widget->addGraph();
            ui->qiya_widget->graph(0)->setPen(QPen(QColor(40, 110, 255)));
            ui->qiya_widget->replot();
        } else {
            payload.append(0x02);
            ui->cqgather_pushButton->setText(tr("开始采集"));
            icheck = 1;
        }

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_AIRPRESS_GATHER_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    }

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        //AppendTextEditMessage(FormatOutputMessage(1,     tr("设置充气模式参数是[%1]").arg(ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode ==SYSCOMMONINTERFACE:: PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            //AppendTextEditMessage(FormatOutputMessage(1,     tr("设置充气模式参数是[%1]").arg(ByteArrConvStr(testData))));
        }
    }
}


void diffProductTest::on_diffmode_comboBox_activated(int index)
{
    /*清空日志信息*/
    testData.clear();
    payload.clear();

    LogInfo("%d",index);

    if(index <= 1){
        quint8 diffv = ui->diffmode_comboBox->currentIndex();
        payload.append(diffv);
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_DIFFMODE_CMD,payload);
    }
    if(index == 2){
        payload[0] = (unsigned char)':';
        payload[1] = (unsigned char)'0';
        payload[2] = (unsigned char)';';

    }else if(index == 3){
        payload[0] = (unsigned char)':';
        payload[1] = (unsigned char)'1';
        payload[2] = (unsigned char)';';

    }else if(index == 4){
        payload[0] = (unsigned char)':';
        payload[1] = (unsigned char)'2';
        payload[2] = (unsigned char)';';

    }else if(index == 5){
        payload[0] = (unsigned char)':';
        payload[1] = (unsigned char)'3';
        payload[2] = (unsigned char)';';

    }else if(index == 6){
        payload[0] = (unsigned char)':';
        payload[1] = (unsigned char)'4';
        payload[2] = (unsigned char)';';

    }else if(index == 7){
        payload[0] = (unsigned char)':';
        payload[1] = (unsigned char)'5';
        payload[2] = (unsigned char)';';
    }else if(index == 8){
        payload[0] = (unsigned char)':';
        payload[1] = (unsigned char)'6';
        payload[2] = (unsigned char)';';
    }

#if diffProductTest_USB_USETYPE == 1
    if(pEditConfigDialog->sendByteArr(testData)>0){

        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送差模模式指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }
#else
    if(index <= 1){
         if(pSerialPortManage->sendByteArr(SerialPortManage::ENM_AUTOTEST,testData)>0){

         }
    } else {

        if(pSerialPortManage->sendByteArr(SerialPortManage::ENM_PRESSTEST,payload)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送压力计指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(payload))));
        }
    }

#endif


}


void diffProductTest::on_stimoff_comboBox_activated(int index)
{
    /*清空日志信息*/
    testData.clear();
    payload.clear();

    quint8 stimoff = ui->stimoff_comboBox->currentIndex();
    quint8 resval = ui->res_comboBox->currentIndex();
    payload.append(stimoff);
    payload.append(resval);
    AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_STIMMODE_CMD,payload);
#if diffProductTest_USB_USETYPE == 1

#else

#endif
    if(pEditConfigDialog->sendByteArr(testData)>0){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
    }

}


void diffProductTest::on_res_comboBox_activated(int index)
{
    /*清空日志信息*/
    testData.clear();
    payload.clear();

    quint8 stimoff = ui->stimoff_comboBox->currentIndex();
    quint8 resval = ui->res_comboBox->currentIndex();
    payload.append(stimoff);
    payload.append(resval);
    AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_STIMMODE_CMD,payload);
#if diffProductTest_USB_USETYPE == 1

#else

#endif
    if(pEditConfigDialog->sendByteArr(testData)>0){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
    }
}


void diffProductTest::on_led_comboBox_activated(int index)
{
    /*清空日志信息*/
    testData.clear();
    payload.clear();

    quint8 led = ui->led_comboBox->currentIndex();
    payload.append(led);
    AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_LED_CMD,payload);
#if diffProductTest_USB_USETYPE == 1

#else

#endif
    if(pEditConfigDialog->sendByteArr(testData)>0){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送灯语指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
    }
}

void diffProductTest:: Slot_logLineEditMessage(QString msg)
{
    //LogInfo("Slot_logLineEditMessage");
    //hexStr = msg;
    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, msg));

}

void diffProductTest:: Slot_RecvOTaMessage(QByteArray data)
{
    if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase){
        return;
    }

    //LogInfo("Slot_RecvOTaMessage");
    //hexStr = msg;
    //AppendTextEditMessage(FormatOutputMessage(1, msg));
     m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),data);
}

void diffProductTest::on_pushButton_switchhex_clicked()
{
    QString filePath = QFileDialog::getOpenFileName(
        this,                        // 父窗口
        "选择 HEX 文件",             // 对话框标题
        QDir::homePath(),            // 默认目录（可选）
        "HEX 文件 (*.hex *.txt)"     // 文件过滤器
        );

    // 2. 如果用户取消选择，filePath 为空
    if (filePath.isEmpty()) {
        return;
    }

    // 3. 调用你的解析方法
    //HexFileParser parser;
    if (pHexFileParser->parseFile(filePath)) {
        QMessageBox::information(this, tr("成功"), tr("HEX 文件解析成功！"));
        // 可以在这里处理解析后的数据（如显示在界面）
    } else {
        QMessageBox::critical(this, tr("错误"), tr("HEX 文件解析失败！"));
    }
}


void diffProductTest::on_pushButton_ota_mcu1_clicked()
{
    otaprocess:: GetInstance()->parainit();
    otaprocess::GetInstance()->selecttaraddr(0x02);
    otaprocess:: GetInstance()->set_process_step(0);

    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("对MCU1进行升级")));
}


void diffProductTest::on_pushButton_ota_mcu2_clicked()
{
    otaprocess:: GetInstance()->parainit();
    otaprocess::GetInstance()->selecttaraddr(0x03);
    otaprocess:: GetInstance()->set_process_step(0);

    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1, tr("对MCU2进行升级")));
}


void diffProductTest::on_uart0hand_pushButton_clicked()
{
    /*清空日志信息*/
    testData.clear();
    payload.clear();
    hexStr.clear();
    formattedHex.clear();


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){


# if 1
        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_HANDSHAKE_CMD,payload);
#else
        static quint8 cnt = 0;
        QString str = "MD2-L36-TYPE-ERR";
        quint8 rssi = -66+128;

        payload.append(cnt++);
        QByteArray nameData = str.toUtf8();
        if (nameData.size() > 32) {
            nameData = nameData.left(32);  // 截断超出的部分
        } else {
            nameData.append(QByteArray(32 - nameData.size(), 0));  // 不足补0
        }
        payload.append(nameData);
        payload.append(rssi);

        AutoTestMaster::packageData(testData,AutoTestMaster::AutoTestMasterCmd::AUTOTEST_APP_UART_REPORT_SLAVE_DEV,payload);


#endif

    } else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){


    }
#if diffProductTest_USB_USETYPE == 1

#else

#endif
    if(pEditConfigDialog->sendByteArr(testData)>0){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送设备握手指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
    }
}


void diffProductTest::on_stimstart_pushButton_clicked()
{
    testData.clear();
    payload.clear();


    quint8 stimmode = ui->stimmode_tabWidget->currentIndex();

    quint8 wavetype = ui->wavetype_comboBox->currentIndex();

    quint8 alternmode = ui->wavealtern_comboBox->currentIndex();

    quint8 pormode= ui->wavepor_comboBox->currentIndex();

    quint8 stimch = ui->stimch_comboBox->currentIndex();

    quint8 stimtuoluo = ui->stimtuoluo_comboBox->currentIndex();

    quint8 stimcuradjustmode = ui->setcurmode_comboBox->currentIndex();

    if(stimch == 0){
         gd1stimstart = 1;
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("使能电刺激A通道")));
    } else if(stimch==1){

       gd2stimstart = 1;
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("使能电刺激B通道")));
    }else if(stimch==2){
        gd1stimstart = 1;
       gd2stimstart = 1;
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("使能电刺激AB通道")));
    } else {

    }

    if(wavetype == 0){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("波形类型是方波")));
    } else if(wavetype == 1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("波形类型是正旋波")));
    }else if(wavetype == 2){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("波形类型是三角方波")));
    }else if(wavetype == 3){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("波形类型是指数三角方波")));
    }else if(wavetype == 4){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("波形类型是CI波")));
    }

    if(alternmode == 0){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("波形是非交替模式")));
    } else if(alternmode==1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("波形是交替模式")));
    } else {

    }

    if(pormode == 0){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("波形是单极性")));
    } else if(pormode==1){
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("波形是双极性")));
    } else {

    }

    if(stimmode == 0){


        bool ok;
        /*相间间隔*/
        quint8 phaseinter = ui->lfphaseinter_spinBox_2->text().toInt(&ok, 10)/10;

        /*低频1*/
        quint16 freq1 = (ui->lffreq1_doubleSpinBox_2->value())*10;
        quint8 freq1h = (freq1 >> 8)&0xff ;
        quint8 freq1l=  (freq1)&0xff ;
        /*低频1上半波脉宽1*/
        quint8 toppulse1= ui->lftoppulse1_spinBox_2->text().toInt(&ok, 10)/10 ;
        /*低频1下半波脉宽1*/
        quint8 botpulse1= ui->lfbottompulse1_spinBox_2->text().toInt(&ok, 10)/10; ;

        /*上升时间*/
        quint8 uptime= (ui->lfuptime_doubleSpinBox_2->value())*10;;
        /*下降时间*/
        quint8 downtime= (ui->lfdowntime_doubleSpinBox_2->value())*10;;
        /*变频时间*/
        quint8 vartime= (ui->lfvartime_doubleSpinBox_2->value())*10;;

        /*低频2*/
        quint16 freq2 = (ui->lffreq2_doubleSpinBox_2->value())*10;
        quint8 freq2h = (freq2 >> 8)&0xff ;
        quint8 freq2l  = (freq2)&0xff ;
        /*低频2上半波脉宽2*/
        quint8 toppulse2= ui->lftoppulse2_spinBox_2->text().toInt(&ok, 10)/10 ;
        /*低频2下半波脉宽2*/
        quint8 botpulse2= ui->lfbottompulse2_spinBox_2->text().toInt(&ok, 10)/10 ;

        /*低频3*/
        quint16 freq3 = (ui->lffreq3_doubleSpinBox_2->value())*10;
        quint8 freq3h = (freq3 >> 8)&0xff ;
        quint8 freq3l= (freq3)&0xff ;
        /*低频3上半波脉宽3*/
        quint8 toppulse3= ui->lftoppulse3_spinBox_2->text().toInt(&ok, 10)/10 ;
        /*低频3下半波脉宽3*/
        quint8 botpulse3= ui->lfbottompulse3_spinBox_2->text().toInt(&ok, 10)/10 ;


        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("低频电刺激参数相间间隔是[%1]频率1是[%2]上半波脉宽[%3]下半波脉宽[%4]上升时间[%5]下降时间[%6]变频时间[%7]频率2是[%8]上半波脉宽[%9]下半波脉宽[%10]频率3是[%11]上半波脉宽[%12]下半波脉宽[%13]")

                                                         .arg(phaseinter*10)
                                                         .arg(freq1/10.0,0,'f',1)
                                                         .arg(toppulse1*10)
                                                         .arg(botpulse1*10)
                                                         .arg(uptime/10.0,0,'f',1)
                                                         .arg(downtime/10.0,0,'f',1)
                                                         .arg(vartime/10.0,0,'f',1)
                                                         .arg(freq2/10.0,0,'f',1)
                                                         .arg(toppulse2*10)
                                                         .arg(botpulse2*10)
                                                         .arg(freq3/10.0,0,'f',1)
                                                         .arg(toppulse3*10)
                                                         .arg(botpulse3*10)
                                                         .toUtf8()
                                                         .constData()));

        payload.clear();
        payload.append(static_cast<quint8>(wavetype));
        payload.append(static_cast<quint8>(alternmode));
        payload.append(static_cast<quint8>(pormode));
        payload.append(static_cast<quint8>(phaseinter));

        payload.append(static_cast<quint8>(freq1h));
        payload.append(static_cast<quint8>(freq1l));
        payload.append(static_cast<quint8>(toppulse1));
        payload.append(static_cast<quint8>(botpulse1));

        payload.append(static_cast<quint8>(uptime));
        payload.append(static_cast<quint8>(downtime));
        payload.append(static_cast<quint8>(vartime));


        payload.append(static_cast<quint8>(freq2h));
        payload.append(static_cast<quint8>(freq2l));
        payload.append(static_cast<quint8>(toppulse2));
        payload.append(static_cast<quint8>(botpulse2));


        payload.append(static_cast<quint8>(freq3h));
        payload.append(static_cast<quint8>(freq3l));
        payload.append(static_cast<quint8>(toppulse3));
        payload.append(static_cast<quint8>(botpulse3));

        if(stimch == 0){
            quint8 ch = 0;
            payload.append(static_cast<quint8>(ch));
            /*发送电刺激参数命令*/
            if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
                MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_LOWFREQ_STIMPARA_CMD,payload);
            } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

            }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

            } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


            }


            if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

                m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A低频参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

            }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

                if(pEditConfigDialog->sendByteArr(testData)>0){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A低频参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
                }
            }

         /*发送电刺激开始命令*/
        payload.clear();
        testData.clear();
        quint8 startstim = 1;
        payload.append(static_cast<quint8>(startstim));
        payload.append(static_cast<quint8>(stimtuoluo));
        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A低频电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A低频电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }



        } else if(stimch == 1){
            quint8 ch = 0;
            payload.append(static_cast<quint8>(ch));
            /*发送电刺激参数命令*/
            if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
                MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_LOWFREQ_STIMPARA_CMD,payload);
            } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

            }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

            } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


            }


            if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

                m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B低频参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

            }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

                if(pEditConfigDialog->sendByteArr(testData)>0){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B低频参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
                }
            }

         /*发送电刺激开始命令*/
        payload.clear();
        testData.clear();
        quint8 startstim = 1;
        payload.append(static_cast<quint8>(startstim));
        payload.append(static_cast<quint8>(stimtuoluo));



        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B低频电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B低频电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }



        } else  if(stimch == 2){
            quint8 ch = 1;
            payload.append(static_cast<quint8>(ch));
            payloadBackup.clear();
            payloadBackup.append(payload);
            /*发送电刺激参数命令*/
            if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
                MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_LOWFREQ_STIMPARA_CMD,payload);
            } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

            }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

            } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


            }


            if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

                m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A低频参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

            }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

                if(pEditConfigDialog->sendByteArr(testData)>0){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A低频参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
                }
            }

         /*发送电刺激开始命令*/
        payload.clear();
        testData.clear();
        quint8 startstim = 1;
        payload.append(static_cast<quint8>(startstim));
        payload.append(static_cast<quint8>(stimtuoluo));
        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A低频电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A低频电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }

        /***********************B通道参数*******************************************/
        /*发送电刺激参数命令*/
        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_LOWFREQ_STIMPARA_CMD,payloadBackup);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A低频参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A低频参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }

     /*发送电刺激开始命令*/
    payload.clear();
    testData.clear();

    payload.append(static_cast<quint8>(startstim));
    payload.append(static_cast<quint8>(stimtuoluo));
    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


    }


    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B低频电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

    }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

        if(pEditConfigDialog->sendByteArr(testData)>0){
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B低频电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
        }
    }



    }


    } else if(stimmode == 1){

             bool ok;
             /*相间间隔*/
             quint8 mfbphaseinter = ui->mfburstphaseinter_spinBox_2->text().toInt(&ok, 10)/10;


             quint16 mfbfreq1 = (ui->mffreq1_doubleSpinBox_2->value())*1.0;
             quint8 mfbfreq1h = (mfbfreq1 >> 8)&0xff ;
             quint8 mfbfreq1l=  (mfbfreq1)&0xff ;
             /*低频1上半波脉宽1*/
             quint8 mfbtoppulse1= ui->mfbursttoppulse1_spinBox_2->text().toInt(&ok, 10)/10 ;
             /*低频1下半波脉宽1*/
             quint8 mfbbotpulse1= ui->mfburstbottompulse1_spinBox_2->text().toInt(&ok, 10)/10; ;

             /*上升时间*/
             quint8 mfbuptime= (ui->mfburstuptime_doubleSpinBox_2->value())*10;;
             /*下降时间*/
             quint8 mfbdowntime= (ui->mfburstdowntime_doubleSpinBox_2->value())*10;;

            /*中频爆发频率*/
             quint16 mfbfreq = (ui->mfburstfreq_doubleSpinBox_2->value());
             quint8 mfbfreq2h = (mfbfreq >> 8)&0xff ;
             quint8 mfbfreq2l=  (mfbfreq)&0xff ;

             /*中频爆发占比*/
             quint8 mfbfreqpercent  = ui->mfburstpercent_comboBox_2->currentIndex();

             mfbfreqpercent = 20+(mfbfreqpercent)*10;

             AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,tr("中频爆发电刺激参数相间间隔是[%1]频率是[%2]上半波脉宽[%3]下半波脉宽[%4]上升时间[%5]下降时间[%6]爆发频率是[%7]爆发占比是[%8]")
                                                              .arg(mfbphaseinter*10)
                                                              .arg(mfbfreq1*1.0,0,'f',1)
                                                              .arg(mfbtoppulse1*10)
                                                              .arg(mfbbotpulse1*10)
                                                              .arg(mfbuptime/10.0,0,'f',1)
                                                              .arg(mfbdowntime/10.0,0,'f',1)
                                                              .arg(mfbfreq*1.0,0,'f',1)
                                                              .arg(mfbfreqpercent)
                                                              .toUtf8()
                                                              .constData()));

             payload.clear();

             payload.append(static_cast<quint8>(wavetype));
             payload.append(static_cast<quint8>(alternmode));
             payload.append(static_cast<quint8>(pormode));
             payload.append(static_cast<quint8>(mfbphaseinter));

             payload.append(static_cast<quint8>(mfbfreq1h));
             payload.append(static_cast<quint8>(mfbfreq1l));
             payload.append(static_cast<quint8>(mfbtoppulse1));
             payload.append(static_cast<quint8>(mfbbotpulse1));

             payload.append(static_cast<quint8>(mfbuptime));
             payload.append(static_cast<quint8>(mfbdowntime));
             payload.append(static_cast<quint8>(mfbfreq2h));
             payload.append(static_cast<quint8>(mfbfreq2l));

             payload.append(static_cast<quint8>(mfbfreqpercent));


        if(stimch == 0){
            quint8 ch = 0;
            payload.append(static_cast<quint8>(ch));
            /*发送电刺激参数命令*/
            if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
                MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_MIDFREQBURST_STIMPARA_CMD,payload);
            } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

            }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

            } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


            }


            if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

                m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A中频爆发参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

            }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

                if(pEditConfigDialog->sendByteArr(testData)>0){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A中频爆发参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
                }
            }

         /*发送电刺激开始命令*/
        payload.clear();
        testData.clear();
        quint8 startstim = 1;
        payload.append(static_cast<quint8>(startstim));
        payload.append(static_cast<quint8>(stimtuoluo));
        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A中频爆发电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A中频爆发电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }



        } else if(stimch == 1){
            quint8 ch = 0;
            payload.append(static_cast<quint8>(ch));
            /*发送电刺激参数命令*/
            if(SYSCOMMONINTERFACE::xPlatFormProductType <=SYSCOMMONINTERFACE:: PlatFormProductType_P3){
                MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_MIDFREQBURST_STIMPARA_CMD,payload);
            } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

            }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

            } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


            }


            if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

                m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B中频爆发电刺激参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

            }else if(SYSCOMMONINTERFACE::xPlatFormMode ==SYSCOMMONINTERFACE:: PlatForm_AutoTest){

                if(pEditConfigDialog->sendByteArr(testData)>0){
                    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B中频爆发电刺激参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
                }
            }

         /*发送电刺激开始命令*/
        payload.clear();
        testData.clear();
        quint8 startstim = 1;
        payload.append(static_cast<quint8>(startstim));
        payload.append(static_cast<quint8>(stimtuoluo));



        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode ==SYSCOMMONINTERFACE:: PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B中频爆发电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B中频爆发电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }



        } else  if(stimch == 2){



       }


    }else if(stimmode == 2){

        bool ok;
            /*相间间隔*/
            quint8 mfmphaseinter = ui->mfmoduphaseinter_spinBox_2->text().toInt(&ok, 10)/10;

            /*载波频率*/
            quint16 mfzaibofreq1 = (ui->mfzaibo_doubleSpinBox_2->value());
            quint8 mfzaibofreqh = (mfzaibofreq1 >> 8)&0xff ;
            quint8 mfzaibofreql=  (mfzaibofreq1)&0xff ;

            /*脉宽*/
            quint8 mfzaibopulse= ui->mfmodutoppulse1_spinBox_2->text().toInt(&ok, 10)/10 ;

            /*上升时间*/
            quint8 mfbuptime= (ui->mfmoduuptime_doubleSpinBox_2->value())*10;;
            /*下降时间*/
            quint8 mfbdowntime= (ui->mfmodudowntime_doubleSpinBox_2->value())*10;;

            /*中频调制频率*/
            quint16 mfmodufreq = (ui->mfmodufreq_doubleSpinBox_2->value());
            quint8 mfmodufreqh = (mfmodufreq >> 8)&0xff ;
            quint8 mfmodufreql=  (mfmodufreq)&0xff ;

            /*中频调制占比*/
            quint8 mfmodufreqpercent1  = ui->mfmodupercent_comboBox_2->currentIndex();

            mfmodufreqpercent1 = 20+(mfmodufreqpercent1)*10;

             /*中频调制幅度*/
            quint8 mfmodufudu = ui->mfmodushendu_spinBox_2->value();

#if 0
            QThread::msleep(500);

            AppendTextEditMessage(FormatOutputMessage(1,tr("中频爆发电刺激参数相间间隔是[%1]频率是[%2]上半波脉宽[%3]下半波脉宽[%4]上升时间[%5]下降时间[%6]爆发频率是[%7]爆发占比是[%8]")
                                                             .arg(mfmphaseinter*10)
                                                             .arg(mfzaibofreq1*1.0,0,'f',1)
                                                             .arg(mfzaibofreq1*10)
                                                             .arg(mfzaibofreq1*10)
                                                             .arg(mfzaibofreq1/10.0,0,'f',1)
                                                             .arg(mfzaibofreq1/10.0,0,'f',1)
                                                             .arg(mfzaibofreq1*1.0,0,'f',1)
                                                             .arg(mfmodufudu)
                                                             .toUtf8()
                                                             .constData()));

#endif


            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,tr("中频调制电刺激参数相间间隔是[%1]载波频率是[%2]载波脉宽是[%3]上升时间[%4]下降时间[%5]调制频率是[%6]调制占比是[%7]调制深度是[%8]")
                                                             .arg(mfmphaseinter*10)
                                                             .arg(mfzaibofreq1*1.0,0,'f',1)
                                                             .arg(mfzaibopulse*10)
                                                             .arg(mfbuptime/10.0,0,'f',1)
                                                             .arg(mfbdowntime/10.0,0,'f',1)
                                                             .arg(mfmodufreq*1.0,0,'f',1)
                                                             .arg(mfmodufreqpercent1)
                                                             .arg(mfmodufudu)
                                                             .toUtf8()
                                                             .constData()));

            payload.clear();


            payload.append(static_cast<quint8>(alternmode));
            payload.append(static_cast<quint8>(mfmphaseinter));
            payload.append(static_cast<quint8>(mfzaibofreqh));
            payload.append(static_cast<quint8>(mfzaibofreql));

            payload.append(static_cast<quint8>(mfzaibopulse));
            payload.append(static_cast<quint8>(mfbuptime));
            payload.append(static_cast<quint8>(mfbdowntime));
            payload.append(static_cast<quint8>(mfmodufreqh));
            payload.append(static_cast<quint8>(mfmodufreql));

            payload.append(static_cast<quint8>(mfmodufreqpercent1));
            payload.append(static_cast<quint8>(mfmodufudu));


   if(stimch == 0){
       quint8 ch = 0;
       payload.append(static_cast<quint8>(ch));
       /*发送电刺激参数命令*/
       if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
           MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_MIDFREQMODULATE_STIMPARA_CMD,payload);
       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

       }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


       }


       if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

           m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A中频调制参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

       }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

           if(pEditConfigDialog->sendByteArr(testData)>0){
               AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A中频调制参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
           }
       }

    /*发送电刺激开始命令*/
   payload.clear();
   testData.clear();
   quint8 startstim = 1;
   payload.append(static_cast<quint8>(startstim));
   payload.append(static_cast<quint8>(stimtuoluo));
   if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
       MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
   } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

   }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

   } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


   }


   if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

       m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
       AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A中频调制电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

   }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

       if(pEditConfigDialog->sendByteArr(testData)>0){
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A中频调制电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
       }
   }



   } else if(stimch == 1){
       quint8 ch = 0;
       payload.append(static_cast<quint8>(ch));
       /*发送电刺激参数命令*/
       if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
           MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_MIDFREQMODULATE_STIMPARA_CMD,payload);
       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

       }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


       }


       if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

           m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B中频调制电刺激参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

       }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

           if(pEditConfigDialog->sendByteArr(testData)>0){
               AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B中频调制电刺激参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
           }
       }

    /*发送电刺激开始命令*/
   payload.clear();
   testData.clear();
   quint8 startstim = 1;
   payload.append(static_cast<quint8>(startstim));
   payload.append(static_cast<quint8>(stimtuoluo));



   if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
       MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
   } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

   }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

   } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


   }


   if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

       m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
       AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B中频调制电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

   }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

       if(pEditConfigDialog->sendByteArr(testData)>0){
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B中频调制电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
       }
   }



   } else  if(stimch == 2){



  }


}else if(stimmode == 3){

        bool ok;
         /*刺激频率*/
         quint16 ediagfreq = (ui->ediagfreq_doubleSpinBox_2->value()*10);
         quint8 ediagfreqh = (ediagfreq >> 8)&0xff ;
         quint8 ediagfreql=  (ediagfreq)&0xff ;

         /*上半波脉宽*/
         quint32 ediagppulse= ui->ediagpulse_spinBox_2->text().toInt(&ok, 10)/10 ;

         /*下半波脉宽*/
         quint32 ediagnpulse= ui->ediagbottompulse_spinBox_2->text().toInt(&ok, 10)/10 ;

         quint8 ediagppulse1 = (ediagppulse >> 24)&0xff ;
         quint8 ediagppulse2 = (ediagppulse >> 16)&0xff ;
         quint8 ediagppulse3 = (ediagppulse >> 8)&0xff ;
         quint8 ediagppulse4 = (ediagppulse)&0xff ;

         quint8 ediagnpulse1 = (ediagnpulse >> 24)&0xff ;
         quint8 ediagnpulse2 = (ediagnpulse >> 16)&0xff ;
         quint8 ediagnpulse3 = (ediagnpulse >> 8)&0xff ;
         quint8 ediagnpulse4 = (ediagnpulse)&0xff ;

         /*上升时间*/
         quint8 uptime= (ui->ediaguptime_doubleSpinBox_2->value())*10;;
         /*下降时间*/
         quint8 downtime= (ui->ediagdowntime_doubleSpinBox_2->value())*10;;

         AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,tr("电诊断设置的参数-刺激频率是[%1]上半波脉宽是[%2]下半波脉宽是[%3]上升时间[%4]下降时间[%5]")
                                                          .arg(ediagfreq/10.0,0,'f',1)
                                                          .arg(ediagppulse*10)
                                                          .arg(ediagnpulse*10)
                                                          .arg(uptime/10.0,0,'f',1)
                                                          .arg(downtime/10.0,0,'f',1)
                                                          .toUtf8()
                                                          .constData()));
         payload.clear();



         payload.append(static_cast<quint8>(wavetype));
         payload.append(static_cast<quint8>(alternmode));
         payload.append(static_cast<quint8>(pormode));

         payload.append(static_cast<quint8>(ediagfreqh));
         payload.append(static_cast<quint8>(ediagfreql));


         payload.append(static_cast<quint8>(ediagppulse1));
         payload.append(static_cast<quint8>(ediagppulse2));
         payload.append(static_cast<quint8>(ediagppulse3));
         payload.append(static_cast<quint8>(ediagppulse4));

         payload.append(static_cast<quint8>(ediagnpulse1));
         payload.append(static_cast<quint8>(ediagnpulse2));
         payload.append(static_cast<quint8>(ediagnpulse3));
         payload.append(static_cast<quint8>(ediagnpulse4));

         payload.append(static_cast<quint8>(uptime));
         payload.append(static_cast<quint8>(downtime));

   if(stimch == 0){
       quint8 ch = 0;
       payload.append(static_cast<quint8>(ch));
       /*发送电刺激参数命令*/
       if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
           MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_EDIAG_STIMPARA_CMD,payload);
       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

       }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


       }


       if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

           m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电诊断参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

       }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

           if(pEditConfigDialog->sendByteArr(testData)>0){
               AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电诊断参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
           }
       }

    /*发送电刺激开始命令*/
   payload.clear();
   testData.clear();
   quint8 startstim = 1;
   payload.append(static_cast<quint8>(startstim));
   payload.append(static_cast<quint8>(stimtuoluo));
   if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
       MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
   } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

   }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

   } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


   }


   if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

       m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
       AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电诊断电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

   }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

       if(pEditConfigDialog->sendByteArr(testData)>0){
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电诊断电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
       }
   }



   } else if(stimch == 1){
       quint8 ch = 0;
       payload.append(static_cast<quint8>(ch));
       /*发送电刺激参数命令*/
       if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
           MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_SET_EDIAG_STIMPARA_CMD,payload);
       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

       }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


       }


       if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

           m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电诊断电刺激参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

       }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

           if(pEditConfigDialog->sendByteArr(testData)>0){
               AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电诊断电刺激参数设置指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
           }
       }

    /*发送电刺激开始命令*/
   payload.clear();
   testData.clear();
   quint8 startstim = 1;
   payload.append(static_cast<quint8>(startstim));
   payload.append(static_cast<quint8>(stimtuoluo));



   if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
       MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
   } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

   }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

   } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


   }


   if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

       m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
       AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电诊断电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

   }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

       if(pEditConfigDialog->sendByteArr(testData)>0){
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电诊断电刺激开始指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
       }
   }



   } else  if(stimch == 2){



  }


}







}


void diffProductTest::on_stimstop_pushButton_clicked()
{


    quint8 stimch = ui->stimch_comboBox->currentIndex();
    //ui->curadjust_doubleSpinBox->setValue(0);

   if(stimch == 0){
       gd1stimstart = 0;
        quint8 startstim = 2;
        quint8 stimoff1 = 0;

        testData.clear();
        payload.clear();

        payload.append(static_cast<quint8>(startstim));
        payload.append(static_cast<quint8>(stimoff1));




        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            LastGdMasterErrcode.bits.reserr = 0;
            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A停止电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A停止电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }


   } else if(stimch == 1){
       quint8 startstim = 2;
       quint8 stimoff1 = 0;
       gd2stimstart = 0;
       testData.clear();
       payload.clear();
       payload.append(static_cast<quint8>(startstim));
       payload.append(static_cast<quint8>(stimoff1));




       if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            LastGdSlaveErrcode.bits.reserr = 0;
            gd1CurrentMax = 0;
           MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

       }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


       }


       if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

           m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B停止电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

       }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

           if(pEditConfigDialog->sendByteArr(testData)>0){
               AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B停止电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
           }
       }


  }else if(stimch == 2){
       quint8 startstim = 2;
       quint8 stimoff1 = 0;

            gd1stimstart = 0;
           gd2stimstart = 0;
       testData.clear();
       payload.clear();
       payload.append(static_cast<quint8>(startstim));
       payload.append(static_cast<quint8>(stimoff1));




       if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
            LastGdSlaveErrcode.bits.reserr = 0;
            LastGdMasterErrcode.bits.reserr = 0;
             gd2CurrentMax = 0;
           MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

       }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


       }


       if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

           m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A停止电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

       }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

           if(pEditConfigDialog->sendByteArr(testData)>0){
               AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A停止电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
           }
       }




       testData.clear();
       payload.clear();
       payload.append(static_cast<quint8>(startstim));
       payload.append(static_cast<quint8>(stimoff1));


       if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
           LastGdSlaveErrcode.bits.reserr = 0;
           LastGdMasterErrcode.bits.reserr = 0;
           gd1CurrentMax = 0;
           gd2CurrentMax = 0;
           MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_RUN_CMD,payload);
       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

       }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

       } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


       }


       if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

           m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B停止电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

       }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

           if(pEditConfigDialog->sendByteArr(testData)>0){
               AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B停止电刺激指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
           }
       }


  }




}


void diffProductTest::on_currentadjust_pushButton_clicked()
{

    quint8 stimch = ui->stimch_comboBox->currentIndex();
    quint8 stimcuradjustmode = ui->setcurmode_comboBox->currentIndex();

    quint16 current = (ui->curadjust_doubleSpinBox->value())*10;

    quint8 current_h = (current>>8)&0xff;
    quint8 current_l= (current)&0xff;

    if(stimcuradjustmode == 0){
        stimcuradjustmode = 1;
    } else if(stimcuradjustmode == 1){
        stimcuradjustmode = 2;
    } else{

    }

    if(stimch == 0){


         testData.clear();
         payload.clear();

         payload.append(static_cast<quint8>(current_h));
         payload.append(static_cast<quint8>(current_l));
         payload.append(static_cast<quint8>(stimcuradjustmode));




         if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

             MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_CURRENT_CMD,payload);
         } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

         }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

         } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


         }


         if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

             m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
             AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

         }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

             if(pEditConfigDialog->sendByteArr(testData)>0){
                 AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
             }
         }


    } else if(stimch == 1){
        testData.clear();
        payload.clear();

        payload.append(static_cast<quint8>(current_h));
        payload.append(static_cast<quint8>(current_l));
        payload.append(static_cast<quint8>(stimcuradjustmode));




        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_CURRENT_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }


   }else if(stimch == 2){
        testData.clear();
        payload.clear();

        payload.append(static_cast<quint8>(current_h));
        payload.append(static_cast<quint8>(current_l));
        payload.append(static_cast<quint8>(stimcuradjustmode));




        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_CURRENT_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }




        testData.clear();
        payload.clear();

        payload.append(static_cast<quint8>(current_h));
        payload.append(static_cast<quint8>(current_l));
        payload.append(static_cast<quint8>(stimcuradjustmode));


        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_CURRENT_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }


   }





}


void diffProductTest::on_curadjust_doubleSpinBox_valueChanged(double arg1)
{
    quint8 stimch = ui->stimch_comboBox->currentIndex();
    quint8 stimcuradjustmode = ui->setcurmode_comboBox->currentIndex();

    quint16 current = (ui->curadjust_doubleSpinBox->value())*10;

    quint8 current_h = (current>>8)&0xff;
    quint8 current_l= (current)&0xff;


    if(stimcuradjustmode == 0){
        stimcuradjustmode = 1;
    } else if(stimcuradjustmode == 1){
        stimcuradjustmode = 2;
    } else{

    }

    if(LastGdMasterErrcode.bits.reserr == 1){

        if(current > (gd1CurrentMax)*10){
            ui->curadjust_doubleSpinBox->setValue(gd1CurrentMax);
            return;
        }

    }

    if(LastGdSlaveErrcode.bits.reserr == 1){

        if(current > (gd2CurrentMax)*10){
            ui->curadjust_doubleSpinBox->setValue(gd2CurrentMax);
            return;
        }

    }


    if(stimch == 0){


         testData.clear();
         payload.clear();

         payload.append(static_cast<quint8>(current_h));
         payload.append(static_cast<quint8>(current_l));
         payload.append(static_cast<quint8>(stimcuradjustmode));




         if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

             MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_CURRENT_CMD,payload);
         } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

         }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

         } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


         }


         if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

             m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
# if TEST_L3_STIME_RESCHECK == 0
             AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
#endif
         }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

             if(pEditConfigDialog->sendByteArr(testData)>0){
                 AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
             }
         }


    } else if(stimch == 1){
        testData.clear();
        payload.clear();

        payload.append(static_cast<quint8>(current_h));
        payload.append(static_cast<quint8>(current_l));
        payload.append(static_cast<quint8>(stimcuradjustmode));




        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_CURRENT_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }


   }else if(stimch == 2){
        testData.clear();
        payload.clear();

        payload.append(static_cast<quint8>(current_h));
        payload.append(static_cast<quint8>(current_l));
        payload.append(static_cast<quint8>(stimcuradjustmode));




        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_CURRENT_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道A电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }




        testData.clear();
        payload.clear();

        payload.append(static_cast<quint8>(current_h));
        payload.append(static_cast<quint8>(current_l));
        payload.append(static_cast<quint8>(stimcuradjustmode));


        if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){

            MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::SLave_GD,MDProductL3::MDProductL3Cmd::APP_UART_ADJUST_STIM_CURRENT_CMD,payload);
        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

        }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

        } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


        }


        if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_HardWareTest){

            m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
            AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));

        }else if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

            if(pEditConfigDialog->sendByteArr(testData)>0){
                AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("发送通道B电刺激调节指令参数是[%1]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData))));
            }
        }


   }

}


void diffProductTest::on_pushButton_senddata_clicked()
{
    // 返回 int，未选中时返回 -1
    int index = ui->comboBox_conch->currentIndex();//0是蓝牙，1是串口，2是can

    testData.clear();
    payload.clear();


    //DATA
    QString strData = ui->lineEdit_inputtestdata->text();
    strData.remove(QRegExp("\\s"));
    QByteArray  sData = QByteArray::fromHex(strData.toLocal8Bit());





    if(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_P3){
        payload.append(sData);
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_E1){

    }else if((SYSCOMMONINTERFACE::xPlatFormProductType >= SYSCOMMONINTERFACE::PlatFormProductType_T2)&&(SYSCOMMONINTERFACE::xPlatFormProductType <= SYSCOMMONINTERFACE::PlatFormProductType_HE2)){

    } else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_HD){


    }else if(SYSCOMMONINTERFACE::xPlatFormProductType == SYSCOMMONINTERFACE::PlatFormProductType_MAGGATHER){
        payload.append(sData);
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_EMG_SAMPLE_CMD,payload);
    }


    if(index == 0){

        m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("蓝牙发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));

    }else if(index == 1){

        if(pEditConfigDialog->sendByteArr(testData)>0){
           AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("串口发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
        }
    } else if(index == 2){

        pmCanTpManager->TpTransmit(0,(const uint8_t*)testData.constData(),testData.size());
        QString payloadstring =  SYSCOMMONINTERFACE::ByteArrConvStr(testData);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("cantp发送的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
    }

}



void diffProductTest:: Slot_RecvCanTpData(uint8_t ch, QByteArray data)
{

    AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("cantp接收的数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(data)).arg(data.size())));

}


void diffProductTest::on_comboBox_conch_2_activated(int index)
{

}


void diffProductTest::on_comboBox_gzec_done_activated(int index)
{

     bool ok;
    int idx = ui->comboBox_gzec_done->currentIndex();//0是蓝牙，1是串口，2是can

    testData.clear();
    payload.clear();

    quint8 block = 0;


    quint8 lmit  = ui->comboBox_gzec_done_re->currentIndex();


    if(idx == 0){

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_DELETE_GZEC_CMD,payload);

        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("删除加密电极指令数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
    } else if(idx == 1){

        // 初始化反向映射
        QHash<QString, quint8> reverseTypeMap = SYSCOMMONINTERFACE::buildReverseMap(SYSCOMMONINTERFACE::L3ectypeMap);

        int currentIndex = ui->ectype_comboBox->currentIndex();
        QString text = ui->ectype_comboBox->itemText(currentIndex);
        quint8 type = reverseTypeMap.value(text, 255); // 255 为默认错误值

        block = 0;
        payload.append(lmit);
        payload.append(static_cast<quint8>(block));
        payload.append(static_cast<quint8>(type)); // 长度
        payload.append(static_cast<quint8>(0xff));
        payload.append(static_cast<quint8>(0xff));
        payload.append(static_cast<quint8>(0xff));
        payload.append(static_cast<quint8>(0xff));
        payload.append(static_cast<quint8>(0xff));
        payload.append(static_cast<quint8>(0xff));
        payload.append(static_cast<quint8>(0xff));

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_WRIRE_GZEC_CMD,payload);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("写入加密电极第一块指令数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
    }else if(idx == 2){
        int year =  ui->ecyearlineEdit->text().toInt(&ok);
        int month = ui->ecmonthlineEdit->text().toInt(&ok);
        int number   = ui->ecnumlineEdit->text().toInt(&ok);

         block = 1;
        payload.append(lmit);
        payload.append(static_cast<quint8>(block));
        payload.append(static_cast<quint8>(year)); // 长度
        payload.append(static_cast<quint8>(month));
        payload.append(static_cast<quint8>((number>>16)&0xff));
        payload.append(static_cast<quint8>((number>>8)&0xff));
        payload.append(static_cast<quint8>((number>>0)&0xff));
        payload.append(static_cast<quint8>(0xff));
        payload.append(static_cast<quint8>(0xff));
        payload.append(static_cast<quint8>(0xff));

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_WRIRE_GZEC_CMD,payload);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("写入加密电极第二块指令数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
    }else if(idx == 3){
        block = 0;
        payload.append(static_cast<quint8>(block));
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_READ_GZEC_CMD,payload);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("读取加密电极第一块指令数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
    }else if(idx == 4){
        block = 1;
        payload.append(static_cast<quint8>(block));
        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_READ_GZEC_CMD,payload);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("读取加密电极第二块指令数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
    }else if(idx == 5){

        MDProductL3::packageData(testData,MDProductL3::MultiChipTargetAddress::MOBILE,MDProductL3::MultiChipTargetAddress::Master_GD,MDProductL3::MDProductL3Cmd::APP_UART_CTRL_GZEC_CMD,payload);
        AppendTextEditMessage(SYSCOMMONINTERFACE::FormatOutputMessage(1,     tr("读取加密电极控制指令数据是[%1]长度为[%2]").arg(SYSCOMMONINTERFACE::ByteArrConvStr(testData)).arg(testData.size())));
    }






    m_CustomBlueTooth->WriteCharacteristic(this->getwriteCharacteristic(),testData);



}

