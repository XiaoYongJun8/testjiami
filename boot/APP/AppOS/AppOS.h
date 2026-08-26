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

#if!defined (__APPOS_H_)
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */
/* polyspace<MISRA-C3:21.1:Not a defect:Justified> Normal. */
#define __APPOS_H_

/*******************************************************************************
|    Other Header File Inclusion
|******************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include <stdlib.h>

#include "FreeRTOS.h"

#include "task.h"
#include "event_groups.h"
#include "queue.h"  
#include "semphr.h"

/*******************************************************************************
|    Compile Option or configuration Section (for test/debug)
|******************************************************************************/

/*******************************************************************************
|    Macro Definition
|******************************************************************************/
/* polyspace<MISRA-C3:2.5:Not a defect:Justified> Normal. */

#define AppOs_DeleteTask          vTaskDelete
#define AppOs_SleepTask           vTaskDelay
#define AppOs_SleepAbsTask        vTaskDelayUntil
#define AppOs_SleepAbortask       xTaskAbortDelay

#define AppOs_Malloc              pvPortMalloc
#define AppOs_Free                vPortFree

#define AppOs_EnableInterrupt     portENABLE_INTERRUPTS
#define AppOs_DisableInterrupt    portDISABLE_INTERRUPTS								 

#define AppOs_MaxDelayTime        portMAX_DELAY
#define AppOs_UblockDelayTime     0x00


#define APPOS_FALSE               0
#define APPOS_TRUE                1


#define APPOS_EVENT_WAIT_ANY      0
#define APPOS_EVENT_WAIT_ALL      1

#define APPOS_EVENT_CLEAR         1
#define APPOS_EVENT_NOTCLEAR      0


#define LED_EVENT_SYSTEM_UP              0x01
#define LED_EVENT_SYSTEM_LISTEN          0x02
#define LED_EVENT_SYSTEM_START_PLAN      0x04
#define LED_EVENT_SYSTEM_PAUSE_PLAN      0x08
#define LED_EVENT_SYSTEM_STOP_PLAN       0x10
#define LED_EVENT_SYSTEM_CHARGEING       0x20
#define LED_EVENT_SYSTEM_DOWM            0x40


#define  APPOS_QUEUE_t   xQUEUE
/*******************************************************************************
|    Enum Definition
|******************************************************************************/
typedef enum{
	
	APPOS_PERIOD_TASK,
	APPOS_MCU1UART0_TASK,
	APPOS_MCU1UART2_TASK,
	APPOS_MCU2UART0_TASK,
	APPOS_TASK_NUM,
}APPOS_TaskIndex_t;

typedef enum{
	APPOS_MCU1_UART0_SEM,
	APPOS_MCU1_UART2_SEM,
	APPOS_MCU2_UART0_SEM,
	APPOS_SEM_NUM,
}APPOS_SemIndex_t;

typedef enum{
	APPOS_LED_EVENT,
	APPOS_EVENT_NUM,
}APPOS_EventIndex_t;


/*******************************************************************************
|    Typedef Definition
|******************************************************************************/


typedef TaskHandle_t              AppOS_Task_t;
typedef SemaphoreHandle_t         AppOS_Sem_t;
typedef SemaphoreHandle_t         AppOS_Mutex_t;
typedef QueueHandle_t             AppOS_Queue_t;
typedef QueueSetHandle_t          AppOS_EventSet_t;
typedef QueueSetMemberHandle_t    AppOS_EventMember_t;
typedef EventGroupHandle_t        AppOS_Event_t;
typedef TaskFunction_t            AppOS_TaskFunc_t;

typedef BaseType_t     AppOS_Base_t;
typedef UBaseType_t    AppOS_Ubase_t;
typedef TickType_t     AppOS_Tick_t;
typedef AppOS_Base_t   AppOS_Err_t;


typedef struct  
{
    TaskFunction_t pxTaskCode;
    const char * const pcName;		/*lint !e971 Unqualified char types are allowed for strings and single characters only. */
    const uint32_t ulStackDepth;
    void * const pvParameters;
    UBaseType_t uxPriority;
	TaskHandle_t * const pxCreatedTask ;
}xAppOS_TaskConfig_t;


typedef struct 
{
    uint8_t             config;     
    uint8_t             config_bak;
    uint16_t            count;
    uint16_t            count_bak;
    void                (* callback)(void);
}xAppOS_TaskTimerConfig_t;


typedef struct 
{
	uint32_t queue_size;
	uint32_t msg_size;
}AppOs_QueueConfig_t;


typedef struct
{
    uint8_t module;
    uint32_t id;
    void *data;
}AppOS_ModuleMsg_t;

#define      APPOS_QUEUEMSG_SIZE    sizeof(AppOS_ModuleMsg_t)
#define      APPOS_CAR_MSG_SIZE     1


typedef enum{
	APPOS_CAR_MSG,
	APPOS_QUEUE_NUM,
}AppOs_QueueUseType_t;


typedef void (*AppOs_ModuleMsgEventHandle_t)(AppOS_ModuleMsg_t *msg,uint8_t event);
typedef void (*AppOs_EventHandle_t)(uint32_t);
/*******************************************************************************
|    Table Definition
|******************************************************************************/

/*******************************************************************************
|    Global Function Prototypes
|******************************************************************************/

extern uint8_t  timer_set_stop(uint8_t id);
extern void APPOS_TimerConfigInit(void);
extern uint8_t  APPOS_SetTimerReset(uint8_t id);
extern uint8_t  AppOS_SetStartTime(uint8_t timeid,uint8_t config,uint16_t count ,void (* callback)(void));


/*task*/
extern uint8_t AppOS_GetTaskCreateTable(uint8_t idx,xAppOS_TaskConfig_t* pTaskcfg);
extern BaseType_t AppOS_TaskCreate(xAppOS_TaskConfig_t *task);
extern void AppOS_TaskDelete(AppOS_Task_t task);
extern void APPOS_AllTaskStart(void);
extern void AppOs_TaskSuspend(AppOS_Task_t task);
extern void AppOs_ResumeTask(AppOS_Task_t task,uint8_t intortask);
extern uint32_t AppOs_TaskNotifyTask(AppOS_Base_t clear, int32_t time);
extern uint32_t AppOs_TaskNotifyRelease(AppOS_Task_t task,uint8_t intortask);
extern AppOS_Err_t AppOs_TaskNotifyWait(uint32_t *value, int32_t time);
extern AppOS_Err_t AppOs_TaskNotify(AppOS_Task_t task, uint32_t value, eNotifyAction action,uint8_t intortask);
extern AppOS_Err_t AppOs_TaskNotifyDeinit(AppOS_Task_t task);
extern AppOS_Task_t AppOs_GetTaskListHandle(uint8_t handle);

extern void AppOs_CreateOneTask(uint8_t taskidx);
extern void AppOS_DeleteOneTask(uint8_t taskidx);
extern AppOS_Tick_t AppOs_GetTick(uint8_t intortask);

/*scheduler*/
extern void APPOS_StartScheduler(void);
extern void APPOS_StopScheduler(void);
extern void AppOs_SchedulerUnlock(void);
extern AppOS_Err_t AppOs_GetSchedulerState(void);


/*sem*/
extern AppOS_Sem_t AppOs_CreateBinarySem(void);
extern AppOS_Sem_t AppOs_CreateCountSem(uint32_t value);
extern void AppOs_DestorySem(AppOS_Sem_t sem);
extern AppOS_Err_t AppOs_DeinitSem(AppOS_Sem_t sem);
extern AppOS_Err_t AppOs_ReleaseSem(AppOS_Sem_t sem,uint8_t intortask);
extern AppOS_Err_t AppOs_TakeSem(AppOS_Sem_t sem,uint32_t time,uint8_t intortask);
extern uint32_t AppOs_GetCountSemValue(AppOS_Sem_t sem);
extern AppOS_Sem_t AppOs_GetSemListHandle(uint8_t handle);

extern AppOS_Mutex_t AppOs_CreateMutex(void);

/*event group*/
extern AppOS_Event_t AppOs_CreateEvent(void);
extern uint32_t AppOs_CreateAllEvent(void);
extern uint32_t AppOs_SendEvent(AppOS_Event_t event, uint32_t bits,uint8_t intortask);
extern uint32_t AppOs_SendEventBits(uint8_t event, uint32_t bits,uint8_t intortask);
extern uint32_t AppOs_WaitEvent(AppOS_Event_t event, uint32_t bits,uint8_t clearonexit, AppOS_Base_t wait_mode, uint32_t time);
extern uint32_t AppOs_SyncEvent(AppOS_Event_t event, uint32_t set_bit, uint32_t bits, uint32_t time);
extern uint32_t AppOs_ClearEvent(AppOS_Event_t event, uint32_t bits);
extern uint32_t AppOs_ClearEventBits(uint8_t event, uint32_t bits);
extern AppOS_Event_t AppOs_GetEventListHandle(uint8_t handle);

extern uint32_t AppOs_ChangeLedEventBits(uint32_t sendbits,uint32_t clearbits,uint8_t intortask);


/*queue*/

extern uint32_t AppOs_CreateAllQueue(void);
extern AppOS_Err_t AppOS_Deinit(AppOS_Queue_t queue);
extern void AppOs_DeleteQueue(AppOS_Queue_t queue);
extern AppOS_Err_t AppOS_SendDataToQueue(AppOS_Queue_t queue, void *msg, AppOS_Tick_t tick,uint8_t intortask);
extern AppOS_Err_t AppOS_RecvDataFormQueue(AppOS_Queue_t queue, void *msg, int32_t time,uint8_t intortask);
extern AppOS_Queue_t AppOS_GetQueueHandle(uint8_t handle);
extern uint32_t AppOs_CreateAllQueue(void);



extern float AppOs_GetHeadMemoryReamainPercent(void);
#endif
/*EOF*/
