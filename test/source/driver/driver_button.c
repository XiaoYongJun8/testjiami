/*******************************************************************************
|  File Name:  driver_key.c
|  Description:  Implementation of the key management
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
#include <stdlib.h>
#include <string.h>

#include "driver_button.h"
#include "mcal_gpio.h"

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
#define DRIVER_EVENT_CB( pxButton, eEvent ) if( (pxButton)->CB[eEvent] ) (pxButton)->CB[eEvent]( (xButton_t*)pxButton )

#define DRIVER_DEBOUNCE_TICKS   2
#define DRIVER_TICKS_INTERVAL    10
#define DRIVER_SHORT_TICKS       ( 120 / DRIVER_TICKS_INTERVAL ) //128ms
#define DRIVER_LONG_START_TICKS  ( 450 / DRIVER_TICKS_INTERVAL ) //450ms 实际约1S
#define DRIVER_LONG_PRESS_TICKS  ( 1500 / DRIVER_TICKS_INTERVAL ) //1500ms 实际约2S

/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum {
    eAtionNone = 0,
    eAtionPress,
} eButtonAtion_e;

/*******************************************************************************
|    Typedef Definition
|******************************************************************************/

/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/
static xButton_t* s_pxButtonListHead = NULL;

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
Name            : DriverButton_Handler
Parameters(in)  : pxButton:按键指针
Parameters(out) : None
Return value    : None
Description     : 按键状态处理
|******************************************************************************/
static void DriverButton_Handler( xButton_t* pxButton )
{
    bool bButtonTempLevel = false;

    if ( pxButton == NULL ) {
        return;
    }
    if ( pxButton->ButtonRead ) {
        bButtonTempLevel = pxButton->ButtonRead();
    }
    if( bButtonTempLevel != pxButton->bButtonLevel) {
        if( ++( pxButton->ucDebounceCnt ) >= DRIVER_DEBOUNCE_TICKS ) {
            pxButton->bButtonLevel = bButtonTempLevel;
            pxButton->ucDebounceCnt = 0;
        }
    } else {
        pxButton->ucDebounceCnt = 0;
    }

    if( ( pxButton->ucState > 0 ) && ( pxButton->usTicks < UINT16_MAX ) ) {
        pxButton->usTicks++;
    }

    switch ( pxButton->ucState ) {
    case eAtionNone: {
        if( pxButton->bButtonLevel == pxButton->bActiveLevel ) {
            pxButton->ucEvent = eButtonPressDown;
            pxButton->usTicks = 0;
            pxButton->ucRepeat = 1;
            pxButton->ucState = 1;
            DRIVER_EVENT_CB( pxButton, eButtonPressDown );
        } else {
            pxButton->ucEvent = eButtonEventNone;
        }
        break;
    }
    case 1: {
        if( pxButton->bButtonLevel != pxButton->bActiveLevel ) {
            pxButton->ucEvent = eButtonPressUp;
            DRIVER_EVENT_CB( pxButton, eButtonPressUp );
            pxButton->usTicks = 0;
            pxButton->ucState = 2;
        } else if( pxButton->usTicks > DRIVER_LONG_START_TICKS ) {
            pxButton->ucEvent = eButtonLongPressStart;
            DRIVER_EVENT_CB( pxButton, eButtonLongPressStart );
            pxButton->ucState = 5;
        }
        break;
    }
    case 2: {
        if( pxButton->bButtonLevel == pxButton->bActiveLevel ) {
            pxButton->ucEvent = eButtonPressDown;
            pxButton->ucRepeat++;
            pxButton->usTicks = 0;
            pxButton->ucState = 3;
            DRIVER_EVENT_CB( pxButton, eButtonPressDown );
            DRIVER_EVENT_CB( pxButton, eButtonPressDownRepeat );
        } else if( pxButton->usTicks > DRIVER_SHORT_TICKS ) {
            if( pxButton->ucRepeat == 1 ) {
                pxButton->ucEvent = eButtonSinglClick;
                DRIVER_EVENT_CB( pxButton, eButtonSinglClick );
            } else if( pxButton->ucRepeat == 2 ) {
                pxButton->ucEvent = eButtonDoubleClick;
                DRIVER_EVENT_CB( pxButton, eButtonDoubleClick );
            }
            pxButton->ucState = 0;
        }
        break;
    }
    case 3: {
        if( pxButton->bButtonLevel != pxButton->bActiveLevel ) {
            pxButton->ucEvent = eButtonPressUp;
            DRIVER_EVENT_CB( pxButton, eButtonPressUp );
            if( pxButton->usTicks < DRIVER_SHORT_TICKS ) {
                pxButton->usTicks = 0;
                pxButton->ucState = 2;
            } else {
                pxButton->ucState = 0;
            }
        } else if( pxButton->usTicks > DRIVER_SHORT_TICKS ) {
            pxButton->ucState = 0;
        }
        break;
    }
    case 5: {
        if( pxButton->bButtonLevel == pxButton->bActiveLevel ) {
            if ( pxButton->usTicks == DRIVER_LONG_PRESS_TICKS ) {
                pxButton->ucEvent = eButtonLongPress1s;
                DRIVER_EVENT_CB( pxButton, eButtonLongPress1s );
            }
        } else {
            pxButton->ucEvent = eButtonPressUp;
            pxButton->ucState = 0;
            DRIVER_EVENT_CB( pxButton, eButtonPressUp );

        }
        break;
    }
    default: {
        pxButton->ucState = 0;
        break;
    }
    }
}

/*******************************************************************************
Name            : DriverButton_Init
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 按键初始化
|******************************************************************************/
void DriverButton_Init( void )
{

}

/*******************************************************************************
Name            : DriverButton_Add
Parameters(in)  : pxButton:按键指针
                  ReadFun:按键状态读取函数指针
                  bButtonActiveLevel:按键按下有效电平
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 按键添加
|******************************************************************************/
int32_t DriverButton_Add( xButton_t* pxButton, GetButtonLevel ReadFun, bool bButtonActiveLevel )
{
    xButton_t* pxTarget = NULL;

    if ( pxButton == NULL || ReadFun == NULL ) {
        return -1;
    }

    memset( pxButton, 0, sizeof( xButton_t ) );

    pxButton->ButtonRead = ReadFun;
    pxButton->bButtonLevel = pxButton->ButtonRead();
    pxButton->bActiveLevel = bButtonActiveLevel;

    pxTarget = s_pxButtonListHead;
    /* 按键存在检查 */
    while( pxTarget ) {
        if( pxTarget == pxButton ) return -2;
        pxTarget = pxTarget->xNext;
    }
    /* 链表头插 */
    pxButton->xNext = s_pxButtonListHead;
    s_pxButtonListHead = pxButton;

    return 0;
}

/*******************************************************************************
Name            : DriverButton_EventRegister
Parameters(in)  : pxButton:按键指针
                  xFun:按键事件回调函数指针
                  eEvent:按键事件
Parameters(out) : None
Return value    : 0-success
                  others-fail
Description     : 按键事件回调注册
|******************************************************************************/
int32_t DriverButton_EventRegister( xButton_t* pxButton, EventCallback xFun, eButtonEvent_e eEvent )
{
    if ( ( pxButton == NULL ) || ( eEvent >= eButtonEventMax ) ) {
        return -1;
    }

    pxButton->CB[eEvent] = xFun;

    return 0;
}

/*******************************************************************************
Name            : DriverButton_10MSFuntion
Parameters(in)  : None
Parameters(out) : None
Return value    : None
Description     : 按键循环处理
|******************************************************************************/
void DriverButton_10MSFuntion( void )
{
    xButton_t* pxTarget;

    for( pxTarget = s_pxButtonListHead; pxTarget != NULL; pxTarget = pxTarget->xNext ) {
        DriverButton_Handler( pxTarget );
    }
}
