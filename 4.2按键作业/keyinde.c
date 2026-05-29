#include <REGX52.H>
#include <intrins.h>

void Delay20ms()		//@12.000MHz
{
	unsigned char i, j, k;

	_nop_();
	_nop_();
	i = 1;
	j = 234;
	k = 113;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}


unsigned char keyinde()
{
	unsigned char k=0;
	if(P3_0==0)
	{
		Delay20ms();		
		while(P3_0==0);
		Delay20ms();		
			k=7;
	}
		if(P3_1==0)
	{
		Delay20ms();
		while(P3_1==0);
		Delay20ms();
			k=6;
	}
		if(P3_2==0)
	{
		Delay20ms();
		while(P3_2==0);
		Delay20ms();
			k=5;
	}
		if(P3_3==0)
	{
		Delay20ms();
		while(P3_3==0);
		Delay20ms();
			k=4;
	}
	return k;
}