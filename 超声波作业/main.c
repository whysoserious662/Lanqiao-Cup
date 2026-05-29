#include <REGX52.H>
#include <ultrasonic.H>
#include <timer1.H>
#include <tube.H>

unsigned char d=1,duty;

void main()
{
	Timer1Init();
	Timer0Init();
	P2=P2&0x1f|0x80;
	P0=0xff;
	while(1)
	{
		d=getdis();
		tube_SetBuf(1,30);
		tube_SetBuf(6,d/100);
		tube_SetBuf(7,d/10%10);
		tube_SetBuf(8,d%10);
		if(d<30)
		{
			duty=80;
		}
		else
		{
			duty=20;
		}
	}
}

unsigned char count=0,count1=0;
void timer1IR() interrupt 3
{
	TL1 = 0x9C;		//设置定时初值
	TH1 = 0xFF;		//设置定时初值
	count++;
	count1++;	
	if(count>=20)
	{
		count=0;
		tube_Loop();
	}
	P2=P2&0x1f|0xa0;
	if(count==duty)
	{
		P0_5=1;
	}
	if(count1>=10)
	{
		count1=0;
		P0_5=0;
	}
	
}


