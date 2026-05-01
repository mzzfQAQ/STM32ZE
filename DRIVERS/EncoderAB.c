#include "EncoderAB.h"



_Encoder_t WheelEncoder[2];


void MotorEncoder_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_ICInitTypeDef TIM_ICInitStructure;
		
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3 | RCC_APB1Periph_TIM4, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE); 
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	TIM_TimeBaseStructure.TIM_Period = 0xFFFF;
	TIM_TimeBaseStructure.TIM_Prescaler = 0;
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
	
	TIM_EncoderInterfaceConfig(TIM3, TIM_EncoderMode_TI12, TIM_ICPolarity_Falling, TIM_ICPolarity_Rising);
	TIM_ICStructInit(&TIM_ICInitStructure);
	
	TIM_ICInitStructure.TIM_ICFilter = 10; 
	TIM_ICInit(TIM3, &TIM_ICInitStructure); 
	
	NVIC_InitTypeDef NVIC_InitStructure;
  NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);

	TIM_ClearFlag(TIM3, TIM_FLAG_Update);
	TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);
	TIM_SetCounter(TIM3,0);
	TIM_Cmd(TIM3, ENABLE); 
	
	/*------------------------------------------------------------------------------*/
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	TIM_TimeBaseStructure.TIM_Period = 0xFFFF;
	TIM_TimeBaseStructure.TIM_Prescaler = 0;
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);
	
	TIM_EncoderInterfaceConfig(TIM4, TIM_EncoderMode_TI12, TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
	TIM_ICStructInit(&TIM_ICInitStructure);
	
	TIM_ICInitStructure.TIM_ICFilter = 10; 
	TIM_ICInit(TIM4, &TIM_ICInitStructure); 
	
	TIM_ClearFlag(TIM4, TIM_FLAG_Update);
	TIM_ITConfig(TIM4, TIM_IT_Update, ENABLE);
	TIM_SetCounter(TIM4,0);
	TIM_Cmd(TIM4, ENABLE); 
}

void TIM3_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM3,TIM_IT_Update) == SET)
	{
		WheelEncoder[WHEEL_AL].EncoderOverflowCount++;
	}
	TIM_ClearITPendingBit(TIM3,TIM_IT_Update);
}


void Read_Encoder(TIM_TypeDef* TIMx, _Encoder_t* Encoder)
{
	//读取定时器的计数寄存器的原始数值	
	Encoder->EncoderVal = TIMx->CNT; // 0 - 65535
	
	/* 方式一：电机测速 */
	if(Encoder->EncoderVal> 0x7FFF)
		Encoder->CurrSpeed = (Encoder->EncoderVal - 0xFFFF);  //将定义的计数值的计数范围强制转换到 (-65536 / 2) 到 (+65536 / 2)
	else
		Encoder->CurrSpeed = Encoder->EncoderVal;

	TIMx->CNT = 0x0000;  //脉冲计数器清零，为了下一周期的脉冲数测量做准备


	/* 方式二：电机测速 */
//	if(Encoder->EncoderVal> 0xEFFF)
//		Encoder->CurrSpeed = (Encoder->EncoderVal - 0xFFFF);  //将定义的计数值的计数范围强制转换到 (-4096) 到 (61439)
//	else
//		Encoder->CurrSpeed = Encoder->EncoderVal;	
//	
//	TIMx->CNT = 0x0000;  //脉冲计数器清零，为了下一周期的脉冲数测量做准备
	
	
	/* 方式三：电机测速 */
//	if((TIMx->CR1 & 0x0010) == 0x0000)
//		Encoder->CurrSpeed = Encoder->EncoderOverflowCount * TIMx->ARR + (Encoder->EncoderVal - Encoder->EncoderVal_last);
//	else
//		Encoder->CurrSpeed = (Encoder->EncoderOverflowCount * TIMx->ARR - (Encoder->EncoderVal - Encoder->EncoderVal_last)) * (-1);	
//	
//	Encoder->EncoderOverflowCount = 0.0f;
//	Encoder->EncoderVal_last = Encoder->EncoderVal;
  
	//编码器读数的积分就得到了位置
	Encoder->CurrPosition += Encoder->CurrSpeed;
}

