
#include "logindialog.h"
#include "ui_logindialog.h"

#include "common_type.h"
#include "MyPushButton.h"
#include "global.h"
#include <QFontDatabase>
#include <QDebug>
#include "SystemService/logutil.h"
#include "SystemService/SerialPortManage.h"

void initFontDatabase()
{
    if (QFontDatabase::addApplicationFont(":/awesomefont/font/fa-solid-900.ttf") < 0)
    {

       qWarning() << "FontAwesome cannot be loaded !";
    } else {
        qWarning() << "FontAwesome can be loaded !";
    }

}

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginDialog)
{

    #pragma execution_character_set("utf-8");

    initFontDatabase();


    ui->setupUi(this);

    // 隐藏标题栏的所有按钮（包括图标、最小化、最大化、关闭和帮助按钮）
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);





    // 定义颜色变量
    QString backgroundColor = "#E3F2FD";      // 页面背景色
    QString borderColor = "#90CAF9";          // 边框色（比背景深一点）
    QString textColor = "#1565C0";            // 文字颜色
    QString hoverColor = "rgba(144, 202, 249, 0.3)";  // 悬停色

    this->setStyleSheet("background-color: #E3F2FD;");


    QString buttonStyle = QString(
                              "QPushButton {"
                              "    background-color: %1;"           // 使用页面背景色
                              "    border: 2px solid %2;"
                              "    border-radius: 6px;"
                              "    color: %3;"
                              "    padding: 1px 1px;"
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


    QString labelStyle = QString(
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
                                "    border: 2px solid %3;"
                                "}"
                                "QLineEdit::placeholder {"
                                "    font-size: 14px;"                            // 占位符字体稍小
                                "    color: rgba(%2, 0.6);"
                                "}"
                                ).arg(borderColor, textColor, hoverColor);

    // 应用到所有QLineEdit
    for (QLineEdit *lineEdit : ui->stackedWidget->widget(0)->findChildren<QLineEdit*>()) {
        lineEdit->setStyleSheet(lineeditStyle);
    }

    for (QLabel *label : ui->stackedWidget->widget(0)->findChildren<QLabel*>()) {
        label->setStyleSheet(labelStyle);
    }

    for (QComboBox *combo : ui->stackedWidget->widget(0)->findChildren<QComboBox*>()) {
        combo->setStyleSheet(comboxStyle);
    }

    // 应用到所有按钮
    for (QPushButton *button : ui->stackedWidget->widget(0)->findChildren<QPushButton*>()) {
        button->setStyleSheet(buttonStyle);
    }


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




// 将小图片拉伸铺满整个窗口

    QPixmap pixmap(":/image/image/loginimage.png");
    if(!pixmap.isNull()) {
        ui->login_label->setPixmap(pixmap);
        ui->login_label->setScaledContents(true); // 这个最重要！
    }


}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::on_minimumBtn_clicked()
{
     this->showMinimized();
}


void LoginDialog::on_closeBtn_clicked()
{
    this->close();
}


void LoginDialog::on_loginBtn_clicked()
{
    QString currentText = ui->comboBox->currentText();

    if(currentText.trimmed() == tr("自动化工装测试")){
        SYSCOMMONINTERFACE::xPlatFormMode = SYSCOMMONINTERFACE::PlatForm_AutoTest;
        LogInfo("%s" ,currentText.toUtf8().constData());
    } else if(currentText.trimmed() == tr("固件性能测试")){
        SYSCOMMONINTERFACE::xPlatFormMode = SYSCOMMONINTERFACE::PlatForm_HardWareTest;
        LogInfo("%s" ,currentText.toUtf8().constData());
    }

    SerialPortManage* pSerialPortManage = SerialPortManage :: GetInstance();
    pSerialPortManage->StartAdAptCom();

    emit loginCorrect();
}

