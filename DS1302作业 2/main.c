#include <REGX52.H>
#include <tube.H>
#include <ds1302.H>
#include <timer1.H>

void main()
{
	DS1302_Init();
	Timer1Init();
	while(1)
	{
		DS1302_Read();
		tube_SetBuf(7,time[1]/16);
		tube_SetBuf(8,time[1]%16);
		tube_SetBuf(4,time[0]/16);
		tube_SetBuf(5,time[0]%16);
	}
}


unsigned char count=0;
void timer1IR() interrupt 3
{
	TL1 = 0x18;	
	TH1 = 0xFC;	
	count++;
	if(count>=2)
	{
		count=0;
		tube_Loop();
	}
}
