/*******************************************************************************
|  File Name:  utils_shell.c
|  Description:  Implementation of the shell management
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
#include "utils_shell.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define UTILS_GET_ESC_FLAG      0x01
#define UTILS_GET_SQUARE_FLAG   0x02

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
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : UtilsShell_Printf
Parameters(in)  : pxShell：控制台指针
                  fmt:参数
Parameters(out) : None
Return value    : None
Description     : 控制台格式化打印处理函数
|******************************************************************************/
static void UtilsShell_Printf( xShell_t* pxShell, bool bChangeLine, char *fmt, ... )
{
    /* 打印信息超过256字节会有问题 */
    uint8_t ucPrintBuffArray[256]; 
    va_list Arg;

    va_start( Arg, fmt );
    vsprintf( (char*)ucPrintBuffArray, fmt, Arg );
    va_end( Arg );

    if ( pxShell->xShellSendData ) {
        pxShell->xShellSendData( ucPrintBuffArray, strlen( (char*)ucPrintBuffArray ) );
        if ( bChangeLine ) {
            pxShell->xShellSendData( (uint8_t*)UTILS_CHANGE_LINE_STRING_FOR_WINDOWS, UTILS_CHANGE_LINE_STRING_LEN_FOR_WINDOWS );
        }
    }
}

/*******************************************************************************
Name            : UtilsShell_GetChar
Parameters(in)  : pxShell：控制台指针
Parameters(out) : pucChar：控制台数据缓存指针
Return value    : 成功获取数据长度
Description     : 控制台获取接收数据处理函数
|******************************************************************************/
static int UtilsShell_GetChar( xShell_t* pxShell, uint8_t* pucChar )
{
    return ( UtilsRingBuffer_Read( &pxShell->xShellBuff, pucChar, 1 ) == 1 );
}

/*******************************************************************************
Name            : UtilsShell_GetChar
Parameters(in)  : pxShell：控制台指针
Parameters(out) : None
Return value    : None
Description     : 清空命令处理函数
|******************************************************************************/
static inline void UtilsShell_ClearLine( xShell_t* pxShell )
{
    for ( int i = 0; i < pxShell->ucCmdLen; i++ ) {
        pxShell->xShellSendData( (uint8_t*)"\b \b", 3 );
    }
}

/*******************************************************************************
Name            : UtilsShell_RestoreLine
Parameters(in)  : pxShell：控制台指针
Parameters(out) : None
Return value    : None
Description     : 回显命令处理函数
|******************************************************************************/
static inline void UtilsShell_RestoreLine( xShell_t* pxShell )
{
    pxShell->xShellSendData( pxShell->ucCmdBuffArray, pxShell->ucCmdLen );
}

/*******************************************************************************
Name            : UtilsShell_ParseCmd
Parameters(in)  : pxShell：控制台指针
Parameters(out) : None
Return value    : None
Description     : 控制台命令解析处理函数
|******************************************************************************/
static void UtilsShell_ParseCmd( xShell_t* pxShell )
{
    uint8_t* pucArg[UTILS_SHELL_ARG_MAX_NUM];
    int32_t siArgNum = 0;
    uint8_t* pucTemp = pxShell->ucCmdBuffArray;
    bool bIsCmdValid = false;
    
    while ( *pucTemp && siArgNum < UTILS_SHELL_ARG_MAX_NUM ) {
        while ( *pucTemp == ' ' ) pucTemp++;
        if ( *pucTemp == '\0' ) break;
        pucArg[siArgNum++] = pucTemp;
        while ( *pucTemp && *pucTemp != ' ' ) pucTemp++;
        if ( *pucTemp ) {
            *pucTemp++ = '\0';
        }
    }

    if ( siArgNum == 0 ) {
        return;
    }

    pucTemp = pxShell->ucCmdBuffArray;
    while ( *pucTemp == ' ' ) pucTemp++;
    if ( *pucTemp != '\0' ) {
        bIsCmdValid = true;
    }

    if ( bIsCmdValid && pxShell->ucCmdLen > 0 && pxShell->ucCmdLen < UTILS_SHELL_CMD_BUF_SIZE ) {
        if ( pxShell->ucHistoryCnt == 0 || strcmp( (char*)pxShell->ucHistoryCmdArray[pxShell->ucHistoryCnt - 1], (char*)pxShell->ucCmdBuffArray ) != 0 ) {
            if ( pxShell->ucHistoryCnt < UTILS_SHELL_HISTORY_MAX ) {
                strcpy( (char*)pxShell->ucHistoryCmdArray[pxShell->ucHistoryCnt++], (char*)pxShell->ucCmdBuffArray );
            } else {
                for ( int i = 0; i < UTILS_SHELL_HISTORY_MAX - 1; i++ ) {
                    strcpy( (char*)pxShell->ucHistoryCmdArray[i], (char*)pxShell->ucHistoryCmdArray[i + 1] );
                }
                strcpy( (char*)pxShell->ucHistoryCmdArray[UTILS_SHELL_HISTORY_MAX - 1], (char*)pxShell->ucCmdBuffArray );
            }
        }
    }

    pxShell->ucHistoryIndex = pxShell->ucHistoryCnt;
    for ( int i = 0; pxShell->xCmdTable[i].pucName; i++ ) {
        if ( !strcmp( (char*)pucArg[0], (char*)pxShell->xCmdTable[i].pucName ) ) {
            pxShell->xCmdTable[i].Fun( pxShell, siArgNum, (char**)pucArg );
            pxShell->xShellSendData( (uint8_t*)"\n\r", 2 );
            return;
        }
    }

    pxShell->xShellSendData( (uint8_t*)"Unknown command\n\r", strlen( "Unknown command\n\r" ) );
}

/*******************************************************************************
Name            : UtilsShell_Recv
Parameters(in)  : pxShell：控制台指针
                  Fun：控制台输出数据函数指针
                  pucShellName：控制台名称
Parameters(out) : None
Return value    : None
Description     : TAB补全处理函数
|******************************************************************************/
static void UtilsShell_TabComplete( xShell_t* pxShell )
{
    uint8_t ucPrefixArray[UTILS_SHELL_CMD_BUF_SIZE];
    const uint8_t* pucMatch = NULL;
    int32_t siMatchCnt = 0;

    strncpy( (char*)ucPrefixArray, (char*)pxShell->ucCmdBuffArray, pxShell->ucCmdLen );
    ucPrefixArray[pxShell->ucCmdLen] = 0;

    for ( int i = 0; pxShell->xCmdTable[i].pucName; i++ ) {
        if ( (void*)strstr( (void*)pxShell->xCmdTable[i].pucName, (void*)ucPrefixArray ) == (void*)pxShell->xCmdTable[i].pucName ) {
            pucMatch = pxShell->xCmdTable[i].pucName;
            siMatchCnt++;
        }
    }

    if ( siMatchCnt == 1 ) {
        strcpy( (char*)pxShell->ucCmdBuffArray, (char*)pucMatch );
        pxShell->ucCmdLen = strlen( (char*)pucMatch );
        pxShell->xShellPrintf( pxShell, false, "\n\r%s> ", pxShell->pucShellName );
        pxShell->xShellSendData( pxShell->ucCmdBuffArray, pxShell->ucCmdLen );
    } else if ( siMatchCnt > 1 ) {
        pxShell->xShellSendData( (uint8_t*)"\n\r", strlen( (char*)"\n\r" ) );
        for ( int i = 0; pxShell->xCmdTable[i].pucName; i++ ) {
            if ( (void*)strstr( (void*)pxShell->xCmdTable[i].pucName, (void*)ucPrefixArray ) == (void*)pxShell->xCmdTable[i].pucName ) {
                pxShell->xShellPrintf( pxShell, true, "%s", pxShell->xCmdTable[i].pucName );
            }
        }

        pxShell->xShellPrintf( pxShell, false, "%s> ", pxShell->pucShellName );
        pxShell->xShellSendData( pxShell->ucCmdBuffArray, pxShell->ucCmdLen );
    }
}

/*******************************************************************************
Name            : UtilsShell_Recv
Parameters(in)  : pxShell：控制台指针
                  Fun：控制台输出数据函数指针
                  pucShellName：控制台名称
Parameters(out) : None
Return value    : None
Description     : 控制台初始化处理函数
|******************************************************************************/
void UtilsShell_Init( xShell_t* pxShell, ShellSend Fun, uint8_t* pucShellName )
{
    memset( pxShell, 0, sizeof( xShell_t ) );

    UtilsRingBuffer_Init( &pxShell->xShellBuff, pxShell->ucCmdRXBuffArray, sizeof( pxShell->ucCmdRXBuffArray ) );

    pxShell->pucShellName = pucShellName;
    pxShell->xShellSendData = Fun;
    pxShell->xShellPrintf = UtilsShell_Printf;
    pxShell->xShellPrintf( pxShell, false, "\n\rShell %s start\n\r%s> ", pxShell->pucShellName, pxShell->pucShellName );
}

/*******************************************************************************
Name            : UtilsShell_Recv
Parameters(in)  : pxShell：控制台指针
                  pucData：输入数据指针
                  ulDataLen：输入数据长度
Parameters(out) : None
Return value    : 成功接收数据长度
Description     : 控制台数据接收处理函数
|******************************************************************************/
uint32_t UtilsShell_Recv( xShell_t* pxShell, uint8_t* pucData, uint32_t ulDataLen )
{
    return UtilsRingBuffer_Write( &pxShell->xShellBuff, pucData, ulDataLen );
}

/*******************************************************************************
Name            : UtilsShell_CmdRegister
Parameters(in)  : pxShell：控制台指针
                  xCmdShell：控制台命令指针
Parameters(out) : None
Return value    : 0-success others-fail
Description     : 控制台命令注册处理函数
|******************************************************************************/
int32_t UtilsShell_CmdRegister( xShell_t* pxShell, xCmdCfg_t* pxCmdShell )
{
    if ( pxShell->ucCmdCount >= UTILS_SHELL_CMD_MAX_NUM ) {
        return -1;
    }

    if ( ( pxCmdShell->Fun == NULL ) || ( pxCmdShell->pucName == NULL ) ) {
        return -2;
    }

    memcpy( &pxShell->xCmdTable[pxShell->ucCmdCount], pxCmdShell, sizeof( xCmdCfg_t ) );
    pxShell->ucCmdCount++;

    return 0;
}

/*******************************************************************************
Name            : UtilsShell_Process
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 控制台循环处理函数
|******************************************************************************/
void UtilsShell_Process( xShell_t* pxShell )
{
    uint8_t ucCharGet;

    while ( UtilsShell_GetChar( pxShell, &ucCharGet ) ) {
        switch ( ucCharGet ) {
        case '\n':
        case '\r':
            pxShell->xShellSendData( "\n\r", 2 );
            pxShell->ucCmdBuffArray[pxShell->ucCmdLen] = 0;
            UtilsShell_ParseCmd( pxShell );
            pxShell->ucCmdLen = 0;
            pxShell->xShellPrintf( pxShell, false, "%s> ", pxShell->pucShellName );
            break;
        case '\b':
            if ( pxShell->ucCmdLen > 0 ) {
                pxShell->ucCmdLen--;
                pxShell->xShellSendData( "\b \b", 3 );
            }
            break;
        case '\t':
            UtilsShell_TabComplete( pxShell );
            break;
        case 27:
            pxShell->ucCmdFlag |= UTILS_GET_ESC_FLAG;
            break;
        case '[':
            if ( pxShell->ucCmdFlag & UTILS_GET_ESC_FLAG ) {
                pxShell->ucCmdFlag &= ~UTILS_GET_ESC_FLAG;
                pxShell->ucCmdFlag |= UTILS_GET_SQUARE_FLAG;
            }
            break;
        case 'A':
            if ( pxShell->ucCmdFlag & UTILS_GET_SQUARE_FLAG ) {
                pxShell->ucCmdFlag &= ~UTILS_GET_SQUARE_FLAG;
                if ( pxShell->ucHistoryIndex > 0 ) {
                    pxShell->ucHistoryIndex--;
                    UtilsShell_ClearLine( pxShell );
                    strcpy( (char*)pxShell->ucCmdBuffArray, (const char*)pxShell->ucHistoryCmdArray[pxShell->ucHistoryIndex] );
                    pxShell->ucCmdLen = strlen( (const char*)pxShell->ucCmdBuffArray );
                    UtilsShell_RestoreLine( pxShell );
                }
                break;
            }
            goto normal_char;
        case 'B':
            if (pxShell->ucCmdFlag & UTILS_GET_SQUARE_FLAG) {
                pxShell->ucCmdFlag &= ~UTILS_GET_SQUARE_FLAG;
                pxShell->ucHistoryIndex++;
                UtilsShell_ClearLine( pxShell );
                if ( pxShell->ucHistoryIndex >= pxShell->ucHistoryCnt ) {
                    pxShell->ucHistoryIndex = pxShell->ucHistoryCnt;
                    pxShell->ucCmdBuffArray[0] = 0;
                    pxShell->ucCmdLen = 0;
                } else {
                    strcpy( (char*)pxShell->ucCmdBuffArray, (const char*)pxShell->ucHistoryCmdArray[pxShell->ucHistoryIndex] );
                    pxShell->ucCmdLen = strlen( (char*)pxShell->ucCmdBuffArray );
                }
                UtilsShell_RestoreLine( pxShell );
                break;
            }
            goto normal_char;
        normal_char:
        default:
            if ( pxShell->ucCmdFlag & UTILS_GET_SQUARE_FLAG ) {
                pxShell->ucCmdFlag &= ~UTILS_GET_SQUARE_FLAG;
                break;
            }
            if ( pxShell->ucCmdLen < UTILS_SHELL_CMD_BUF_SIZE ) {
                pxShell->ucCmdBuffArray[pxShell->ucCmdLen++] = ucCharGet;
                pxShell->xShellSendData( &ucCharGet, 1 );
            }
            break;
        }
    }
}
