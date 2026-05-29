#include <REG52.H>
#include <intrins.h>

sbit HC138_A2=P2^7;
sbit HC138_A1=P2^6;
sbit HC138_A0=P2^5;

void Delay500ms()		//@12.000MHz
{
	unsigned char i, j, k;

	_nop_();
	_nop_();
	i = 23;
	j = 205;
	k = 120;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}

void Delay50ms()		//@12.000MHz
{
	unsigned char i, j, k;

	_nop_();
	_nop_();
	i = 3;
	j = 72;
	k = 161;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}


void LEDrunning()
{
	unsigned int i;
		HC138_A2=1;
		HC138_A1=0;
		HC138_A0=0;	
	for(i=1;i<=8;i++)
	{
		P0=(0xff<<i);
		Delay50ms();
	}
	for(i=1;i<=8;i++)
	{
		P0=~(0xff<<i);
		Delay50ms();
	}

}

void main()
{
	unsigned int i=0;
		HC138_A2=1;
		HC138_A1=0;
		HC138_A0=0;	
	for(i=0; i<3;i++)
	{
		P0=0x00;
		Delay500ms();
		P0=0xFF;
		Delay500ms();
	}
	while(1)
	{
		LEDrunning();
	}
}
