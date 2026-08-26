#ifndef _IAP_H
#define _IAP_H


#include "gd32f30x.h"
#include "cmsis_os.h"
#include "device.h"


#define IAP_FRAME_DOWNSTRAEM_HEADER_1	0XAA
#define IAP_FRAME_DOWNSTRAEM_HEADER_2	0XA5

#define IAP_FRAME_UPSTRAEM_HEADER_1		0XBB
#define IAP_FRAME_UPSTRAEM_HEADER_2		0XA5


#define IAP_TOKEN			0X5AA55AA5		/*升级BIN头部的固定数据*/

typedef struct
{
	uint32_t token;							/*升级包握手的TOKEN*/
	uint32_t random_seed ;					/*生成的随机数，IAP升级时互相校验身份用*/ 
	uint32_t sum_check;						/*固件接收完毕后，累加校验和*/
	uint32_t bin_total_bytes;				/*固件总字节数*/
	uint32_t bin_received_bytes;			/*已收到的升级包字节数*/
	uint32_t flash_address_offset;			/*烧录固件的偏移地址，单帧固件包含128个有效字节，每次累加128*/
	uint16_t block_num;						/*固件升级过程中数据包的序列号*/
	uint8_t	 need_report_sucess;			/*需要上报升级成功*/
} iap_para;


extern iap_para iap_p;

/*IAP升级指令*/
typedef enum 
{
	IAP_READ_FW_VERSION=0x00,			/*读取固件版本信息指令*/
	IAP_MACHINE_RESET=0x01,				/*设备复位*/
	IAP_HANDSHAKE=0x02,					/*握手*/
	IAP_APP_TO_BOOT=0x03,				/*APP 层跳转 Boot 层指令*/
	IAP_REQUEST_SEED_DECODE=0x04,		/*解密指令---PC 向 MCU 索要种子数据指令*/
	IAP_SEND_SEED_DECODE=0x05,			/*解密指令---PC 向 MCU 发送解密秘钥*/
	IAP_ERASE=0x06,						/*擦除 FLASH 指令*/
	IAP_ACK_WAIT=0x0A,					/*在线升级反馈等待时间指令*/
	IAP_FM_PACKET=0x10,					/*发送需要升级的数据传输指令*/
	IAP_FM_COMPLETE=0x11,				/*发送数据完成指令*/
	IAP_BOOT_TO_APP=0x12,				/*跳转 APP 指令*/
	IAP_DATA_ERR=0x20,					/*接收数据有误*/
	IAP_READ_FW_VERSION_ACK=0x21,		/*读取固件版本信息指令*/
	IAP_UPDATE_MODULE=0x22,				/*发送选择升级的模块指令*/	
	IAP_START_ADDRESS=0x23,				/*发送升级模块的起始地址指令*/
	IAP_TOTAL_BYTES=0x24,				/*发送升级模块的程序字节数指令*/
} iap_cmd;


void IAP_Init(void);
void Iap_Frame_Parse(uint8_t *buf,iap_para *iap,bootloader_iap_s *bootloader);
void Report_Shake_Result(uint8_t result);
void Report_Decode_Seed(uint32_t seed);
void Report_Decode_Result(uint8_t result);
void Report_Erase_Result(uint8_t result);
void Report_RecData_Response(uint16_t block_num,uint8_t result);
void Report_Sum_Check_Result(uint8_t result);
void Report_Iap_Sucess(void);

#endif


