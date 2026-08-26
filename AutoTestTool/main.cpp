#include "mainwindow.h"

#include <QApplication>

#include "SystemService/logutil.h"
#include "global.h"
#include "excel/execelmanger.h"
#include "libxl/libxl.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);


    QApplication::setQuitOnLastWindowClosed(true);
    // 保证当前程序的唯一性——单例模式
    QCoreApplication::setOrganizationName("Wrightin");
    QCoreApplication::setApplicationName("AutoTestTool");

    QString filename = "QtCreator-LT-";
    QString qtmp = QDateTime::currentDateTime().toString("yyyy-MM-dd");
    qDebug() << qtmp;
    filename += qtmp;
    qDebug() << filename;

    LogUtil::Init(filename, 1000);

    LogUtil::SetDebug(true);
    LogUtil::SetDebug(&LogUtil::wsLog, true);
    LogUtil::SetLogLevel(SX_LOG_DEBUG);
    LogUtil::SetLogLevel(&LogUtil::wsLog,SX_LOG_DEBUG);

# if 0
    ExcelManager* excelman  = new ExcelManager();

    excelman->createExcel();

    excelman->updateData(Excel::product_type, NULL);

    QString loadFilePath=QCoreApplication::applicationDirPath() + "\\" + PROJECT_SAVEEXCEL_FILEFOLDER_NAME+"\\"+QStringLiteral("澜渟1代（质量）.xlsx");

    excelman->save(loadFilePath);

    excelman->closeExcel();
#endif


    MainWindow w;

    return a.exec();
}
