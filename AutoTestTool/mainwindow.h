#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "logindialog.h"
#include "diffproducttest.h"
#include "chargingcasetest.h"
#include "t30pelvichosttest.h"
#include "t30abdomenhosttest.h"
#include "autotestwidget.h"
#include "editconfigdialog.h"
#include "SystemService/SerialPortManage.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void initTreeWidgetItems();
    void initObjects();
    void initUI();
    void initConnections();

private slots:
    void slot_loginCorrect();

    void on_pushButton_Test_clicked();

    void on_closeBtn_clicked();

    void on_maximumBtn_clicked();

    void on_minimumBtn_clicked();

    void on_restoreBtn_clicked();

    void on_treeWidget_itemDoubleClicked(QTreeWidgetItem *item, int column);

    void slot_userConfigMenu_triggered(QAction *action);

signals:
    void StartAutoTestCorrect();
    void signal_StartDiffProductTest();
    void signal_StartChargingCaseTest();
    void signal_StartT30PelvicHostTest();
    void signal_StartT30AbdomenHostTest();


private:
    Ui::MainWindow *ui;
    LoginDialog* pLoginDialog;
    AutoTestWidget* pAutoTestWidget;
    diffProductTest* pdiffProductTestWidget;
    ChargingCaseTest* pChargingCaseTestWidget;
    T30PelvicHostTest* pT30PelvicHostTestWidget;
    T30AbdomenHostTest* pT30AbdomenHostTestWidget;

    SerialPortManage* pSerialPortManage;


    QMenu *m_userConfigMenu; // 用户设置菜单
    QAction *m_editParamAction; // 编辑流程和参数
    QAction *m_historyViewAction;
    EditConfigDialog *m_editConfigDialog;
};
#endif // MAINWINDOW_H
