#ifndef __UART_H
#define __UART_H

#include "sys.h"

void USART1_Init(void);
void USART1_SendByte(u8 byte);
void USART1_SendString(char *str);

#endif /* __UART_H */