#include <REGX52.H>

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



//中断1000毫秒
/*unsigned int count=0;
void time() interrupt 3
{
	TL1 = 0x18;		
	TH1 = 0xFC;
	count++;
	if(count>=1000)
	{
		count=0;
		
	}

	
}	*/

