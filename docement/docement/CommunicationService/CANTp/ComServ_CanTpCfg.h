/*******************************************************************************
|  File Name:  ComServ_CanTpCfg.h
|  Description:  CAN TP NPDU ID and buffer configuration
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

#ifndef __COMSERV_CANTP_CFG_H__
#define __COMSERV_CANTP_CFG_H__

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "gd32f30x.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define COMSERV_CANTP_NPDU_ID_PHYS    (0x700U)
#define COMSERV_CANTP_NPDU_ID_FUNC    (0x7DFU)
#define COMSERV_CANTP_NPDU_ID_DIAG    (0x701U)

#define COMSERV_CANTP_RX_FIFO_SIZE    (256U)
#define COMSERV_CANTP_CAN_HANDLE      CAN0


typedef uint32_t(*Comser_CanTpDataDataIndicationCallFun) (uint8_t *pDataBuf, uint32_t length );
void CanTpDataDataIndicationRegsiter(Comser_CanTpDataDataIndicationCallFun pfun);

#endif /* __COMSERV_CANTP_CFG_H__ */
