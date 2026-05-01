/******************** (C) COPYRIGHT 2014 ANO Tech ********************************
 * 作者  ：NEFU 机器人工程专业 Dr.齐佳明
 * 文件  ：scheduler.c
 * 描述  ：任务调度
 * 技术  ：QQ546163199
**********************************************************************************/
#include "scheduler.h"

_loop_t loop;
float tic, toc;


void Loop_check()  //TIME INTTERRUPT
{
	loop.cnt_1ms++;      //u16
	loop.cnt_2ms++;
	loop.cnt_5ms++;
	loop.cnt_10ms++;
	loop.cnt_20ms++;
	loop.cnt_50ms++;

	if( loop.check_flag == 1)
	{
		loop.err_flag ++;     //每累加一次，证明代码在预定周期内没有跑完。
	}
	else
	{	
		loop.check_flag = 1;	//该标志位在循环的最后被清零
	}
}


/* 1ms 周期任务 */
//数传通信定时调用
float loop_1ms_time;
void Duty_1ms()
{
	loop_1ms_time = Get_Cycle_T(0)/1000000.0f; 	
	
	tic = GetSysTime_us()/1000000.0f;
		
	VOFA_DT_Data_Exchange();												
		
	toc =  GetSysTime_us()/1000000.0f;
	
}



/* 2ms 周期任务 */
//debug基本维持在2ms左右
float loop_2ms_time; 
void Duty_2ms()
{                        
	loop_2ms_time = Get_Cycle_T(1)/1000000.0f; 						//获取内环准确的执行周期
	
	tic = GetSysTime_us()/1000000.0f;			  
	
	toc =  GetSysTime_us()/1000000.0f;
}


/* 5ms 周期任务 */
//debug基本维持在5ms左右
float loop_5ms_time;

float TargetPosition_WHEEL_AL = 1;
float TargetPosition_WHEEL_BR = 1;
float TargetVelocity = 666;

void Duty_5ms()
{                       
	loop_5ms_time = Get_Cycle_T(2)/1000000.0f;					  //获取外环准确的执行周期
	
	tic = GetSysTime_us()/1000000.0f;			  
	
	//针对电机的测速和定位，分别是左轮和右轮
	//速度是 脉冲数/5ms
	//位置是 直接用脉冲数计算累加和得到的
	Read_Encoder(TIM3, &WheelEncoder[WHEEL_AL]);
	Read_Encoder(TIM4, &WheelEncoder[WHEEL_BR]);
//		
//	PositionLoop_Position(loop_5ms_time, TargetPosition, (float)(WheelEncoder[WHEEL_AL].CurrPosition));
//	motor_out[WHEEL_AL] = (int)ctrl_1.output * (1);
//	VelocityLoop_Increment(loop_5ms_time, TargetVelocity, (float)(WheelEncoder[WHEEL_AL].CurrSpeed));
//	motor_out[WHEEL_AL] = (int)ctrl_2.output * (1);
//	motor_out[WHEEL_BR] = (int)ctrl_2.output * (0);
//	
//	
//	PositionLoop_Increment(loop_5ms_time, TargetPosition, (float)(WheelEncoder[WHEEL_AL].CurrPosition));
//	motor_out[WHEEL_AL] = (int)ctrl_1.output * (1);
	
//	VelocityLoop_Position(loop_5ms_time, TargetVelocity, (float)(WheelEncoder[WHEEL_AL].CurrSpeed));
//	motor_out[WHEEL_AL] = (int)ctrl_2.output * (1);
//	motor_out[WHEEL_BR] = (int)ctrl_2.output * (0);
//	VelocityLoop_Increment(loop_5ms_time, TargetVelocity, (float)(WheelEncoder[WHEEL_AL].CurrSpeed));

//	VelocityLoop_Position(loop_5ms_time, LIMIT(ctrl_1.output, -300.0f, 500.0f), (float)(WheelEncoder[WHEEL_AL].CurrSpeed));
//	VelocityLoop_Increment(loop_5ms_time, LIMIT(ctrl_1.output, -300.0f, 500.0f), (float)(WheelEncoder[WHEEL_AL].CurrSpeed));

	//最终实现小车两个轮的PWM配置
//	motor_out[WHEEL_AL] = (int)ctrl_2.output * (1);
//	motor_out[WHEEL_BR] = (int)ctrl_2.output * (0);


/*
内环增量式速度环，外环位置式位置环
*/
    PositionLoop_Position(loop_5ms_time, TargetPosition_WHEEL_AL, (float)(WheelEncoder[WHEEL_AL].CurrPosition), WHEEL_AL);
	VelocityLoop_Increment(loop_5ms_time, LIMIT(ctrl_1[WHEEL_AL].output,-200.0f,200.0f), (float)(WheelEncoder[WHEEL_AL].CurrSpeed),WHEEL_AL);
	motor_out[WHEEL_AL] = (int)ctrl_2[WHEEL_AL].output * (1);
	
	PositionLoop_Position(loop_5ms_time, TargetPosition_WHEEL_BR, (float)(WheelEncoder[WHEEL_BR].CurrPosition),WHEEL_BR);
	VelocityLoop_Increment(loop_5ms_time, LIMIT(ctrl_1[WHEEL_BR].output,-800.0f,800.0f), (float)(WheelEncoder[WHEEL_BR].CurrSpeed),WHEEL_BR);
	motor_out[WHEEL_BR] = (int)ctrl_2[WHEEL_BR].output * (1);

		
	SetPwm(motor_out, (int)(-7199), (int)7199);

	toc =  GetSysTime_us()/1000000.0f;
}



/* 10ms 周期任务 */
float loop_10ms_time;
void Duty_10ms()
{
	loop_10ms_time = Get_Cycle_T(3)/1000000.0f;
	
	tic = GetSysTime_us()/1000000.0f;			  
	
	toc =  GetSysTime_us()/1000000.0f;
}



/* 20ms 周期任务 */
float loop_20ms_time;
void Duty_20ms()
{			
	loop_20ms_time = Get_Cycle_T(4)/1000000.0f;
	
	tic = GetSysTime_us()/1000000.0f;
	
	toc =  GetSysTime_us()/1000000.0f;
}



/* 50ms 周期任务 */
float loop_50ms_time;
void Duty_50ms()
{
	loop_50ms_time = Get_Cycle_T(5)/1000000.0f; 	
	
	tic = GetSysTime_us()/1000000.0f;		
		
	LED_SystemRun();
		
	toc =  GetSysTime_us()/1000000.0f;
}



/* Minimal task period is 1ms, and the operation time of each sub-task should be less than 1ms  */
void Duty_Loop()   					  
{
	if( loop.check_flag == 1 )
	{
		/* 1ms period task */
		if( loop.cnt_1ms >= 1)
		{
			loop.cnt_1ms = 0;
			Duty_1ms();							
		}
		
		/* 2ms period task */
		if( loop.cnt_2ms >= 2 )
		{
			loop.cnt_2ms = 0;
			Duty_2ms();						 
		}
		
		/* 1ms period task */
		if( loop.cnt_5ms >= 5 )
		{
			loop.cnt_5ms = 0;
			Duty_5ms();						  
		}
		
		/* 1ms period task */
		if( loop.cnt_10ms >= 10 )
		{
			loop.cnt_10ms = 0;
			Duty_10ms();					  
		}
		
		/* 1ms period task */
		if( loop.cnt_20ms >= 20 )
		{
			loop.cnt_20ms = 0;
			Duty_20ms();					  
		}
		
		/* 1ms period task */
		if( loop.cnt_50ms >= 50 )
		{
			loop.cnt_50ms = 0;
			Duty_50ms();					  
		}
		
		/* 循环运行完毕标志 */
		loop.check_flag = 0;		  
	}
}

