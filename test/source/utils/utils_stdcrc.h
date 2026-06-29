/*******************************************************************************
|  File Name:  utils_stdcrc.h
|  Description:  Head file of the standard crc utility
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

#ifndef _UTILS_STD_CRC_H_
#define _UTILS_STD_CRC_H_

/*******************************************************************************
|    Header File Inclusion
|******************************************************************************/
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* CRC8 polynomial */
#define UTILS_STD_CRC_INITIAL_VALUE8          ( (uint8_t)0xFFu )
#define UTILS_STD_CRC_POLYNOMIAL_8            ( (uint8_t)0x1Du )
#define UTILS_STD_CRC_FINAL_XOR_CRC8          ( (uint8_t)0xFFu )

#define UTILS_STD_CRC_INITIAL_VALUE16         ( (uint16_t)0xFFFFu )
#define UTILS_STD_CRC_POLYNOMIAL_16           ( (uint16_t)0x1021u )

#define UTILS_STD_CRC_INITIAL_VALUE32         ( (uint32_t)0xFFFFFFFFUL )
#define UTILS_STD_CRC_POLYNOMIAL_32           ( (uint32_t)0xEDB88320UL )
#define UTILS_STD_CRC_FINAL_XOR_CRC32         ( (uint32_t)0xFFFFFFFFUL )

#define UTILS_STD_LOOP_NUM                    ( 8U )
#define UTILS_STD_BUFFER_SIZE                 ( 256U )

#define UTILS_STD_CRC_DISABLE                 ( 0U )
#define UTILS_STD_CRC_ENABLE                  ( 1U )

/* CRC 8 */
#define UTILS_STD_CRC_8_RUNTIME               ( 1U )
#define UTILS_STD_CRC_8_TABLE                 ( 0U )

/* CRC 16 */
#define UTILS_STD_CRC_16_RUNTIME              ( 0U )
#define UTILS_STD_CRC_16_TABLE                ( 1U )

/* CRC 32 */
#define UTILS_STD_CRC_32_RUNTIME              ( 0U )
#define UTILS_STD_CRC_32_TABLE                ( 1U )

#define UTILS_STD_CRCCFG_8_MODE               ( UTILS_STD_CRC_8_RUNTIME )
#define UTILS_STD_CRCCFG_16_MODE              ( UTILS_STD_CRC_16_RUNTIME )
#define UTILS_STD_CRCCFG_32_MODE              ( UTILS_STD_CRC_32_RUNTIME )

/*config the method class*/
#define UTILS_STD_CRCCFG_CLASS_CRC8           UTILS_STD_CRC_ENABLE
#define UTILS_STD_CRCCFG_CLASS_CRC16          UTILS_STD_CRC_ENABLE
#define UTILS_STD_CRCCFG_CLASS_CRC32          UTILS_STD_CRC_DISABLE

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Extern variables declaration
|******************************************************************************/

/*******************************************************************************
|    Function Declaration
|******************************************************************************/

#if ( UTILS_STD_CRCCFG_CLASS_CRC8 == UTILS_STD_CRC_ENABLE )
uint8_t UtilsStdCRC_CalculateCRC8( const uint8_t* pucData, uint32_t ulDataLen, uint8_t ucStartValue, bool bIsFirstCall );
#endif
#if ( UTILS_STD_CRCCFG_CLASS_CRC16 == UTILS_STD_CRC_ENABLE )
uint16_t UtilsStdCRC_CalculateCRC16( const uint8_t* pucData, uint32_t ulDataLen, uint16_t usStartValue, bool bIsFirstCall );
#endif
#if ( UTILS_STD_CRCCFG_CLASS_CRC32 == UTILS_STD_CRC_ENABLE )
uint32_t UtilsStdCRC_CalculateCRC32( const uint8_t* pucData, uint32_t ulDataLen, uint32_t ulStartValue, bool bIsFirstCall );
#endif

#ifdef __cplusplus
}
#endif

#endif /* _UTILS_STD_CRC_H_ */
