#ifndef __ANOPTV8_H__
#define __ANOPTV8_H__
/***********************************************************************/
#include "stm32f10x.h"
#include "time.h"
#include "stdio.h"	
#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "math.h"
#include "stdlib.h"
/***********************************************************************/
#include "usart.h"
#include "scheduler.h"
#include "systime.h"
#include "led.h"
#include "sys.h"
#include "led.h"
#include "TB6612.h"
#include "DIRIO.h"
#include "EncoderAB.h"
#include "control.h"
#include "mymath.h"
/***********************************************************************/
#include "AnoPTv8DataTrans.h"
/***********************************************************************/



//================系统===================
#define MAXMOTORS 		(4)		

#define GET_TIME_NUM 	(7)		//设置获取时间的数组数量

#define MAX_WHEEL_VELOCITY  3200
#define PULSE_CIRCLE_CNT    60000

//=======================================
/***************中断优先级******************/
#define NVIC_GROUP NVIC_PriorityGroup_3		//中断分组选择
#define NVIC_PWMIN_P			1		            //接收机采集
#define NVIC_PWMIN_S			1
/***********************************************/


extern u8 Init_Finish;


#endif

