#ifndef _CONTROL_H
#define _CONTROL_H
#include "TB6612.h"
#include "AnoPTv8.h"

//#define Middle_angle (-1.23467f)


typedef struct 
{
	float targetVal;
	float actualVal;
	
	float kp;
	float ki;
	float kd;
	
	float err;        // k instant
	float err_last;   // k-1 instant
	float err_prev;   // k-2 instant
	
	float err_i;
	float err_d;
	
	float output;
}_PID_t;


float FirstOrderLPFCoff(float fc, float T);


void VelocityLoop_Position(float T, float targetVelocity, float actualVelocity,enum Motor_Index index);
void VelocityLoop_Increment(float T, float targetVelocity, float actualVelocity,enum Motor_Index index);


void PositionLoop_Position(float T, float targerPosition, float actualPosition,enum Motor_Index index);
void PositionLoop_Increment(float T, float targerPosition, float actualPosition,enum Motor_Index index);


//void PositionLoop_Position(float T, float targerPosition);
//void PositionLoop_Increment(float T, float targerPosition);
	
//void PositionLoop(float T);
//void VelocityLoop(float T);
//void VelocityLoop(float T, float targetVal);

//void Velocity(float T);
//void Turn(float T);


extern _PID_t ctrl_1[2];
extern _PID_t ctrl_2[2];
extern _PID_t ctrl_3;

//extern float Middle_angle;

extern s16 motor_out[4];

void PIDParamsInit(void);

//void PID_Params_Init(_PID_t* pid);



#endif
