#include <STC15F2K60S2.H>


void Timer1Init(void)		//100微秒@12.000MHz
{
	AUXR &= 0xBF;		//定时器时钟12T模式
	TMOD &= 0x0F;		//设置定时器模式
	TL1 = 0x9C;		//设置定时初值
	TH1 = 0xFF;		//设置定时初值
	TF1 = 0;		//清除TF1标志
	TR1 = 1;		//定时器1开始计时
	
	ET1=1;
	EA=1;
}



//unsigned char counter_L1 = 0;
//unsigned char counter_L2 = 0;
//void Timer1_ISR() interrupt 3 {
//	  TL1 = 0x18;		
//	  TH1 = 0xFC;	

//    counter_L1++;
//    counter_L2++;

//    if (counter_L1 >= 100) {
//        P0_0= ~P0_0;
//        counter_L1 = 0;
//    }

//    if (counter_L2 >= 200) {
//        P0_1= ~P0_1;
//        counter_L2 = 0;
//    }
//}