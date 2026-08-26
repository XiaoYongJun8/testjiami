#ifndef _DEVICE_H
#define _DEVICE_H


#include "gd32f30x.h"


#define WORK_STATE_IDLE			0		/*设备为空闲状态*/
#define WORK_STATE_RUN			1		/*设备为工作状态*/

#define DEVICE_MODULE_INDEX		2		/*模块索引*/

typedef struct
{
	uint8_t		iap_flag;						/*IAP升级标志位*/
	uint8_t		software_version;				/*软件版本号*/
	uint32_t	sum_check;						/*固件接收完毕后，累加校验和*/
	uint32_t	bin_total_bytes;				/*固件总字节数*/
}bootloader_iap_s;

#define IAP_NONEED_UPDATE			0XFF			/*无需升级，因为FLASH默认为0XFF，所以直接定义为0XFF*/
#define IAP_WAIT_COPY				0XFE			/*BIN文件已下载、校验完成,需要更新BIN*/
#define IAP_COPY_END				0XFD			/*IAP已在BOOTLOADER里复制完毕*/


typedef struct
{
	int16_t 	temperature[4];						/*四个NTC温度值,单位℃*/
	uint8_t     person_exist;						/*人是否在位状态*/
	uint8_t 	work_state;							/*工作状态,空闲中或者工作中*/
	uint8_t		boot_version;						/*BootLoader版本号*/
	uint8_t     app_master_version;					/*APP主版本号*/
	uint8_t		app_slave_version;					/*APP次版本号*/
	uint16_t 	vo;									/*电压值*/
	uint16_t	vcap;								/*电压值*/
}device_s;

extern device_s device_p;
extern bootloader_iap_s bootloader_iap;

void Device_Driver_Init(void);
void Device_Para_Init(void);


#endif


