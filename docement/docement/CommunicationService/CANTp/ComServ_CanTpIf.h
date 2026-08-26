/*******************************************************************************
|  File Name:  ComServ_CanTpIf.h
|  Description:  CAN TP transport layer hardware interface adapter header
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|     All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| AI            Cursor Agent           MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2026-06-24    01.00.00     AI        Creation
|
|******************************************************************************/

#ifndef __COMSERV_CANTPIF_H__
#define __COMSERV_CANTPIF_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include "fifo.h"
#include "ComServ_CanTpCfg.h"

/*******************************************************************************
|    Global Variable Declaration
|******************************************************************************/
extern fifo_TypeDef g_canRxFifo;
extern fifo_TypeDef g_canRxFuncFifo;
extern fifo_TypeDef g_canTxFifo;
extern uint32_t tpChannelToCanChannel[];

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern uint8_t TpCanTransmit( uint8_t ucCanChannel, uint8_t *pucData );
extern void ComServ_CanTpIf_Init( void );

#ifdef __cplusplus
}
#endif

#endif /* __COMSERV_CANTPIF_H__ */
