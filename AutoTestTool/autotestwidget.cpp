#include "autotestwidget.h"
#include "ui_autotestwidget.h"

#include <QCoreApplication>
#include <QDebug>
#include <QSettings>
#include <QLabel>
#include <QDateTime>

#include "SystemService/logutil.h"
#include "common_type.h"

QString TestItemEngNameToChinaName(const QString &testName)
{
    QString testName_CN;

    if (testName == "system_noise")
    {
        testName_CN = QStringLiteral("系统噪声");
    }
    else if (testName == "resulotion")
    {
        testName_CN = QStringLiteral("分辨率");
    }
    else if (testName == "indication_accuracy")
    {
        testName_CN = QStringLiteral("示值准确度");
    }
    else if (testName == "notch_filter")
    {
        testName_CN = QStringLiteral("工频陷波");
    }
    else if (testName == "diff_input_impedance")
    {
        testName_CN = QStringLiteral("差模输入阻抗");
    }
    else if (testName == "CMRR")
    {
        testName_CN = QStringLiteral("共模抑制比");
    }
    else if (testName == "feedback_accuracy")
    {
        testName_CN = QStringLiteral("反馈阈值准确度");
    }
    else if (testName == "passband")
    {
        testName_CN = QStringLiteral("通频带");
    }
    else if (testName == "test_range")
    {
        testName_CN = QStringLiteral("测量范围");
    }
    else if (testName == "sinewave_stim_intensity")
    {
        testName_CN = QStringLiteral("正弦波刺激强度");
    }
    else if (testName == "sinewave_stim_frequence")
    {
        testName_CN = QStringLiteral("正弦波刺激频率");
    }
    else if (testName == "sinewave_stim_plusewidth")
    {
        testName_CN = QStringLiteral("正弦波刺激脉宽");
    }
    else if (testName == "squarewave_stim_intensity")
    {
        testName_CN = QStringLiteral("方波刺激强度");
    }
    else if (testName == "squarewave_stim_frequence")
    {
        testName_CN = QStringLiteral("方波刺激频率");
    }
    else if (testName == "squarewave_stim_plusewidth")
    {
        testName_CN = QStringLiteral("方波刺激脉宽");
    }
    else if (testName == "squarewave_stim_period")
    {
        testName_CN = QStringLiteral("方波刺激周期");
    }
    else if (testName == "pressure")
    {
        testName_CN = QStringLiteral("压力测试");
    }
    else if (testName == "suppress_noise")
    {
        testName_CN = QStringLiteral("工频噪声抑制");
    }
    else if (testName == "LEDAndFallOff")
    {
        testName_CN = QStringLiteral("电极脱落测试");
    }
    else if (testName == "manual_input")
    {
        testName_CN = QStringLiteral("人工录入项目");
    }
    else if (testName == "myoelectricity_gather")
    {
        testName_CN = QStringLiteral("肌电采集");
    }
    else if (testName == "stim_test")
    {
        testName_CN = QStringLiteral("电刺激测试");
    }
    else if (testName == "lanting_write")
    {
        testName_CN = QStringLiteral("烧写信息");
    }
    else if (testName == "battery_check")
    {
        testName_CN = QStringLiteral("电池电量检测");
    }
    else if (testName == "factory_no")
    {
        testName_CN = QStringLiteral("出厂编号校验");
    }
    else if (testName == "charger_test")
    {
        testName_CN = QStringLiteral("充电测试");
    }
    else if (testName == "encryption_chip_rw")
    {
        testName_CN = QStringLiteral("加密芯片读写");
    }
    else if (testName == "all_light_on")
    {
        testName_CN = QStringLiteral("LED检测");
    }
    else if (testName == "pressure_in")
    {
        testName_CN = QStringLiteral("压力模块性能");
    }
    else if (testName == "pressure_out")
    {
        testName_CN = QStringLiteral("泄气阀放气");
    }
    else if (testName == "pressure_tight")
    {
        testName_CN = QStringLiteral("气路密封性测试");
    }
    else if (testName == "mediumpower_squarewave_stim_intensity")
    {
        testName_CN = QStringLiteral("中频爆发方波刺激强度");
    }
    else if (testName == "mediumpower_squarewave_stim_frequence")
    {
        testName_CN = QStringLiteral("中频爆发方波刺激频率");
    }
    else if (testName == "mediumpower_squarewave_stim_plusewidth")
    {
        testName_CN = QStringLiteral("中频爆发方波刺激脉宽");
    }
    else if (testName == "different_loads")
    {
        testName_CN = QStringLiteral("不同负载下电流变化");
    }
    //    else if( testName == "channel_stim_view" )
    //    {
    //        testName_CN = "旋钮测试";
    //    }

    return testName_CN;
}




AutoTestWidget::AutoTestWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AutoTestWidget)
{

      #pragma execution_character_set("utf-8");
    ui->setupUi(this);

    setWindowFlags(this->windowFlags() | Qt::FramelessWindowHint | Qt::Dialog);
    setWindowModality(Qt::ApplicationModal);



    loadCfginiFilePath = QCoreApplication::applicationDirPath() + "\\" + "configini" + "\\" + QStringLiteral("L3_QC.ini");

    this->setFocusPolicy(Qt::ClickFocus);
    LogInfo("loadCfginiFilePath:[%s]",loadCfginiFilePath.toUtf8().constData());


    // 设置波形图的横纵轴等
    m_plotVector.append(ui->widget_2);
    m_plotVector.append(ui->widget_3);
    m_plotVector.append(ui->widget_6);
    m_plotVector.append(ui->widget_7);
    foreach (QCustomPlot *plot, m_plotVector)
    {
        QSharedPointer<QCPAxisTickerTime> timeTicker(new QCPAxisTickerTime);
        timeTicker->setTimeFormat("%m:%s");
        plot->xAxis->setTicker(timeTicker);
        plot->xAxis->setRange(0, 0 + 11);
        plot->axisRect()->setupFullAxesBox();
        plot->yAxis->setRange(0, 1000);
    }
    // 定义颜色
    QString backgroundColor = "#E3F2FD";  // 页面背景色
    // 只设置可见的坐标轴
    QColor axisColor = Qt::darkBlue;

    foreach (QCustomPlot *plot, m_plotVector)
    {
        plot->setBackground(QColor(backgroundColor));

        plot->xAxis->setBasePen(QPen(axisColor, 1));
        plot->xAxis->setTickPen(QPen(axisColor, 1));
        plot->xAxis->setSubTickPen(QPen(axisColor, 1));
        plot->xAxis->setTickLabelColor(axisColor);
        plot->xAxis->setLabelColor(axisColor);

        plot->xAxis2->setBasePen(QPen(axisColor, 1));
        plot->xAxis2->setTickPen(QPen(axisColor, 1));
        plot->xAxis2->setSubTickPen(QPen(axisColor, 1));
        plot->xAxis2->setTickLabelColor(axisColor);
        plot->xAxis2->setLabelColor(axisColor);


        plot->yAxis->setBasePen(QPen(axisColor, 1));
        plot->yAxis->setTickPen(QPen(axisColor, 1));
        plot->yAxis->setSubTickPen(QPen(axisColor, 1));
        plot->yAxis->setTickLabelColor(axisColor);
        plot->yAxis->setLabelColor(axisColor);

        plot->yAxis2->setBasePen(QPen(axisColor, 1));
        plot->yAxis2->setTickPen(QPen(axisColor, 1));
        plot->yAxis2->setSubTickPen(QPen(axisColor, 1));
        plot->yAxis2->setTickLabelColor(axisColor);
        plot->yAxis2->setLabelColor(axisColor);

    }

    ui->tableWidget->setStyleSheet(
        QString("background-color: %1;").arg(backgroundColor)
        );






    //设置字体颜色
    ui->label->setStyleSheet("color: white;");

    ui->minimumBtn->setMyIconType(FontType);
    ui->closeBtn->setMyIconType(FontType);

    ui->minimumBtn->setMyIconSource(MINIMIZE_FONT_ICON);
    ui->closeBtn->setMyIconSource(CLOSE_FONT_ICON);

    ui->minimumBtn->showIconContent();
    ui->closeBtn->showIconContent();

    ui->minimumBtn->setBackgroundStyle(true, NULL);
    ui->closeBtn->setBackgroundStyle(true, NULL);
#if 1
    ui->minimumBtn->setFontColor("white");
    ui->closeBtn->setFontColor("white");
    ui->minimumBtn->setHoverFontColor("gray");
    ui->closeBtn->setHoverFontColor("gray");
#endif

    // 设置表头字体
    ui->tableWidget->horizontalHeader()->setFont(QFont("song", 20));
    QFont font = ui->tableWidget->horizontalHeader()->font();
    font.setBold(true);
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->horizontalHeader()->setFont(font);



    QSettings settingFile(loadCfginiFilePath, QSettings::IniFormat);

    settingFile.setIniCodec("UTF-8");
    QString testFlowStr = settingFile.value("auto_test_flow").toString();
    QStringList testFlowList = testFlowStr.split(",");

    LogInfo("loadCfginiFilePathCfgNum:[%d]",testFlowList.count());


    ui->tableWidget->setRowCount(testFlowList.count());

    int i = 0;
    foreach (QString testName, testFlowList)
    {
        QString testName_CN;
        testName_CN = TestItemEngNameToChinaName(testName);

        QTableWidgetItem *item1 = new QTableWidgetItem(QString::number(1 + i));
        item1->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 0, item1);

        QTableWidgetItem *item2 = new QTableWidgetItem(testName_CN);
        item2->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 1, item2);

        QLabel* label = new QLabel("等待检测");
        label->setAlignment(Qt::AlignCenter);

        labelMapToTestProgress[testName] = label;
        ui->tableWidget->setCellWidget(i, 2, label);


        ++i;
    }
    ui->tableWidget->verticalHeader()->setVisible(false);


    // 设置列宽：序号列固定，名称列自适应
    ui->tableWidget->setColumnWidth(0, 100);  // 固定60像素
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);

#if 0
    //ui->tableWidget->horizontalHeader()->setDefaultSectionSize(260);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Interactive);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Interactive);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows); // 设置选中模式为选中行

#endif


     ui->m_typeLabel->setText("产品型号：");
     ui->m_lantinProCode->setText("烧写序列号：");
}

AutoTestWidget::~AutoTestWidget()
{
    delete ui;
}


void AutoTestWidget:: solt_ResponStartAutoTestSignl()
{
    this->show();
    this->showMaximized();
    //this->showFullScreen();
}

void AutoTestWidget::on_minimumBtn_clicked()
{
    this->showMinimized();
}


void AutoTestWidget::on_closeBtn_clicked()
{
    this->close();
    this->deleteLater();
}

void AutoTestWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QStyleOption opt;
    opt.initFrom(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this); // 绘制样式
}

