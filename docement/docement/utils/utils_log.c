/*******************************************************************************
|  File Name:  utils_log.c
|  Description:  Implementation of the log management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|          All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| CM            ChenMin                MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   -----------------------------------------
| 2026-01-16    01.00.00     CM        Creation
|
|******************************************************************************/

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "utils_log.h"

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
static LogWriteData_t s_xLogCallBackFun;

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : UtilsLog_GetFileName
Parameters(in)  : pucPath:文件路径
Parameters(out) : None
Return value    : 指向文件名首地址的指针
Description     : 获取路径中的的文件名，滤除路径
|******************************************************************************/
static uint8_t* UtilsLog_GetFileName( uint8_t* pucPath )
{
    uint8_t* pucFile = NULL;
    uint32_t ulPathStringLen = strlen( (char *)pucPath );
    uint8_t* pucTemp = pucPath + ulPathStringLen - 1;

    while( ulPathStringLen ) {
        if( ( *pucTemp == '/' ) || ( *pucTemp == '\\' ) ) {
            pucFile = pucTemp;
            break;
        }
        ulPathStringLen--;
        pucTemp--;
    }
    pucFile = pucFile == NULL ? pucPath : pucFile + 1;

    return pucFile;
}

/*******************************************************************************
Name            : UtilsLog_WriteFormat
Parameters(in)  : ucLogLevel:日志等级
                  pucFile:调用文件所在路径
                  siLine:调用函数所在路径
                  fmt:参数
Parameters(out) : None
Return value    : None
Description     : 格式化打印日志接口
|******************************************************************************/
void UtilsLog_Init( LogWriteData_t xCB )
{
    s_xLogCallBackFun = xCB;
}

/*******************************************************************************
Name            : UtilsLog_WriteFormat
Parameters(in)  : ucLogLevel:日志等级
                  pucFile:调用文件所在路径
                  siLine:调用函数所在路径
                  fmt:参数
Parameters(out) : None
Return value    : None
Description     : 格式化打印日志接口
|******************************************************************************/
void UtilsLog_WriteFormat( uint8_t ucLogLevel, uint8_t* pucFile, int32_t siLine, char* fmt, ... )
{
    static uint8_t s_ucLevelStrArray[][6] = { "ERROR", "WARN", "INFO", "DEBUG" };
    /* 打印信息超过256字节会有问题 */
    uint8_t ucPrintBuffArray[256];
    va_list Arg;

    if( ucLogLevel < UTILS_LOG_LEVEL_CFG ) {
        uint8_t PrintLen = sprintf(ucPrintBuffArray, "[LOG][%s:%d %s] ",  UtilsLog_GetFileName(pucFile), siLine, s_ucLevelStrArray[ucLogLevel]);

        va_start(Arg, fmt);
        vsprintf( &ucPrintBuffArray[PrintLen], fmt, Arg );
        va_end(Arg);

        if ( s_xLogCallBackFun ) {
            s_xLogCallBackFun( ucPrintBuffArray, strlen( ucPrintBuffArray ) );
            s_xLogCallBackFun( "\r\n", 2 );
        }
    }
}

/*******************************************************************************
Name            : UtilsLog_Write
Parameters(in)  : fmt:参数
Parameters(out) : None
Return value    : None
Description     : 通用打印日志接口，可替代printf
|******************************************************************************/
void UtilsLog_Write( char* fmt, ... )
{
    /* 打印信息超过256字节会有问题 */
    uint8_t ucPrintBuffArray[256];
    va_list Arg;

    va_start(Arg, fmt);
    vsprintf(ucPrintBuffArray, fmt, Arg);
    va_end(Arg);

    if ( s_xLogCallBackFun ) {
        s_xLogCallBackFun( ucPrintBuffArray, strlen( ucPrintBuffArray ) );
    }
}


static char logbuffer[256];
/*******************************************************************************
Name            : UtilsLog_Write
Parameters(in)  : fmt:参数
Parameters(out) : None
Return value    : None
Description     : 通用打印日志接口，可替代printf
|******************************************************************************/
void UtilsLog_PrintHexData(uint8_t* pdata,uint16_t len)
{
	int loglen = 0;
	memset(logbuffer,0,sizeof(logbuffer));

    if(len > 255) {
       return;
    }
	
	for(int i = 0; i< len; i++){
		loglen+= snprintf(logbuffer+loglen,sizeof(logbuffer),"[%0x]",pdata[i]);
	}
	UTILS_LOG_DEBUG("%s",logbuffer);
}
