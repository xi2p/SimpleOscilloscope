#include "pbdata.h"


void delay(u32 nCount)
{
	for(;nCount!=0;nCount--);
}


void delay_us(u32 nCount)//us级延时
{
	SysTick->LOAD = 72 * nCount;				//设置定时器重装值
	SysTick->VAL = 0x00;					//清空当前计数值
	SysTick->CTRL = 0x00000005;				//设置时钟源为HCLK，启动定时器
	while(!(SysTick->CTRL & 0x00010000));	//等待计数到0
	SysTick->CTRL = 0x00000004;				//关闭定时器
}

void delay_ms(u16 a)
{
	while(a--)
	{
		delay_us(1000);
	}
}