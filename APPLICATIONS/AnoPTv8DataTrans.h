#ifndef __ANOPTV8DATATRANS_H
#define __ANOPTV8DATATRANS_H
#include "AnoPTv8.h"

//#define ANOPTV8_MYDEVID		(0x03)
//#define ANOPTV8DEVID_ALL	(0xFF)

//#define ANOPTV8_PAR_MAXCOUNT	100
//#define ANOPTV8_CMD_MAXCOUNT	30

//#define ANOPTV8_FRAME_HEAD			  0xAB
//#define ANOPTV8_FRAME_HEADLEN 		6
//#define ANOPTV8_FRAME_MAXDATALEN	300
//#define ANOPTV8_FRAME_MAXDATALEN	300


//数据拆分宏定义，在发送大于1字节的数据类型时，比如int16、float等，需要把数据拆分成单独字节进行发送
#define BYTE0(dwTemp)       ( *( (char *)(&dwTemp)		) )
#define BYTE1(dwTemp)       ( *( (char *)(&dwTemp) + 1) )
#define BYTE2(dwTemp)       ( *( (char *)(&dwTemp) + 2) )
#define BYTE3(dwTemp)       ( *( (char *)(&dwTemp) + 3) )
	

//typedef struct
//{
//	u8 msg_id;
//  u8 msg_data;
//  u8 send_check;
//  u8 send_version;
//  u8 send_status;
//  u8 send_sensor1;
//  u8 send_sensor2;
//  u8 send_pid1;
//  u8 send_pid2;
//  u8 send_pid3;
//  u8 send_pid4;
//  u8 send_pid5;
//  u8 send_pid6;
//  u8 send_rcdata;
//  u8 send_offset;
//  u8 send_motopwm;
//  u8 send_power;
//  u8 send_user;
//  u8 send_speed;
//  u8 send_location;
//	u8 send_userdata_1;
//	u8 send_userdata_2;
//	u8 send_userdata_3;
//	u8 send_userdata_4;
//	u8 send_userdata_5;
//	u8 send_userdata_6;
//	u8 send_string;
//}_dt_flag_t;


void VOFA_DT_Data_Exchange(void);
void VOFA_DT_Send(void);
void VOFA_DT_Send_Data(u8 *dataToSend , u8 length);

void VOFA_DT_Data_Receive_Prepare(u8 data);
void VOFA_DT_Data_Receive_Anl(u8 *data_buf,u8 num);


float randIntNum(int min, int max);
float randFloatNum(float min, float max);
#endif
