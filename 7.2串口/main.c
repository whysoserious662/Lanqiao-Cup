#include <REGX52.H>
#include <uart.h>
#include <intrins.h>

void Delay2000ms()		//@12.000MHz
{
	unsigned char i, j, k;

	_nop_();
	_nop_();
	i = 92;
	j = 50;
	k = 238;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}


void main()
{
	UartInit();
	Delay2000ms();
	sendstring("hello,world.\r\n");
	while(1)
	{

	}
}

unsigned char s;
void uartservice() interrupt 4
{
	if(RI==1)
	{
		RI=0;
		s=SBUF;
		sendbyte(s);
	}
}