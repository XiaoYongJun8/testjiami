
#include "logutil.h"

#include <QFileInfo>
#include <QDir>
#include <QThread>
#include <QtDebug>
#include <QCoreApplication>

const char* PSXUART = "SXUART";
const char* PSXSOCK = "SXSOCK";
const char* PREPORT = "REPORT";

Log LogUtil::defLog;
Log LogUtil::wsLog;
LogUtil::LogUtil()
{

}

Log::Log()
{

}

/**
 * @brief Log::Init
 * @param logFName: log file name without path
 * @param maxSize: log file max size in MB, default 10MB
 */
bool Log::Init(QString logFName, int maxSize)
{
    QString appFullDir =  QCoreApplication::applicationDirPath() + "/";
    logpath = appFullDir + "log/";
    logfile = logFName;
    //qDebug() << "logpath=" << logpath << "logfile=" << logfile;
    maxFileSize = maxSize;
    maxFileBytes = maxSize * 1024 * 1024;
    isDebug = false;
    showLogLevel = SX_LOG_INFO;
    return Open();
}

bool Log::Open()
{
    QDir dir(logpath);
    if(!dir.exists())
    {
        dir.mkdir(logpath);
    }

    flog.setFileName(logpath + logfile);
    flog.open(QIODevice::WriteOnly | QIODevice::Append);
    if(!flog.isOpen())
    {
        qDebug() << "open log file " + logpath + logfile + " failed!";
        return false;
    }
    curFileBytes = flog.size();
    return true;
}

void LogUtil::Init(QString logFName, int maxSize)
{
    defLog.Init(logFName, maxSize);
    //wsLog.Init("webservice.log", maxSize);
}

Log* LogUtil::CreateLog(QString logFName, int maxSize)
{
    Log* log = new Log();
    log->Init(logFName, maxSize);
    return log;
}

void LogUtil::WriteLog(LOGLEVEL level, const char *file, int line, const char *fmt, ...)
{
    va_list ap;
    const static char empty[1] = {0};
    va_start(ap, fmt);
    VWriteLog(&defLog, level, file, line, empty, true, fmt, ap);
    va_end(ap);
}

void LogUtil::WriteLogap(LOGLEVEL level, const char *file, int line, const char *fmt, va_list ap)
{
    VWriteLog(&defLog, level, file, line, "", true, fmt, ap);
}

void LogUtil::WriteLog(Log* log, LOGLEVEL level, const char *file, int line, const char *fmt, ...)
{
    va_list ap;
    const static char empty[1] = {0};
    va_start(ap, fmt);
    VWriteLog(log, level, file, line, empty, true, fmt, ap);
    va_end(ap);
}

void LogUtil::WriteLogEx(LOGLEVEL level, const char *file, int line, bool newLine, const char *fmt, ...)
{
    va_list ap;
    const static char empty[1] = {0};
    va_start(ap, fmt);
    VWriteLog(&defLog, level, file, line, empty, newLine, fmt, ap);
    va_end(ap);
}

void LogUtil::WriteLogEx(Log* log, LOGLEVEL level, const char *file, int line, bool newLine, const char *fmt, ...)
{
    va_list ap;
    const static char empty[1] = {0};
    va_start(ap, fmt);
    VWriteLog(log, level, file, line, empty, newLine, fmt, ap);
    va_end(ap);
}
void LogUtil::WriteLogEx(LOGLEVEL level, const char *file, int line, const char* prefixStr, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    VWriteLog(&defLog, level, file, line, prefixStr, true, fmt, ap);
    va_end(ap);
}

void LogUtil::WriteLogEx(Log* log, LOGLEVEL level, const char *file, int line, const char* prefixStr, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    VWriteLog(log, level, file, line, prefixStr, true, fmt, ap);
    va_end(ap);
}

void LogUtil::VWriteLog(Log* log, LOGLEVEL level, const char *file, int line, const char* prefixStr, bool newLine, const char *fmt, va_list ap)
{
    const static char levelStr[][8] = {"MUST","ERROR", "WARN","INFO","DEBUG", "TRACE"};
    char fmtfname[256] = {0};
    char thinfo[128] = {0};
    QString qbuff;
    QString qtmp;

    if(level > log->showLogLevel)
        return;

    level = level < 0 ? SX_LOG_INFO : level >= SX_LOG_ALL ? SX_LOG_DEBUG : level;

    if(newLine)
    {
        qtmp = QDateTime::currentDateTime().toString("MM-dd hh:mm:ss.zzz");
        qbuff.sprintf("%s [%4s:%-4d %s T%s-%p] %s", qtmp.toStdString().c_str(), get_file_name(file, fmtfname)
                      , line, (char*)levelStr[level], get_thread_info(thinfo, sizeof(thinfo)), QThread::currentThread()
                      , prefixStr);
        if(prefixStr[0] != '\0')
            qbuff.append(" ");
    }

    //get log message
    qtmp.vsprintf(fmt, ap);
    qbuff.append(qtmp);
    if(newLine)
        qbuff.append("\n");

    if(log->isDebug)
        qDebug() << qbuff;

    QByteArray strByteArr = qbuff.toUtf8();

    log->logmutex.lock();
    if(log->curFileBytes + strByteArr.length() > log->maxFileBytes)
    {
        BackupLog(log);
        log->Open();
    }

    if(!log->flog.isOpen())
        log->Open();

    log->curFileBytes += strByteArr.length();
    log->flog.write(strByteArr.data(), strByteArr.length());
    log->flog.flush();
    log->logmutex.unlock();
}

void LogUtil::SetDebug(Log *log, bool useDebug)
{
    log->isDebug = useDebug;
}

void LogUtil::SetDebug(bool useDebug)
{
    defLog.isDebug = useDebug;
}

void LogUtil::SetLogLevel(Log *log, int showLevel)
{
    log->showLogLevel = (enum LOGLEVEL)showLevel;
}

void LogUtil::SetLogLevel(int showLevel)
{
    defLog.showLogLevel = (enum LOGLEVEL)showLevel;
}

int LogUtil::GetLogLevel(Log *log)
{
    return log->showLogLevel;
}

int LogUtil::GetLogLevel()
{
    return defLog.showLogLevel;
}

void LogUtil::Sync(Log* log)
{
    log->flog.flush();
}

void LogUtil::Sync()
{
    defLog.flog.flush();
}

bool LogUtil::BackupLog(Log* log)
{
    int ret = true;
    QString newFName;

    QFileInfo finfo(log->logpath + log->logfile);
    newFName = finfo.absolutePath() + "/" + finfo.baseName() + QDateTime::currentDateTime().toString("yyyyMMddhhmmss") +
               "." + finfo.suffix();
    qDebug() << "rename" << log->logpath + log->logfile << " to " << newFName;

    log->flog.close();
    ret = log->flog.rename(log->logpath + log->logfile, newFName);
    qDebug() << "rename return " << ret;

    return ret;
}

//fmtlen:需取偶数
const char* LogUtil::format_file_name(const char* filename, int fmtlen, char* fmtfname)
{
    static char fname_prefix[]="../IHTestTool/";
    static char fname_prefix2[]="..\\IHTestTool\\";
    static int prefix_len = sizeof(fname_prefix) - 1;

    if(NULL == filename || NULL == fmtfname)
        return NULL;
    int offset = 0, len = 0, padding=0;

    if(strstr(filename, fname_prefix) != NULL || strstr(filename, fname_prefix2) != NULL)
        filename = filename + prefix_len;

    len = (int)strlen(filename);
    if(len <= fmtlen)
        return filename;

    //RecvFluxFromPcap.c len=18,fmtlen=12
    //RecvF..cap.c
    //RecvFluxFromPcap2.c len=19,fmtlen=12
    //RecvF..ap2.c
    padding = (fmtlen - 2) / 2;
    offset = len - padding;
    sprintf(fmtfname, "%*.*s..%s", padding, padding, filename, filename + offset);
    return (const char*)fmtfname;
}

const char *LogUtil::get_file_name(const char *filename, char *fmtfname)
{
    QFileInfo finfo(filename);

    strcpy(fmtfname, finfo.fileName().toStdString().c_str());
    return (const char*)fmtfname;
}

const char *LogUtil::get_thread_info(char* thInfo, int maxlen)
{
# if 0
    snprintf(thInfo, maxlen, "%lu-%s", (unsigned long)QThread::currentThreadId()
             , QThread::currentThread()->objectName().toStdString().c_str());
#else

    QString threadInfo = QString("%1-%2")
                             .arg(reinterpret_cast<quintptr>(QThread::currentThreadId()))
                             .arg(QThread::currentThread()->objectName());

    qstrncpy(thInfo, threadInfo.toLocal8Bit().data(), maxlen);

#endif
    return thInfo;
}





