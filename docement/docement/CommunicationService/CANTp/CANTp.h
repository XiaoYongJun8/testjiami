
/* Copyright Statement:
 *
 * This software/firmware and related documentation ("AutoChips Software") are
 * protected under relevant copyright laws. The information contained herein is
 * confidential and proprietary to AutoChips Inc. and/or its licensors. Without
 * the prior written permission of AutoChips inc. and/or its licensors, any
 * reproduction, modification, use or disclosure of AutoChips Software, and
 * information contained herein, in whole or in part, shall be strictly
 * prohibited.
 *
 * AutoChips Inc. (C) 2018. All rights reserved.
 *
 * BY OPENING THIS FILE, RECEIVER HEREBY UNEQUIVOCALLY ACKNOWLEDGES AND AGREES
 * THAT THE SOFTWARE/FIRMWARE AND ITS DOCUMENTATIONS ("AUTOCHIPS SOFTWARE")
 * RECEIVED FROM AUTOCHIPS AND/OR ITS REPRESENTATIVES ARE PROVIDED TO RECEIVER
 * ON AN "AS-IS" BASIS ONLY. AUTOCHIPS EXPRESSLY DISCLAIMS ANY AND ALL
 * WARRANTIES, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE OR
 * NONINFRINGEMENT. NEITHER DOES AUTOCHIPS PROVIDE ANY WARRANTY WHATSOEVER WITH
 * RESPECT TO THE SOFTWARE OF ANY THIRD PARTY WHICH MAY BE USED BY,
 * INCORPORATED IN, OR SUPPLIED WITH THE AUTOCHIPS SOFTWARE, AND RECEIVER AGREES
 * TO LOOK ONLY TO SUCH THIRD PARTY FOR ANY WARRANTY CLAIM RELATING THERETO.
 * RECEIVER EXPRESSLY ACKNOWLEDGES THAT IT IS RECEIVER'S SOLE RESPONSIBILITY TO
 * OBTAIN FROM ANY THIRD PARTY ALL PROPER LICENSES CONTAINED IN AUTOCHIPS
 * SOFTWARE. AUTOCHIPS SHALL ALSO NOT BE RESPONSIBLE FOR ANY AUTOCHIPS SOFTWARE
 * RELEASES MADE TO RECEIVER'S SPECIFICATION OR TO CONFORM TO A PARTICULAR
 * STANDARD OR OPEN FORUM. RECEIVER'S SOLE AND EXCLUSIVE REMEDY AND AUTOCHIPS'S
 * ENTIRE AND CUMULATIVE LIABILITY WITH RESPECT TO THE AUTOCHIPS SOFTWARE
 * RELEASED HEREUNDER WILL BE, AT AUTOCHIPS'S OPTION, TO REVISE OR REPLACE THE
 * AUTOCHIPS SOFTWARE AT ISSUE, OR REFUND ANY SOFTWARE LICENSE FEES OR SERVICE
 * CHARGE PAID BY RECEIVER TO AUTOCHIPS FOR SUCH AUTOCHIPS SOFTWARE AT ISSUE.
 */

/*************<start>******************/
#ifndef __CANTP_H__
#define __CANTP_H__

#ifdef __cplusplus
extern "C" {
#endif


/*************<include>****************/
#include <stdint.h>
#include "ComServ_CanTpIf.h"
    
/* error numbers for ErrorCallback functions                               */

/* error code */
#define N_OK            (0)
#define N_TIMEOUT_A     (1)     ///<????????????
#define N_TIMEOUT_Bs    (2)     ///<???FC????
#define N_TIMEOUT_Cr    (3)
#define N_WRONG_SN      (4)
#define N_INVALID_FS    (5)
#define N_UNEXP_PDU     (6)
#define N_WFT_OVRN      (7)
#define N_BUFFER_OVFLW  (8)
#define N_ERROR         (9)
#define N_SEND_SUCCESS  (10)
#define N_SEND_FAILED   (11)
#define N_RECEIVE_SUCCESS   (12)
#define N_RECEIVE_FAILED   (13)

#define RX_FIFO_LENGTH      128
typedef struct
{
    uint16_t TpArTimer;//R  time
    uint16_t TpBrTimer;//R  time
    uint16_t TpCrTimer;//R  time
    uint16_t TpAsTimer;//S  time
    uint16_t TpBsTimer;//S time
    uint16_t TpCsTimer;//S  time
    uint8_t  Bs;
    uint8_t  STmin;
}TpParamSTypeDef;

/*************<global function>****************/
/* CANTP?????????? */

/**
* UdsRxGetBuffer
*
* @param[in]  tpChannel: ???????buffer??tpChannel
* @param[in]  bufferLength: ??????buffer????
* @return  buffer????NULL??????????
*
* @brief  CANTP?????????Buffer????��?????????
*/
uint8_t* UdsRxGetBuffer(uint8_t tpChannel, uint16_t bufferLength);
/**
* UdsRxReleaseBuffer
*
* @param[in]  tpChannel: ???????buffer??tpChannel
* @return  
*
* @brief  CANTP????????????
*/
void UdsRxReleaseBuffer(uint8_t tpChannel);
/**
* UdsDataIndication
*
* @param[in]  tpChannel: ?????????????tpChannel
* @param[in]  pDataBuf: ?????????????
* @param[in]  length: ?????????????
* @return  
*
* @brief  CANTP???????????????????????????UDS?????
*/
void UdsDataIndication(uint8_t tpChannel, uint8_t *pDataBuf, uint16_t length);
/**
* UdsFuncDataIndication
*
* @param[in]  tpChannel: ?????????????tpChannel
* @param[in]  pDataBuf: ?????????????
* @param[in]  length: ?????????????
* @return  
*
* @brief  CANTP?????????????????????????UDS?????
*/
void UdsFuncDataIndication(uint8_t tpChannel, uint8_t *pDataBuf, uint16_t length);
/**
* UdsTxResultCofirm
*
* @param[in]  tpChannel: ???tpChannel
* @param[in]  N_result: ??????
*  
* @return  
*
* @brief  CANTP??????????????
*/
void UdsTxResultCofirm(uint8_t tpChannel, uint8_t N_result);
/**
* UdsRxResultCofirm
*
* @param[in]  tpChannel: ???tpChannel
* @param[in]  N_result: ??????
*  
* @return  
*
* @brief  CANTP??????????????
*/
void UdsRxResultCofirm(uint8_t tpChannel, uint8_t N_result);


/* CANTP??????? */
/**
* TpInit
*
* @param[in]  tpChannel: ???tpChannel
* @param[in]  initParam: ?????????
* @return  
*
* @brief  CANTP???????????????????tpChannel
*/
void TpInit(uint8_t tpChannel, TpParamSTypeDef *initParam);
/**
* TpTransmit
*
* @param[in]  tpChannel: ???tpChannel
* @param[in]  pData: ???????????
* @param[in]  dataLength: ???????????
* @return  
*
* @brief  ????CANTP??????UDS????
*/
uint8_t TpTransmit(uint8_t tpChannel, uint8_t *pData, uint16_t dataLength);
/**
* TpTimerTask
*
* @param[in]
* @return  
*
* @brief  CANTP???????????????1ms???????
*/
void TpTimerTask(void);
/**
* TpTxTask
*
* @param[in]
* @return  
*
* @brief  CANTP????????????????????????????
*/
void TpTxTask(void);
/**
* TpRxTask
*
* @param[in]
* @return  
*
* @brief  CANTP?????????????????????????????
*/
void TpRxTask(void);

/* CANTP????????????????? */
/**
* TpRxDrvTxOKConfirm
*
* @param[in] canHandle: ???CAN???
* @return  
*
* @brief  ?????????????????????UDS?????FC???????
*/
void TpRxDrvTxOKConfirm(uint32_t canHandle);
/**
* TpTxDrvTxOKConfirm
*
* @param[in] canHandle: ???CAN???
* @return  
*
* @brief  ?????????????????????UDS?????FF??SF??CF???????
*/
void TpTxDrvTxOKConfirm(uint32_t canHandle);//sender  txok i
/**
* TpCanRxProcess
*
* @param[in] canHandle: ???CAN???
* @param[in] data: ????????
* @return  
*
* @brief  TP???????????CAN??????????????
*/
void TpCanRxProcess(uint32_t canHandle, uint8_t *data);
/**
* TpCanRxFuncProcess
*
* @param[in] canHandle: ???CAN???
* @param[in] data: ????????
* @return  
*
* @brief  TP??????????CAN??????????????
*/
void TpCanRxFuncProcess(uint32_t canHandle, uint8_t *data);

void TpTxFifoTask(void);
uint8_t TpTransmitWithFifo(uint8_t tpChannel, uint8_t *pData, uint16_t dataLength);



#ifdef __cplusplus
}
#endif

#endif /* __CANTP_H__ */

/*************<end>********************/
