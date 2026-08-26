/*******************************************************************************
|  File Name:  platform_config.h
|  Description:  Implementation of the Lib Config Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD
|     All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun              MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/

#if!defined (LOG_UTIL_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define LOG_UTIL_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "stdio.h"
#include "platform_config.h"
/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
#define LOG_NONE		-1
#define LOG_FLAG __FILE__,__LINE__


#ifdef BLE_RELEASE
#define log_bms(fmt, args...) 
#define log_ems(fmt, args...) 
#define log_hb(fmt, args...)  
#define log_trace(fmt, args...)
#define log_debug(fmt, args...)
#define log_info(fmt, args...)
#define log_warn(fmt, args...)
#define log_error(fmt, args...)
#define log_fatal(fmt, args...)
#define log_must(fmt, args...)
#define log_newline()
#define err_exit(code,fmt,args...)
#define err_return(code,fmt,args...)
#define log_return(code,fmt,args...)
#else
#define log_bms(fmt, args...) write_log(&xLogConfig,LOG_FLAG,LOG_LV_BMS,fmt,##args)
#define log_ems(fmt, args...) write_log(&xLogConfig,LOG_FLAG,LOG_LV_EMS,fmt,##args)
#define log_hb(fmt, args...)  write_log(&xLogConfig,LOG_FLAG,LOG_LV_HB,fmt,##args)
#define log_trace(fmt, args...) write_log(&xLogConfig,LOG_FLAG,LOG_LV_TRACE,fmt,##args)
#define log_debug(fmt, args...) write_log(&xLogConfig,LOG_FLAG,LOG_LV_DEBUG,fmt,##args)
#define log_info(fmt, args...) write_log(&xLogConfig,LOG_FLAG,LOG_LV_INFO,fmt,##args)
#define log_warn(fmt, args...) write_log(&xLogConfig,LOG_FLAG,LOG_LV_WARN,fmt,##args)
#define log_error(fmt, args...) write_log(&xLogConfig,LOG_FLAG,LOG_LV_ERR,fmt,##args)
#define log_fatal(fmt, args...) write_log(&xLogConfig,LOG_FLAG,LOG_LV_FATAL,fmt,##args)
#define log_must(fmt, args...) write_log(&xLogConfig,LOG_FLAG,LOG_LV_IMPT,fmt,##args)
#define log_newline() _write_log(&xLogConfig,"","\n")
#define err_exit(code,fmt,args...)\
do{\
	write_log(&xLogConfig,LOG_FLAG,LOG_LV_ERR,fmt,##args);\
	exit(code);\
}while(0)
#define err_return(code,fmt,args...)\
do{\
	write_log(&xLogConfig,LOG_FLAG,LOG_LV_ERR,fmt,##args);\
	return(code);\
}while(0)
#define log_return(code,fmt,args...)\
do{\
	write_log(&xLogConfig,LOG_FLAG,LOG_LV_INFO,fmt,##args);\
	return(code);\
}while(0)

#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
enum em_log_level
{
    LOG_LV_IMPT = 0,	//重要，用来输出一些必要的信息
    LOG_LV_MUST = 0,	//重要，用来输出一些必要的信息
    LOG_LV_FATAL,		//严重错误
    LOG_LV_ERR,			//错误
    LOG_LV_WARN,		//警告
    LOG_LV_INFO,		//一般信息
    LOG_LV_DEBUG,		//调试信息
    LOG_LV_TRACE,		//调试信息
    LOG_LV_ALL
};

enum LOGLV_MODE
{
    LOGLV_MODE_LINEAR = 1,
    LOGLV_MODE_SELECT = 2
};

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Table Definition
|******************************************************************************/
typedef struct st_logutil
{
    FILE*				logfp;
    int					log_level_mode;
    volatile int		write_log_level;
    volatile int		log_level_sets[LOG_LV_ALL + 1];
    char				log_level_str[64];
    char*				 plogPrefix;
} logutil_t;

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern logutil_t xLogConfig;


int logutil_init_ex(logutil_t* plog, int write_log_level, enum LOGLV_MODE log_level_mode);
#define logutil_init(plog, write_log_level) logutil_init_ex(plog, write_log_level, LOGLV_MODE_LINEAR)
void write_log(logutil_t* plog, char* file, int line, int logLevel, char* fmt, ...);
void _write_log(logutil_t* plog, char* bufhead, char* buffer);
void set_log_level_mode(logutil_t* plog, int mode);
void set_log_level_ex(logutil_t* plog, char* loglv_sets);
int get_log_level_ex(logutil_t* plog);
int get_log_level(logutil_t* plog);
void set_log_level(logutil_t* plog, int logLevel);

void LogUtil_Init(void);

#endif
/*EOF*/

