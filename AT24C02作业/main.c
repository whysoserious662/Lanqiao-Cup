#include <REGX52.H>
#include <AT24C02.H>
#include <tube.h>
#include <timer1.h>

unsigned char a=0;

void Delay5ms()		//@12.000MHz
{
	unsigned char i, j;

	i = 59;
	j = 90;
	do
	{
		while (--j);
	} while (--i);
}


void main()
{
	Timer1Init();
	AT24C02_WriteByte(255,126);
	Delay5ms();
	a=AT24C02_ReadByte(255);
	tube_SetBuf(1,15);
	tube_SetBuf(6,a/100);
	tube_SetBuf(7,a/10%10);
	tube_SetBuf(8,a%10);	
	while(1)
	{	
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