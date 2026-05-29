#include <REGX52.H>
#include <tube.H>
#include <timer1.H>
#include <iic.H>


unsigned char temp,t;
float a;
unsigned char AD()
{
	I2CStart();
	I2CSendByte(0x90);
	I2CWaitAck();
	
	I2CSendByte(0x43);
	I2CWaitAck();	
	
	I2CStart();
	I2CSendByte(0x91);
	I2CWaitAck();
	
	temp=I2CReceiveByte();
	I2CSendAck(1);
	I2CStop();
	
	return temp;
}



void main()
{
	Timer1Init();
	tube_SetBuf(1,29);
	while(1)
	{
		t=AD();
	}
}



unsigned char count=0,count1=0;
void timer1IR() interrupt 3
{
	TL1 = 0x18;		//设置定时初值
	TH1 = 0xFC;		//设置定时初值
	
	count++;
	count1++;
	
	if(count1>=200)
	{
		count1=0;
		a=5.0*(t/255.0);
		tube_SetBuf(6,(int)a+19);
		tube_SetBuf(7,(int)(a*10)%10);
		tube_SetBuf(8,(int)(a*100)%10);
	}
	
	if(count>=2)
	{
		count=0;
		tube_Loop();
	}
}



