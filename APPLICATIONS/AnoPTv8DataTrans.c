#include "AnoPTv8DataTrans.h"


/* 发送数据缓存*/
uint8_t data_to_send[100]; 


/////////////////////////////////////////////////////////////////////////////////////
//Send_Data函数是协议中所有发送数据功能使用到的发送函数
//移植时，用户应根据自身应用的情况，根据使用的通信方式，实现此函数
void VOFA_DT_Send_Data(u8 *dataToSend , u8 length)
{
	USART1_Send(dataToSend, length);
}


/////////////////////////////////////////////////////////////////////////////////////
//Data_Exchange函数处理各种数据发送请求，比如想实现每5ms发送一次传感器数据至上位机，即在此函数内实现
//此函数应由用户每1ms调用一次
u8 cnt = 0;
u8 userdata1_cnt = 1;
void VOFA_DT_Data_Exchange(void)
{
	/* ------------ 1ms period ------------ */
	VOFA_DT_Send();
}

/////////////////////////////////////////////////////////////////////////////////////
//Data_Receive_Prepare函数是协议预解析，根据协议的格式，将收到的数据进行一次性格式解析，如果正确的话再进行数据解析
//此函数解析出符合格式的数据帧之后，会自行调用数据解析函数
void VOFA_DT_Data_Receive_Prepare(u8 data)
{
}



/////////////////////////////////////////////////////////////////////////////////////
//Data_Receive_Anl函数是协议数据解析函数，该函数会首先对协议数据进行校验
//校验通过后对数据进行解析，实现相应功能
//此函数可以不用用户手动调用，由函数Data_Receive_Prepare自动调用
void VOFA_DT_Data_Receive_Anl(u8 *data_buf,u8 num)
{
}


float randIntNum(int min, int max)
{
	int randNum = (rand() % (max + 1 - min) + min);
	randNum = (float)randNum;
	return randNum;
}

float randFloatNum(float min, float max)
{
	float randNum = (float)rand() / (float)RAND_MAX * (max - min) + min;
	return randNum;
}


/////////////////////////////////////////////////////////////////////////////////////
//任意浮点型数据
void VOFA_DT_Send(void)
{
	uint8_t _cnt = 0;
	float _temp;
	
	//小车的双轮速度
	_temp = WheelEncoder[WHEEL_AL].CurrSpeed;
	data_to_send[_cnt++] = BYTE0(_temp);       
  data_to_send[_cnt++] = BYTE1(_temp);
	data_to_send[_cnt++] = BYTE2(_temp);
	data_to_send[_cnt++] = BYTE3(_temp);
	
	_temp = WheelEncoder[WHEEL_BR].CurrSpeed;
	data_to_send[_cnt++] = BYTE0(_temp);       
  data_to_send[_cnt++] = BYTE1(_temp);
	data_to_send[_cnt++] = BYTE2(_temp);
	data_to_send[_cnt++] = BYTE3(_temp);
	
	//小车的双轮位置
	_temp = WheelEncoder[WHEEL_AL].CurrPosition;
	data_to_send[_cnt++] = BYTE0(_temp);       
  data_to_send[_cnt++] = BYTE1(_temp);
	data_to_send[_cnt++] = BYTE2(_temp);
	data_to_send[_cnt++] = BYTE3(_temp);
	
	_temp = WheelEncoder[WHEEL_BR].CurrPosition;
	data_to_send[_cnt++] = BYTE0(_temp);       
  data_to_send[_cnt++] = BYTE1(_temp);
	data_to_send[_cnt++] = BYTE2(_temp);
	data_to_send[_cnt++] = BYTE3(_temp);
	
	//双轮速度环的期望值
	_temp = ctrl_2[WHEEL_AL].targetVal;
	data_to_send[_cnt++] = BYTE0(_temp);       
  data_to_send[_cnt++] = BYTE1(_temp);
	data_to_send[_cnt++] = BYTE2(_temp);
	data_to_send[_cnt++] = BYTE3(_temp);
	
	_temp = ctrl_2[WHEEL_BR].targetVal;
	data_to_send[_cnt++] = BYTE0(_temp);       
  data_to_send[_cnt++] = BYTE1(_temp);
	data_to_send[_cnt++] = BYTE2(_temp);
	data_to_send[_cnt++] = BYTE3(_temp);
	
	//双轮位置环的期望值
	_temp = ctrl_1[WHEEL_AL].targetVal;
	data_to_send[_cnt++] = BYTE0(_temp);       
  data_to_send[_cnt++] = BYTE1(_temp);
	data_to_send[_cnt++] = BYTE2(_temp);
	data_to_send[_cnt++] = BYTE3(_temp);
	
	_temp = ctrl_1[WHEEL_BR].targetVal;
	data_to_send[_cnt++] = BYTE0(_temp);       
  data_to_send[_cnt++] = BYTE1(_temp);
	data_to_send[_cnt++] = BYTE2(_temp);
	data_to_send[_cnt++] = BYTE3(_temp);
	
	
		//双轮速度环的输出
	_temp = ctrl_2[WHEEL_AL].output;
	data_to_send[_cnt++] = BYTE0(_temp);       
  data_to_send[_cnt++] = BYTE1(_temp);
	data_to_send[_cnt++] = BYTE2(_temp);
	data_to_send[_cnt++] = BYTE3(_temp);
	
	_temp = ctrl_2[WHEEL_BR].output;
	data_to_send[_cnt++] = BYTE0(_temp);       
  data_to_send[_cnt++] = BYTE1(_temp);
	data_to_send[_cnt++] = BYTE2(_temp);
	data_to_send[_cnt++] = BYTE3(_temp);

	
	/* VOFA固定的数据帧尾 */
	data_to_send[_cnt++] = 0x00;
	data_to_send[_cnt++] = 0x00;
	data_to_send[_cnt++] = 0x80;
	data_to_send[_cnt++] = 0x7F;

	VOFA_DT_Send_Data(data_to_send, _cnt);
}
