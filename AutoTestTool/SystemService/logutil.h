#ifndef LOGUTIL_H
#define LOGUTIL_H
#include <QString>
#include <QFile>
#include <QDateTime>
#include <QDebug>
#include <QMutex>

enum LOGLEVEL
{
    SX_LOG_MUST= 0,
    SX_LOG_ERR,
    SX_LOG_WARN,
    SX_LOG_INFO,
    SX_LOG_DEBUG,
    SX_LOG_TRACE,
    SX_LOG_VERBOSE,
    SX_LOG_ALL
};

#ifndef LOG_FLAG
#define LOG_FLAG __FILE__, __LINE__
#endif
#define LogMust(fmt, args)    LogUtil::WriteLog(SX_LOG_MUST, LOG_FLAG, fmt, ##args)
#define LogError(fmt, ...)   LogUtil::WriteLog(SX_LOG_ERR, LOG_FLAG, fmt, ##__VA_ARGS__)
#define LogWarn(fmt, args)    LogUtil::WriteLog(SX_LOG_WARN, LOG_FLAG, fmt, ##args)
//#define LogInfo(fmt, ...)    LogUtil::WriteLog(SX_LOG_INFO, LOG_FLAG, fmt, __VA_ARGS__)
#define LogInfo(fmt, ...)    LogUtil::WriteLog(SX_LOG_INFO, LOG_FLAG, fmt, ##__VA_ARGS__)
#define LogDebug(fmt, args)   LogUtil::WriteLog(SX_LOG_DEBUG, LOG_FLAG, fmt, ##args)
#define LogTrace(fmt, args)   LogUtil::WriteLog(SX_LOG_TRACE, LOG_FLAG, fmt, ##args)
#define LogVerbose(fmt, args) LogUtil::WriteLog(SX_LOG_VERBOSE, LOG_FLAG, fmt, ##args)

#define WSLogMust(fmt, args) LogUtil::WriteLog(&LogUtil::wsLog, SX_LOG_MUST, LOG_FLAG, fmt, ##args)
#define WSLogError(fmt, args) LogUtil::WriteLog(&LogUtil::wsLog, SX_LOG_ERR, LOG_FLAG, fmt, ##args)
#define WSLogWarn(fmt, args) LogUtil::WriteLog(&LogUtil::wsLog, SX_LOG_WARN, LOG_FLAG, fmt, ##args)
#define WSLogInfo(fmt, args) LogUtil::WriteLog(&LogUtil::wsLog, SX_LOG_INFO, LOG_FLAG, fmt, ##args)
#define WSLogDebug(fmt, args) LogUtil::WriteLog(&LogUtil::wsLog, SX_LOG_DEBUG, LOG_FLAG, fmt, ##args)
#define WSLogTrace(fmt, args) LogUtil::WriteLog(&LogUtil::wsLog, SX_LOG_TRACE, LOG_FLAG, fmt, ##args)
#define WSLogVerbose(fmt, args) LogUtil::WriteLog(&LogUtil::wsLog, SX_LOG_VERBOSE, LOG_FLAG, fmt, ##args)

#ifdef APP_DEBUG
#define LogDInfo(fmt, args...)   LogUtil::WriteLog(SX_LOG_INFO, LOG_FLAG, fmt, ##args)
#define LogDDebug(fmt, args...)   LogUtil::WriteLog(SX_LOG_DEBUG, LOG_FLAG, fmt, ##args)
#define LogDTrace(fmt, args...)   LogUtil::WriteLog(SX_LOG_TRACE, LOG_FLAG, fmt, ##args)
#define LogDVerbose(fmt, args...) LogUtil::WriteLog(SX_LOG_VERBOSE, LOG_FLAG, fmt, ##args)
#define SXDebug()                qDebug() << "[DEBUG: " << __FILE__ << ":" << __LINE__ << "] "
#else
#define LogDInfo(fmt, args)
#define LogDDebug(fmt, args)
#define LogDTrace(fmt, args)
#define LogDVerbose(fmt, args)
#define SXDebug()
#endif

//添加日志前缀，使用LogUtil::WriteLogEx()函数
extern const char* PSXUART;
extern const char* PSXSOCK;
extern const char* PREPORT;

class Log
{
public:
    Log();
    bool Init(QString logFName = "app.log", int maxSize = 10);
    bool Open();

public:
    QString logpath;
    QString logfile;
    QFile flog;

    int maxFileSize;                              //unit MB
    long maxFileBytes;
    long curFileBytes;
    LOGLEVEL showLogLevel;
    QMutex logmutex;

    bool isDebug;
};

class LogUtil
{
public:
    LogUtil();

    static void Init(QString logFName = "app.log", int maxSize = 10);
    static Log* CreateLog(QString logFName, int maxSize);
    static void SetLogLevel(Log* log, int showLevel);
    static void SetLogLevel(int showLevel);
    static void SetDebug(Log* log, bool useDebug);
    static void SetDebug(bool useDebug);
    static void WriteLog(LOGLEVEL level, const char* file, int line, const char* fmt, ...);
    static void WriteLogap(LOGLEVEL level, const char* file, int line, const char* fmt, va_list ap);
    static void WriteLog(Log *log, LOGLEVEL level, const char* file, int line, const char* fmt, ...);
    static void WriteLogEx(LOGLEVEL level, const char *file, int line, bool newLine, const char *fmt, ...);
    static void WriteLogEx(Log* log, LOGLEVEL level, const char *file, int line, bool newLine, const char *fmt, ...);
    static void WriteLogEx(LOGLEVEL level, const char *file, int line, const char *prefixStr, const char *fmt, ...);
    static void WriteLogEx(Log *log, LOGLEVEL level, const char *file, int line, const char *prefixStr, const char *fmt, ...);
    static void VWriteLog(Log *log, LOGLEVEL level, const char* file, int line, const char *prefixStr, bool newLine, const char* fmt, va_list ap);
    static int GetLogLevel(Log* log);
    static int GetLogLevel();
    static void Sync(Log *log);
    static void Sync();

private:
    static bool BackupLog(Log *log);
    static const char* format_file_name(const char* filename, int fmtlen, char* fmtfname);
    static const char* get_file_name(const char* filename, char* fmtfname);
    static const char* get_thread_info(char *thInfo, int maxlen);

public:
    static Log defLog;
    static Log wsLog;

};


#endif // LOGUTIL_H
