/*******************************************************************************
|  File Name:  main.c
|  Description:  Implementation of the Os Task Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|	  All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun         MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/


/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "LogUtil.h"
#include "SEGGER_RTT.h"
/*******************************************************************************
|    Macro Definition
|******************************************************************************/


/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/
logutil_t xLogConfig;
/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/


/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static int splitStringToArray(char* pstr, char* psplit, char** parr, int maxcnt)
{
    char* pcur = pstr;
    char* pfind = NULL;
    int cnt = 0;
    int offset = strlen(psplit);

    if(NULL == pstr || NULL == psplit || NULL == parr || 0 == strlen(pstr))
        return 0;

    while((pfind = strstr(pcur, psplit)) != NULL && cnt < maxcnt)
    {
        parr[cnt++] = pcur;
        *pfind = '\0';
        pcur = pfind + offset;
    }
    if(cnt < maxcnt)
    {
        parr[cnt++] = pcur;
    }
    return cnt;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
char* get_fname(char* fullname)
{
	char* pfile = NULL;
	char* ptmp = fullname;

	while(*ptmp != '\0')
	{
		if(*ptmp == '/' || *ptmp == '\\')
			pfile = ptmp;
		ptmp++;
	}
	pfile = pfile == NULL ? fullname : pfile + 1;

	return pfile;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
int logutil_init_ex(logutil_t *plog,int write_log_level, enum LOGLV_MODE log_level_mode)
{
	//int ret =0;
	//if(plog == NULL)
	//	return 1;

	plog->logfp=NULL;
	plog->log_level_mode = log_level_mode;
	set_log_level(plog,write_log_level);

	return 0;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
extern int SEGGER_RTT_vprintf(unsigned BufferIndex, const char * sFormat, va_list * pParamList);
void write_log(logutil_t* plog,char* file, int line, int logLevel, char* fmt, ...)
{
    va_list ap;
    static char levelStr[][8] = {"IMPT", "FATAL", "ERROR", "WARN", "INFO", "DEBUG","TRACE", "BMS", "EMS", "HB","ALL"};

	logLevel = logLevel < 0 ? LOG_LV_INFO : logLevel >= LOG_LV_ALL ? LOG_LV_DEBUG : logLevel;
	if((plog->log_level_mode ==LOGLV_MODE_LINEAR && logLevel <= plog->write_log_level)
	 ||(plog->log_level_mode ==LOGLV_MODE_SELECT && plog->log_level_sets[logLevel]))
    {
       
        //snprintf(bufhead, sizeof(bufhead), "%s [%12s:%-4d %5s T%lu] ", buftime, format_file_name(file, 12, fmtfname), line, (char*)levelStr[logLevel], syscall(__NR_gettid));
		SEGGER_RTT_printf(0,"[LOG] [%6.6s:%-3d %s] ", get_fname(file), line, (char*)levelStr[logLevel]);
        va_start(ap, fmt);
        //vprintf(fmt, ap);
		SEGGER_RTT_vprintf(0,fmt,&ap);
        va_end(ap);
	
		SEGGER_RTT_printf(0,"\r\n");  
    }
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void _write_log(logutil_t* plog,char* bufhead, char* buffer)
{
	printf("%s%s\n", bufhead, buffer);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void set_log_level_mode(logutil_t* plog,int mode)
{
	if(plog == NULL || (mode != LOGLV_MODE_LINEAR && mode != LOGLV_MODE_SELECT))
		return;

	plog->log_level_mode = mode;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void set_log_level_ex(logutil_t* plog,char* loglv_setstr)
{
	int i=0,cnt=0;
	int logLevel=0;
	char *pResult[16]={NULL};

	if(plog->log_level_mode == LOGLV_MODE_SELECT)
    {
		strncpy(plog->log_level_str ,loglv_setstr, sizeof(plog->log_level_str));
		for(i=0; i<=LOG_LV_ALL; i++)
		{
			plog->log_level_sets[i]=0;
		}
		cnt = splitStringToArray(plog->log_level_str, ",", (char**)&pResult, 16);
		for(i=0; i<cnt; i++)
		{
			logLevel = atoi(pResult[i]);
			logLevel = logLevel < 0 ? LOG_LV_INFO : logLevel > LOG_LV_ALL ? LOG_LV_DEBUG : logLevel;
    		plog->log_level_sets[logLevel]=1;
		}

		strncpy(plog->log_level_str ,loglv_setstr, sizeof(plog->log_level_str));
	}
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
int get_log_level_ex(logutil_t* plog)
{
	int max_log_lv=LOG_LV_INFO;
	int i=0;
	for(i=LOG_LV_ALL - 1; i >= 0; i--)
	{
		if(plog->log_level_sets[i] == 0)
		{
			max_log_lv=i;
			break;
		}
	}

    return max_log_lv;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void set_log_level(logutil_t* plog,int logLevel)
{
	if(plog->log_level_mode == LOGLV_MODE_LINEAR)
	{
		if(logLevel == LOG_NONE)
			plog->write_log_level = logLevel;
		else
		{
		    logLevel = logLevel < 0 ? LOG_LV_INFO : logLevel > LOG_LV_ALL ? LOG_LV_DEBUG : logLevel;
		    plog->write_log_level = logLevel;
		}
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
int get_log_level(logutil_t* plog)
{
	if(plog->log_level_mode == LOGLV_MODE_LINEAR)
    	return plog->write_log_level;
	else
		return get_log_level_ex(plog);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void LogUtil_Init(void)
{
	logutil_init(&xLogConfig, LOG_LV_ALL);
}





