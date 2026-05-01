#include "control.h"


/* 位置环PID结构体 */
_PID_t ctrl_1[2];

/* 速度环PID结构体 */
_PID_t ctrl_2[2];


s16 motor_out[MAXMOTORS] = {0, 0, 0, 0};


//void PIDParamsInit(void)
//{
//	ctrl_1.kp = 0.32100001f;
//	ctrl_1.ki = 0.000f;
//	ctrl_1.kd = 0.000f;
//	
//	ctrl_2.kp = 10.321f;
//	ctrl_2.ki = 0.000f;
//	ctrl_2.kd = 0.000f;
//}


float FirstOrderLPFCoff(float fc, float T)
{
	float a = 0.0f;
	a = 1.0f / (2 * MY_PPPIII * T * fc + 1);
	
	return a;
}


/**************************************************************************
速度环 - 位置式PID
**************************************************************************/
float EXP_LPF_TMP = 0.0f;
float EXP_AS = 0.0f;
void VelocityLoop_Position(float T, float targetVelocity, float actualVelocity,enum Motor_Index index)
{
//	//在给定截止频率的情况下，计算离散LPF的系数
//	float lpf_coff;
//	lpf_coff = FirstOrderLPFCoff(11.234, T);
//	
//	//对输入的期望速度进行暂存处理
//	EXP_LPF_TMP = targetVelocity;
//	
//	//对输入的期望速度进行一阶低通滤波
//	EXP_AS = lpf_coff * EXP_AS + (1.0f - lpf_coff) * EXP_LPF_TMP;
//	
//	//对滤波后期望速度进行限幅	
//	EXP_AS = LIMIT(EXP_AS, -1800, 1800 );      
//	
//	//对期望速度进行真实赋值
	ctrl_2[index].targetVal = targetVelocity;

	//实际速度赋值
	ctrl_2[index].actualVal = actualVelocity;
	
	//计算当前速度误差 = 期望速度 - 当前速度
	ctrl_2[index].err = ctrl_2[index].targetVal - ctrl_2[index].actualVal;
	
	//速度误差积分	
	ctrl_2[index].err_i += (ctrl_2[index].ki * ctrl_2[index].err * T);
	
	//速度误差积分限幅
	ctrl_2[index].err_i = LIMIT( ctrl_2[index].err_i, -4000.0f, 4000.f);
	
	//速度误差微分
	ctrl_2[index].err_d = ctrl_2[index].kd * (ctrl_2[index].err - ctrl_2[index].err_last) / T;
		
	//记录历史数据
	ctrl_2[index].err_last = ctrl_2[index].err;
	ctrl_2[index].err_prev = ctrl_2[index].err_last;
	
	//PID输出
	ctrl_2[index].output = (ctrl_2[index].kp * ctrl_2[index].err) + (ctrl_2[index].err_i) + (ctrl_2[index].err_d);	
	
	//对速度环的输出进行限幅，默认的定时器的ARR是(7200 - 1)对应的满占空比
	ctrl_2[index].output = LIMIT( ctrl_2[index].output, -7200.0f, 7200.f);
}


/**************************************************************************
速度环 - 增量式PID
**************************************************************************/
void VelocityLoop_Increment(float T, float targetVelocity, float actualVelocity,enum Motor_Index index)
{
	ctrl_2[index].targetVal = targetVelocity;

	//实际速度赋值
	ctrl_2[index].actualVal = actualVelocity;
	
	//计算当前速度误差 = 期望速度 - 当前速度
	ctrl_2[index].err = ctrl_2[index].targetVal - ctrl_2[index].actualVal;
	
	//速度误差积分	
	ctrl_2[index].err_i += (ctrl_2[index].ki * ctrl_2[index].err * T);
	
	//速度误差积分限幅
	ctrl_2[index].err_i = LIMIT( ctrl_2[index].err_i, -4000.0f, 4000.f);
	
	//速度误差微分
	ctrl_2[index].err_d = ctrl_2[index].kd * (ctrl_2[index].err - 2 * ctrl_2[index].err_last + ctrl_2[index].err_prev) / T;
			

	
	
	//PID输出
	ctrl_2[index].output += ctrl_2[index].kp * (ctrl_2[index].err - ctrl_2[index].err_last) + ctrl_2[index].ki*ctrl_2[index].err * T + ctrl_2[index].kd / T * (ctrl_2[index].err -2 * ctrl_2[index].err_last +ctrl_2[index].err_prev);	

		//记录历史数据
	ctrl_2[index].err_last = ctrl_2[index].err;
	ctrl_2[index].err_prev = ctrl_2[index].err_last;
	
	
	//对速度环的输出进行限幅，默认的定时器的ARR是(7200 - 1)对应的满占空比
	ctrl_2[index].output = LIMIT( ctrl_2[index].output, -7200.0f, 7200.f);
}



/**************************************************************************
位置环 - 位置式PID
**************************************************************************/
void PositionLoop_Position(float T, float targerPosition, float actualPosition,enum Motor_Index index)
{

	ctrl_1[index].targetVal = targerPosition * PULSE_CIRCLE_CNT;

	//实际速度赋值
	ctrl_1[index].actualVal = actualPosition;
	
	//计算当前速度误差 = 期望速度 - 当前速度
	ctrl_1[index].err = ctrl_1[index].targetVal - ctrl_1[index].actualVal;
	
	//速度误差积分	
	ctrl_1[index].err_i += (ctrl_1[index].ki * ctrl_1[index].err * T);
	
	//速度误差积分限幅
	ctrl_1[index].err_i = LIMIT( ctrl_1[index].err_i, -4000.0f, 4000.f);
	
	//速度误差微分
	ctrl_1[index].err_d = ctrl_1[index].kd * (ctrl_1[index].err - ctrl_1[index].err_last) / T;
		
	//记录历史数据
	ctrl_1[index].err_last = ctrl_1[index].err;
	ctrl_1[index].err_prev = ctrl_1[index].err_last;
	
	//PID输出
	ctrl_1[index].output = (ctrl_1[index].kp * ctrl_1[index].err) + (ctrl_1[index].err_i) + (ctrl_1[index].err_d);	
	
	//对速度环的输出进行限幅，默认的定时器的ARR是(7200 - 1)对应的满占空比
	ctrl_1[index].output = LIMIT( ctrl_1[index].output, -7200.0f, 7200.f);

}


/**************************************************************************
位置环 - 增量式PID
**************************************************************************/
void PositionLoop_Increment(float T, float targerPosition, float actualPosition,enum Motor_Index index)
{
    ctrl_1[index].targetVal = targerPosition * PULSE_CIRCLE_CNT;

	//实际速度赋值
	ctrl_1[index].actualVal = actualPosition;
	
	//计算当前速度误差 = 期望速度 - 当前速度
	ctrl_1[index].err = ctrl_1[index].targetVal - ctrl_1[index].actualVal;
	
	//速度误差积分	
	ctrl_1[index].err_i += (ctrl_1[index].ki * ctrl_1[index].err * T);
	
	//速度误差积分限幅
	ctrl_1[index].err_i = LIMIT( ctrl_1[index].err_i, -4000.0f, 4000.f);
	
	//速度误差微分
	ctrl_1[index].err_d = ctrl_1[index].kd * (ctrl_1[index].err - 2 * ctrl_1[index].err_last + ctrl_2[index].err_prev) / T;
		
	
	
	//PID输出
	ctrl_1[index].output += ctrl_1[index].kp * (ctrl_1[index].err - ctrl_1[index].err_last) + ctrl_1[index].ki*ctrl_1[index].err * T + ctrl_1[index].kd / T * (ctrl_1[index].err -2 * ctrl_1[index].err_last +ctrl_1[index].err_prev);	
	
	//记录历史数据
	ctrl_1[index].err_last = ctrl_1[index].err;
	ctrl_1[index].err_prev = ctrl_1[index].err_last;
	
	//对速度环的输出进行限幅，默认的定时器的ARR是(7200 - 1)对应的满占空比
	ctrl_1[index].output = LIMIT( ctrl_1[index].output, -7200.0f, 7200.f);
}
