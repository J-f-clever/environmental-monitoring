#include "tim.h"






void TIM3_3_Config(uint16_t ccr)
{
	//寄存器
	RCC->APB2ENR |= (0X1<<3);//PB
	RCC->APB1ENR |= (0X1<<1);//TIM3
	//GPIO配置
	GPIOB->CRL &= ~(0xf<<0);
	GPIOB->CRL |= (0xB<<0);//复用推挽输出

	//定时器基本配置
	TIM3->CR1 &= ~(0X3<<8);//采样频率1倍频
	TIM3->CR1 |= (0X1<<7);//自动重装载预装载使能
	TIM3->CR1 &= ~(0X7<<4);//选择边沿对齐中的向上计数
	TIM3->CR1 &= ~(0X1<<3);//计数不停止
	TIM3->CR1 &= ~(0X1<<1);//更新允许
	TIM3->CNT = 0;//计数器清0
	TIM3->PSC = 7200-1;//计数频率为100us
	TIM3->ARR = 200;//计数200次后会更新
	//通道配置
	TIM3->CCMR2 &= ~(0X3<<0);//输出模式
	TIM3->CCMR2 |= (0X1<<2);//输出比较快速使能，缩短2个时钟周期
	TIM3->CCMR2 |= (0X1<<3);//输出比较预装载使能
	TIM3->CCMR2 |= (0X6<<4);//选择PWM模式1
	TIM3->CCER &= ~(0X1<<9);//有效电平为高电平
	TIM3->CCER |= (0X1<<8);//输出使能
	TIM3->CCR3 = ccr;//占空比设置
	

	TIM3->CR1 &= ~(0X1<<0);//关闭计数



}





