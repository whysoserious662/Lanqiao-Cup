#include <REGX52.H>
#include <intrins.h>

sbit HC138_A2=P2^7;
sbit HC138_A1=P2^6;
sbit HC138_A0=P2^5;

unsigned char counter_L1 = 0;
unsigned char counter_L2 = 0;
unsigned char counter_L3 = 0;
unsigned char counter_L4 = 0;

void Timer1Init(void)		//1毫秒@12.000MHz
{
	TMOD &= 0x0F;		//设置定时器模式
	TL1 = 0x18;		//设置定时初值
	TH1 = 0xFC;		//设置定时初值
	TF1 = 0;		//清除TF1标志
	TR1 = 1;		//定时器1开始计时
    //记得使能！！！
    ET1 = 1;         // 允许定时器0中断
    EA = 1;          // 开启全局中断
}



void Timer1_ISR() interrupt 3 {
	  TL1 = 0x18;		
	  TH1 = 0xFC;	

    counter_L1++;
    counter_L2++;
	  counter_L3++;
    counter_L4++;

    if (counter_L1 >= 50) {
        P0_0= ~P0_0;
        counter_L1 = 0;
    }

    if (counter_L2 >= 100) {
        P0_1= ~P0_1;
        counter_L2 = 0;
    }
    if (counter_L3 >= 150) {
        P0_2= ~P0_2;
        counter_L3 = 0;
    }

    if (counter_L4 >= 200) {
        P0_3= ~P0_3;
        counter_L4 = 0;
    }		
}

void main()
{
	HC138_A2=1;
	HC138_A1=0;
	HC138_A0=0;	
	P0=0xff;	
	P0_0=0;
	P0_1=0;
	P0_2=0;
	P0_3=0;
	Timer1Init();
	while(1)
	{
		
	}
}
