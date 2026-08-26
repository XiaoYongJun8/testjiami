/*******************************************************************************
|  File Name:  utils_comprotocolparser.c
|  Description:  Implementation of the communication protocol parser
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
#include "utils_protocolparser.h"
#include "utils_crc16modbus.h"
#include "string.h"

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
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : UtilsProtocolParser_Init
Parameters(in)  : pxComCtrl:Pointer handle of the parser
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : Initialization of the communication protocol module
|******************************************************************************/
eProtocolRet_e UtilsProtocolParser_Init( xProtocolCtrl_t *pxComCtrl )
{
    eProtocolRet_e eRet;
    int32_t siRet = 0;

    pxComCtrl->ulTimeOutCnt = pxComCtrl->xCfg.ulTimeOutCntSet;
    siRet = UtilsRingBuffer_Init( &pxComCtrl->xRXBuffCtrl, pxComCtrl->ucRXBuffArray, sizeof( pxComCtrl->ucRXBuffArray ) );
    if ( siRet ) {
        eRet = eProtocolRXbuffError;
    } else {
        eRet = eProtocolOK;
    }

    return eRet;
}

/*******************************************************************************
Name            : UtilsProtocolParser_PackFrame
Parameters(in)  : pxComCtrl:Pointer handle of the parser
                  ucCmd:Communication command to be sent
                  pucData:Pointer to the address of the data to be sent
                  ucDataLen:Length of the data to be sent
Parameters(out) : None
Return value    : Total length of the packaged data frame
Description     : Pack the data into a formatted communication data frame and cached in the TX buffer.
|******************************************************************************/
uint16_t UtilsProtocolParser_PackFrame( xProtocolCtrl_t *pxComCtrl, uint8_t ucCmd, uint8_t* pucData, uint8_t ucDataLen )
{
    uint16_t usCrc = 0;
    uint16_t usSendLen = 0;
    uint16_t usMaxDataLen = PROTOCOL_FRAME_MAX_LEN - PROTOCOL_FRAME_MIN_LEN;

    /* Check length of data to be packed */
    if ( pxComCtrl->xCfg.ucHasAddr ) {
        usMaxDataLen -= 2;
    }

    if ( ucDataLen >= usMaxDataLen ) {
        return usSendLen;
    }

    /* Fill head of frame */
    for( int iterator = 0; iterator < PROTOCOL_HEAD_LEN; iterator++ ) {
        pxComCtrl->ucTXBuffArray[usSendLen++] = pxComCtrl->xCfg.ucHeadSendArray[iterator];
    }

    /* Fill length and address of frame */
    if ( pxComCtrl->xCfg.ucHasAddr ) {
        pxComCtrl->ucTXBuffArray[usSendLen++] = ucDataLen + 3;
        pxComCtrl->ucTXBuffArray[usSendLen++] = pxComCtrl->xCfg.ucSourceAddr;
        pxComCtrl->ucTXBuffArray[usSendLen++] = pxComCtrl->xCfg.ucTargetAddr;
    } else {
        pxComCtrl->ucTXBuffArray[usSendLen++] = ucDataLen + 1;
    }

    /* Fill cmd of frame */
    pxComCtrl->ucTXBuffArray[usSendLen++] = ucCmd;

    /* Fill data of frame */
    if( ucDataLen > 0) {
        memcpy( &pxComCtrl->ucTXBuffArray[usSendLen], pucData, ucDataLen );
        usSendLen += ucDataLen;
    }

    /* Fill crc check data of frame */
    usCrc = UtilsCRC16Modbus_Calculate( &pxComCtrl->ucTXBuffArray[eFrameByteData], pxComCtrl->ucTXBuffArray[eFrameByteLen] );
    pxComCtrl->ucTXBuffArray[usSendLen++] = (usCrc >> 8) & 0xff;
    pxComCtrl->ucTXBuffArray[usSendLen++] = usCrc & 0xff;

    return usSendLen;
}

/*******************************************************************************
Name            : UtilsProtocolParser_GetFrame
Parameters(in)  : pxComCtrl:Pointer handle of the parser
Parameters(out) : pucFrame:Pointer to the address of the buffer where the data frame is stored
                  pulFrameLen:Pointer to the address of the data frame length
Return value    : 0-success
                  others-fail
Description     : Get communication data frames that conform to the communication protocol format
|******************************************************************************/
eProtocolRet_e UtilsProtocolParser_GetFrame( xProtocolCtrl_t *pxComCtrl, uint8_t* pucFrame, uint32_t* pulFrameLen )
{
    eProtocolRet_e eRet;
    bool bLoop = true;
    uint32_t ulLen;
    uint32_t ulRemoveCnt;
    uint16_t usCrc = 0;

    /* There is a data packet header in the current buffer that matches but the length is insufficient.
     * It might be a fragmented packet. The timeout counter starts and we wait for the complete data to arrive */
    if ( pxComCtrl->ulReadFrameLen > 0 ) {
        /* No timeout,continue counting */
        if ( pxComCtrl->ulTimeOutCnt ) {
            pxComCtrl->ulTimeOutCnt--;
        } else {
            /* Timeout. Considered as invalid data, discard this packet header */
            UtilsRingBuffer_Clean(&pxComCtrl->xRXBuffCtrl, 2);
            pxComCtrl->ulReadFrameLen = 0;
        }
    }

    while( bLoop ) {
        /* Get the data length within the ring buffer */
        ulLen = UtilsRingBuffer_ItemsCountGet(&pxComCtrl->xRXBuffCtrl);
        /* Insufficient length for the minimum frame or in the process of packet waiting */
        if( ( ulLen < PROTOCOL_FRAME_MIN_LEN ) || ( ulLen < pxComCtrl->ulReadFrameLen ) ) {
            /* End and exit this analysis */
            bLoop = false;
            eRet = eProtocolNoData;
            break;
        }

        /* The data length is sufficient to reach the minimum frame size. Then,
         * a copy of the data with the minimum frame length is retrieved from the ring buffer */
        if( PROTOCOL_FRAME_MIN_LEN != UtilsRingBuffer_Pick( &pxComCtrl->xRXBuffCtrl, pucFrame, PROTOCOL_FRAME_MIN_LEN ) ) {
            /* Copy failed. It seems that the ring buffer has malfunctioned.
             * We will exit this parsing process and report the ring buffer error */
            bLoop = false;
            eRet = eProtocolRXbuffError;
            break;
        }

        ulRemoveCnt = 0;
        /* Check the head of frame */
        if( ( pucFrame[eFrameByteHeadFirst] != pxComCtrl->xCfg.ucHeadRecvArray[0] ) || ( pucFrame[eFrameByteHeadSecond] != pxComCtrl->xCfg.ucHeadRecvArray[1] ) ) {
            /* Delete invalid bytes in the frame header until a next frame header is found
             * or delete the entire data of the minimum frame length */
            ulRemoveCnt = 1;
            for( uint32_t i = 1; i < PROTOCOL_FRAME_MIN_LEN; i++ ) {
                if(pucFrame[i] == pxComCtrl->xCfg.ucHeadRecvArray[0]) break;
                ulRemoveCnt++;
            }

            UtilsRingBuffer_Clean(&pxComCtrl->xRXBuffCtrl, ulRemoveCnt);
            continue;
        }

        /* Update timeout count */
        pxComCtrl->ulTimeOutCnt = pxComCtrl->xCfg.ulTimeOutCntSet;
        /* Calculate the total length of this complete packet according to the communication protocol:
         * the sum length = effective data length + packet header + CRC + packet length */
        pxComCtrl->ulReadFrameLen = pucFrame[eFrameByteLen] + PROTOCOL_CRC_LEN + PROTOCOL_HEAD_LEN + PROTOCOL_FRAME_SIZE_LEN;
        /* Check if the complete package has been received */
        if( ulLen < pxComCtrl->ulReadFrameLen ) {
            /* The data in the circular buffer is not complete. The packet length is incorrect.
             * It might be a packet concatenation issue.
             * Exit this parsing process and start handling the concatenation issue */
            bLoop = false;
            eRet = eProtocolLenError;
            break;
        }

        /* The maximum length of the current protocol packet will not exceed the length of the temporary buffer.
         * This limitation is imposed here to prevent accidental boundary crossing of transmission errors */
        if ( PROTOCOL_FRAME_MAX_LEN < pxComCtrl->ulReadFrameLen ) {
            pxComCtrl->ulReadFrameLen = PROTOCOL_FRAME_MAX_LEN;
        }

        /* Attempt to copy the complete data of a packet from the ring buffer to the temporary buffer */
        if( pxComCtrl->ulReadFrameLen == UtilsRingBuffer_Pick( &pxComCtrl->xRXBuffCtrl, pucFrame, pxComCtrl->ulReadFrameLen ) ) {
            /* Check Crc16 of frame */
            usCrc = UtilsCRC16Modbus_Calculate( &pucFrame[eFrameByteData], pucFrame[eFrameByteLen] );
            if( usCrc == ( ( pucFrame[pxComCtrl->ulReadFrameLen - 2] << 8 ) | pucFrame[pxComCtrl->ulReadFrameLen - 1] ) ) {
                /* CRC check passed. This frame of data in the circular buffer has been removed.
                 * The parsing was successful and the program exited normally */
                UtilsRingBuffer_Clean(&pxComCtrl->xRXBuffCtrl, pxComCtrl->ulReadFrameLen);
                *pulFrameLen = pxComCtrl->ulReadFrameLen;
                bLoop = false;
                eRet = eProtocolOK;
            } else {
                /* CRC check failed. This is not the target data frame.
                 * Remove the invalid data and search for the next header */
                ulRemoveCnt = 1;
                for( uint32_t i = 1; i < pxComCtrl->ulReadFrameLen; i++ ) {
                    if( pucFrame[i] == pxComCtrl->xCfg.ucHeadRecvArray[0] ) break;
                    ulRemoveCnt++;
                }
                UtilsRingBuffer_Clean( &pxComCtrl->xRXBuffCtrl, ulRemoveCnt );
            }
        } else {
            /* Copy failed. It seems that the ring buffer has malfunctioned.
             * We will exit this parsing process and report the ring buffer error */
            bLoop = false;
            eRet = eProtocolRXbuffError;
        }
        pxComCtrl->ulReadFrameLen = 0;
    }

    if( eRet == eProtocolRXbuffError ) {
        UtilsRingBuffer_Clean(&pxComCtrl->xRXBuffCtrl, pxComCtrl->xRXBuffCtrl.ulBufferSize);
    }

    return eRet;
}

/*******************************************************************************
Name            : UtilsProtocolParser_DataPush
Parameters(in)  : pxComCtrl:Pointer handle of the parser
                  pucData:Pointer of the data to be pushed in
                  ulDataLen:Length of the data to be pushed in
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : Get communication data frames that conform to the communication protocol format
|******************************************************************************/
eProtocolRet_e UtilsProtocolParser_DataPush( xProtocolCtrl_t *pxComCtrl, uint8_t* pucData, uint32_t ulDataLen )
{
    eProtocolRet_e eRet;
    uint32_t ulLenWrite = 0;

    ulLenWrite = UtilsRingBuffer_Write(&pxComCtrl->xRXBuffCtrl, pucData, ulDataLen);
# if 1
    if ( ulLenWrite == ulDataLen ) {
        eRet = eProtocolOK;
    } else {
        eRet = eProtocolRXbuffError;
    }
      return eRet;

#else 

    return ulLenWrite;
#endif

  
}
