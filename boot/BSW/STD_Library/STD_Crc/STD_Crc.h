/*******************************************************************************
|  File Name:  Std_Crc.h
|  Description:  Implementation of the CRC Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of NingBo Joyson New Energy(JOYSON).
|     All rights are reserved by JOYSON.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           YaJun Xia              CAEA
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2021-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/

#if !defined (_STD_CRC_H)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define _STD_CRC_H

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "STD_CrcCfg.h"
#include "stdbool.h"

/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct Type_FilterStruct
{
    uint8_t ucStatus;
    uint8_t ucLastStatus;
    uint8_t ucValidStatus;
    uint16_t usFilterCount;
/* polyspace<MISRA-C3:5.6:Not a defect:Justified> NO fluence */
} LibFilterStruct;
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global KAM with extern linkage
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/

#if ( STD_CRCCFG_CLASS_CRC8== STD_CRC_ENABLE)
extern uint8_t CRC_CalculateCRC8(const uint8_t * Crc_DataPtr, uint32_t Crc_Length, uint8_t Crc_StartValue8, uint8_t Crc_IsFirstCall);
#endif
#if ( STD_CRCCFG_CLASS_CRC16== STD_CRC_ENABLE)
extern uint16_t CRC_CalculateCRC16(const uint8_t * Crc_DataPtr, uint32_t Crc_Length, uint16_t Crc_StartValue16, uint8_t Crc_IsFirstCall);
#endif
#if ( STD_CRCCFG_CLASS_CRC32 == STD_CRC_ENABLE)
extern uint32 CRC_CalculateCRC32(const uint8 * Crc_DataPtr, uint32 Crc_Length, uint32 Crc_StartValue32, uint8 Crc_IsFirstCall);
#endif

extern uint16_t CRC16_Cal( uint8_t* pchMsg, uint8_t wDataLen );
extern uint8_t LIB_StatusFilter( LibFilterStruct *pFilterStatus, uint16_t filterMaxCnt );
#endif

/*EOF*/
