/*
 * UART.h
 *
 *  Created on: Sep 10, 2025
 *      Author: ADMIN
 */

#ifndef INC_UARTHC05_H_
#define INC_UARTHC05_H_

void UART1_Init(uint32_t baudrate);
void USART1_IRQHandler(void);
uint8_t UART1_Available(void);
char UART1_ReadChar(void);
void UART1_SendChar(char c);
void UART1_SendString(const char *str);


#endif /* INC_UARTHC05_H_ */
