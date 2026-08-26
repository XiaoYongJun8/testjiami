/*******************************************************************************
|  File Name:  utils_log.h
|  Description:  Head file of the log management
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

#ifndef _UTILS_LOG_H_
#define _UTILS_LOG_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define UTILS_LOG_LEVEL_CFG         4

#define UTILS_LOG_LEVEL_ALL         4
#define UTILS_LOG_LEVEL_DEBUG       3
#define UTILS_LOG_LEVEL_INFO        2
#define UTILS_LOG_LEVEL_WARN        1
#define UTILS_LOG_LEVEL_ERROR       0

#define UTILS_LOG_FLAG        __FILE__, __LINE__

#ifdef BLE_RELEASE
#define UTILS_LOG_DEBUG( fmt, args... )   (void)0
#define UTILS_LOG_INFO( fmt, args... )    (void)0
#define UTILS_LOG_WARN( fmt, args... )    (void)0
#define UTILS_LOG_ERROR( fmt, args... )   (void)0
#else
#define UTILS_LOG_DEBUG( fmt, args... ) UtilsLog_WriteFormat( UTILS_LOG_LEVEL_DEBUG, UTILS_LOG_FLAG, fmt, ##args )
#define UTILS_LOG_INFO( fmt, args... )  UtilsLog_WriteFormat( UTILS_LOG_LEVEL_INFO, UTILS_LOG_FLAG, fmt, ##args )
#define UTILS_LOG_WARN( fmt, args... )  UtilsLog_WriteFormat( UTILS_LOG_LEVEL_WARN, UTILS_LOG_FLAG, fmt, ##args )
#define UTILS_LOG_ERROR( fmt, args... ) UtilsLog_WriteFormat( UTILS_LOG_LEVEL_ERROR, UTILS_LOG_FLAG, fmt, ##args )
#endif

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void (*LogWriteData_t)( uint8_t* pucData, uint32_t ulDataLen );

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void UtilsLog_Init( LogWriteData_t xCB );
void UtilsLog_WriteFormat( uint8_t ucLogLevel, uint8_t* pucFile, int32_t siLine, char* fmt, ... );
void UtilsLog_Write( char* fmt, ... );
void UtilsLog_PrintHexData(uint8_t* pdata,uint16_t len);

#ifdef __cplusplus
}
#endif

#endif /* _UTILS_LOG_H_ */
