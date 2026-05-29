#include <REGX52.H>

//数码管显示缓存区
unsigned char tube_Buf[9]={0,10,10,10,10,10,10,10,10};

//数码管段码表
unsigned char tubeTable[]={ 
0xc0,  //0
0xf9,  //1
0xa4,  //2
0xb0,  //3
0x99,  //4
0x92,  //5
0x82,  //6
0xf8,  //7
0x80,  //8
0x90,  //9
0xff,	 //空
0x88,  //A
0x83,  //B
0xc6,  //C
0xa1,  //D
0x86,  //E
0x8e,  //F
0xbf,  //- 第17个
0x7f,	//.
0xc0&0x7f,	//0.
0xf9&0x7f,	//1.
0xa4&0x7f,	//2.
0xb0&0x7f,  //3.
0x99&0x7f,	//4.
0x92&0x7f,	//5.
0x82&0x7f,	//6.
0xf8&0x7f,	//7.
0x80&0x7f,	//8.
0x90&0x7f,  //9.
0x88,
0xc7 //L
};

/**
  * @brief  设置显示缓存区
  * @param  Location 要设置的位置，范围：1~8
  * @param  Number 要设置的字符，范围：段码表索引范围
  * @retval 无
  */
void tube_SetBuf(unsigned char Location,Number)
{
	tube_Buf[Location]=Number;
}

/**
  * @brief  数码管扫描显示,配合tube_Loop函数
  * @param  Location 要显示的位置，范围：1~8
  * @param  Number 要显示的数字，范围：段码表索引范围
  * @retval 无
  */
void tube_Scan(unsigned char Location,Number)
{
	P0=0xff;				//段码清0，消影
	P2 = P2 & 0x1F | 0xE0;			// P27~P25清零，再定位Y7C
  P2 &= 0x1F;						// P27~P25清零
  P0 = 1<<(Location-1); 				// 位选
  P2 = P2 & 0x1F | 0xC0;			// P27~P25清零，再定位Y6C
  P2 &= 0x1F;						// P27~P25清零
	P0=tubeTable[Number];	//段选段码输出
	P2 = P2 & 0x1F | 0xE0;			// P27~P25清零，再定位Y7C
	P2 &= 0x1F;						// P27~P25清零
}

/**
  * @brief  数码管驱动函数，在中断中调用
  * @param  无
  * @retval 无
  */
void tube_Loop(void)
{
	static unsigned char i=1;
		tube_Scan(i,tube_Buf[i]);		
	i++;
	if(i>=9){i=1;}
}
