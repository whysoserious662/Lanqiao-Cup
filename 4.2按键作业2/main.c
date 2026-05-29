#include <REGX52.H>
#include <keymat.h>
#include <HC138.h>
#include <timer1.h>

unsigned char k1=0;
unsigned char s1=0,s2=0;

void main()
{

	Timer1Init();
	HC138(4);
	P0=0xff;
	while(1)
	{
		k1=Key();	
		if(k1==8)
		{
			s1=~s1;
		}
		if(k1==9)
		{
			s2=~s2;
		}
		if(s1==0)
		{
			P0_0=1;
			P0_2=1;
			P0_4=1;
			P0_6=1;
		}
		if(s2==0)
		{
			P0_1=1;
			P0_3=1;
			P0_5=1;
			P0_7=1;
		}
	}
}

unsigned char counter_L1 = 0;
unsigned char counter_L2 = 0;
unsigned char count1= 0;
void Timer1_ISR() interrupt 3 {
	  TL1 = 0x18;		
	  TH1 = 0xFC;	

    counter_L1++;
    counter_L2++;
	count1++;
	if(count1>=20)
	{	
		Key_Loop();
		count1= 0;
	}
    if (s1&&(counter_L1 >= 100)) {
        	P0_0=!P0_0;
			P0_2=!P0_2;
			P0_4=!P0_4;
			P0_6=!P0_6;
        counter_L1 = 0;
    }
    if (s2&&(counter_L2 >= 200)) {
        	P0_1=!P0_1;
			P0_3=!P0_3;
			P0_5=!P0_5;
			P0_7=!P0_7;
        counter_L2 = 0;
    }
}

