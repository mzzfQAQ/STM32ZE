#include "TB6612.h"

void TB6612_Init(u32 psc, u32 arr)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);	
 	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);  
		
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1|GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	TIM_TimeBaseStructure.TIM_Prescaler = psc; 
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; 
	TIM_TimeBaseStructure.TIM_Period = arr; 
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; 
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure); 
	
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; 
 	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; 
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; 
	TIM_OCInitStructure.TIM_Pulse = PWM_DEAD_DUTY;
	TIM_OC2Init(TIM2, &TIM_OCInitStructure);  
	TIM_OC2PreloadConfig(TIM2, TIM_OCPreload_Enable);  
	
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; 
 	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; 
	TIM_OCInitStructure.TIM_Pulse = PWM_DEAD_DUTY;
	TIM_OC3Init(TIM2, &TIM_OCInitStructure); 
	TIM_OC3PreloadConfig(TIM2, TIM_OCPreload_Enable); 
	
  TIM_ARRPreloadConfig(TIM2, ENABLE);
	TIM_Cmd(TIM2, ENABLE);  
}


void SetPwm(s16 pwm[MAXMOTORS],s16 min,s16 max)
{
	//设置PWM的缓冲数组
	s16 pwm_tem[MAXMOTORS];
	s16 pwm_cal;
	
	//对每个车轮的PWM进行限幅操作
	pwm_tem[WHEEL_AL] = pwm[WHEEL_AL];
	pwm_tem[WHEEL_AL] = LIMIT(pwm_tem[WHEEL_AL], min, max);
	
	pwm_tem[WHEEL_BR] = pwm[WHEEL_BR];
	pwm_tem[WHEEL_BR] = LIMIT(pwm_tem[WHEEL_BR], min, max);
	
	//左轮PWM配置
	if(pwm_tem[WHEEL_AL] >= 0)
	{
		WHEEL_AL_AIN1 = 1;
		WHEEL_AL_AIN2 = 0;		
		pwm_cal = PWM_CTRL_RADIO * pwm_tem[WHEEL_AL] + PWM_DEAD_DUTY;
	}
	else if(pwm_tem[WHEEL_AL] < 0)
	{
		WHEEL_AL_AIN1 = 0;
		WHEEL_AL_AIN2 = 1;
		pwm_cal = (PWM_CTRL_RADIO * pwm_tem[WHEEL_AL] - PWM_DEAD_DUTY) * (-1);
	}
	TIM_SetCompare2(TIM2, pwm_cal);
	
	
	
	//右轮PWM配置
	if(pwm_tem[WHEEL_BR] >= 0)
	{
		WHEEL_BR_BIN1 = 1;
		WHEEL_BR_BIN2 = 0;
		pwm_cal = PWM_CTRL_RADIO * pwm_tem[WHEEL_BR] + PWM_DEAD_DUTY;
	}
	else if(pwm_tem[WHEEL_BR] < 0)
	{
		WHEEL_BR_BIN1 = 0;
		WHEEL_BR_BIN2 = 1;
		pwm_cal = (PWM_CTRL_RADIO * pwm_tem[WHEEL_BR] - PWM_DEAD_DUTY) * (-1);
	}
	TIM_SetCompare3(TIM2, pwm_cal);
}

