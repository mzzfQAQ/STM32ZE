#include "AnoPTv8.h"

 
/************************************************
 东北林业大学 2022级机器人工程专业 嵌入式开发课程 
 TIMERLOOPTASK 示例代码
 技术支持：q546163199@163.com
 作者：东北林业大学 机器人工程专业 Dr. Jiaming Qi
 适配芯片：STM32F103ZET6
 适配上位机：匿名助手 V1.1.0
************************************************/

u8 Init_Finish = 0;


int main(void)
{	
	/* 中断优先级组别设置 */
	NVIC_PriorityGroupConfig(NVIC_GROUP);		
	
	/* 滴答时钟 */
	SysTick_Configuration(); 								
	
	/* LED功能初始化 */
	LED_Init();					
	
	Direction_IO_Init();
	
	TB6612_Init(1 - 1, 7200 - 1);
	
	MotorEncoder_Init();
	
	/* 串口1初始化，用于无线传输 */
	USART1_Init(500000);
	
	/* 延时 */
	Delay_ms(100);
			
	/* 系统计数周期初始化 */
	Cycle_Time_Init();											
	
//	PIDParamsInit();
		
	/* 所有初始化完成后，Init_finish为1 */
	Init_Finish = 1;
	/*左轮串级位置速度环
	*/
	ctrl_1[WHEEL_AL].kp = 0.32100001f;
	ctrl_1[WHEEL_AL].ki = 0.000f;
	ctrl_1[WHEEL_AL].kd = 0.000f;
	
	ctrl_2[WHEEL_AL].kp = 10.00f;
	ctrl_2[WHEEL_AL].ki = 0.000f;
	ctrl_2[WHEEL_AL].kd = 0.000f;
	
	/*右轮串级位置速度环
	*/
	ctrl_1[WHEEL_BR].kp = 0.32100001f;
	ctrl_1[WHEEL_BR].ki = 0.000f;
	ctrl_1[WHEEL_BR].kd = 0.000f;
	
	ctrl_2[WHEEL_BR].kp = 10.00f;
	ctrl_2[WHEEL_BR].ki = 0.000f;
	ctrl_2[WHEEL_BR].kd = 0.000f;
	
	
	

	while(1)
	{
		Duty_Loop();			
	}
}
