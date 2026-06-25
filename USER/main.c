#include "stm32f10x.h"
#include "gpio.h"
#include "usart.h"
#include "oled.h"
#include "tim.h"
#include "dht11.h"
#include "wifi.h"


//发布主题
u8 Pub_Topic[]="attributes";
//发布消息（发布报文的有效负载）
u8 Pub_Message[48];
u8 check_char[48];
int cnd=0,len=0;

int main(void)
{
	//中断优先级分组
	NVIC_SetPriorityGrouping(5);//抢占和次级各占2位
	LED_Config();
	KEY_Config();
	USART1_Config(115200);
	OLED_Config();
	BEEP_Config();
	UART_Init();//串口2初始化
	WIFI_Init();//WIFI模块初始化
	TIM3_3_Config(0);
	DHT11_Config();
	if(TCP_Init()==1) //wifi连接网络
	{
		USART1_SendStr("tcp ok",sizeof("tcp ok"));//wifi连接网络成功打印
	}
	
	while(1)
	{
		if(GPIOA->IDR & (0X1<<0))//判断按键WKUP是否按下
		{
			switch(cnd)
			{
				case 0:
					//构建PUBLISH报文
					DHT11_Getdata();
					sprintf(Pub_Message,"{\"TEMP\":%d,\"HUM\":%d}",data[2],data[0]);
					len = MqttPublishData((char*)Pub_Topic,(char*)Pub_Message,strlen((char*)Pub_Message));
					USART1_SendStr("准备发送\r\n",sizeof("准备发送\r\n"));		
					USART1_SendStr("PUBLISH报文长度%d\r\n",len);
					char AT_BUF[27]={0};
					sprintf(AT_BUF,"%s%d","AT+CIPSEND=",len);
	//				USART1_SendStr(AT_BUF,strlen(AT_BUF));
	//				USART1_SendStr("\r\n",2);
					if(cmdAT ( AT_BUF, "OK", ">",strlen(AT_BUF) ))  
						cnd++;
				break;				
				case 1:
					USART1_SendStr("开始发送PUBLISH报文\r\n",sizeof("开始发送PUBLISH报文\r\n"));
					//发送PUBLISH报文
					if(cmdAT ( (char*)MQTT_SEND_RealtimeData, "SEND OK", NULL ,len)) 
					{ 
						USART1_SendStr("发布成功，请到服务器查看设备接收情况!\r\n",sizeof("发布成功，请到服务器查看设备接收情况!!\r\n"));
						cnd=0;
						DELAY_Nms(5000);
					}
				break;
				default:
					return 1;	
			}	
		}
		
		if(wifiRecvOver == 1)
		{
			for(int i=0;i<recvCnt;i++)
			{
				if(wifiRecvBuf[i]!=0&&i<recvCnt-1)
					check_char[i]=wifiRecvBuf[i];
				else
					check_char[i]=0xff;
			}
			if(strstr(check_char,"{\"LED\":true}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr("\r\n",2);
				GPIOB->ODR &= ~(0x1<<5);//开灯
			}
			if(strstr(check_char,"{\"LED\":false}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr("\r\n",2);
				GPIOB->ODR |= (0x1<<5);//关灯
			}
			if(strstr(check_char,"{\"BEEP\":true}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr("\r\n",2);
				BEEP_On(1000);//报警
			}
			if(strstr(check_char,"{\"MOTOR\":true}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr("\r\n",2);
				TIM3->CR1 |= (0X1<<0);//开始计数
				TIM3->CCR3 = 5;
			}
			if(strstr(check_char,"{\"MOTOR\":false}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr("\r\n",2);
				TIM3->CR1 |= (0X1<<0);//开始计数
				TIM3->CCR3 = 15;
			}
			memset(wifiRecvBuf,0,recvCnt);
			recvCnt=0;
			wifiRecvOver = 0;
		}
		
	}
}
