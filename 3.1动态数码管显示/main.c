#include <REGX52.H>
#include <tube.H>
#include <timer1.H>

void main()
{
	Timer1Init();
	while(1)
	{
		tube_SetBuf(1,2);
		tube_SetBuf(2,0);
		tube_SetBuf(3,0);
		tube_SetBuf(4,4);
		tube_SetBuf(5,0);
		tube_SetBuf(6,2);
		tube_SetBuf(7,1);
		tube_SetBuf(8,0);	
	}
}

unsigned int count=0;
void time() interrupt 3
{
	TL1 = 0x18;		
	TH1 = 0xFC;
	count++;
	if(!(count%2))
	{
		count=0;
		tube_Loop();		
	}
}