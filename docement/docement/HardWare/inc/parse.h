#ifndef _PARSE_H
#define _PARSE_H


#include "gd32f30x.h"
#include "cmsis_os.h"
#include "device.h"
#include "magnetism.h"

extern osMessageQueueId_t Buzzer_QueneHandle;
extern osSemaphoreId_t Comm_SemaphoresHandle;

#define CMD_FRAME_DOWNSTRAEM_HEADER_1	0XAA
#define CMD_FRAME_DOWNSTRAEM_HEADER_2	0XA5

#define CMD_FRAME_UPSTRAEM_HEADER_1		0XBB
#define CMD_FRAME_UPSTRAEM_HEADER_2		0XA5



void Data_Frame_Parse(uint8_t *buf);
void Debug_Data_Frame_Parse( uint8_t *buf );

void Report_Simple_Ack( uint8_t module_index ,uint8_t function_code);
void Report_Firmwar_Version( device_s *dev);
void Report_Device_State(device_s *dev,mag_block_s *mag);
void Report_Eeprom_Data(uint8_t block_num,uint8_t *data);

#endif



