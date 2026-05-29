#include <REGX52.H>
#include <onewire.h>
#include <timer1.h>
#include <tube.h>

unsigned int t;
float tt;


void main()
{
	Timer1Init();
	tube_SetBuf(1,13);
	while(1)
	{
		t=readtemperature();
		tt=t/16.0;
//		temp=t;
//		temp=((t>>4)*10000);//整数部分
//		temp=temp+((t&0x000f)*625);//小数部分
//		tube_SetBuf(5,temp/100000);
//		tube_SetBuf(6,(temp/10000%10)+19);
//		tube_SetBuf(7,temp/1000%10);
//		tube_SetBuf(8,temp/100%10);
		tube_SetBuf(5,(int)(tt/10));
		tube_SetBuf(6,((int)tt%10)+19);
		tube_SetBuf(7,(int)(tt*10)%10);
		tube_SetBuf(8,(int)(tt*100)%10);		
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


