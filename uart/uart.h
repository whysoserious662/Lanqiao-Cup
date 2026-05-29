#ifndef _UART_H_
#define _UART_H_

void UartInit(void);
void sendbyte(unsigned char dat);
void sendstring(unsigned char *str);

#endif 