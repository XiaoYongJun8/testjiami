/*******************************************************************************
|  File Name:  mcal_iic.c
|  Description:  Implementation of the iic management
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
#include "mcal_iic.h"
#include "mcal_irq.h"
#include "utils_log.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define MCAL_IIC_BUFFER_LENGTH   32

#define MCAL_IIC_READ            1
#define MCAL_IIC_WRITE           0

#define MCAL_IIC_MASTER_ADDR     0x44

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
enum eIICError {
    eIICNoMem = 1,
    eIICState,
    eIICMtNack,
    eIICArbLost,
    eIICBusError,
    eIICOvr,
    eIICPecerr,
    eIICTimeout,
    eIICSmbalert,
};

enum eIICState {
    eIICReady = 0,
    eIICMrx,
    eIICMtx,
    eIICSrx,
    eIICStx,
};

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    uint8_t ucSlaveAddr;
    uint8_t ucRunState;
    uint8_t ucErrorFlag;
    uint8_t ucNackSendFlag:1;
    uint8_t ucStopSendFlag:1;
    uint8_t ucRepeatStartFlag:1;
    uint8_t ucReserve:5;
} xIICCtrl_t;

typedef struct {
    uint8_t ucBuffLen;
    uint8_t ucBuffIndex;
    uint8_t ucBuffArray[MCAL_IIC_BUFFER_LENGTH];
} xIICBuff_t;

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static volatile xIICCtrl_t s_xIICControler;
static volatile xIICSlaveCallback_t* s_pxSlaveFun = NULL;
static volatile xIICBuff_t s_xMasterBuff;
static volatile xIICBuff_t s_xSlaveTXBuff;
static volatile xIICBuff_t s_xSlaveRXBuff;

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
Name            : McalIIC_IRQHandle
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : iic中断处理
|******************************************************************************/
__HIGH_CODE
static void McalIIC_IRQHandle( void )
{
    uint32_t ulEvent = I2C_GetLastEvent();

   if ( ulEvent & ( RB_I2C_MSL << 16 ) ) {
       if ( ulEvent & RB_I2C_SB ) {
           I2C_SendData( s_xIICControler.ucSlaveAddr );
       }

       if ( ulEvent & ( RB_I2C_TRA << 16 ) ) {
           if ( ulEvent & ( RB_I2C_ADDR | RB_I2C_BTF | RB_I2C_TxE | ( RB_I2C_TRA << 16 ) ) ) {
               if ( s_xMasterBuff.ucBuffIndex < s_xMasterBuff.ucBuffLen ) {
                   I2C_SendData( s_xMasterBuff.ucBuffArray[s_xMasterBuff.ucBuffIndex++] );
               } else {
                   if ( s_xIICControler.ucStopSendFlag ) {
                       s_xIICControler.ucRunState = eIICReady;
                       I2C_GenerateSTOP( ENABLE );
                   } else {
                       s_xIICControler.ucRepeatStartFlag = true;
                       I2C_ITConfig( I2C_IT_BUF, DISABLE );
                       I2C_ITConfig( I2C_IT_EVT, DISABLE );
                       I2C_ITConfig( I2C_IT_ERR, DISABLE );
                       I2C_GenerateSTART( ENABLE);
                       s_xIICControler.ucRunState = eIICReady;
                   }
               }
           }

           if ( ulEvent & RB_I2C_AF ) {
               I2C_ClearFlag( I2C_FLAG_AF );
               s_xIICControler.ucErrorFlag = eIICMtNack;
               s_xIICControler.ucRunState = eIICReady;
               I2C_GenerateSTOP( ENABLE );
           }
       } else {
           if( ulEvent & RB_I2C_ADDR ) {
               if ( s_xMasterBuff.ucBuffLen ) {
                   I2C_AcknowledgeConfig( ENABLE );
               } else {
                   I2C_AcknowledgeConfig( DISABLE );
                   s_xIICControler.ucNackSendFlag = true;
               }
           }

           if ( ulEvent & RB_I2C_RxNE ) {
               s_xMasterBuff.ucBuffArray[s_xMasterBuff.ucBuffIndex++] = I2C_ReceiveData();

               if ( s_xMasterBuff.ucBuffIndex < s_xMasterBuff.ucBuffLen ) {
                   I2C_AcknowledgeConfig( ENABLE );
               } else {
                   I2C_AcknowledgeConfig( DISABLE );

                   if ( s_xIICControler.ucNackSendFlag ) {
                       s_xIICControler.ucNackSendFlag = false;
                       if ( s_xIICControler.ucStopSendFlag ) {
                           I2C_GenerateSTOP( ENABLE );
                           s_xIICControler.ucRunState = eIICReady;
                       } else {
                           I2C_ITConfig( I2C_IT_BUF, DISABLE );
                           I2C_ITConfig( I2C_IT_EVT, DISABLE );
                           I2C_ITConfig( I2C_IT_ERR, DISABLE );
                           I2C_GenerateSTART( ENABLE );
                           s_xIICControler.ucRepeatStartFlag = true;
                           s_xIICControler.ucRunState = eIICReady;
                       }
                   } else {
                       s_xIICControler.ucNackSendFlag = true;
                   }
               }
           }

           if ( ulEvent & RB_I2C_AF ) {
               I2C_ClearFlag( I2C_FLAG_AF );
               s_xMasterBuff.ucBuffArray[s_xMasterBuff.ucBuffIndex++] = I2C_ReceiveData();

               if ( s_xIICControler.ucStopSendFlag ) {
                   s_xIICControler.ucRunState = eIICReady;
                   I2C_GenerateSTOP( ENABLE );
               } else {
                   I2C_ITConfig(I2C_IT_BUF, DISABLE);
                   I2C_ITConfig(I2C_IT_EVT, DISABLE);
                   I2C_ITConfig(I2C_IT_ERR, DISABLE);
                   I2C_GenerateSTART( ENABLE );
                   s_xIICControler.ucRepeatStartFlag = true;
                   s_xIICControler.ucRunState = eIICReady;
               }
           }
       }
   } else {
       if ( ulEvent & RB_I2C_ADDR ) {
           if ( ulEvent & ( ( RB_I2C_TRA << 16 ) | RB_I2C_TxE ) ) {
               s_xIICControler.ucRunState = eIICStx;
               s_xSlaveTXBuff.ucBuffIndex = 0;
               s_xSlaveTXBuff.ucBuffLen = 0;

               if ( s_pxSlaveFun && s_pxSlaveFun->xSend ) {
                   s_pxSlaveFun->xSend( s_xSlaveTXBuff.ucBuffArray, &s_xSlaveTXBuff.ucBuffLen );
               }
           } else {
               s_xIICControler.ucRunState = eIICSrx;
               s_xSlaveRXBuff.ucBuffIndex = 0;
           }
       }

       if ( ulEvent & ( RB_I2C_TRA << 16 ) ) {
           I2C_AcknowledgeConfig(ENABLE);

           if ( ulEvent & RB_I2C_AF ) {
               I2C_ClearFlag(I2C_FLAG_AF);
               I2C_AcknowledgeConfig(ENABLE);
               s_xIICControler.ucRunState = eIICReady;
               ulEvent = 0;
           }

           if ( ulEvent & ( RB_I2C_BTF | RB_I2C_TxE ) ) {
               if ( s_xSlaveTXBuff.ucBuffIndex < s_xSlaveTXBuff.ucBuffLen ) {
                   I2C_SendData( s_xSlaveTXBuff.ucBuffArray[s_xSlaveTXBuff.ucBuffIndex++] );
               } else {
                   I2C_SendData( 0xff );
               }
           }
       } else {
           if ( ulEvent & RB_I2C_RxNE ) {
               if ( s_xSlaveRXBuff.ucBuffIndex < MCAL_IIC_BUFFER_LENGTH ) {
                   s_xSlaveRXBuff.ucBuffArray[s_xSlaveRXBuff.ucBuffIndex++] = I2C_ReceiveData();
                   I2C_AcknowledgeConfig( ENABLE );
               } else {
                   I2C_AcknowledgeConfig( DISABLE );
               }
           }

           if ( ulEvent & RB_I2C_STOPF ) {
               R16_I2C_CTRL1 |= RB_I2C_PE;
               if ( s_pxSlaveFun && s_pxSlaveFun->xRecv ) {
                   s_pxSlaveFun->xRecv( s_xSlaveRXBuff.ucBuffArray, &s_xSlaveRXBuff.ucBuffIndex );
                   s_xSlaveRXBuff.ucBuffIndex = 0;
               }

               if ( ulEvent & RB_I2C_AF ) {
                   I2C_ClearFlag( I2C_FLAG_AF );
                   I2C_AcknowledgeConfig( ENABLE );
               }
           }
       }

       if ( ulEvent & RB_I2C_BERR ) {
           I2C_ClearFlag( RB_I2C_BERR );
           I2C_GenerateSTOP( ENABLE );
           s_xIICControler.ucErrorFlag = eIICBusError;
       }

       if ( ulEvent & RB_I2C_ARLO ) {
           I2C_ClearFlag( RB_I2C_ARLO );
           s_xIICControler.ucErrorFlag = eIICArbLost;
       }

       if ( ulEvent & RB_I2C_OVR ) {
           I2C_ClearFlag( RB_I2C_OVR );
           s_xIICControler.ucErrorFlag = eIICOvr;
       }

       if ( ulEvent & RB_I2C_PECERR ) {
           I2C_ClearFlag( RB_I2C_PECERR );
           s_xIICControler.ucErrorFlag = eIICPecerr;
       }

       if ( ulEvent & RB_I2C_TIMEOUT ) {
           I2C_ClearFlag( RB_I2C_TIMEOUT );
           s_xIICControler.ucErrorFlag = eIICTimeout;
       }

       if ( ulEvent & RB_I2C_SMBALERT ) {
           I2C_ClearFlag( RB_I2C_SMBALERT );
           s_xIICControler.ucErrorFlag = eIICSmbalert;
       }
   }
}

/*******************************************************************************
Name            : McalIIC_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : iic初始化
|******************************************************************************/
void McalIIC_Init( void )
{
    s_xIICControler.ucSlaveAddr = 0;
    s_xIICControler.ucRunState = 0;
    s_xIICControler.ucErrorFlag = 0;
    s_xIICControler.ucRepeatStartFlag = false;
    s_xIICControler.ucStopSendFlag = true;

    I2C_Init( I2C_Mode_I2C, 400000, I2C_DutyCycle_16_9, I2C_Ack_Enable, I2C_AckAddr_7bit, MCAL_IIC_MASTER_ADDR );

    I2C_ITConfig( I2C_IT_BUF, ENABLE );
    I2C_ITConfig( I2C_IT_EVT, ENABLE );
    I2C_ITConfig( I2C_IT_ERR, ENABLE );

    McalIrq_CallbackRegistered( eMcalI2cIrq, McalIIC_IRQHandle);
    McalIrq_Config( eMcalI2cIrq, true );
}

/*******************************************************************************
Name            : McalIIC_SlaveCallbackRegistered
Parameters(in)  : xpCallBack:从机回调函数结构体指针
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 从机回调函数注册
|******************************************************************************/
int32_t McalIIC_SlaveCallbackRegistered( xIICSlaveCallback_t *xpCallBack )
{
    if ( xpCallBack == NULL ) {
        return -1;
    }

    s_pxSlaveFun = xpCallBack;

    return 0;
}

/*******************************************************************************
Name            : McalIIC_MasterWrite
PParameters(in) : ucAddr7Bit:目标从机地址
                  pucData:待发送数据指针
                  ucDataLen:待发送数据长度
                  ucSendStop:停止信号发送标志
                  ucWaitEnd:等待发送完成标志
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 主机iic写通讯
|******************************************************************************/
int32_t McalIIC_MasterWrite( uint8_t ucAddr7Bit, uint8_t* pucData, uint8_t ucDataLen, bool ucSendStop, bool ucWaitEnd )
{

    if ( ucDataLen > MCAL_IIC_BUFFER_LENGTH ) {
        return -eIICNoMem;
    }

    if ( s_xIICControler.ucRunState != eIICReady ) {
        return -eIICState;
    }

    if ( ucDataLen == 0 ) {
        return 0;
    }

    s_xIICControler.ucRunState = eIICMtx;
    s_xIICControler.ucStopSendFlag = ucSendStop;
    s_xIICControler.ucErrorFlag = 0;
    s_xIICControler.ucSlaveAddr = MCAL_IIC_WRITE;
    s_xIICControler.ucSlaveAddr |= ucAddr7Bit << 1;

    s_xMasterBuff.ucBuffIndex = 0;
    s_xMasterBuff.ucBuffLen = ucDataLen;
    memcpy( s_xMasterBuff.ucBuffArray, pucData, ucDataLen );

    I2C_GenerateSTOP( DISABLE );

    if ( s_xIICControler.ucRepeatStartFlag == true ) {
        s_xIICControler.ucRepeatStartFlag = false;

        do {
            I2C_SendData( s_xIICControler.ucSlaveAddr );
        } while( R16_I2C_STAR1 & RB_I2C_BTF );

        I2C_ITConfig( I2C_IT_BUF, ENABLE );
        I2C_ITConfig( I2C_IT_EVT, ENABLE );
        I2C_ITConfig( I2C_IT_ERR, ENABLE );
    } else {
        I2C_GenerateSTART( ENABLE );
    }

    while( ucWaitEnd && ( s_xIICControler.ucRunState == eIICMtx ) ) {
        continue;
    }

    if ( s_xIICControler.ucErrorFlag ) {
        return -s_xIICControler.ucErrorFlag;
    }

    return 0;
}

/*******************************************************************************
Name            : McalIIC_MasterRead
Parameters(in)  : ucAddr7Bit:目标从机地址
                  ucDataLen:预期读取数据长度
                  ucSendStop:停止信号发送标志
                  TimeoutMS:读超时时间（ms）
Parameters(out) : pucData:预期读取数据指针
Return value    : 成功读取的数据长度
Description     : 主机iic读通讯
|******************************************************************************/
int32_t McalIIC_MasterRead( uint8_t ucAddr7Bit, uint8_t* pucData, uint8_t ucDataLen, bool ucSendStop, int32_t TimeoutMS )
{
    int32_t siTimeStep = 0;
    uint8_t ucForever = ( TimeoutMS == -1 );

    if ( ucDataLen > MCAL_IIC_BUFFER_LENGTH ) {
        return -eIICNoMem;
    }

    if ( s_xIICControler.ucRunState != eIICReady ) {
        return -eIICState;
    }

    if ( ucDataLen == 0 ) {
        return 0;
    }

    s_xIICControler.ucRunState = eIICMrx;
    s_xIICControler.ucStopSendFlag = ucSendStop;
    s_xIICControler.ucErrorFlag = 0;

    s_xIICControler.ucSlaveAddr = MCAL_IIC_READ;
    s_xIICControler.ucSlaveAddr |= ucAddr7Bit << 1;

    s_xMasterBuff.ucBuffIndex = 0;
    s_xMasterBuff.ucBuffLen = ucDataLen - 1;

    I2C_GenerateSTOP( DISABLE );

    if ( s_xIICControler.ucRepeatStartFlag == true ) {
        s_xIICControler.ucRepeatStartFlag = false;

        do {
            I2C_SendData( s_xIICControler.ucSlaveAddr );
        } while( R16_I2C_STAR1 & RB_I2C_BTF );

        I2C_ITConfig( I2C_IT_BUF, ENABLE );
        I2C_ITConfig( I2C_IT_EVT, ENABLE );
        I2C_ITConfig( I2C_IT_ERR, ENABLE );
    } else {
        I2C_GenerateSTART( ENABLE );
    }

    while ( s_xIICControler.ucRunState == eIICMrx ) {
        mDelayuS(100);
        siTimeStep++;
        if ( ( !ucForever ) && ( siTimeStep >= ( TimeoutMS * 10 ) ) ) {
            break;
        }
    }

    if ( s_xMasterBuff.ucBuffIndex < ucDataLen )
        ucDataLen = s_xMasterBuff.ucBuffIndex;

    memcpy( pucData, s_xMasterBuff.ucBuffArray, ucDataLen );

    return ucDataLen;
}
