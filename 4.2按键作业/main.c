#include <REGX52.H>
#include <keyinde.h>
#include <HC138.h>

void main()
{
	unsigned char k;
	unsigned char s1=0, s2=0;
	HC138(4);
	P0=0xff;
	while(1)
	{
		k=keyinde();
		if(k==5)
		{
			s1=!s1;
		}
		else if(k==4)
		{
			s2=!s2;
		}
		if(s1)
		{
			P0_1=0;
			P0_3=0;
			P0_5=0;
			P0_7=0;
		}
		else
		{
			P0_1=1;
			P0_3=1;
			P0_5=1;
			P0_7=1;
		}
		if(s2)
		{
			P0_2=0;
			P0_4=0;
			P0_6=0;
			P0_0=0;
		}
		else
		{
			P0_0=1;
			P0_2=1;
			P0_4=1;
			P0_6=1;
		}
	}
}



