#include "STC15F2K60S2.h"

sbit TX=P1^0;
sbit RX=P1^1;

void Timer0Init(void)		//12微秒@12.000MHz
{
	AUXR &= 0x7F;		//定时器时钟12T模式
	TMOD &= 0xF0;		//设置定时器模式
	TL0 = 0xF4;		//设置定时初值
	TH0 = 0xFF;		//设置定时初值
	TF0 = 0;		//清除TF0标志
	TR0 = 0;		
}

unsigned char getdis()
{
	unsigned char dis,num;
	TX=0;
	TL0 = 0xF4;		//设置定时初值
	TH0 = 0xFF;		//设置定时初值
	TR0=1;
	for(num=0;num<10;num++)
	{
		while(TF0==0);
		TX^=1;
		TF0=0;		
	}
	TR0 = 0;	
  TL0 = 0x00;		//设置定时初值
	TH0 = 0x00;		//设置定时初值
	TF0 = 0;		//清除TF0标志
	TR0 = 1;
	while(RX==1&&TF0==0);
	if(TF0)
	{
		TF0=0;
		dis=255;
	}
	else
	{
		dis=((TH0<<8)|TL0)*0.017;
	}
	return dis;
}


