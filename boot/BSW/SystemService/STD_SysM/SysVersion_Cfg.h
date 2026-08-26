/*******************************************************************************
|  File Name:  SysVersion_Cfg.h
|  Description:  Implementation of the System Version Config Management
|-------------------------------------------------------------------------------
| (c) This software is the proprietary of NingBo Joyson New Energy(JOYSON).
|     All rights are reserved by JOYSON.
|-------------------------------------------------------------------------------
| Initials      Name                   Company
| --------      --------------------   -----------------------------------------
| XYJ           xiayajun               JOYSON
|-------------------------------------------------------------------------------
|               R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------------------
| Date          Version      Author    Description
| ------------  --------     -------   ------------------------------------
| 2018-06-21    01.00.00     XYJ       Creation
|
|******************************************************************************/


#if !defined (_SYS_VERSION_CFG_H)
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal */
/* polyspace<MISRA-C3:1.1:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
#define _SYS_VERSION_CFG_H

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include "Std_Types.h"

/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* System Version Information */

#define SYSV_SW_MAJOR_VERSION                           (1u)
#define SYSV_SW_MINOR_VERSION                           (2u)
#define SYSV_SW_PATCH_VERSION                           (3u)     /* 1.2.3   */

#define SYSV_BOOT_MAJOR_VERSION                         (1u)
#define SYSV_BOOT_MINOR_VERSION                         (0u)
#define SYSV_BOOT_PATCH_VERSION                         (0u)     /* 1.0.0   */

/* polyspace:begin<MISRA-C3:2.5:Not a defect:Justified> Normal */
#define SYSV_HW_MAJOR_VERSION							(3u)      /* J21809_SAIC PCB_COM_Board_B1_20211112 */
#define SYSV_HW_MINOR_VERSION							(0u)     
#define SYSV_HW_PATCH_VERSION							(0u)  

/*******************************************************************************
|    Enum Definition
|******************************************************************************/

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/



#endif
/*EOF*/
/* polyspace:end<MISRA-C3:2.5:Not a defect:Justified> Normal */
