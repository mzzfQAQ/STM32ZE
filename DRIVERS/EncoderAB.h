#ifndef _ENCODERAB_H
#define _ENCODERAB_H
#include "AnoPTv8.h"



enum Motor_Index
{
	WHEEL_AL = 0,
	WHEEL_BR,
	WHEEL_CX,
	WHEEL_DX,
	WHEEL_EX,
	WHEEL_FX,
};


typedef struct
{
	float EncoderVal;
	float EncoderVal_last;
	float EncoderOverflowCount;
	float CurrSpeed;
	float CurrPosition;
}_Encoder_t;


void MotorEncoder_Init(void);


void Read_Encoder(TIM_TypeDef* TIMx, _Encoder_t* Encoder);

extern _Encoder_t WheelEncoder[2];

#endif
