/*******************************************************************************
|  File Name:  driver_key.h
|  Description:  Head file of the key management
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

#ifndef _DRIVER_BUTTON_H_
#define _DRIVER_BUTTON_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
|    Macro Definition
|******************************************************************************/

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eButtonEventNone = 0,
    eButtonPressDown,
    eButtonPressUp,
    eButtonPressDownRepeat,
    eButtonSinglClick,
    eButtonDoubleClick,
    eButtonLongPressStart,
    eButtonLongPress1s,
    eButtonEventMax
} eButtonEvent_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void (*EventCallback)( void* );
typedef bool (*GetButtonLevel)( void );

typedef struct xButton {
    uint8_t ucRepeat;
    uint8_t ucEvent;
    uint8_t ucState;
    uint8_t ucDebounceCnt;
    uint16_t usTicks;
    bool bActiveLevel;
    bool bButtonLevel;
    GetButtonLevel ButtonRead;
    EventCallback CB[eButtonEventMax];
    struct xButton* xNext;
} xButton_t;

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/
void DriverButton_Init( void );
int32_t DriverButton_Add( xButton_t* pxButton, GetButtonLevel ReadFun, bool bButtonActiveLevel );
int32_t DriverButton_EventRegister( xButton_t* pxButton, EventCallback xFun, eButtonEvent_e eEvent );
void DriverButton_10MSFuntion( void );

#ifdef __cplusplus
}
#endif

#endif /* _DRIVER_BUTTON_H_ */
