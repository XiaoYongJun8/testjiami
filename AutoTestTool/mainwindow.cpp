#include "mainwindow.h"

#include "ui_mainwindow.h"

#include "common_type.h"
#include "MyPushButton.h"
#include "SystemService/SerialPortManage.h"
#include "SystemService/logutil.h"
#include "global.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{

    //pSerialPortManage =  SerialPortManage::GetInstance();

    pLoginDialog = new LoginDialog;

    pAutoTestWidget = new AutoTestWidget;

    //pdiffProductTestWidget = new diffProductTest;
    pdiffProductTestWidget = diffProductTest::GetInstance();
    pChargingCaseTestWidget = ChargingCaseTest::GetInstance();
    pT30PelvicHostTestWidget = T30PelvicHostTest::GetInstance();
    pT30AbdomenHostTestWidget = T30AbdomenHostTest::GetInstance();

    connect(pLoginDialog, SIGNAL(loginCorrect()), this, SLOT(slot_loginCorrect()));

    connect(this, SIGNAL(StartAutoTestCorrect()), pAutoTestWidget, SLOT(solt_ResponStartAutoTestSignl()));

    connect(this, SIGNAL(signal_StartDiffProductTest()), pdiffProductTestWidget, SLOT(slot_ShowDiffProductTest()));
    connect(this, SIGNAL(signal_StartChargingCaseTest()), pChargingCaseTestWidget, SLOT(slot_ShowChargingCaseTest()));
    connect(this, SIGNAL(signal_StartT30PelvicHostTest()), pT30PelvicHostTestWidget, SLOT(slot_ShowT30PelvicHostTest()));
    connect(this, SIGNAL(signal_StartT30AbdomenHostTest()), pT30AbdomenHostTestWidget, SLOT(slot_ShowT30AbdomenHostTest()));

    pLoginDialog->show();

    ui->setupUi(this);
    this->hide();

    initObjects();
    initUI();
    initConnections();



    initTreeWidgetItems();

}




MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::initObjects()
{
     m_userConfigMenu = new QMenu(this);
     m_editParamAction = new QAction(this);
     m_historyViewAction = new QAction(this);
     //m_editConfigDialog = new EditConfigDialog(this);

     m_editConfigDialog = EditConfigDialog::getInstance();
}

void MainWindow::initUI()
{
    /*初始化*/
    #pragma execution_character_set("utf-8");


    // 定义颜色
    QString backgroundColor = "#E3F2FD";  // 页面背景色

    ui->treeWidget->setStyleSheet(
        QString("background-color: %1;").arg(backgroundColor)
        );


    ui->label_12->setText(QString("%1 %2").arg(ui->label_12->text()).arg(SYSCOMMONINTERFACE::version));

    setWindowFlags(Qt::FramelessWindowHint);
    this->setWindowTitle(QString("%1").arg("自动化测试"));
    this->setWindowIcon(QIcon("C:/Users/MEDO/Desktop/MD_WorkSpace/QtArchite/MtQtAutoTestTool/AutoTestTool/imag/appicon.ico"));
    //this->setWindowIcon(QIcon(QCoreApplication::applicationDirPath() + "/"+"appicon.ico"));

    ui->minimumBtn->setMyIconType(FontType);
    ui->maximumBtn->setMyIconType(FontType);
    ui->closeBtn->setMyIconType(FontType);
    //    ui->backwardBtn->setMyIconType(FontType);
    ui->restoreBtn->setMyIconType(FontType);
    ui->configBtn->setMyIconType(FontType);

    ui->minimumBtn->setMyIconSource(MINIMIZE_FONT_ICON);
    ui->maximumBtn->setMyIconSource(MAXIMIZE_FONT_ICON);
    ui->closeBtn->setMyIconSource(CLOSE_FONT_ICON);
    //    ui->backwardBtn->setMyIconSource(BACKWARD_FONT_ICON);
    ui->restoreBtn->setMyIconSource(RESTORE_FONT_ICON);
    ui->configBtn->setMyIconSource(CONFIG_FONT_ICON);

    ui->minimumBtn->showIconContent();
    ui->maximumBtn->showIconContent();
    ui->closeBtn->showIconContent();
    //    ui->backwardBtn->showIconContent();
    ui->restoreBtn->showIconContent();
    ui->configBtn->showIconContent();

    ui->minimumBtn->setBackgroundStyle(true, NULL);
    ui->maximumBtn->setBackgroundStyle(true, NULL);
    ui->closeBtn->setBackgroundStyle(true, NULL);
    //    ui->backwardBtn->setBackgroundStyle(true,NULL);
    ui->restoreBtn->setBackgroundStyle(true, NULL);
    ui->configBtn->setBackgroundStyle(true, NULL);
    ui->restoreBtn->setVisible(false);

    ui->minimumBtn->setFontColor("white");
    ui->maximumBtn->setFontColor("white");
    ui->closeBtn->setFontColor("white");
    //    ui->backwardBtn->setFontColor("white");
    ui->restoreBtn->setFontColor("white");
    ui->configBtn->setFontColor("white");

    ui->minimumBtn->setHoverFontColor("gray");
    ui->maximumBtn->setHoverFontColor("gray");
    ui->closeBtn->setHoverFontColor("gray");
    //    ui->backwardBtn->setFontColor("white");
    ui->restoreBtn->setHoverFontColor("gray");
    ui->configBtn->setHoverFontColor("gray");


    /*设置选项*/
    m_editParamAction->setText(tr("选项"));
    m_historyViewAction->setText(tr("查看历史记录"));

    m_userConfigMenu->addAction(m_editParamAction);
    m_userConfigMenu->addAction(m_historyViewAction);
    ui->configBtn->setMenu(m_userConfigMenu);


}

void MainWindow::initConnections()
{
    connect(m_userConfigMenu, SIGNAL(triggered(QAction *)), this, SLOT(slot_userConfigMenu_triggered(QAction *)));
}


void MainWindow::initTreeWidgetItems()
{


    /*设置字体大小*/
    QFont font;
    font.setPointSize(12);      // 设置字体大小
    font.setBold(true);         // 设置粗体

    //QTreeWidgetItem *topItem0 = new QTreeWidgetItem(ui->treeWidget);
    //topItem0->setText(0, "自动化测试工装主站");



    QTreeWidgetItem *topItem1 = new QTreeWidgetItem(ui->treeWidget);
        QTreeWidgetItem *secondItem1IntopItem1 = new QTreeWidgetItem();
        QTreeWidgetItem *secondItem2IntopItem1 = new QTreeWidgetItem();
        QTreeWidgetItem *secondItem3IntopItem1 = new QTreeWidgetItem();

    topItem1->addChild(secondItem1IntopItem1);
    topItem1->addChild(secondItem2IntopItem1);
    topItem1->addChild(secondItem3IntopItem1);

    topItem1->setText(0, "澜亭T2");
        secondItem1IntopItem1->setText(0, "盆底主机");
        secondItem2IntopItem1->setText(0, "腹部主机");
        secondItem3IntopItem1->setText(0, "出产编号写入");

    ui->treeWidget->addTopLevelItem(topItem1);

    /*设置颜色*/
    //topItem0->setForeground(0, QBrush(QColor(99, 99, 99)));
    topItem1->setForeground(0, QBrush(QColor(99, 99, 99)));
        secondItem1IntopItem1->setForeground(0, QBrush(QColor(99, 99, 99)));
        secondItem2IntopItem1->setForeground(0, QBrush(QColor(99, 99, 99)));
        secondItem3IntopItem1->setForeground(0, QBrush(QColor(99, 99, 99)));

    /*设置字体*/
    //topItem0->setFont(0, font);
    topItem1->setFont(0, font);
        secondItem1IntopItem1->setFont(0, font);
        secondItem2IntopItem1->setFont(0, font);
        secondItem3IntopItem1->setFont(0, font);


    /*创建item*/
    QTreeWidgetItem *topItem2 = new QTreeWidgetItem(ui->treeWidget);
        QTreeWidgetItem *secondItem1IntopItem2 = new QTreeWidgetItem();
        QTreeWidgetItem *secondItem2IntopItem2 = new QTreeWidgetItem();
        /*设置文本*/
        topItem2->setText(0, "澜亭E1");
        secondItem1IntopItem2->setText(0, "E1单通道");
        secondItem2IntopItem2->setText(0, "E1双通道");
        /*关联item*/
        topItem2->addChild(secondItem1IntopItem2);
        topItem2->addChild(secondItem2IntopItem2);
        ui->treeWidget->addTopLevelItem(topItem2);
        /*设置颜色*/
        topItem2->setForeground(0, QBrush(QColor(99, 99, 99)));
        secondItem1IntopItem2->setForeground(0, QBrush(QColor(99, 99, 99)));
        secondItem2IntopItem2->setForeground(0, QBrush(QColor(99, 99, 99)));
        /*设置字体*/
        topItem2->setFont(0, font);
        secondItem1IntopItem2->setFont(0, font);
        secondItem2IntopItem2->setFont(0, font);


    /*创建item*/
    QTreeWidgetItem *topItem3 = new QTreeWidgetItem(ui->treeWidget);
        /*设置文本*/
        topItem3->setText(0, "澜亭H3");
        /*关联item*/
        ui->treeWidget->addTopLevelItem(topItem3);
        /*设置颜色*/
        topItem3->setForeground(0, QBrush(QColor(99, 99, 99)));
        /*设置字体*/
        topItem3->setFont(0, font);

    /*创建item*/
    QTreeWidgetItem *topItem4 = new QTreeWidgetItem(ui->treeWidget);
        /*设置文本*/
        topItem4->setText(0, "盆底康复治疗仪L3系列");
        /*关联item*/
        ui->treeWidget->addTopLevelItem(topItem4);
        /*设置颜色*/
        topItem4->setForeground(0, QBrush(QColor(99, 99, 99)));
        /*设置字体*/
        topItem4->setFont(0, font);


    /*创建item*/
    QTreeWidgetItem *topItem5 = new QTreeWidgetItem(ui->treeWidget);
        /*设置文本*/
        topItem5->setText(0, "盆底康复治疗仪HD系列");
        /*关联item*/
        ui->treeWidget->addTopLevelItem(topItem5);
        /*设置颜色*/
        topItem5->setForeground(0, QBrush(QColor(99, 99, 99)));
        /*设置字体*/
        topItem5->setFont(0, font);

    /*创建item*/
    QTreeWidgetItem *topItem6 = new QTreeWidgetItem(ui->treeWidget);
        /*设置文本*/
        topItem6->setText(0, "盆底磁设备采集板");
        /*关联item*/
        ui->treeWidget->addTopLevelItem(topItem6);
        /*设置颜色*/
        topItem6->setForeground(0, QBrush(QColor(99, 99, 99)));
        /*设置字体*/
        topItem6->setFont(0, font);


        /*创建item*/
    QTreeWidgetItem *topItem7 = new QTreeWidgetItem(ui->treeWidget);
        QTreeWidgetItem *secondItem1IntopItem7 = new QTreeWidgetItem();
        QTreeWidgetItem *secondItem2IntopItem7 = new QTreeWidgetItem();
        QTreeWidgetItem *secondItem3IntopItem7 = new QTreeWidgetItem();
        /* T30盆底康复治疗仪及其子产品 */
        topItem7->setText(0, "T30盆底康复治疗仪");
        secondItem1IntopItem7->setText(0, "充电盒");
        secondItem2IntopItem7->setText(0, "盆底主机");
        secondItem3IntopItem7->setText(0, "腹部主机");
        topItem7->addChild(secondItem1IntopItem7);
        topItem7->addChild(secondItem2IntopItem7);
        topItem7->addChild(secondItem3IntopItem7);
        ui->treeWidget->addTopLevelItem(topItem7);
        topItem7->setForeground(0, QBrush(QColor(99, 99, 99)));
        secondItem1IntopItem7->setForeground(0, QBrush(QColor(99, 99, 99)));
        secondItem2IntopItem7->setForeground(0, QBrush(QColor(99, 99, 99)));
        secondItem3IntopItem7->setForeground(0, QBrush(QColor(99, 99, 99)));
        topItem7->setFont(0, font);
        secondItem1IntopItem7->setFont(0, font);
        secondItem2IntopItem7->setFont(0, font);
        secondItem3IntopItem7->setFont(0, font);


}

void MainWindow::slot_loginCorrect()
{
     pLoginDialog->hide();
     this->show();
    // ui->setupUi(this);

}


void MainWindow::slot_userConfigMenu_triggered(QAction *action)
{
    if (action == m_editParamAction)
    {
        //LogInfo("m_editParamAction");

         m_editConfigDialog->show();
    }
    else if (action == m_historyViewAction)
    {
        //HistoryRecordDialog historyRecordDlg;
        //historyRecordDlg.exec();
    }
}

void MainWindow::on_pushButton_Test_clicked()
{
    this->hide();
    emit StartAutoTestCorrect();

}


void MainWindow::on_closeBtn_clicked()
{
     this->close();
}


void MainWindow::on_maximumBtn_clicked()
{
    this->showMaximized();
    ui->maximumBtn->setVisible(false);
    ui->restoreBtn->setVisible(true);
}


void MainWindow::on_minimumBtn_clicked()
{
    this->showMinimized();
}


void MainWindow::on_restoreBtn_clicked()
{
    this->showNormal();
    ui->restoreBtn->setVisible(false);
    ui->maximumBtn->setVisible(true);
}


void MainWindow::on_treeWidget_itemDoubleClicked(QTreeWidgetItem *item, int column)
{
    LogInfo("on_treeWidget_itemDoubleClicked");
    QString itemname;

    if(item->parent()!=nullptr){
        if(item->parent()->parent() != nullptr){

        }else {
            itemname = item->parent()->text(0)+item->text(0);
        }

    } else {
        itemname = item->text(0);


    }





#if 0
    if(itemname == "盆底康复治疗仪L3系列"){
        LogInfo("%s",itemname.toUtf8().constData());
        xPlatFormProductType = PlatFormProductType_L3;
    }
#endif

    if(itemname.contains("L3系列")){
        LogInfo("%s",itemname.toUtf8().constData());
        SYSCOMMONINTERFACE::xPlatFormProductType = SYSCOMMONINTERFACE::PlatFormProductType_L3;
    }

    if(itemname.contains("澜亭E1")){
        LogInfo("%s",itemname.toUtf8().constData());
        SYSCOMMONINTERFACE::xPlatFormProductType = SYSCOMMONINTERFACE::PlatFormProductType_E1;
    }

    if(itemname.contains("澜亭T2")){
        LogInfo("%s",itemname.toUtf8().constData());
        SYSCOMMONINTERFACE::xPlatFormProductType = SYSCOMMONINTERFACE::PlatFormProductType_T2;
    }

    if(itemname.contains("澜亭H3")){
        LogInfo("%s",itemname.toUtf8().constData());
        SYSCOMMONINTERFACE::xPlatFormProductType = SYSCOMMONINTERFACE::PlatFormProductType_H3;
    }

    if(itemname.contains("HD系列")){
        LogInfo("%s",itemname.toUtf8().constData());
        SYSCOMMONINTERFACE::xPlatFormProductType = SYSCOMMONINTERFACE::PlatFormProductType_HD;
    }

    if(itemname.contains("盆底磁")){
        LogInfo("%s",itemname.toUtf8().constData());
        SYSCOMMONINTERFACE::xPlatFormProductType = SYSCOMMONINTERFACE::PlatFormProductType_MAGGATHER;
        if(SYSCOMMONINTERFACE::Uart0ConnectStatus != 1){
            QMessageBox::critical(this, "错误提示", "未选择磁设备采集通信串口！！！\r\n在右上角设置选项-常规里面连接串口");
            return;
        }

       // SYSCOMMONINTERFACE::xPlatFormMode = SYSCOMMONINTERFACE::PlatForm_AutoTest;

    }

    if(itemname.contains("充电盒")){
        LogInfo("%s",itemname.toUtf8().constData());
        SYSCOMMONINTERFACE::xPlatFormProductType = SYSCOMMONINTERFACE::PlatFormProductType_ChargingCase;
        emit signal_StartChargingCaseTest();
        return;
    }

    if(itemname.contains("T30") && itemname.contains("盆底主机")){
        LogInfo("%s",itemname.toUtf8().constData());
        SYSCOMMONINTERFACE::xPlatFormProductType = SYSCOMMONINTERFACE::PlatFormProductType_T30PelvicHost;
        emit signal_StartT30PelvicHostTest();
        return;
    }

    if(itemname.contains("T30") && itemname.contains("腹部主机")){
        LogInfo("%s",itemname.toUtf8().constData());
        SYSCOMMONINTERFACE::xPlatFormProductType = SYSCOMMONINTERFACE::PlatFormProductType_T30AbdomenHost;
        emit signal_StartT30AbdomenHostTest();
        return;
    }

    //this->hide();

    if(SYSCOMMONINTERFACE::xPlatFormMode == SYSCOMMONINTERFACE::PlatForm_AutoTest){

#if 1
        if(SYSCOMMONINTERFACE::Uart0ConnectStatus != 1){
            QMessageBox::critical(this, "错误提示", "未选择工装串口！！！\r\n在右上角设置选项-常规里面连接串口");
            return;
        }
#else
       if(pSerialPortManage->GetDevConnectStatus(SerialPortManage::ENM_AUTOTEST)==0){

       }else {
           QMessageBox::critical(this, "错误提示", "未选择工装串口！！！\r\n在右上角设置选项-常规里面连接串口");
           return;
       }

#endif

    }



    signal_StartDiffProductTest();

}

