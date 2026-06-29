/*******************************************************************************
|  File Name:  utils_shell.h
|  Description:  Head file of the shell management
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

#ifndef _UTILS_SHELL_H_
#define _UTILS_SHELL_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

#include "utils_ringbuff.h"

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define UTILS_SHELL_CMD_BUF_SIZE    64
#define UTILS_SHELL_RECV_BUF_SIZE   256
#define UTILS_SHELL_CMD_MAX_NUM     20
#define UTILS_SHELL_ARG_MAX_NUM     8
#define UTILS_SHELL_HISTORY_MAX     10

#define UTILS_CHANGE_LINE_STRING_FOR_WINDOWS        "\r\n"
#define UTILS_CHANGE_LINE_STRING_LEN_FOR_WINDOWS    2

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct xCmdCfg xCmdCfg_t;
typedef struct xShell xShell_t;

typedef void (*ShellSend)( uint8_t* pucData, uint32_t ulDataLen );
typedef void (*CmdFun)( xShell_t* pxShell, int ArgNum, char** pArg );
typedef void (*CmdUsage)( xShell_t* pxShell );
typedef void (*ShellPrintf)( xShell_t* pxShell, bool bChangeLine, char *fmt, ... );

struct xCmdCfg {
    /* Must not be NULL */
    uint8_t* pucName;
    uint8_t* pucBrief;
    /* Must not be NULL */
    CmdFun Fun;
    CmdUsage Usage;
};

struct xShell {
    xRingBuffer_t xShellBuff;
    ShellSend xShellSendData;
    ShellPrintf xShellPrintf;
    xCmdCfg_t xCmdTable[UTILS_SHELL_CMD_MAX_NUM];
    uint8_t* pucShellName;
    uint8_t ucCmdRXBuffArray[UTILS_SHELL_RECV_BUF_SIZE];
    uint8_t ucCmdBuffArray[UTILS_SHELL_CMD_BUF_SIZE];
    uint8_t ucCmdLen;
    uint8_t ucCmdCount;
    uint8_t ucCmdFlag;

    uint8_t ucHistoryCmdArray[UTILS_SHELL_HISTORY_MAX][UTILS_SHELL_CMD_BUF_SIZE];
    uint8_t ucHistoryCnt;
    uint8_t ucHistoryIndex;
};

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void UtilsShell_Init( xShell_t* pxShell, ShellSend Fun, uint8_t* pucShellName );
uint32_t UtilsShell_Recv( xShell_t* pxShell, uint8_t* pucData, uint32_t ulDataLen );
int32_t UtilsShell_CmdRegister( xShell_t* pxShell, xCmdCfg_t* pxCmdShell );
void UtilsShell_Process( xShell_t* pxShell );

#ifdef __cplusplus
}
#endif

#endif /* _UTILS_SHELL_H_ */
