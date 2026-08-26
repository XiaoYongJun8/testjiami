/*******************************************************************************
|  File Name:  main.c
|  Description:  Implementation of the Os Task Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of MD.
|	  All rights are reserved by MD.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           XiaoYongJun         MD
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2024-08-23    01.00.00     XYJ       Creation
|
|******************************************************************************/


/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "Mcal_CycleBuffer.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

#define CYCBUF_DATACOPY_MODE_0   (0)
#define CYCBUF_DATACOPY_MODE_1   (1)
#define CYCBUF_DATACOPY_MODE (CYCBUF_DATACOPY_MODE_1)

#define TRUE  1
#define FALSE  0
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
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

static CycBufCtrlBlock_t CycBufCtrlBlock[CYCBUF_NUM_MAX];

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void CycBuf_Init(void)
{
	CYCBUF_ENTER_CRITICAL_AREA();

	for(uint32_t i = 0; i < CYCBUF_NUM_MAX; i++)
	{
		CycBufCtrlBlock[i].DataBuf 		= NULL;
		CycBufCtrlBlock[i].DataBufSize 	= 0;
		CycBufCtrlBlock[i].ReadCursor 	= 0;
		CycBufCtrlBlock[i].WriteCursor 	= 0;
		CycBufCtrlBlock[i].Status 		= CYCBUF_FREE;
	}

	CYCBUF_EXIT_CRITICAL_AREA();
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t CycBuf_Open(uint8_t* const ID_Buf, uint8_t* const DataBuf, const uint32_t DataBufSize)
{
	uint8_t Ret= CYCBUF_RET_SUCCESS;
	uint8_t i;
        
    if((0 == DataBufSize) || (NULL == DataBuf)) {
		if(0 == DataBufSize) {
			Ret =CYCBUF_RET_OPEN_ABORT;
		}
		else {
			Ret = CYCBUF_RET_ERR_PARAMETER;
		}
    }
    else {
		CYCBUF_ENTER_CRITICAL_AREA();
		
		for(i = 0; i < CYCBUF_NUM_MAX; i++)
		{
			if(CYCBUF_FREE == CycBufCtrlBlock[i].Status) {
				break;
			}
			else {
				;
			}
		}
		
		if(i >= CYCBUF_NUM_MAX)	{
			Ret = CYCBUF_RET_BUF_OUT_OF_MAX;
		}
		else {        
			CycBufCtrlBlock[i].DataBuf 		= DataBuf;
			CycBufCtrlBlock[i].DataBufSize 	= DataBufSize;
			CycBufCtrlBlock[i].ReadCursor 	= 0;
			CycBufCtrlBlock[i].WriteCursor 	= 0;
			CycBufCtrlBlock[i].Status 		= CYCBUF_INUSE;
	        
			*ID_Buf = i;
			
			Ret = CYCBUF_RET_SUCCESS;
		}
		
		CYCBUF_EXIT_CRITICAL_AREA();
    }

	return Ret;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t CycBuf_Close(const uint8_t ID)
{
	uint8_t Ret;

	CYCBUF_ENTER_CRITICAL_AREA();

	if(ID < CYCBUF_NUM_MAX)	{
		CycBufCtrlBlock[ID].DataBuf 	= NULL;
		CycBufCtrlBlock[ID].DataBufSize = 0;
		CycBufCtrlBlock[ID].ReadCursor 	= 0;
		CycBufCtrlBlock[ID].WriteCursor = 0;
		CycBufCtrlBlock[ID].Status 		= CYCBUF_FREE;
		
		Ret = CYCBUF_RET_SUCCESS;
	}
	else {
		Ret = CYCBUF_RET_ERR_PARAMETER;
	}
	
	CYCBUF_EXIT_CRITICAL_AREA();
	
	return Ret;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t CycBuf_Write(const uint8_t ID, const uint8_t* const WriteBuf, const uint32_t WriteSize)
{
	uint8_t  Ret;
	uint8_t  Rollback;
	uint32_t i;
	uint32_t FreeBufSize;


	if((ID >= CYCBUF_NUM_MAX) || (NULL == WriteBuf)	|| ( 0 == WriteSize)) {
		Ret = CYCBUF_RET_ERR_PARAMETER;
	}
	else {
		CYCBUF_ENTER_CRITICAL_AREA();
		
		if(CYCBUF_FREE == CycBufCtrlBlock[ID].Status)
		{
			Ret = CYCBUF_RET_NOT_OPEN;
		}
		else {
			if(((CycBufCtrlBlock[ID].WriteCursor + 1) % CycBufCtrlBlock[ID].DataBufSize) == CycBufCtrlBlock[ID].ReadCursor) {
				Ret = CYCBUF_RET_BUF_FULL;
			}
			else
			{
				if(CycBufCtrlBlock[ID].WriteCursor >= CycBufCtrlBlock[ID].ReadCursor) {
					FreeBufSize = CycBufCtrlBlock[ID].DataBufSize + CycBufCtrlBlock[ID].ReadCursor - CycBufCtrlBlock[ID].WriteCursor;
					Rollback = TRUE;
				}
				else {
					FreeBufSize = CycBufCtrlBlock[ID].ReadCursor - CycBufCtrlBlock[ID].WriteCursor;
					Rollback = FALSE;
				}
				
				if(WriteSize >= FreeBufSize) {
					Ret = CYCBUF_RET_BUF_NO_ENOUGH_BUF;
				}
				else
				{		
					/* 从循环缓存复制数据,      两种方案，待性能测试比较                */
					#if(CYCBUF_DATACOPY_MODE == CYCBUF_DATACOPY_MODE_0)
					
					for(i = 0; i < WriteSize; i++)
					{
						CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].WriteCursor] = WriteBuf[i];
						CycBufCtrlBlock[ID].WriteCursor	= (CycBufCtrlBlock[ID].WriteCursor + 1) % CycBufCtrlBlock[ID].DataBufSize;
					}
					
					#else

					if(Rollback) {
						uint32_t FirstPartLen;
						uint32_t SecondPartLen;

						FirstPartLen = CycBufCtrlBlock[ID].DataBufSize - CycBufCtrlBlock[ID].WriteCursor;
						if(FirstPartLen >= WriteSize) {				
							for(i = 0; i < WriteSize; i++)
							{
								CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].WriteCursor + i] = WriteBuf[i];
							}
						}
						else {
							for(i = 0; i < FirstPartLen; i++)
							{
								CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].WriteCursor + i] = WriteBuf[i];
							}

							SecondPartLen = WriteSize - FirstPartLen;
							for(i = 0; i < SecondPartLen; i++)
							{
								CycBufCtrlBlock[ID].DataBuf[i] = WriteBuf[FirstPartLen + i];
							}
						}
					}
					else {
						for(i = 0; i < WriteSize; i++)
						{
							CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].WriteCursor + i] = WriteBuf[i];
						}	
					}

					CycBufCtrlBlock[ID].WriteCursor = (CycBufCtrlBlock[ID].WriteCursor + WriteSize) % CycBufCtrlBlock[ID].DataBufSize;
					
					#endif		
					
					Ret = CYCBUF_RET_SUCCESS;
				}
			}
		}
		
		CYCBUF_EXIT_CRITICAL_AREA();
	}
	return Ret;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t CycBuf_PreviewRead(const uint8_t ID, uint8_t* const ReadBuf, const uint32_t ReadSize)
{
	uint8_t  Ret;
	uint32_t i;
	uint8_t  Rollback;
	uint32_t UsedBufSize;
	uint32_t WriteCursorBuf;
	uint32_t ReadCursorBuf;

	if((ID >= CYCBUF_NUM_MAX) || (NULL == ReadBuf)	|| ( 0 == ReadSize)) {
		Ret = CYCBUF_RET_ERR_PARAMETER;
	}
	else
	{
		CYCBUF_ENTER_CRITICAL_AREA();

		WriteCursorBuf =  CycBufCtrlBlock[ID].WriteCursor;
		ReadCursorBuf =  CycBufCtrlBlock[ID].ReadCursor;

		if(CYCBUF_FREE == CycBufCtrlBlock[ID].Status)
		{
			Ret = CYCBUF_RET_NOT_OPEN;
		}
		else {
			if(CycBufCtrlBlock[ID].WriteCursor == CycBufCtrlBlock[ID].ReadCursor) {
				Ret = CYCBUF_RET_BUF_EMPTY;
			}
			else  {
				/* 计算有效数据个数 */
				if(CycBufCtrlBlock[ID].WriteCursor >= CycBufCtrlBlock[ID].ReadCursor) {
					UsedBufSize = CycBufCtrlBlock[ID].WriteCursor - CycBufCtrlBlock[ID].ReadCursor;
					Rollback = FALSE;
				}
				else {
					UsedBufSize = CycBufCtrlBlock[ID].DataBufSize + CycBufCtrlBlock[ID].WriteCursor - CycBufCtrlBlock[ID].ReadCursor;
					Rollback = TRUE;
				}
				
				if(ReadSize > UsedBufSize) {
					Ret = CYCBUF_RET_BUF_NO_ENOUGH_DATA;
				}
				else {		
					/* 从循环缓存复制数据,      两种方案，待性能测试比较                */
					#if(CYCBUF_DATACOPY_MODE == CYCBUF_DATACOPY_MODE_0)
					
					for(i = 0; i < ReadSize; i++)
					{
						ReadBuf[i] = CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].ReadCursor];
						CycBufCtrlBlock[ID].ReadCursor = (CycBufCtrlBlock[ID].ReadCursor + 1) % CycBufCtrlBlock[ID].DataBufSize;
					}
					
					#else
					
					if(Rollback) {
						uint32_t FirstPartLen;
						uint32_t SecondPartLen;

						FirstPartLen = CycBufCtrlBlock[ID].DataBufSize - CycBufCtrlBlock[ID].ReadCursor;
						if(FirstPartLen >= ReadSize) {				
							for(i = 0; i < ReadSize; i++)
							{
								ReadBuf[i] = CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].ReadCursor + i];
							}
						}
						else {
							for(i = 0; i < FirstPartLen; i++)
							{
								ReadBuf[i] = CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].ReadCursor + i];
							}

							SecondPartLen = ReadSize - FirstPartLen;
							for(i = 0; i < SecondPartLen; i++)
							{
								ReadBuf[FirstPartLen + i] = CycBufCtrlBlock[ID].DataBuf[i];
							}
						}
					}
					else {
						for(i = 0; i < ReadSize; i++)
						{
							ReadBuf[i] = CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].ReadCursor + i];
						}	
					}

					CycBufCtrlBlock[ID].ReadCursor = (CycBufCtrlBlock[ID].ReadCursor + ReadSize) % CycBufCtrlBlock[ID].DataBufSize;
					
					#endif

					Ret = CYCBUF_RET_SUCCESS;
				}
			}
		}

		CycBufCtrlBlock[ID].WriteCursor = WriteCursorBuf;
		CycBufCtrlBlock[ID].ReadCursor = ReadCursorBuf;
		
		CYCBUF_EXIT_CRITICAL_AREA();
	}
	
	return Ret;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t CycBuf_Read(const uint8_t ID, uint8_t* const ReadBuf, const uint32_t ReadSize)
{
	uint8_t  Ret;
	uint32_t i;
	uint8_t  Rollback;
	uint32_t UsedBufSize;

	if((ID >= CYCBUF_NUM_MAX) || (NULL == ReadBuf)	|| ( 0 == ReadSize)) {
		Ret = CYCBUF_RET_ERR_PARAMETER;
	}
	else
	{
		CYCBUF_ENTER_CRITICAL_AREA();
		
		if(CYCBUF_FREE == CycBufCtrlBlock[ID].Status)
		{
			Ret = CYCBUF_RET_NOT_OPEN;
		}
		else {
			if(CycBufCtrlBlock[ID].WriteCursor == CycBufCtrlBlock[ID].ReadCursor) {
				Ret = CYCBUF_RET_BUF_EMPTY;
			}
			else  {
				/* 计算有效数据个数 */
				if(CycBufCtrlBlock[ID].WriteCursor >= CycBufCtrlBlock[ID].ReadCursor) {
					UsedBufSize = CycBufCtrlBlock[ID].WriteCursor - CycBufCtrlBlock[ID].ReadCursor;
					Rollback = FALSE;
				}
				else {
					UsedBufSize = CycBufCtrlBlock[ID].DataBufSize + CycBufCtrlBlock[ID].WriteCursor - CycBufCtrlBlock[ID].ReadCursor;
					Rollback = TRUE;
				}
				
				if(ReadSize > UsedBufSize) {
					Ret = CYCBUF_RET_BUF_NO_ENOUGH_DATA;
				}
				else {		
					/* 从循环缓存复制数据,      两种方案，待性能测试比较                */
					#if(CYCBUF_DATACOPY_MODE == CYCBUF_DATACOPY_MODE_0)
					
					for(i = 0; i < ReadSize; i++)
					{
						ReadBuf[i] = CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].ReadCursor];
						CycBufCtrlBlock[ID].ReadCursor = (CycBufCtrlBlock[ID].ReadCursor + 1) % CycBufCtrlBlock[ID].DataBufSize;
					}
					
					#else
					
					if(Rollback) {
						uint32_t FirstPartLen;
						uint32_t SecondPartLen;

						FirstPartLen = CycBufCtrlBlock[ID].DataBufSize - CycBufCtrlBlock[ID].ReadCursor;
						if(FirstPartLen >= ReadSize) {				
							for(i = 0; i < ReadSize; i++)
							{
								ReadBuf[i] = CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].ReadCursor + i];
							}
						}
						else {
							for(i = 0; i < FirstPartLen; i++)
							{
								ReadBuf[i] = CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].ReadCursor + i];
							}

							SecondPartLen = ReadSize - FirstPartLen;
							for(i = 0; i < SecondPartLen; i++)
							{
								ReadBuf[FirstPartLen + i] = CycBufCtrlBlock[ID].DataBuf[i];
							}
						}
					}
					else {
						for(i = 0; i < ReadSize; i++)
						{
							ReadBuf[i] = CycBufCtrlBlock[ID].DataBuf[CycBufCtrlBlock[ID].ReadCursor + i];
						}	
					}

					CycBufCtrlBlock[ID].ReadCursor = (CycBufCtrlBlock[ID].ReadCursor + ReadSize) % CycBufCtrlBlock[ID].DataBufSize;
					
					#endif

					Ret = CYCBUF_RET_SUCCESS;
				}
			}
		}
		
		CYCBUF_EXIT_CRITICAL_AREA();
	}
	
	return Ret;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t CycBuf_Remove(const uint8_t ID, const uint32_t RemoveSize)
{
	uint8_t  Ret;
	uint32_t Len;

	if((ID >= CYCBUF_NUM_MAX) || ( 0 == RemoveSize)) {
		Ret = CYCBUF_RET_ERR_PARAMETER;
	}
	else
	{
		CYCBUF_ENTER_CRITICAL_AREA();
		
		if(CYCBUF_FREE == CycBufCtrlBlock[ID].Status)
		{
			Ret = CYCBUF_RET_NOT_OPEN;
		}
		else {
			/* 检测有效数据数 */
			if(CycBufCtrlBlock[ID].WriteCursor >= CycBufCtrlBlock[ID].ReadCursor) {
				Len = CycBufCtrlBlock[ID].WriteCursor - CycBufCtrlBlock[ID].ReadCursor;
			}
			else {
				Len = CycBufCtrlBlock[ID].DataBufSize + CycBufCtrlBlock[ID].WriteCursor - CycBufCtrlBlock[ID].ReadCursor;
			}

			/* 移除指定长度数据 */
			if(Len >= RemoveSize) {
				CycBufCtrlBlock[ID].ReadCursor = (CycBufCtrlBlock[ID].ReadCursor + RemoveSize) % CycBufCtrlBlock[ID].DataBufSize;
				Ret = CYCBUF_RET_SUCCESS;		
			}
			else {
				Ret = CYCBUF_RET_BUF_NO_ENOUGH_DATA;
			}
		}
		
		CYCBUF_EXIT_CRITICAL_AREA();
	}
	
	return Ret;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t CycBuf_IsEmpty(const uint8_t ID)
{
	uint8_t Ret = CYCBUF_RET_SUCCESS;

	if(ID >= CYCBUF_NUM_MAX) {
		Ret =  CYCBUF_RET_ERR_PARAMETER;
	}
	else {
		CYCBUF_ENTER_CRITICAL_AREA();
			
		if(CYCBUF_INUSE != CycBufCtrlBlock[ID].Status) {
			Ret = CYCBUF_RET_NOT_OPEN;
		}
		else {
			if(CycBufCtrlBlock[ID].WriteCursor == CycBufCtrlBlock[ID].ReadCursor) {
				Ret = CYCBUF_RET_BUF_EMPTY;
			}
			else {
				Ret = CYCBUF_RET_BUF_NOT_EMPTY;
			}
		}

		CYCBUF_EXIT_CRITICAL_AREA();
	}
	
	return Ret;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t CycBuf_IsFull(const uint8_t ID)
{
	uint8_t Ret = CYCBUF_RET_SUCCESS;

	if(ID >= CYCBUF_NUM_MAX) {
		Ret =  CYCBUF_RET_ERR_PARAMETER;
	}
	else {
		CYCBUF_ENTER_CRITICAL_AREA();
		
		if(CYCBUF_INUSE != CycBufCtrlBlock[ID].Status) {
			Ret = CYCBUF_RET_NOT_OPEN;
		}
		else {
			if(CycBufCtrlBlock[ID].WriteCursor + 1 == CycBufCtrlBlock[ID].ReadCursor) {
				Ret = CYCBUF_RET_BUF_FULL;
			}
			else {
				Ret = CYCBUF_RET_BUF_NOT_FULL;
			}
		}

		CYCBUF_EXIT_CRITICAL_AREA();
	}
	return Ret;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t CycBuf_CheckData(const uint8_t ID, uint32_t* const len)
{
	uint8_t Ret = CYCBUF_RET_SUCCESS;

	if(ID >= CYCBUF_NUM_MAX) {
		Ret =  CYCBUF_RET_ERR_PARAMETER;
	}
	else {
		CYCBUF_ENTER_CRITICAL_AREA();
		
		if(CYCBUF_INUSE != CycBufCtrlBlock[ID].Status) {
			Ret = CYCBUF_RET_NOT_OPEN;
		}
		else {
			if(CycBufCtrlBlock[ID].WriteCursor >= CycBufCtrlBlock[ID].ReadCursor) {
				*len = CycBufCtrlBlock[ID].WriteCursor - CycBufCtrlBlock[ID].ReadCursor;
			}
			else {
				*len = CycBufCtrlBlock[ID].DataBufSize + CycBufCtrlBlock[ID].WriteCursor - CycBufCtrlBlock[ID].ReadCursor;
			}

			Ret = CYCBUF_RET_SUCCESS;
		}

		CYCBUF_EXIT_CRITICAL_AREA();
	}
	
	return Ret;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t CycBuf_Reset(const uint8_t ID)
{
	uint8_t Ret = CYCBUF_RET_SUCCESS;

	if(ID >= CYCBUF_NUM_MAX) {
		Ret =  CYCBUF_RET_ERR_PARAMETER;
	}
	else {
		CYCBUF_ENTER_CRITICAL_AREA();
		
		if(CYCBUF_INUSE != CycBufCtrlBlock[ID].Status) {
			Ret = CYCBUF_RET_NOT_OPEN;
		}
		else {
			CycBufCtrlBlock[ID].ReadCursor = 0;
			CycBufCtrlBlock[ID].WriteCursor = 0;
		}
		
		CYCBUF_EXIT_CRITICAL_AREA();
	}
	return Ret;
}


