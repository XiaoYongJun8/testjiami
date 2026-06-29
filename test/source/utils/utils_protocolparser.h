/*******************************************************************************
|  File Name:  utils_comprotocolparser.h
|  Description:  Head file of the communication protocol parser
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

#ifndef _UTILS_PROTOCOL_PARSER_H_
#define _UTILS_PROTOCOL_PARSER_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "utils_ringbuff.h"

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define PROTOCOL_FRAME_MAX_LEN          256
/* Head(2Bytes) + Length(1Byte) + CMD(1Byte) + CRC(2Byte) */
#define PROTOCOL_FRAME_MIN_LEN          6

#define PROTOCOL_TX_BUFF_LEN            ( PROTOCOL_FRAME_MAX_LEN )
#define PROTOCOL_RX_BUFF_LEN            ( PROTOCOL_FRAME_MAX_LEN * 4 )

#define PROTOCOL_HEAD_LEN               2
#define PROTOCOL_CRC_LEN                2
#define PROTOCOL_FRAME_SIZE_LEN         1

#define FRAME_HAND_FIRST                0xA5
#define FRAME_HAND_SECOND               0x5A

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eFrameByteHeadFirst = 0,
    eFrameByteHeadSecond,
    eFrameByteLen,
    eFrameByteData,
} eComProtocolFrameByteIdx_e;

typedef enum {
    eFrameDataSourceAddr = eFrameByteData,
    eFrameDataTargetAddr,
    eFrameDataCmdAddr,
    eFrameDataInfoAddr,
} eComProtocolFrameDataIdxAddr_e;

typedef enum {
    eFrameDataCmd = eFrameByteData,
    eFrameDataInfo,
} eComProtocolFrameDataIdx_e;

typedef enum {
    eProtocolOK = 0,
    eProtocolNoData,
    eProtocolHeadError,
    eProtocolCmdError,
    eProtocolLenError,
    eProtocolCRCError,
    eProtocolRXbuffError,
    eProtocolTXbuffError,
    eProtocolUnexpectedError,
} eProtocolRet_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    uint32_t ulTimeOutCntSet;
    uint8_t ucHeadRecvArray[PROTOCOL_HEAD_LEN];
    uint8_t ucHeadSendArray[PROTOCOL_HEAD_LEN];
    uint8_t ucHasAddr;
    uint8_t ucTargetAddr;
    uint8_t ucSourceAddr;
} xProtocolCfg_t;

typedef struct {
    xProtocolCfg_t xCfg;
    xRingBuffer_t xRXBuffCtrl;
    uint32_t ulLengthOfFrame;
    uint32_t ulTimeOutCnt;
    uint32_t ulReadFrameLen;
    uint8_t ucRXBuffArray[PROTOCOL_RX_BUFF_LEN];
    uint8_t ucTXBuffArray[PROTOCOL_TX_BUFF_LEN];
    uint8_t ucTempBuffArray[PROTOCOL_FRAME_MAX_LEN];
} xProtocolCtrl_t;

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
eProtocolRet_e UtilsProtocolParser_Init( xProtocolCtrl_t *pxComCtrl );
uint16_t UtilsProtocolParser_PackFrame( xProtocolCtrl_t *pxComCtrl, uint8_t ucCmd, uint8_t* pucData, uint8_t ucLen );
eProtocolRet_e UtilsProtocolParser_GetFrame( xProtocolCtrl_t *pxComCtrl, uint8_t* pucFrame, uint32_t* pulFrameLen );
eProtocolRet_e UtilsProtocolParser_DataPush( xProtocolCtrl_t *pxComCtrl, uint8_t* pucData, uint32_t ulDataLen );

#ifdef __cplusplus
}
#endif

#endif /* _UTILS_PROTOCOL_PARSER_H_ */
