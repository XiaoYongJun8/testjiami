/*******************************************************************************
|  File Name:  ComServ_CanTp.h
|  Description:  CAN TP transport layer service interface header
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

#ifndef __COMSERV_CANTP_H__
#define __COMSERV_CANTP_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
extern void ComServ_CanTp_Init( void );
extern void ComServ_CanTp_1msTask( void );

#ifdef __cplusplus
}
#endif

#endif /* __COMSERV_CANTP_H__ */
