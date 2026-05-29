#include <REGX52.H>
#include <intrins.h>

sfr P4 = 0xC0; 

sbit R1 = P3^0;
sbit R2 = P3^1;
sbit R3 = P3^2;
sbit R4 = P3^3;

sbit C4 = P3^4;
sbit C3 = P3^5;
sbit C2 = P4^2;
sbit C1 = P4^4;

unsigned char Key_KeyNumber;

/**
  * @brief  获取按键键码
  * @param  无
  * @retval 按下按键的键码，范围：0,4~19,0表示无按键按下
  */
unsigned char Key(void)
{
	unsigned char Temp=0;
	Temp=Key_KeyNumber;
	Key_KeyNumber=0;
	return Temp;
}

/**
  * @brief  获取当前按键的状态，无消抖及松手检测
  * @param  无
  * @retval 按下按键的键码，范围：0,4~19,0表示无按键按下
  */
unsigned char Key_GetState()
{
	unsigned char key_num=0;
	
    R1 = 0;
	R2 = R3 = R4 = 1;
	C1 = C2 = C3 = C4 =1;
	if(C1 == 0)
	{
		key_num = 7;
	}
	else if(C2 == 0)
	{
		key_num = 11;
	}
	else if(C3 == 0)
	{
		key_num = 15;
	}
	else if(C4 == 0)
	{
		key_num = 19;
	}
	
	R2 = 0;
	R1 = R3 = R4 = 1;
	C1 = C2 = C3 = C4 =1;
	if(C1 == 0)
	{
		key_num = 6;
	}
	else if(C2 == 0)
	{
		key_num = 10;
	}
	else if(C3 == 0)
	{
		key_num = 14;
	}
	else if(C4 == 0)
	{
		key_num = 18;
	}
	
	R3 = 0;
	R2 = R1 = R4 = 1;
	C1 = C2 = C3 = C4 =1;
	if(C1 == 0)
	{
		key_num = 5;
	}
	else if(C2 == 0)
	{
		key_num = 9;
	}
	else if(C3 == 0)
	{
		key_num = 13;
	}
	else if(C4 == 0)
	{
		key_num = 17;
	}
	
	R4 = 0;
	R2 = R3 = R1 = 1;
	C1 = C2 = C3 = C4 =1;
	if(C1 == 0)
	{
		key_num = 4;
	}
	else if(C2 == 0)
	{
		key_num = 8;
	}
	else if(C3 == 0)
	{
		key_num = 12;
	}
	else if(C4 == 0)
	{
		key_num = 16;
	}
	
	return key_num;
}

void Key_Loop()//定时器里面每隔20ms扫描一次
{
	static unsigned char NowState=0,LastState=0;
	LastState=NowState;				//按键状态更新
	NowState=Key_GetState();		//获取当前按键状态
	//如果上个时间点按键按下，这个时间点未按下，则是松手瞬间，以此避免消抖和松手检测
	if(LastState==4 && NowState==0)
	{
		Key_KeyNumber=4;
	}
	if(LastState==5 && NowState==0)
	{
		Key_KeyNumber=5;
	}
	if(LastState==6 && NowState==0)
	{
		Key_KeyNumber=6;
	}
	if(LastState==7 && NowState==0)
	{
		Key_KeyNumber=7;
	}
	if(LastState==8 && NowState==0)
	{
		Key_KeyNumber=8;
	}
	if(LastState==9 && NowState==0)
	{
		Key_KeyNumber=9;
	}
	if(LastState==10 && NowState==0)
	{
		Key_KeyNumber=10;
	}
	if(LastState==11 && NowState==0)
	{
		Key_KeyNumber=11;
	}
	if(LastState==12 && NowState==0)
	{
		Key_KeyNumber=12;
	}
	if(LastState==13 && NowState==0)
	{
		Key_KeyNumber=13;
	}
	if(LastState==14 && NowState==0)
	{
		Key_KeyNumber=14;
	}
	if(LastState==15 && NowState==0)
	{
		Key_KeyNumber=15;
	}
	if(LastState==16 && NowState==0)
	{
		Key_KeyNumber=16;
	}
	if(LastState==17 && NowState==0)
	{
		Key_KeyNumber=17;
	}
	if(LastState==18 && NowState==0)
	{
		Key_KeyNumber=18;
	}
	if(LastState==19 && NowState==0)
	{
		Key_KeyNumber=19;
	}
}


	