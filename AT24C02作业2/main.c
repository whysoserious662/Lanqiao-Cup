#include "STC15F2K60S2.H"
#include <AT24C02.H>
#include <tube.h>
#include <timer1.h>
#include <uart.h>

static unsigned char a=0;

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
	UartInit();
	a=AT24C02_ReadByte(10);
	while(1)
	{	
		tube_SetBuf(1,15);
		tube_SetBuf(6,a/100);
		tube_SetBuf(7,a/10%10);
		tube_SetBuf(8,a%10);	
	}
}



void uartservice() interrupt 4
{
	if(RI==1)
	{
		RI=0;
		a=SBUF;
		sendbyte(a);
		AT24C02_WriteByte(10,a);
		Delay5ms();
	}
}
