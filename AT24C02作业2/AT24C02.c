#include <REGX52.H>
#include "iic.h"

#define AT24C02_ADDRESS 0xA0

/**
  * @brief  AT24C02写入一个字节
  * @param  WordAddress 要写入字节的地址
  * @param  Data 要写入的数据
  * @retval 无
  */
void AT24C02_WriteByte(unsigned char WordAddress,unsigned char Data)
{
	I2CStart();
	I2CSendByte(AT24C02_ADDRESS);
	I2CWaitAck();
	I2CSendByte(WordAddress);
	I2CWaitAck();
	I2CSendByte(Data);
	I2CWaitAck();
	I2CStop();
}


/**
  * @brief  AT24C02读取一个字节
  * @param  WordAddress 要读出字节的地址
  * @retval 读出的数据
  */
unsigned char AT24C02_ReadByte(unsigned char WordAddress)
{
	unsigned char Data;
	I2CStart();
	I2CSendByte(AT24C02_ADDRESS);
	I2CWaitAck();
	I2CSendByte(WordAddress);
	I2CWaitAck();
	I2CStart();
	I2CSendByte(AT24C02_ADDRESS|0x01);
	I2CWaitAck();
	Data=I2CReceiveByte();
	I2CSendAck(1);
	I2CStop();
	return Data;
}