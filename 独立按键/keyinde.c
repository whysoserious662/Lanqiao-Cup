#include <REGX52.H>

unsigned char kknum=0;

unsigned char key()
{
	unsigned char temp=0;
	temp=kknum;
	kknum=0;
	return temp;	
}

unsigned char key_get()
{
	unsigned char key=0;
	if(P3_0==0) {key=7;}
	if(P3_1==0) {key=6;}
	if(P3_2==0) {key=5;}
	if(P3_3==0) {key=4;}
	return key;
}

void key_loop()
{
	static unsigned char laststate=0,nowstate=0;
	laststate=nowstate;
	nowstate=key_get();
	if(laststate==7&&nowstate==0){kknum=7;}
	if(laststate==6&&nowstate==0){kknum=6;}
	if(laststate==5&&nowstate==0){kknum=5;}
	if(laststate==4&&nowstate==0){kknum=4;}
}





