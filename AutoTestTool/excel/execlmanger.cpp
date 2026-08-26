#include "excel/execelmanger.h"
#include "SystemService/logutil.h"
#include <QtDebug>
#include <objbase.h> // 必须包含这个头文件
#include <QDir>
#include <QCoreApplication>
//#include "ProjectConfig.h"
#include "global.h"

using namespace Excel;

ExcelManager::ExcelManager(QObject *parent)
    : QObject(parent), m_excel(NULL), m_workbooks(NULL),
    m_workbook(NULL), m_worksheet1(NULL), m_worksheet2(NULL),
    m_worksheet3(nullptr), bexcelOpen(false)
{

}


ExcelManager::~ExcelManager()
{
    if (m_excel != NULL)
    {
        m_excel->dynamicCall("Quit()"); // 关闭excel
        m_excel->deleteLater();
        delete m_excelTemplate;
    }

    LogInfo("m_excelDoc is null") ;
}


/**
 * @brief ExcelManager::createExcel     从模板打开一个文件，并设置储存路径。注意：没有保存，要另外调用save
 * @param loadFrom                      模板路径
 * @param saveAs                        保存路径
 */
bool ExcelManager::createExcel()
{

    QString loadFilePath;

    loadFilePath="C:\\TestData\\template\\MLDB4.xlsx";

     m_excelTemplate = &ExcelTemplate::report_LanTingT2;


     m_excelTemplate->m_filePath = QCoreApplication::applicationDirPath() + "\\" + PROJECT_TEMPLATEEXCEL_FILEFOLDER_NAME+"\\"+QStringLiteral("澜渟1代（质量）.xlsx");

    loadFilePath = m_excelTemplate->m_filePath;


    QString appFullDir =  QCoreApplication::applicationDirPath() + "/";
    QString logpath = appFullDir + PROJECT_TEMPLATEEXCEL_FILEFOLDER_NAME+"/";

    QDir dir(logpath);
    if(!dir.exists())
    {
        dir.mkdir(logpath);
        LogInfo("create:%s sucess",logpath.toUtf8().constData());
    }


    QString appFullDir1 =  QCoreApplication::applicationDirPath() + "/";
    QString logpath1 = appFullDir+ PROJECT_SAVEEXCEL_FILEFOLDER_NAME+ "/";

    QDir dir1(logpath1);
    if(!dir1.exists())
    {
        dir1.mkdir(logpath1);
        LogInfo("create:%s sucess",logpath1.toUtf8().constData());
    }


    //QString logfile = logFName;

    LogInfo(" filename :%s ",loadFilePath.toUtf8().constData());

    QFile file(loadFilePath);
    if (!file.exists())
    {
        LogInfo("%s open filed %s",loadFilePath.toLocal8Bit().constData(),file.errorString().toLocal8Bit().constData());
        return false;
    } else {
        LogInfo("%s open sucess",loadFilePath.toUtf8().constData());
    }

    CoInitializeEx(NULL, COINIT_MULTITHREADED); // 必须加，控制COM用
    OleInitialize(0);

    m_excel = new QAxObject();
    //OleUninitialize();

    bool controlLoaded = m_excel->setControl("Excel.Application");
    if (controlLoaded)
    {
        m_excel->dynamicCall("SetVisible(bool)", false);
        m_excel->setProperty("DisplayAlerts", false);
        m_workbooks = m_excel->querySubObject("Workbooks");
        if (m_workbooks)
        {
            m_workbook = m_workbooks->querySubObject("Open(const QString&)", loadFilePath);
            QAxObject *worksheets = m_workbook->querySubObject("Sheets");
            m_worksheet1 = worksheets->querySubObject("Item(int)", 1);
            m_worksheet2 = worksheets->querySubObject("Item(int)", 2);
            //m_worksheet3 = worksheets->querySubObject("Item(int)", 3);
        }

        m_excel->blockSignals(false);
        connect(m_excel, SIGNAL(exception(int, QString, QString, QString)), this, SLOT(excelException(int, QString, QString, QString)), Qt::UniqueConnection);
        bexcelOpen = true;
        LogInfo("%0x",m_worksheet1);
        LogInfo("%0x",m_worksheet2);
        return true;
    }
    else
    {
        LogInfo ("set excel control failed");
        m_excel->deleteLater();
        m_excel = 0;
    }
    return false;
}


void ExcelManager::excelException(int code, QString source, QString description, QString help)
{
    bexcelOpen = false;
    LogInfo("code:%d",code);
    LogInfo("source:%s",source.toUtf8().constData());
    LogInfo("description:%s",description.toUtf8().constData());
    LogInfo("help:%s",help.toUtf8().constData());

}


bool ExcelManager::updateData(Excel::ExcelDataType dataType, const QVariant &var /*, const int startRow, const int startCol*/)
{

    int startRow  = 0;
    int startCol  = 0;
    int sheet =  0;



    switch(dataType){

    case (Excel::product_type):

        sheet = m_excelTemplate->product_type1.sheet;



        startRow = m_excelTemplate->product_type1.startRow;
        startCol = m_excelTemplate->product_type1.startCol;

        write(m_worksheet1, startRow, startCol, "hellow");

        LogInfo("sheet:%d,startRow:%d,startCol:%d",sheet,startRow,startCol);

        break;
    }

    return true;

}


bool ExcelManager::write(QAxObject *worksheet, int row, int col, QString var)
{
    if (row == -1 && col == -1){
        LogInfo("rowcol == -1");
        return true;
    }


    // TODO 检测excel有没有关闭
    QAxObject *cell;
    cell = worksheet->querySubObject("Cells(Int, Int)", row, col);
    if (cell == NULL)
    {
        LogInfo("querySubObject failed");
        bexcelOpen = false;
        return false;
    }
    bool success = cell->setProperty("Value", var);
    if (!success) {
        LogInfo("Failed to set cell value");
        return false;
    }
    delete cell;
     LogInfo("querySubObject OK");
    return true;
}

void ExcelManager::closeExcel()
{
    if (m_excel)
    {
        m_excel->dynamicCall("Quit()"); // 关闭excel
        m_excel->deleteLater();
        m_excel = 0;
    }
}


bool ExcelManager::save(const QString &savePath)
{
    try
    {

        m_workbook->dynamicCall("SaveAs(const QString&)", QDir::toNativeSeparators(savePath));
        //        m_workbook->dynamicCall("SaveAs(const QString&)",savePath);
        m_workbooks->dynamicCall("Close()"); // 关闭文件
    }
    catch (...)
    {
        LogInfo(" save %s failed",savePath.toUtf8().constData());
        return false;
    }
     LogInfo(" save %s sucess",savePath.toUtf8().constData());
    return true;
}
