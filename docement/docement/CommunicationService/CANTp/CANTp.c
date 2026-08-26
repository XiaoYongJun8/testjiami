/* Copyright Statement:
 *
 * This software/firmware and related documentation ("AutoChips Software") are
 * protected under relevant copyright laws. The information contained herein is
 * confidential and proprietary to AutoChips Inc. and/or its licensors. Without
 * the prior written permission of AutoChips inc. and/or its licensors,  any
 * reproduction,  modification,  use or disclosure of AutoChips Software,  and
 * information contained herein,  in whole or in part,  shall be strictly
 * prohibited.
 *
 * AutoChips Inc. (C) 2018. All rights reserved.
 *
 * BY OPENING THIS FILE,  RECEIVER HEREBY UNEQUIVOCALLY ACKNOWLEDGES AND AGREES
 * THAT THE SOFTWARE/FIRMWARE AND ITS DOCUMENTATIONS ("AUTOCHIPS SOFTWARE")
 * RECEIVED FROM AUTOCHIPS AND/OR ITS REPRESENTATIVES ARE PROVIDED TO RECEIVER
 * ON AN "AS-IS" BASIS ONLY. AUTOCHIPS EXPRESSLY DISCLAIMS ANY AND ALL
 * WARRANTIES,  EXPRESS OR IMPLIED,  INCLUDING BUT NOT LIMITED TO THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY,  FITNESS FOR A PARTICULAR PURPOSE OR
 * NONINFRINGEMENT. NEITHER DOES AUTOCHIPS PROVIDE ANY WARRANTY WHATSOEVER WITH
 * RESPECT TO THE SOFTWARE OF ANY THIRD PARTY WHICH MAY BE USED BY, 
 * INCORPORATED IN,  OR SUPPLIED WITH THE AUTOCHIPS SOFTWARE,  AND RECEIVER AGREES
 * TO LOOK ONLY TO SUCH THIRD PARTY FOR ANY WARRANTY CLAIM RELATING THERETO.
 * RECEIVER EXPRESSLY ACKNOWLEDGES THAT IT IS RECEIVER'S SOLE RESPONSIBILITY TO
 * OBTAIN FROM ANY THIRD PARTY ALL PROPER LICENSES CONTAINED IN AUTOCHIPS
 * SOFTWARE. AUTOCHIPS SHALL ALSO NOT BE RESPONSIBLE FOR ANY AUTOCHIPS SOFTWARE
 * RELEASES MADE TO RECEIVER'S SPECIFICATION OR TO CONFORM TO A PARTICULAR
 * STANDARD OR OPEN FORUM. RECEIVER'S SOLE AND EXCLUSIVE REMEDY AND AUTOCHIPS'S
 * ENTIRE AND CUMULATIVE LIABILITY WITH RESPECT TO THE AUTOCHIPS SOFTWARE
 * RELEASED HEREUNDER WILL BE,  AT AUTOCHIPS'S OPTION,  TO REVISE OR REPLACE THE
 * AUTOCHIPS SOFTWARE AT ISSUE,  OR REFUND ANY SOFTWARE LICENSE FEES OR SERVICE
 * CHARGE PAID BY RECEIVER TO AUTOCHIPS FOR SUCH AUTOCHIPS SOFTWARE AT ISSUE.
 */

/*************<start>******************/

/*************<include>****************/
#include "CANTp.h"
#include "fifo.h"
#include <string.h>
#include "ComServ_CanTpIf.h"
#include "LogUtil.h"
//PCItype define
#define PCISingleFrame               (0x00)// single frame
#define PCIFirstFrame                (0x10)// first frame
#define PCIConsecutiveFrame          (0x20)// consecutive frame
#define PCIFlowControl               (0x30)// flow control
//FC define
#define FCContinueToSend     (0x00)
#define FCWait               (0X01)
#define FCOverflow           (0X02)

#define TwoU8ToU16(a,b)     (uint16_t)(((uint16_t)(a) << 8) | (b))

#define TpChannelCount    1

#define TpCanChannelCount   1
uint8_t g_ucReadCanTpTxBuffer[COMSERV_CANTP_RX_FIFO_SIZE];
/*************<global typedef>****************/

#define __TpRxGetBuffer(tpChannel, dataLength)      UdsRxGetBuffer(tpChannel, dataLength)
#define __TpRxReleaseBuffer(tpChannel)      UdsRxReleaseBuffer(tpChannel)
#define __TpReciveDataInd(tpChannel, pData, dataLength)      UdsDataIndication(tpChannel, pData, dataLength)
#define __TpReciveFuncDataInd(tpChannel, pData, dataLength)      UdsFuncDataIndication(tpChannel, pData, dataLength)
#define __TpTxResultConfirm(tpChannel, N_result)                    UdsTxResultCofirm(tpChannel, N_result)
#define __TpRxResultConfirm(tpChannel, N_result)                    UdsRxResultCofirm(tpChannel, N_result)

typedef enum
{
    PhysicalAddr = 0, //
    FunctionalAddr,  //
} TAtypeETypeDef; //

typedef enum
{
    RxStateIdle = 0,//
    RxStateWaitTxFC,
    RxStateTxFC,
    RxStateWaitRxCF,
    RxStateErr,
} RxStateETypeDef; //
typedef enum
{
    TxStateIdle = 0,
    TxStateWaitTxSF = 1,
    TxStateTxSF = 2,
    TxStateWaitTxFF = 3,
    TxStateTxFF = 4,
    TxStateWaitRxFC = 5,
    TxStateWaitTxCF = 6,
    TxStateTxCF = 7,
    TxStateWaitTxCFOver = 8,
    TxStateTxCFOver = 9,
    TxStateErr = 10,
} TxStateETypeDef;
typedef enum
{
    TP_RESULT_OK = 0,
    TP_RESULT_TIMEOUT_A,
    TP_RESULT_TIMEOUT_Bs,
    TP_RESULT_TIMEOUT_Cr,
    TP_RESULT_WRONG_SN,
    TP_RESULT_INVALID_FS,
    TP_RESULT_UNEXP_PDU,
    TP_RESULT_WFT_OVRN,
    TP_RESULT_BUFFER_OVFLW,
    TP_RESULT_ERROR,
} Tp_Result_ETypeDef;
typedef struct
{
    uint16_t Timer;
    TxStateETypeDef TxState;
    uint8_t queued:1;
    uint8_t retransmit:1;
}TpTxStateSTypeDef;
typedef struct
{
    uint16_t Timer;
    RxStateETypeDef RxState;
    uint8_t queued:1;
    uint8_t retransmit:1;
}TpRxStateSTypeDef; 

typedef struct
{
    uint8_t *DataPtr;
    uint16_t DataIndex;
    uint16_t DataLength;
    uint8_t CanChannel;
    uint8_t BlockSize;
    uint8_t STMin;
    uint8_t sn:4;
    uint8_t NoBSflag:1;
}TpTxCtrlSTypeDef;
typedef struct
{
    uint8_t *DataPtr;
    uint16_t DataIndex;
    uint16_t DataLength;
    uint8_t CanChannel;
    uint8_t BlockSize;
    uint8_t flowStatus;
    uint8_t STMin;
    uint8_t sn:4;
}TpRxCtrlSTypeDef;

/*************<function declare>****************/
void TpTxInit(uint8_t tpChannel, uint8_t errCode);
void TpRxInit(uint8_t tpChannel, uint8_t errCode);
static uint8_t TpTxPreCanTransmit(uint8_t tpChannel);
static uint8_t TpTxStateTask(uint8_t tpChannel);
static uint8_t TpRxStateTask(uint8_t tpChannel);
static uint8_t TpTxCFPrepare(uint8_t tpChannel);
static void TpRxPCISFProcess(uint8_t tpChannel, uint8_t *data);
static void TpRxPCIFFProcess(uint8_t tpChannel, uint8_t *data);
static void TpRxPCICFProcess(uint8_t tpChannel, uint8_t *data);
static void TpRxPCIFCProcess(uint8_t tpChannel, uint8_t *data);
//static void TpCanRxProcess(uint32_t canHandle, uint8_t *data);
//static void TpCanRxFuncProcess(uint32_t canHandle, uint8_t *data);

//static void TpCanRxProcess(uint32_t canHandle, uint8_t *data);
//static void TpCanRxFuncProcess(uint32_t canHandle, uint8_t *data);
/*************<Variables>****************/
extern uint32_t tpChannelToCanChannel[]; 

uint8_t canRxFifoBuff[TpChannelCount][RX_FIFO_LENGTH];
fifo_TypeDef canRxFifo[TpChannelCount];
TpTxStateSTypeDef tpTxState[TpChannelCount]; 
TpRxStateSTypeDef tpRxState[TpChannelCount];
TpTxCtrlSTypeDef  tpTxCtrl[TpChannelCount];
TpRxCtrlSTypeDef  tpRxCtrl[TpChannelCount];
uint8_t tpTxCanBuffer[TpCanChannelCount][8];
uint8_t tpRxCanBuffer[TpCanChannelCount][8];
uint8_t tpCanChannel[TpCanChannelCount];
TpParamSTypeDef tpParamDefault[TpChannelCount];

#define pTpCanTxData(tpChannel)     (tpTxCanBuffer[tpTxCtrl[tpChannel].CanChannel])
#define pTpCanTxFCData(tpChannel)     (tpRxCanBuffer[tpRxCtrl[tpChannel].CanChannel])

#define CanChannelIsFree    0xFF

#define TpTxGetCanChannel(tpChannel)            (tpTxCtrl[tpChannel].CanChannel)
#define TpRxGetCanChannel(tpChannel)            (tpRxCtrl[tpChannel].CanChannel)
#define TpTxTransmitCanChannel(tpChannel)      (tpCanChannel[tpTxCtrl[tpChannel].CanChannel])
#define TpRxTransmitCanChannel(tpChannel)      (tpCanChannel[tpRxCtrl[tpChannel].CanChannel])

#define IsTpTxTransmitCanChannelFree(tpChannel)     (TpTxTransmitCanChannel(tpChannel) == CanChannelIsFree)
#define SetTpTxTransmitCanChannelFree(tpChannel)    (TpTxTransmitCanChannel(tpChannel) = CanChannelIsFree)
#define SetTpTxTransmitCanChannelLock(tpChannel)    (TpTxTransmitCanChannel(tpChannel) = tpChannel)

#define IsTpRxTransmitCanChannelFree(tpChannel)     (TpRxTransmitCanChannel(tpChannel) == CanChannelIsFree)
#define SetTpRxTransmitCanChannelFree(tpChannel)    (TpRxTransmitCanChannel(tpChannel) = CanChannelIsFree)
#define SetTpRxTransmitCanChannelLock(tpChannel)    (TpRxTransmitCanChannel(tpChannel) = tpChannel)
/*************<global function>****************/
/**
 * TpInit
 *
 * @param[in] tpChannel: inited tp channel
 * @param[in] initParam: init param
 * @return void
 *
 * @brief transport protocol init 
 */
void TpInit(uint8_t tpChannel, TpParamSTypeDef *initParam)
{
    if (initParam == NULL)
    {
        tpParamDefault[tpChannel].Bs = 8;
        tpParamDefault[tpChannel].STmin = 20;
        tpParamDefault[tpChannel].TpArTimer = 1000;
        tpParamDefault[tpChannel].TpAsTimer = 1000;
        tpParamDefault[tpChannel].TpBrTimer = 2;
        tpParamDefault[tpChannel].TpBsTimer = 1000;
        tpParamDefault[tpChannel].TpCrTimer = 1000;
        tpParamDefault[tpChannel].TpCsTimer = 1000;
    }
    else
    {
        tpParamDefault[tpChannel].Bs = initParam->Bs;
        tpParamDefault[tpChannel].STmin = initParam->STmin;
        tpParamDefault[tpChannel].TpArTimer = initParam->TpArTimer;
        tpParamDefault[tpChannel].TpAsTimer = initParam->TpAsTimer;
        tpParamDefault[tpChannel].TpBrTimer = initParam->TpBrTimer;
        tpParamDefault[tpChannel].TpBsTimer = initParam->TpBsTimer;
        tpParamDefault[tpChannel].TpCrTimer = initParam->TpCrTimer;
        tpParamDefault[tpChannel].TpCsTimer = initParam->TpCsTimer;
    }
    SetTpTxTransmitCanChannelFree(tpChannel);
    SetTpRxTransmitCanChannelFree(tpChannel);
//    fifo_Init(&canRxFifo[tpChannel], &canRxFifoBuff[tpChannel][0], RX_FIFO_LENGTH);
    TpTxInit(tpChannel, N_OK);
    TpRxInit(tpChannel, N_OK);
}
/**
 * TpTransmit
 *
 * @param[in] tpChannel: transfer data channel
 * @param[in] pData: data point
 * @param[in] dataLength: data length
 * @return none
 *
 * @brief interface to up layer to transfer data by tp channel
 */
uint8_t TpTransmit(uint8_t tpChannel, uint8_t *pData, uint16_t dataLength)
{
	
	if(tpTxCtrl[tpChannel].DataLength != 0){
		return 1;
	}
	
    if (dataLength <= 7)
    {   /* single frame */
        tpTxState[tpChannel].TxState = TxStateTxSF;
    }
    else
    {  /* first frame */
        tpTxState[tpChannel].TxState = TxStateTxFF;
    }
    tpTxState[tpChannel].Timer = tpParamDefault[tpChannel].TpAsTimer;
    /* storage parameters */
    tpTxCtrl[tpChannel].DataPtr = pData;
    tpTxCtrl[tpChannel].DataIndex = 0;
    tpTxCtrl[tpChannel].DataLength = dataLength;
    
    /* set transmission flag */
    tpTxState[tpChannel].queued = 1;
    return 0; 
}
/**
 * TpTxInit
 *
 * @param[in] tpChannel: init channel
 * @param[in] errCode: init error code
 * @return none
 *
 * @brief init tp channel Tx param and confirm to up layer with errcode
 */
void TpTxInit(uint8_t tpChannel, uint8_t errCode)
{
    tpTxState[tpChannel].queued = 0;
    tpTxState[tpChannel].retransmit = 0;
    tpTxState[tpChannel].Timer = 0;
    tpTxState[tpChannel].TxState = TxStateIdle;
    tpTxCtrl[tpChannel].sn = 0;
    tpTxCtrl[tpChannel].BlockSize = 0;
    tpTxCtrl[tpChannel].DataIndex = 0;
    tpTxCtrl[tpChannel].DataLength = 0;
    tpTxCtrl[tpChannel].DataPtr = 0;
    tpTxCtrl[tpChannel].DataPtr = 0;
    SetTpTxTransmitCanChannelFree(tpChannel);   ///release buffer
    __TpRxReleaseBuffer(tpChannel);
    __TpTxResultConfirm(tpChannel, errCode);      ///confirm up layer
	
	if(errCode == N_SEND_SUCCESS){
		log_info("All Data Send Sucess");
	} else {
		log_info("TpTxInit-errCode[%d]",errCode);
	}
	
}
/**
 * TpRxInit
 *
 * @param[in] tpChannel: init channel
 * @param[in] errCode: init error code
 * @return none
 *
 * @brief init tp channel Rx param and confirm to up layer with errcode
 */
void TpRxInit(uint8_t tpChannel, uint8_t errCode)
{
    tpRxState[tpChannel].queued = 0;
    tpRxState[tpChannel].retransmit = 0;
    tpRxState[tpChannel].Timer = 0;
    tpRxState[tpChannel].RxState = RxStateIdle;    
    tpRxCtrl[tpChannel].DataIndex =0;
    tpRxCtrl[tpChannel].DataLength = 0;
    tpRxCtrl[tpChannel].DataPtr = 0;
    tpRxCtrl[tpChannel].flowStatus = 0;
    tpRxCtrl[tpChannel].sn = 0;
    //release buffer
    SetTpRxTransmitCanChannelFree(tpChannel);
    if (errCode != N_RECEIVE_SUCCESS)  
    {
        __TpRxReleaseBuffer(tpChannel);
    }
    __TpRxResultConfirm(tpChannel, errCode); 
	
	if(errCode == N_RECEIVE_SUCCESS){
		log_info("All Data Recv Sucess");
	} else {
		log_info("TpRxInit-errCode[%d]",errCode);
	}
}
/**
 * TpRxDrvTxOKConfirm
 *
 * @param[in] canHandle: Can channel 
 * @return none
 *
 * @brief Tp layer Rx channel send OK confirm function,callback by driver layer
 */
void TpRxDrvTxOKConfirm(uint32_t canHandle)// reciver  txok i
{
    uint8_t tpChannel = 0;
    for (tpChannel=0;tpChannel<TpChannelCount;tpChannel++)
    {
        if (canHandle == tpChannelToCanChannel[tpChannel])
        {
            break;
        }
    }
    if (tpChannel >= TpChannelCount)
    {
        return;
    }
    switch (tpRxState[tpChannel].RxState) 
    {
        case RxStateTxFC://wait  FC  TX OVER  isr
            if (FCWait == tpRxCtrl[tpChannel].flowStatus )
            {
                tpRxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBrTimer;
                tpRxState[tpChannel].RxState = RxStateWaitTxFC;
            }
            else
            {
                tpRxState[tpChannel].Timer = tpParamDefault[tpChannel].TpCrTimer;
                tpRxState[tpChannel].RxState = RxStateWaitRxCF;
            }
            break;
        default:
            return;
    }
    SetTpRxTransmitCanChannelFree(tpChannel);
}
/**
 * TpTxDrvTxOKConfirm
 *
 * @param[in] canHandle: Can channel 
 * @return none
 *
 * @brief Tp layer Tx channel send OK confirm function,callback by driver layer
 */
void TpTxDrvTxOKConfirm(uint32_t canHandle)//sender  txok i
{
    
    uint8_t tpChannel = 0;
    for (tpChannel=0;tpChannel<TpChannelCount;tpChannel++)
    {
        if (canHandle == tpChannelToCanChannel[tpChannel])
        {
            break;
        }
    }
    if (tpChannel >= TpChannelCount)
    {
        return;
    }
    switch (tpTxState[tpChannel].TxState)
    {
        case TxStateTxSF://wait  SF  TX OVER  isr
            TpTxInit(tpChannel, N_SEND_SUCCESS);
            break;
        case TxStateTxFF:
            tpTxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBsTimer;
            tpTxState[tpChannel].TxState = TxStateWaitRxFC;
            break;
        case TxStateTxCF:
            if (tpTxCtrl[tpChannel].NoBSflag == 0) 
            {
                if (tpTxCtrl[tpChannel].BlockSize > 0)
                {
                    tpTxCtrl[tpChannel].BlockSize--;
                }
                if (0u == tpTxCtrl[tpChannel].BlockSize )
                {
                    tpTxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBsTimer;
                    tpTxState[tpChannel].TxState = TxStateWaitRxFC;
                }
                else
                {
                    tpTxState[tpChannel].Timer = tpTxCtrl[tpChannel].STMin;
                    tpTxState[tpChannel].TxState = TxStateWaitTxCF;
                }
            }
            else
            {
                tpTxState[tpChannel].Timer = tpTxCtrl[tpChannel].STMin;
                tpTxState[tpChannel].TxState = TxStateWaitTxCF;
            }
            break;
        case  TxStateTxCFOver:
            TpTxInit(tpChannel, N_SEND_SUCCESS);
            break;
        default:
            return;
    }
    SetTpTxTransmitCanChannelFree(tpChannel);
}
/**
 * TpCanRxProcess
 *
 * @param[in] canHandle: Can channel 
 * @param[in] data: received can msg 
 * @return none
 *
 * @brief Tp layer received CAN msg process,called by driver layer
 */
 void TpCanRxProcess(uint32_t canHandle, uint8_t *data)
{
    uint8_t PCItype;
    uint8_t tpChannel = 0;
    for (tpChannel=0;tpChannel<TpChannelCount;tpChannel++)
    {
        if (canHandle == tpChannelToCanChannel[tpChannel])
        {
            break;
        }
    }
    if (tpChannel >= TpChannelCount)
    {
        return;
    }
    PCItype = data[0]&0xF0;
    switch(PCItype)
    {
        case PCISingleFrame:///SF
            TpRxPCISFProcess(tpChannel, data);
            break;
        case PCIFirstFrame:///FF
            TpRxPCIFFProcess(tpChannel, data);
            break;
        case PCIConsecutiveFrame:///CF
            TpRxPCICFProcess(tpChannel, data);
            break;
        case PCIFlowControl:///FC
            TpRxPCIFCProcess(tpChannel, data);
            break;
        default:
            //ignore frame
            break;
    }
}
/**
 * TpCanRxFuncProcess
 *
 * @param[in] canHandle: Can channel 
 * @param[in] data: received can msg 
 * @return none
 *
 * @brief Tp layer received CAN msg process(function address),called by driver layer
 */
 void TpCanRxFuncProcess(uint32_t canHandle, uint8_t *data)
{
    uint8_t PCItype;
    uint8_t temp_SF_DL;
    uint8_t tpChannel = 0;
    for (tpChannel=0;tpChannel<TpChannelCount;tpChannel++)
    {
        if (canHandle == tpChannelToCanChannel[tpChannel])
        {
            break;
        }
    }
    if (tpChannel >= TpChannelCount)
    {
        return;
    }
    PCItype = data[0]&0xF0;
    if (PCItype != PCISingleFrame)
    {
        return; 
    }

    if (RxStateIdle != tpRxState[tpChannel].RxState)
        return;
    //Check SF_DL
    temp_SF_DL = data[0] & 0x0fu;
    /*sf DataLen err!!!!!
      If the network layer receives an SF with an SF_DL equal to zero (0), then the network layer shall ignore the received SF N_PDU.
      If the network layer receives an SF with an SF_DL greater than 7 when using normal addressing,
      or greater than 6 for extended or mixed addressing, then the network layer shall ignore the received SF N_PDU.*/
    if((0 == temp_SF_DL) || (temp_SF_DL > 7 )) { return; } //ignore rx N_PDU
    tpRxCtrl[tpChannel].DataPtr = __TpRxGetBuffer(tpChannel, temp_SF_DL);
    if (tpRxCtrl[tpChannel].DataPtr == NULL)
    {
        TpRxInit(tpChannel, N_RECEIVE_FAILED);
        return;
    }
    memcpy(&tpRxCtrl[tpChannel].DataPtr[0], &data[1], temp_SF_DL);
    tpRxCtrl[tpChannel].DataLength = temp_SF_DL;

    __TpReciveFuncDataInd(tpChannel, &tpRxCtrl[tpChannel].DataPtr[0], temp_SF_DL);

    TpRxInit(tpChannel, N_RECEIVE_SUCCESS); 
}

/**
* TpTimerTask
*
* @param[in]
* @return  
*
* @brief  Tp layer timer task
*/
void TpTimerTask(void)
{
    uint8_t tpChannel;
    for (tpChannel=0; tpChannel<TpChannelCount; tpChannel++)
    {
        if (tpTxState[tpChannel].Timer != 0)
        {   
            tpTxState[tpChannel].Timer--;
        }
        if (tpRxState[tpChannel].Timer != 0)
        {   
            tpRxState[tpChannel].Timer--;
        }
    }
}
/**
 * TpTxTask
 *
 * @param[in] none
 * @return none
 *
 * @brief Tp layer send msg task
 */
void TpTxTask(void)
{
    uint8_t tpChannel;
    for (tpChannel=0; tpChannel<TpChannelCount; tpChannel++)
    {
        if (tpTxState[tpChannel].Timer == 0)
        {
            ///Timerout
            switch (tpTxState[tpChannel].TxState)
            {
                case TxStateWaitRxFC:///<wait for FC frame timeout
                    TpTxInit(tpChannel, N_TIMEOUT_Bs);
                    break;
                case TxStateWaitTxCF:
                case TxStateWaitTxCFOver:
                    TpTxCFPrepare(tpChannel);
                    break;
                case TxStateTxSF:
                case TxStateTxFF:
                case TxStateTxCF:
                case TxStateTxCFOver:
                    TpTxInit(tpChannel, N_TIMEOUT_A);
                    break;
                default: break;
            }
        }
        else
        {   /* try transmit when timer is no zero */
            TpTxStateTask(tpChannel);
        }
    }
}
/**
 * TpRxTask
 *
 * @param[in] none
 * @return none
 *
 * @brief Tp layer receive msg task
 */
void TpRxTask(void)
{
    uint8_t tpChannel;
    uint8_t data[8];
    if (fifo_GetLen(&g_canRxFifo) >= 8)
    {
        fifo_retrieve(&g_canRxFifo, data, 8);  
        TpCanRxProcess(tpChannelToCanChannel[0], data);
    }
    for (tpChannel=0; tpChannel<TpChannelCount; tpChannel++)
    {
        if (tpRxState[tpChannel].Timer == 0)
        {
            ///Timerout
            switch (tpRxState[tpChannel].RxState)
            {
                case RxStateWaitTxFC:
                    tpRxState[tpChannel].Timer = tpParamDefault[tpChannel].TpArTimer;
                    tpRxState[tpChannel].RxState = RxStateTxFC;
                    tpRxState[tpChannel].queued = 1;
                    TpRxStateTask(tpChannel);
                    break;
                case RxStateTxFC:
                    TpRxInit(tpChannel, N_TIMEOUT_A);
                    break;
                case RxStateWaitRxCF:
                    TpRxInit(tpChannel, N_TIMEOUT_Cr);
                    break;
                default: break;
            }
        } 
        else
        {
            TpRxStateTask(tpChannel);
        }
    }
}
/*************<internal function>****************/

/**
 * TpTxPreCanTransmit
 *
 * @param[in] tpChannel: tp channel
 * @return none
 *
 * @brief Tp layer send CAN msg prepare
 */
static uint8_t TpTxPreCanTransmit(uint8_t tpChannel)
{
    uint8_t *source;
    uint8_t *dest;
    uint8_t dataLength;
    source = &tpTxCtrl[tpChannel].DataPtr[tpTxCtrl[tpChannel].DataIndex];
    memset(pTpCanTxData(tpChannel), 0, 8);
    switch (tpTxState[tpChannel].TxState)
    {
        case TxStateTxSF:
            pTpCanTxData(tpChannel)[0] = PCISingleFrame | (uint8_t)(tpTxCtrl[tpChannel].DataLength & 0x000F);
        
            dest = &pTpCanTxData(tpChannel)[1];
            dataLength = (uint8_t)(tpTxCtrl[tpChannel].DataLength & 0x000F);
            break;
        case TxStateTxFF:
            pTpCanTxData(tpChannel)[0] = PCIFirstFrame | ((tpTxCtrl[tpChannel].DataLength & 0x0F00)>>8);
            pTpCanTxData(tpChannel)[1] = (tpTxCtrl[tpChannel].DataLength & 0x00FF);
        
            dest = &pTpCanTxData(tpChannel)[2];
            dataLength = 6;
            break;
        case TxStateTxCF:
        case TxStateTxCFOver:
            pTpCanTxData(tpChannel)[0] = PCIConsecutiveFrame | (tpTxCtrl[tpChannel].sn & 0x0F);
        
            dest = &pTpCanTxData(tpChannel)[1];
            if (TxStateTxCF == tpTxState[tpChannel].TxState)
            {
                dataLength = 7;
            }
            else
            {
                dataLength = tpTxCtrl[tpChannel].DataLength - tpTxCtrl[tpChannel].DataIndex;
            }
            break;
        default: return 1;
    }
    tpTxCtrl[tpChannel].DataIndex += dataLength;
    memcpy(dest, source, dataLength);
    
    return 0;
}
/**
 * TpTxStateTask
 *
 * @param[in] tpChannel: tp channel
 * @return none
 *
 * @brief Tp layer send state process task
 */
static uint8_t TpTxStateTask(uint8_t tpChannel)
{
    if (tpTxState[tpChannel].retransmit != 0)
    {
        tpTxState[tpChannel].retransmit = 0;
        
        if (0 != TpCanTransmit(TpTxGetCanChannel(tpChannel), &pTpCanTxData(tpChannel)[0]))
        {
            tpTxState[tpChannel].retransmit = 1;
        }
    }
    else 
    {
        if (tpTxState[tpChannel].queued != 0)
        {
            if (IsTpTxTransmitCanChannelFree(tpChannel))
            {
                SetTpTxTransmitCanChannelLock(tpChannel);
                tpTxState[tpChannel].queued = 0;
                
                if (0 == TpTxPreCanTransmit(tpChannel))
                {
                    if (0 != TpCanTransmit(TpTxGetCanChannel(tpChannel), &pTpCanTxData(tpChannel)[0]))
                    {
                        tpTxState[tpChannel].retransmit = 1;
                    }
                }
            }
        }
    }
    return 0;
}
/**
 * TpRxStateTask
 *
 * @param[in] tpChannel: tp channel
 * @return none
 *
 * @brief Tp layer receive state process task
 */
static uint8_t TpRxStateTask(uint8_t tpChannel)
{
    if (tpRxState[tpChannel].retransmit != 0)
    {
        tpRxState[tpChannel].retransmit = 0;
        
        if (0 != TpCanTransmit(TpRxGetCanChannel(tpChannel), &pTpCanTxFCData(tpChannel)[0]))
        {
            tpRxState[tpChannel].retransmit = 1;
        }
    }
    else 
    {
        if (tpRxState[tpChannel].queued != 0)
        {
            if (IsTpRxTransmitCanChannelFree(tpChannel))
            {
                SetTpRxTransmitCanChannelLock(tpChannel);
                
                tpRxState[tpChannel].queued = 0;
                pTpCanTxFCData(tpChannel)[0] = PCIFlowControl | tpRxCtrl[tpChannel].flowStatus;
                pTpCanTxFCData(tpChannel)[1] = tpRxCtrl[tpChannel].BlockSize;
                pTpCanTxFCData(tpChannel)[2] = tpRxCtrl[tpChannel].STMin;
                pTpCanTxFCData(tpChannel)[3] = 0;
                pTpCanTxFCData(tpChannel)[4] = 0;
                pTpCanTxFCData(tpChannel)[5] = 0;
                pTpCanTxFCData(tpChannel)[6] = 0;
                pTpCanTxFCData(tpChannel)[7] = 0;
                if (0 != TpCanTransmit(TpRxGetCanChannel(tpChannel), &pTpCanTxFCData(tpChannel)[0]))
                {
                    tpRxState[tpChannel].retransmit = 1;
                }
            }
        }
    }
    return 0;
}
/**
 * TpTxCFPrepare
 *
 * @param[in] tpChannel: tp channel
 * @return none
 *
 * @brief Tp layer send CF frame prepare
 */
static uint8_t TpTxCFPrepare(uint8_t tpChannel)
{
    tpTxCtrl[tpChannel].sn++;
    
    if (tpTxCtrl[tpChannel].DataIndex + 7 >= tpTxCtrl[tpChannel].DataLength)
    {   /* last CF */
        tpTxState[tpChannel].TxState = TxStateTxCFOver;
    }
    else
    {   /* next CF */
        tpTxState[tpChannel].TxState = TxStateTxCF;
    }
    tpTxState[tpChannel].Timer = tpParamDefault[tpChannel].TpAsTimer;
    
    tpTxState[tpChannel].queued = 1;
    
    TpTxStateTask(tpChannel);
    
    return 0;
}
/**
 * TpRxPCISFProcess
 *
 * @param[in] tpChannel: tp channel
 * @param[in] data: received can msg
 * @return none
 *
 * @brief Tp layer receive SF frame process
 */
static void TpRxPCISFProcess(uint8_t tpChannel, uint8_t *data)
{
    uint8_t temp_SF_DL;

    if (RxStateIdle != tpRxState[tpChannel].RxState)
        return;
    //Check SF_DL
    temp_SF_DL = data[0] & 0x0fu;
    /*sf DataLen err!!!!!
      If the network layer receives an SF with an SF_DL equal to zero (0), then the network layer shall ignore the received SF N_PDU.
      If the network layer receives an SF with an SF_DL greater than 7 when using normal addressing,
      or greater than 6 for extended or mixed addressing, then the network layer shall ignore the received SF N_PDU.*/
    if((0 == temp_SF_DL) || (temp_SF_DL > 7 )) { return; } //ignore rx N_PDU
    tpRxCtrl[tpChannel].DataPtr = __TpRxGetBuffer(tpChannel, temp_SF_DL);
    if (tpRxCtrl[tpChannel].DataPtr == NULL)
    {
        TpRxInit(tpChannel, N_RECEIVE_FAILED);
        return;
    }
    memcpy(&tpRxCtrl[tpChannel].DataPtr[0], &data[1], temp_SF_DL);
    tpRxCtrl[tpChannel].DataLength = temp_SF_DL;

    __TpReciveDataInd(tpChannel, &tpRxCtrl[tpChannel].DataPtr[0], temp_SF_DL);

    TpRxInit(tpChannel, N_RECEIVE_SUCCESS); 
}
/**
 * TpRxPCIFFProcess
 *
 * @param[in] tpChannel: tp channel
 * @param[in] data: received can msg
 * @return none
 *
 * @brief Tp layer receive FF frame process
 */
static void TpRxPCIFFProcess(uint8_t tpChannel, uint8_t *data)
{
    uint16_t temp_FF_DL;

    if (RxStateIdle != tpRxState[tpChannel].RxState)
        return;
    //Check FF_DL
    temp_FF_DL = TwoU8ToU16(data[0] & 0x0fu, data[1]);
    if(temp_FF_DL < 7) { return; } //ignore rx N_PDU

    tpRxCtrl[tpChannel].DataIndex = 0;
    if(temp_FF_DL >= 4096)
    {
        //FC = Overflow
        tpRxCtrl[tpChannel].flowStatus = FCOverflow;
    }
    else
    {
        tpRxCtrl[tpChannel].flowStatus = FCContinueToSend;
        tpRxCtrl[tpChannel].DataPtr = __TpRxGetBuffer(tpChannel, temp_FF_DL);
        if (tpRxCtrl[tpChannel].DataPtr == NULL)
        {
            TpRxInit(tpChannel, N_RECEIVE_FAILED);
            return;
        }
        tpRxCtrl[tpChannel].DataLength = temp_FF_DL;
        memcpy(&tpRxCtrl[tpChannel].DataPtr[0], &data[2], 6);
        tpRxCtrl[tpChannel].DataIndex += 6;
        tpRxCtrl[tpChannel].sn = 1;
    }
    tpRxCtrl[tpChannel].BlockSize = tpParamDefault[tpChannel].Bs;
    tpRxCtrl[tpChannel].STMin = tpParamDefault[tpChannel].STmin;
    
    tpRxState[tpChannel].RxState = RxStateWaitTxFC;
    tpRxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBrTimer;
}
/**
 * TpRxPCICFProcess
 *
 * @param[in] tpChannel: tp channel
 * @param[in] data: received can msg
 * @return none
 *
 * @brief Tp layer receive CF frame process
 */
static void TpRxPCICFProcess(uint8_t tpChannel, uint8_t *data)
{
    if (RxStateWaitRxCF != tpRxState[tpChannel].RxState)
        return;
	
    if((data[0] & 0x0f) == tpRxCtrl[tpChannel].sn) //check SN
    {   
        memcpy(&tpRxCtrl[tpChannel].DataPtr[tpRxCtrl[tpChannel].DataIndex], &data[1], 7);
        tpRxCtrl[tpChannel].DataIndex += 7;
        if(tpRxCtrl[tpChannel].DataIndex >= tpRxCtrl[tpChannel].DataLength) //data Rx Finished
        {
            __TpReciveDataInd(tpChannel, tpRxCtrl[tpChannel].DataPtr, tpRxCtrl[tpChannel].DataLength); 
            TpRxInit(tpChannel, N_RECEIVE_SUCCESS); 
            return;
        }

        // correct Sn
        tpRxCtrl[tpChannel].sn++;
        if (tpRxCtrl[tpChannel].BlockSize > 0)
        {
            tpRxCtrl[tpChannel].BlockSize--;
        }

        if ((0 == tpRxCtrl[tpChannel].BlockSize) && (0 != tpParamDefault[tpChannel].Bs))
        {
            // tx FC frame
            tpRxCtrl[tpChannel].flowStatus = FCContinueToSend;
            tpRxCtrl[tpChannel].BlockSize = tpParamDefault[tpChannel].Bs;
            tpRxCtrl[tpChannel].STMin = tpParamDefault[tpChannel].STmin;

            tpRxState[tpChannel].RxState = RxStateWaitTxFC;
            tpRxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBrTimer;
        }
		else
		{
            tpRxState[tpChannel].RxState = RxStateWaitRxCF;
            tpRxState[tpChannel].Timer = tpParamDefault[tpChannel].TpCrTimer;
		}
    }
    else
    {
        TpRxInit(tpChannel, N_WRONG_SN);
    }
}

/**
 * TpRxPCIFCProcess
 *
 * @param[in] tpChannel: tp channel
 * @param[in] data: received can msg
 * @return none
 *
 * @brief Tp layer receive FC frame process
 */
static void TpRxPCIFCProcess(uint8_t tpChannel, uint8_t *data)
{
    uint8_t flowStatus;
    if (TxStateWaitRxFC == tpTxState[tpChannel].TxState)
    {   /* wait for FC */
        flowStatus = data[0] & 0x0F;
        if (FCContinueToSend == flowStatus)
        {   /* continue to send */
            tpTxCtrl[tpChannel].BlockSize = data[1];
            tpTxCtrl[tpChannel].STMin = data[2] + 1;
            
            tpTxState[tpChannel].Timer = tpTxCtrl[tpChannel].STMin;
            tpTxState[tpChannel].TxState = TxStateWaitTxCF;
            if (0 == tpTxCtrl[tpChannel].BlockSize)
            {
                tpTxCtrl[tpChannel].NoBSflag = 1;
            }
        }
        else if (FCWait == flowStatus)
        {   /* wait */
            tpTxState[tpChannel].Timer = tpParamDefault[tpChannel].TpBsTimer;
            tpTxState[tpChannel].TxState = TxStateWaitRxFC;
        }
        else if (FCOverflow == flowStatus)
        {   /* overflow */
            TpTxInit(tpChannel, N_BUFFER_OVFLW);
        }
        else
        {   /* reserved */
            TpTxInit(tpChannel, N_INVALID_FS);
        }
    }
}

uint8_t TpTransmitWithFifo(uint8_t tpChannel, uint8_t *pData, uint16_t dataLength)
{
	if(TpTransmit( tpChannel,  pData,  dataLength) == 1){
		fifo_insert(&g_canTxFifo,pData,dataLength);
		return 1;
	} else {
		return 0;
	}
}










void TpTxFifoTask(void)
{
    uint8_t tpChannel = 0;
	uint32_t datalen = fifo_GetLen(&g_canTxFifo);
    if ((datalen >= 1) && (tpTxCtrl[tpChannel].DataLength ==0))
    {
        fifo_retrieve(&g_canTxFifo, g_ucReadCanTpTxBuffer, datalen);  
		TpTransmitWithFifo( tpChannel,  g_ucReadCanTpTxBuffer,  datalen);
    }
	
}




/*************<end>********************/
