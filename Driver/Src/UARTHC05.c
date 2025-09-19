/*
 * UART.c
 *
 *  Created on: Sep 10, 2025
 *      Author: ADMIN
 */

#include "STM32F103C8.h"
#include "INTERRUPT.h"
#include "UARTHC05.h"

static volatile char rx_char;
static volatile uint8_t rx_flag = 0;

void UART1_Init(uint32_t baudrate){

    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN(1); // Enable clock for GPIOA
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN(1); // Enable clock for USART1

    // PA9 (TX) = Alternate Push-Pull, 50MHz
    GPIOA->CRH &= ~(GPIOA_CRH_MODE9_MASK | GPIOA_CRH_CNF9_MASK); // Clear mode and configuration for PA9
    GPIOA->CRH |= GPIOA_CRH_MODE9(0x03) | GPIOA_CRH_CNF9(0x02); // Set PA9 to Alternate Function Push-Pull

    // PA10 (RX) = Input Floating
    GPIOA->CRH &= ~(GPIOA_CRH_MODE10_MASK | GPIOA_CRH_CNF10_MASK); // Clear mode and configuration for PA10
    GPIOA->CRH |= GPIOA_CRH_CNF10(0x01); // Set PA10 to Input Floating

    // Configure USART1
    USART1->BRR = 72000000 /  baudrate; // Set baud rate to 9600 (assuming 72 MHz clock)
    USART1->CR1 |= USART_CR1_TE(1); // Enable transmitter
    USART1->CR1 |= USART_CR1_RE(1); // Enable receiver
    USART1->CR1 |= USART_CR1_UE(1); // Enable USART1
    USART1->CR1 |= USART_CR1_RXNEIE(1); // Enable RXNE interrupt
    NVIC_EnableIRQ(USART1_IRQn); // Enable USART1 interrupt in NVIC
}

void USART1_IRQHandler(void){
    if (USART1->SR & USART_SR_RXNE) { // Check if the RXNE flag is set
        rx_char = (char)(USART1->DR & 0xFF); // Read the received character
        rx_flag = 1; // Set the flag to indicate a character has been received
    }
}

uint8_t UART1_Available(void){

	return rx_flag; // Return 1 if a character has been received, otherwise 0
}

char UART1_ReadChar(void){
    char c = rx_char; // Get the received character
    rx_flag = 0; // Clear the flag
    return c; // Return the received character
}

void UART1_SendChar(char c){

  while (!(USART1->SR & USART_SR_TXE)); // Wait until transmit data register is empty
    USART1->DR = c; // Send the character
}

void UART1_SendString(const char *str){
    while (*str) {
        UART1_SendChar(*str++); // Send each character in the string
    }
}
