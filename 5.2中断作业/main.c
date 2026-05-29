#include <REGX52.H>
#include <INT0.h>
#include <HC138.h>
#include <intrins.h>

unsigned char s=0;
unsigned char i=0;

unsigned char mirror(unsigned char num)
	{
    unsigned char result = 0;
    for (i = 0; i < 8; i++) {
        // 将num的第i位移到result的相应位置
        result |= ((num >> i) & 1) << (7 - i);
    }
    return result;
}

void main()
{
	HC138(4);
	INT0Init();
	while(1)
	{
		P0=~mirror(s);
	}
}


void INT0_IR() interrupt 0
{
	s++;
}
