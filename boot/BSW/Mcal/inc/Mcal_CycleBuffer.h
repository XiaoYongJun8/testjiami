/*******************************************************************************
|  File Name:  platform_config.h
|  Description:  Implementation of the Lib Config Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD
|     All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun              MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/
#ifndef __MCAL_CYCLEBUFFER_H__
#define __MCAL_CYCLEBUFFER_H__
/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/

#include "stdint.h"
#include "stdio.h"


/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */

#define CYCBUF_ENTER_CRITICAL_AREA()  	//MCAL_MCUCORE_ENTER_CRITICAL_AREA()
#define CYCBUF_EXIT_CRITICAL_AREA()  	//MCAL_MCUCORE_EXIT_CRITICAL_AREA()

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
	CYCBUF_CH_0 = 0,    
	CYCBUF_CH_1, 		
	CYCBUF_CH_2,		
	CYCBUF_CH_3,
	CYCBUF_CH_4,
	CYCBUF_CH_5,
	CYCBUF_CH_6,
	CYCBUF_CH_7,
	CYCBUF_NUM_MAX
}CycBuf_Channel_t;

typedef enum {
	CYCBUF_FREE = 0,
	CYCBUF_INUSE,
	CYCBUF_BUSY,
	CYCBUF_ABANDON
}CycBuf_Status_t;
	

typedef enum {
	CYCBUF_RET_SUCCESS = 0,
	CYCBUF_RET_NOT_OPEN,
	CYCBUF_RET_OPEN_ABORT,
	CYCBUF_RET_BUF_OUT_OF_MAX,
	CYCBUF_RET_ERR_PARAMETER,
	CYCBUF_RET_BUF_FULL,
	CYCBUF_RET_BUF_EMPTY,
	CYCBUF_RET_BUF_NOT_FULL,
	CYCBUF_RET_BUF_NOT_EMPTY,
	CYCBUF_RET_BUF_NO_ENOUGH_BUF,
	CYCBUF_RET_BUF_NO_ENOUGH_DATA,
	CYCBUF_RET_ERR_UNEXPECTED
}CycBuf_Ret_Value_t;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef struct {
    uint8_t* DataBuf;
    uint8_t  Status;
    uint32_t DataBufSize;
    uint32_t ReadCursor;
    uint32_t WriteCursor;
}CycBufCtrlBlock_t;
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/

void CycBuf_Init(void);

extern uint8_t CycBuf_Open(uint8_t* const ID_Buf, uint8_t* const DataBuf, const uint32_t DataBufSize);
extern uint8_t CycBuf_Close(const uint8_t ID);

extern uint8_t CycBuf_Write(const uint8_t ID, const uint8_t* const WriteBuf, const uint32_t DataSize);
extern uint8_t CycBuf_Read(const uint8_t ID, uint8_t* const ReadBuf, const uint32_t ReadSize);
extern uint8_t CycBuf_Remove(const uint8_t ID, const uint32_t RemoveSize);
extern uint8_t CycBuf_PreviewRead(const uint8_t ID, uint8_t* const ReadBuf, const uint32_t ReadSize);

extern uint8_t CycBuf_IsEmpty(const uint8_t ID);
extern uint8_t CycBuf_IsFull(const uint8_t ID);
extern uint8_t CycBuf_CheckData(const uint8_t ID, uint32_t* const len);
extern uint8_t CycBuf_Reset(const uint8_t ID);

#endif

