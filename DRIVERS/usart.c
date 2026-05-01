#include "usart.h"	  

 
//加入以下代码,支持printf函数,而不需要选择use MicroLIB	  
#if 1
#pragma import(__use_no_semihosting)             
//标准库需要的支持函数                 
struct __FILE 
{ 
	int handle; 

}; 

FILE __stdout;       
//定义_sys_exit()以避免使用半主机模式    
void _sys_exit(int x)
{ 
	x = x; 
} 

//_sys_exit(int x) 
//{ 
//	x = x; 
//} 


//重定义fputc函数 
int fputc(int ch, FILE *f)
{      
	while((USART1->SR&0X40)==0);//循环发送,直到发送完毕   
    USART1->DR = (u8) ch;      
	return ch;
}
#endif 


/*使用microLib的方法*/
 /* 
int fputc(int ch, FILE *f)
{
	USART_SendData(USART1, (uint8_t) ch);

	while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET) {}	
   
    return ch;
}
int GetKey (void)  { 

    while (!(USART1->SR & USART_FLAG_RXNE));

    return ((int)(USART1->DR & 0x1FF));
}
*/
 

/* ================================= USART1 INIT ================================= */
void USART1_Init(u32 bound)
{
	//GPIO端口设置
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	 
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1|RCC_APB2Periph_GPIOA, ENABLE);	//使能USART1，GPIOA时钟
  
	//USART1_TX   GPIOA.9
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; //PA.9
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
  GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.9
   
  //USART1_RX	  GPIOA.10初始化
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;//PA10
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
  GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.10  

  //USART1 NVIC 配置
  NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=3 ; //抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;		   //响应优先级0
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			     //IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	                         //根据指定的参数初始化VIC寄存器
  
  //USART 初始化设置
	USART_InitStructure.USART_BaudRate = bound;                  //串口波特率
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;  //字长为8位数据格式
	USART_InitStructure.USART_StopBits = USART_StopBits_1;       //一个停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;          //无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;      //无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	                     //收发模式
  USART_Init(USART1, &USART_InitStructure);         //初始化串口1
	
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);    //开启串口接受中断
  USART_Cmd(USART1, ENABLE);                        //使能串口1 
}



/* 串口发送缓冲 */
u8 Tx1Buffer[256];
u8 Tx1PullCounter = 0;
u8 Tx1PushCounter = 0;

/* 串口接收缓冲 */
u8 Rx1Buffer[256];	


//串口1中断服务程序
void USART1_IRQHandler(void)
{
	uint8_t com_data;
	
	//注意,读取USARTx->SR能避免莫名其妙的错误   	
	if(USART1->SR & USART_SR_ORE)
	{
		com_data = USART1->DR;
	}
	
	//接收中断
	if(USART_GetITStatus(USART1, USART_IT_RXNE))
	{
		USART_ClearITPendingBit(USART1,USART_IT_RXNE);		
		com_data = USART1->DR;
		VOFA_DT_Data_Receive_Prepare(com_data);
	}
	
	
	//发送中断
	if( USART_GetITStatus(USART1,USART_IT_TXE ) )
	{
		USART1->DR = Tx1Buffer[Tx1PullCounter++]; //写DR清除中断标志          
		if(Tx1PullCounter == Tx1PushCounter)
		{
			USART1->CR1 &= ~USART_CR1_TXEIE;		    //关闭TXE（发送中断）中断
		}
		USART_ClearITPendingBit(USART1,USART_IT_TXE);
	}
}

void USART1_Send(u8 *dataToSend ,u8 data_num)
{
  u8 i;
	for(i=0;i<data_num;i++)
	{
		Tx1Buffer[Tx1PushCounter++] = *(dataToSend + i);
	}

	if(!(USART1->CR1 & USART_CR1_TXEIE))
	{
		USART_ITConfig(USART1, USART_IT_TXE, ENABLE); //打开发送中断
	}
}

