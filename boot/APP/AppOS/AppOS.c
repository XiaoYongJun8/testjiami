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


#include "AppOS.h"
#include "AppEmg.h"
#include "AppPump.h"
#include "AppStim.h"
#include "AppBoot.h"
#include "AppUartCom.h"


#include "Mcal_Gpio.h"
#include "Mcal_pwm.h"
#include "Mcal_Timer.h"
#include "Mcal_Flash.h"

#include "std_sysm.h"
#include "LogUtil.h"
#include "platform_config.h"

#include "UartComProtocol.h"


/*******************************************************************************
|    Macro Definition
|******************************************************************************/

#define APPOS_PERIODTASK_TIMES        1
#define APPOS_CHARGE_TASK_TIMES       5
#define APPOS_EC_TASK_TIMES           25
#define APPOS_LEDEVENT_TASK_TIMES     50

//#define APPOS_TASK_NUM               2
//#define APPOS_SEM_NUM                1

/*配置任务栈深度*/
#define APPOS_PERIOD_TASK_DEPTH                1024
#define APPOS_MCU1UART0_SEM_TASK_DEPTH         1024
#define APPOS_MCU1UART2_SEM_TASK_DEPTH         1024
#define APPOS_MCU2UART0_SEM_TASK_DEPTH         1024
#define APPOS_VARFREQ_SEM_TASK_DEPTH           512

/*配置任务优先级*/
#define APPOS_PERIOD_TASK_PRIO                  7
#define APPOS_MCU1UART0_SEM_TASK_PRIO           6   
#define APPOS_MCU1UART2_SEM_TASK_PRIO           5   
#define APPOS_MCU2UART0_SEM_TASK_PRIO           4  
#define APPOS_VARFREQ_SEM_TASK_PRIO             4  


/*时间片任务配置参数*/
#define APPOS_TIMER_MAX_SIZE          6
#define APPOS_PERIOD_TIMER            0x01
#define APPOS_TIMER_CTRL_EN           0x80
#define APPOS_TIMER_PERID_EN          0x40
   
/*******************************************************************************
|    Enum Definition
|******************************************************************************/




/*******************************************************************************
|    Typedef Definition
|******************************************************************************/
typedef void (*AppOS_PeriodTaskHandler_t)(void);
/*******************************************************************************
|    Global variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/


static void AppOS_PeriodTaskEntry(void *handler);
static void AppOS_PeriodTaskHandler(void);

static void AppOs_Mcu1Uart0SemTaskEntry (void *handler);
static void AppOs_Mcu1Uart0SemTaskHandle(AppOs_ModuleMsgEventHandle_t *msg,uint8_t event);


static void AppOs_Mcu1Uart2SemTaskEntry (void *handler);
static void AppOs_Mcu1Uart2SemTaskHandle(AppOs_ModuleMsgEventHandle_t *msg,uint8_t event);


static void  AppOs_Mcu2Uart0SemTaskEntry (void *handler);
static void AppOs_Mcu2Uart0SemTaskHandle(AppOs_ModuleMsgEventHandle_t *msg,uint8_t event);





static void APPOS_1msMainFunction(void);
static void APPOS_5msMainFunction(void);
static void APPOS_10msMainFunction(void);
static void APPOS_50msMainFunction(void);
static void APPOS_100msMainFunction(void);
static void APPOS_1000msMainFunction(void);


/*任务句柄列表*/
static AppOS_Task_t g_xTaskHandleList[APPOS_TASK_NUM];
/*信号量句柄列表*/
static AppOS_Sem_t  g_xSemHandleList[APPOS_SEM_NUM];
/*事件组任务列表*/
static AppOS_Event_t g_xEventHandleList[APPOS_EVENT_NUM];
/*消息队列句柄列表*/
static AppOS_Queue_t g_xQueueHandleList[APPOS_QUEUE_NUM];

static xAppOS_TaskTimerConfig_t  g_xTimerConfigTable[APPOS_TIMER_MAX_SIZE];

static uint32_t g_ulTimerTaskTick = 0;

static  xAppOS_TaskConfig_t g_xAppOS_TaskConfigTable[APPOS_TASK_NUM] = 
{
	
	   /* task             | name      | depth       | para | priority |  */ 
     {
        AppOS_PeriodTaskEntry, 
        "PeriodTask" , 
        APPOS_PERIOD_TASK_DEPTH, 
        AppOS_PeriodTaskHandler,
        APPOS_PERIOD_TASK_PRIO,
       (TaskHandle_t*  )&g_xTaskHandleList[APPOS_PERIOD_TASK]
    },
	
	 {
        AppOs_Mcu1Uart0SemTaskEntry, 
        "mcu1uart0SemTask" , 
        APPOS_MCU1UART0_SEM_TASK_DEPTH, 
        AppOs_Mcu1Uart0SemTaskHandle,
        APPOS_MCU1UART0_SEM_TASK_PRIO,
       (TaskHandle_t*  )&g_xTaskHandleList[APPOS_MCU1UART0_TASK]
    },
	 
	{
        AppOs_Mcu1Uart2SemTaskEntry, 
        "mcu1uart2SemTask" , 
        APPOS_MCU1UART2_SEM_TASK_DEPTH, 
        AppOs_Mcu1Uart2SemTaskHandle,
        APPOS_MCU1UART2_SEM_TASK_PRIO,
       (TaskHandle_t*  )&g_xTaskHandleList[APPOS_MCU1UART2_TASK]
    },
	{
        AppOs_Mcu2Uart0SemTaskEntry, 
        "mcu2uart0SemTask" , 
        APPOS_MCU2UART0_SEM_TASK_DEPTH, 
        AppOs_Mcu2Uart0SemTaskHandle,
        APPOS_MCU2UART0_SEM_TASK_PRIO,
       (TaskHandle_t*  )&g_xTaskHandleList[APPOS_MCU2UART0_TASK]
    },
	
};

/*******************************************************************************
|    Static local variables Declaration
|******************************************************************************/

/*******************************************************************************
|    Static Local Functions Declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Extern variables and functions declaration
|******************************************************************************/

/*******************************************************************************
|    Function Source Code
|******************************************************************************/

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void APPOS_1msMainFunction()
{

	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void APPOS_5msMainFunction()
{

}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void APPOS_10msMainFunction()
{
	if(SYSM_GetDevRole() == MCU_MASTER){
	
	} else {
		
		
	}
	AppOta_10MainFunction();
	//SYSM_ReadPara();
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void APPOS_50msMainFunction()
{
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void APPOS_100msMainFunction()
{
	
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void APPOS_1000msMainFunction()
{
    static int flag = 0;
	static uint8_t count = 0;
//	int ret = 0;
//	uint8_t appflagbuf[8] = DEV_APP_FLAG;
//	uint8_t bootjumpappbuff[8] = DEV_BOOT_JUMP_APP_FLAG;
	if(SYSM_GetDevRole() == MCU_MASTER){
		if(flag){
			Mcal1_SetGpioPin(MCAL1_GPIO_STIM_YLED_OP);
		} else {
			Mcal1_ResetGpioPin(MCAL1_GPIO_STIM_YLED_OP);
		}
		//UartCom_Mcu1Uart2SendData(0,3,0x40,&data,1);
	} else {
      //log_info("slave app is run");
	}		
   
	flag = !flag;
	
	if(count++>=10){
		count = 0;
	//	 if(SYSM_GetProgramRunPos()==1){
			 
			 //SYSM_BootJumpToApplication(MCAL_FLASH_APP_START_ADDR);
	//	 }
//		   taskENTER_CRITICAL();
//			ret = Mcal_FlashErase(DEV_APPBOOT_FLAG_ADDR,DEV_APPBOOT_FLAG_ADDR+DEV_FLASH_PAGE_SIZE-1);
//			if(ret == 1){
//				ret = Mcal_FlashWrite(DEV_APPBOOT_FLAG_ADDR,appflagbuf,4);
//			}
			
			/*写入升级完成标志*/
//			if(ret == 1){
//				ret = Mcal_FlashErase(DEV_APPBOOTJUMP_FLAG_ADDR,DEV_APPBOOTJUMP_FLAG_ADDR+DEV_FLASH_PAGE_SIZE-1);	
//			}
//			if(ret == 1){
//				ret = Mcal_FlashWrite(DEV_APPBOOTJUMP_FLAG_ADDR,bootjumpappbuff,4);
//			}
//		  log_info("will jump app flag[%d]",ret);
//		  SYSM_BootJumpToApplication(DEV_APP_START_ADDR);
	}
    log_info("will jump app[%d]",count);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void AppOS_PeriodTaskEntry(void *handler)
{
    TickType_t last_wake_time;
    const TickType_t period = pdMS_TO_TICKS(APPOS_PERIODTASK_TIMES);

    last_wake_time = xTaskGetTickCount();
	AppOS_PeriodTaskHandler_t pfun = NULL;
    while(1) {
        vTaskDelayUntil(&last_wake_time, period);
		g_ulTimerTaskTick++;
		pfun = (AppOS_PeriodTaskHandler_t)handler;
		if(pfun != NULL){
			pfun();
		}
		
    }
}
uint32_t Appos_SystemTick(void)
{
	return g_ulTimerTaskTick;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void AppOS_PeriodTaskHandler(void)
{
	uint8_t i = 0;
    xAppOS_TaskTimerConfig_t     *p = g_xTimerConfigTable;
    g_ulTimerTaskTick += APPOS_PERIOD_TIMER;
    for(i = 0;i < (uint8_t )APPOS_TIMER_MAX_SIZE ; i++) {
        if(p[i].config&APPOS_TIMER_CTRL_EN) {
            if(p[i].count > 0) {
                p[i].count--;
                if(0 == p[i].count) {
                    if (p[i].config&APPOS_TIMER_PERID_EN) {
                        p[i].count = p[i].count_bak;
                    } else {
                        p[i].count_bak = 0;
                        p[i].config = 0;
                    }
                    if(NULL != p[i].callback) {
                        p[i].callback();
                    }
                }
            }
        }
    }
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
BaseType_t AppOS_TaskCreate(xAppOS_TaskConfig_t *task)
                            
{
    return xTaskCreate(task->pxTaskCode,\
                             task->pcName,\
                             task->ulStackDepth,\
                             task->pvParameters,\
                             task->uxPriority,\
                             task->pxCreatedTask);
                            
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppOs_CreateOneTask(uint8_t taskidx)
{
	 AppOS_Task_t    task_handle = NULL;
	 task_handle = AppOs_GetTaskListHandle(taskidx);
	 xAppOS_TaskConfig_t pcfg = {0};
	if( task_handle == NULL){
		AppOS_GetTaskCreateTable(taskidx,&pcfg);
		if(AppOS_TaskCreate(&pcfg)==1){
			log_info(" creat [%s] task sucess",pcfg.pcName);
		} else {
			log_info(" creat [%s] task failed",pcfg.pcName);
		}
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppOS_TaskDelete(AppOS_Task_t task)
{
	vTaskDelete(task);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppOS_DeleteOneTask(uint8_t taskidx)
{
	if(AppOs_GetTaskListHandle(taskidx) != NULL){
		AppOS_TaskDelete(AppOs_GetTaskListHandle(taskidx));
		g_xTaskHandleList[taskidx] = NULL;
		log_info("delete[%s]task sucess",g_xAppOS_TaskConfigTable[taskidx].pcName);
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t AppOS_GetTaskCreateTable(uint8_t idx,xAppOS_TaskConfig_t* pTaskcfg)
{
	if(idx < APPOS_TASK_NUM){
		
		//pTaskcfg = &g_xAppOS_TaskConfigTable[idx];
		memcpy(pTaskcfg,&g_xAppOS_TaskConfigTable[idx],sizeof(xAppOS_TaskConfig_t));
		return 1;
	} 
	return 0;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppOs_TaskSuspend(AppOS_Task_t task)
{
    vTaskSuspend(task);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppOs_ResumeTask(AppOS_Task_t task,uint8_t intortask)
{
    if (intortask == 1) {
        xTaskResumeFromISR(task);
    } else {
        vTaskResume(task);
    }
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_TaskNotifyTask(AppOS_Base_t clear, int32_t time)
{
    return ulTaskNotifyTake(clear, time);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_TaskNotifyRelease(AppOS_Task_t task,uint8_t intortask)
{
    if (intortask == 1) {
        AppOS_Base_t switch_required = pdFALSE;
        vTaskNotifyGiveFromISR(task, &switch_required);
        portYIELD_FROM_ISR(switch_required);

        return pdPASS;
    } else {
        return xTaskNotifyGive(task);
    }
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Err_t AppOs_TaskNotifyWait(uint32_t *value, int32_t time)
{
    return xTaskNotifyWait(0x00000000, 0xFFFFFFFF, value, time);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Err_t AppOs_TaskNotify(AppOS_Task_t task, uint32_t value, eNotifyAction action,uint8_t intortask)
{
    AppOS_Err_t ret;

    if (intortask) {
        AppOS_Base_t switch_required = pdFALSE;
        ret = xTaskNotifyFromISR(task, value, action, &switch_required);
        portYIELD_FROM_ISR(switch_required);
    } else {
        ret = xTaskNotify(task, value, action);
    }

    return ret;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Err_t AppOs_TaskNotifyDeinit(AppOS_Task_t task)
{
    return xTaskNotifyStateClear(task);
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Err_t AppOs_GetSchedulerState(void)
{
    return xTaskGetSchedulerState();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Tick_t AppOs_GetTick(uint8_t intortask)
{
    if (intortask) {
        return xTaskGetTickCountFromISR();
    } else {
        return xTaskGetTickCount();
    }
}


/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static uint32_t AppOS_TaskAllCreate(void)
{
    uint32_t    ret_handle = 0;
    uint8_t     iterator = 0;

    for(iterator = 0 ; iterator < APPOS_TASK_NUM ;iterator++) {
       
		if(SYSM_GetDevRole() == MCU_MASTER){
			/*在主机程序从机的任务不创建*/
			if(iterator == APPOS_MCU2UART0_TASK){
				continue;
			}
		} else {
			/*在从机程序中主机的任务不创建*/
			if(iterator == APPOS_MCU1UART0_TASK || iterator == APPOS_MCU1UART2_TASK){
				continue;
			}
			
		}
       AppOS_TaskCreate((xAppOS_TaskConfig_t *)&g_xAppOS_TaskConfigTable[iterator]);

       if(g_xTaskHandleList[iterator] != NULL) {
            ret_handle |= (1<<iterator);
			log_info("AppOSCretateTask[%s][sucess]",g_xAppOS_TaskConfigTable[iterator].pcName);
			 } else {
				 log_error("AppOSCretateTask[%s][failed]",g_xAppOS_TaskConfigTable[iterator].pcName); 
			}
    }
    return ret_handle;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t  AppOS_SetStartTime(uint8_t timeid,uint8_t config,uint16_t count ,void (* callback)(void)) 
{
    uint8_t ret = 0;
    xAppOS_TaskTimerConfig_t     *p = g_xTimerConfigTable;


    if(timeid < APPOS_TIMER_MAX_SIZE){
        p[timeid].config            = 0;       /* stop/reset */
        /**************/
        p[timeid].config_bak        = config;       
        p[timeid].count             = count/APPOS_PERIOD_TIMER;
        p[timeid].count_bak         = count/APPOS_PERIOD_TIMER;
        
        p[timeid].callback           = callback;
        
        p[timeid].config = config;
        ret = 1;
    }

    return ret;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t  APPOS_SetTimerReset(uint8_t id) 
{
    uint8_t ret = 0;
    xAppOS_TaskTimerConfig_t     *p = g_xTimerConfigTable;

    if(id < APPOS_TIMER_MAX_SIZE) {
        p[id].config    = p[id].config_bak;
        p[id].count     = p[id].count_bak;
        ret = 1;
    }
    return ret;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void APPOS_TimerNullCB(void)
{
    return;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void APPOS_TimerConfigInit(void)
{
    uint8_t i = 0;
    xAppOS_TaskTimerConfig_t     *p = g_xTimerConfigTable;

    for(i = 0;i < (uint8_t)APPOS_TIMER_MAX_SIZE ; i++) {
        p[i].config     = 0;
        p[i].config_bak = 0;
        p[i].count      = 0;
        p[i].count_bak  = 0;
        p[i].callback   = APPOS_TimerNullCB;
    }
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint8_t  timer_set_stop(uint8_t id) 
{
    uint8_t ret = 0;
    xAppOS_TaskTimerConfig_t     *p = g_xTimerConfigTable;

    if(id < APPOS_TIMER_MAX_SIZE) {
        p[id].config    &= 0x7F;
        p[id].count     = 0;
        ret = 1;
    }
    return ret;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void APPOS_StartScheduler(void)
{
    vTaskStartScheduler();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void APPOS_StopScheduler(void)
{
    vTaskSuspendAll();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppOs_SchedulerUnlock(void)
{
	xTaskResumeAll();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Sem_t AppOs_CreateBinarySem(void)
{
	AppOS_Sem_t xBinarySem;
    xBinarySem =  xSemaphoreCreateBinary();
	return xBinarySem;
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Sem_t AppOs_CreateCountSem(uint32_t value)
{
    return xSemaphoreCreateCounting(AppOs_MaxDelayTime, value);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppOs_DestorySem(AppOS_Sem_t sem)
{
    vSemaphoreDelete(sem);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Err_t AppOs_ReleaseSem(AppOS_Sem_t sem,uint8_t intortask)
{
    AppOS_Err_t ret;
    if (intortask) {
        AppOS_Base_t switch_required = pdFALSE;
        ret = xSemaphoreGiveFromISR(sem, &switch_required);

        portYIELD_FROM_ISR(switch_required);
    } else {
        ret = xSemaphoreGive(sem);
    }
    return ret;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Err_t AppOs_TakeSem(AppOS_Sem_t sem,uint32_t time,uint8_t intortask)
{
    AppOS_Err_t ret;
    if (intortask) {
        AppOS_Base_t switch_required = pdFALSE;
        ret = xSemaphoreTakeFromISR(sem, &switch_required);
        portYIELD_FROM_ISR(switch_required);
    } else {
        ret = xSemaphoreTake(sem,time);
    }
    return ret;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Err_t AppOs_DeinitSem(AppOS_Sem_t sem)
{
    return xQueueReset(sem);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_GetCountSemValue(AppOS_Sem_t sem)
{
    return (uint32_t)uxSemaphoreGetCount(sem);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_CreateAllSem(void)
{
	uint32_t ulSemHandle = 0;
	
	if(SYSM_GetDevRole() == MCU_MASTER){
		
		g_xSemHandleList[APPOS_MCU1_UART0_SEM] = AppOs_CreateBinarySem();
		ulSemHandle |= 1 << APPOS_MCU1_UART0_SEM;
		if(g_xSemHandleList[APPOS_MCU1_UART0_SEM] != NULL){
			log_info("create_mcu1uart0_binary_sem[sucess]");
		} else {
			log_info("create_mcu1uart0_binary_sem[failed]");
		}
		//AppOs_ReleaseSem(AppOs_GetSemListHandle(APPOS_MCU1_UART0_SEM),0);
		
		g_xSemHandleList[APPOS_MCU1_UART2_SEM] = AppOs_CreateBinarySem();
		ulSemHandle |= 1 << APPOS_MCU1_UART2_SEM;
		if(g_xSemHandleList[APPOS_MCU1_UART2_SEM] != NULL){
			log_info("create_mcu1uart2_binary_sem[sucess]");
		} else {
			log_info("create_mcu1uart2_binary_sem[failed]");
		}
   } else{
	   	g_xSemHandleList[APPOS_MCU2_UART0_SEM] = AppOs_CreateBinarySem();
		ulSemHandle |= 1 << APPOS_MCU2_UART0_SEM;
		if(g_xSemHandleList[APPOS_MCU2_UART0_SEM] != NULL){
			log_info("create_mcu2uart0_binary_sem[sucess]");
		} else {
			log_info("create_mcu2uart0_binary_sem[failed]");
		}
	   
   }
   

	
	return ulSemHandle;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_CreateAllEvent(void)
{
	uint32_t ulEventHandle = 0;
	
	if(g_xEventHandleList[0] == NULL){
		g_xEventHandleList[0] = AppOs_CreateEvent();
		ulEventHandle |= 1 << 0;	
	} else {
		ulEventHandle |= 1 << 0;	
	}

	
	if(g_xEventHandleList[0] != NULL){
		log_info("create_led_event[sucess]");
	} else {
		log_info("create_led_event[failed]");
	}

	
	return ulEventHandle;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Sem_t AppOs_GetSemListHandle(uint8_t handle)
{
    AppOS_Sem_t    sem_handle = NULL;
    if(handle < APPOS_SEM_NUM) {
        sem_handle = g_xSemHandleList[handle];
    } 

    return sem_handle;
}


/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Event_t AppOs_GetEventListHandle(uint8_t handle)
{
    AppOS_Event_t    event_handle = NULL;
    if(handle < APPOS_EVENT_NUM) {
        event_handle = g_xEventHandleList[handle];
    } 
    return event_handle;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Task_t AppOs_GetTaskListHandle(uint8_t handle)
{
    AppOS_Task_t    task_handle = NULL;
    if(handle < APPOS_TASK_NUM) {
        task_handle = g_xTaskHandleList[handle];
    } 

    return task_handle;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void  AppOs_Mcu1Uart0SemTaskEntry (void *handler)
{
	AppOS_ModuleMsg_t xModuleMsg;
	AppOs_ModuleMsgEventHandle_t  pModuleFun = NULL;	
	while(1){
			pModuleFun = (AppOs_ModuleMsgEventHandle_t)handler;
			if(pModuleFun != NULL){	
				pModuleFun(&xModuleMsg,0);
			}  
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void  AppOs_Mcu1Uart2SemTaskEntry (void *handler)
{
	AppOS_ModuleMsg_t xModuleMsg;
	AppOs_ModuleMsgEventHandle_t  pModuleFun = NULL;	
	while(1){
			pModuleFun = (AppOs_ModuleMsgEventHandle_t)handler;
			if(pModuleFun != NULL){	
				pModuleFun(&xModuleMsg,0);
			}  
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void  AppOs_Mcu2Uart0SemTaskEntry (void *handler)
{
	AppOS_ModuleMsg_t xModuleMsg;
	AppOs_ModuleMsgEventHandle_t  pModuleFun = NULL;	
	while(1){
			pModuleFun = (AppOs_ModuleMsgEventHandle_t)handler;
			if(pModuleFun != NULL){	
				pModuleFun(&xModuleMsg,0);
			}  
	}
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
float AppOs_GetHeadMemoryReamainPercent(void)
{
	float percent = 0.0;
	percent = ( xPortGetFreeHeapSize());///(configTOTAL_HEAP_SIZE*1.0)*100;
	return percent;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void AppOs_Mcu1Uart0SemTaskHandle(AppOs_ModuleMsgEventHandle_t *msg,uint8_t event)
{
	AppUartCom_ParserMcu1Uart0DataTask(10);
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void AppOs_Mcu1Uart2SemTaskHandle(AppOs_ModuleMsgEventHandle_t *msg,uint8_t event)
{
	AppUartCom_ParserMcu1Uart2DataTask(10);
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
static void AppOs_Mcu2Uart0SemTaskHandle(AppOs_ModuleMsgEventHandle_t *msg,uint8_t event)
{
	AppUartCom_ParserMcu2Uart0DataTask(10);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Event_t AppOs_CreateEvent(void)
{
    return xEventGroupCreate();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_SendEvent(AppOS_Event_t event, uint32_t bits,uint8_t intortask)
{
    AppOS_Err_t ret;

    if (intortask) {
        AppOS_Base_t switch_required = pdFALSE;

        ret = xEventGroupSetBitsFromISR(event, bits, &switch_required);
        if (ret != pdFAIL) {
            portYIELD_FROM_ISR(switch_required);
        }
    } else {
        ret = xEventGroupSetBits(event, bits);
    }

    return ret;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_ChangeLedEventBits(uint32_t sendbits,uint32_t clearbits,uint8_t intortask)
{
	 AppOS_Err_t ret;

    if (intortask) {
        AppOS_Base_t switch_required = pdFALSE;

        ret = xEventGroupSetBitsFromISR(g_xEventHandleList[APPOS_LED_EVENT], sendbits, &switch_required);
        if (ret != pdFAIL) {
            portYIELD_FROM_ISR(switch_required);
        }
    } else {
        ret = xEventGroupSetBits(g_xEventHandleList[APPOS_LED_EVENT], sendbits);
		ret =  xEventGroupClearBits(g_xEventHandleList[APPOS_LED_EVENT],clearbits);
    }

    return ret;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_SendEventBits(uint8_t event, uint32_t bits,uint8_t intortask)
{
    AppOS_Err_t ret;
	
	if(event >= APPOS_EVENT_NUM){
		return 0;
	}
    if (intortask) {
        AppOS_Base_t switch_required = pdFALSE;

        ret = xEventGroupSetBitsFromISR(g_xEventHandleList[event], bits, &switch_required);
        if (ret != pdFAIL) {
            portYIELD_FROM_ISR(switch_required);
        }
    } else {
        ret = xEventGroupSetBits(g_xEventHandleList[event], bits);

    }

    return ret;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/

uint32_t AppOs_WaitEvent(AppOS_Event_t event, uint32_t bits,uint8_t clearonexit, AppOS_Base_t wait_mode, uint32_t time)
{
    return xEventGroupWaitBits(event, bits, clearonexit, wait_mode, time);
}

/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_ClearEvent(AppOS_Event_t event, uint32_t bits)
{
	return xEventGroupClearBits(event,bits);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_ClearEventBits(uint8_t event, uint32_t bits)
{
	if(event >= APPOS_EVENT_NUM){
		return 0;
	}
	return xEventGroupClearBits(g_xEventHandleList[event],bits);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_SyncEvent(AppOS_Event_t event, uint32_t set_bit, uint32_t bits, uint32_t time)
{
    return xEventGroupSync(event, set_bit, bits, time);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Mutex_t AppOs_CreateMutex(void)
{
    return xSemaphoreCreateMutex();
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Queue_t AppOs_CreateQueue(uint32_t queue_size, uint32_t msg_size)
{
    return xQueueCreate(queue_size, msg_size);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void AppOs_DeleteQueue(AppOS_Queue_t queue)
{
     vQueueDelete(queue);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Err_t AppOS_SendDataToQueue(AppOS_Queue_t queue, void *msg, AppOS_Tick_t tick,uint8_t intortask)
{
    AppOS_Err_t ret;

	if (intortask) {
		AppOS_Base_t switch_required = pdFALSE;
		ret = xQueueSendFromISR(queue, msg, &switch_required);
		portYIELD_FROM_ISR(switch_required); 
	} else {
		ret = xQueueSend(queue, msg, tick);
	}
    return ret;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Err_t AppOS_RecvDataFormQueue(AppOS_Queue_t queue, void *msg, int32_t time,uint8_t intortask)
{
    AppOS_Err_t ret;

    if (intortask) {
        AppOS_Base_t switch_required = pdFALSE;
        ret = xQueueReceiveFromISR(queue, msg, &switch_required);
        portYIELD_FROM_ISR(switch_required);
    } else {
        ret = xQueueReceive(queue, msg, time);
    }

    return ret;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Err_t AppOS_Deinit(AppOS_Queue_t queue)
{
    return xQueueReset(queue);
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Queue_t AppOS_GetQueueHandle(uint8_t handle)
{
    AppOS_Queue_t    q_handle = NULL;
    if(handle < APPOS_QUEUE_NUM) {
        q_handle = g_xQueueHandleList[handle];
    }  
    return q_handle;
}



/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
uint32_t AppOs_CreateAllQueue(void)
{
	uint32_t    ret_handle = 0;
//	for(int iterator = 0; iterator < APPOS_QUEUE_NUM;iterator++){
//		g_xQueueHandleList[iterator] = AppOs_CreateQueue(g_xQueueParaCfgTable[iterator].queue_size,g_xQueueParaCfgTable[iterator].msg_size);
//		if(g_xQueueHandleList[iterator] != NULL){
//			 log_info("create [%d] queue sucess ",iterator);
//			 ret_handle |= 1<<iterator;
//		} else {
//			log_info("create [%d] queue failed ",iterator);
//		}
//	}
	return ret_handle;
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
AppOS_Err_t AppOS_SendMsgToQueue(uint8_t qhand,uint32_t event,uint8_t moudle,uint8_t id,uint8_t* data,AppOS_Tick_t tick,uint8_t intortask)
{
	 AppOS_Err_t ret;
	 AppOS_ModuleMsg_t msg;
	
	  msg.module = 0;
	  msg.id = 0;
	  msg.data = data;
	 log_info("msg.data:%p",msg.data);
	 ret = AppOS_SendDataToQueue(g_xQueueHandleList[qhand], &msg,  tick, intortask);
	 return ret;
	
}
/*******************************************************************************
Name            : 
Parameters(in)  : 
Parameters(out) : 
Return value    : 
Description     : 
Call By         : 
|******************************************************************************/
void APPOS_AllTaskStart(void)
{
	APPOS_TimerConfigInit();
	
	
	AppOs_CreateAllSem();
	
	AppOS_TaskAllCreate();

		
	AppOS_SetStartTime(0,APPOS_TIMER_CTRL_EN | APPOS_TIMER_PERID_EN,1,APPOS_1msMainFunction);
	AppOS_SetStartTime(1,APPOS_TIMER_CTRL_EN | APPOS_TIMER_PERID_EN,5,APPOS_5msMainFunction);
	AppOS_SetStartTime(2,APPOS_TIMER_CTRL_EN | APPOS_TIMER_PERID_EN,10,APPOS_10msMainFunction);
	AppOS_SetStartTime(3,APPOS_TIMER_CTRL_EN | APPOS_TIMER_PERID_EN,50,APPOS_50msMainFunction);
	AppOS_SetStartTime(4,APPOS_TIMER_CTRL_EN | APPOS_TIMER_PERID_EN,100,APPOS_100msMainFunction);
	AppOS_SetStartTime(5,APPOS_TIMER_CTRL_EN | APPOS_TIMER_PERID_EN,1000,APPOS_1000msMainFunction);
	
	APPOS_StartScheduler();
}






