#include "led.h"


void LED_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
 	
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB|RCC_APB2Periph_GPIOE, ENABLE);	 //使能PB,PE端口时钟
	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;				 		                         //LED0-->PB.5 端口配置
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		                         //推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		                         //IO口速度为50MHz
  GPIO_Init(GPIOB, &GPIO_InitStructure);					                             //根据设定参数初始化GPIOB.5
  GPIO_SetBits(GPIOB,GPIO_Pin_5);						                                   //PB.5 输出高

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;	    		                           //LED1-->PE.5 端口配置, 推挽输出
  GPIO_Init(GPIOE, &GPIO_InitStructure);	  				                           //推挽输出 ，IO口速度为50MHz
  GPIO_SetBits(GPIOE,GPIO_Pin_5); 						                                 //PE.5 输出高 
	
	GPIO_WriteBit(GPIOB, GPIO_Pin_5, Bit_SET);
	GPIO_WriteBit(GPIOE, GPIO_Pin_5, Bit_RESET);
}
 


void LED_SystemRun(void)
{
	// 利用按位异或进行LED翻转
	// 如果两个相应的二进制位相同,则结果为0
	// 如果两个相应的二进制位不同,则结果为1
	GPIOB->ODR ^= (1<<5);
	GPIOE->ODR ^= (1<<5);
}
