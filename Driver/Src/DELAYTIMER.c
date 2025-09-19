/*
 * DELAYTIMER.c
 *
 *  Created on: Aug 5, 2025
 *      Author: ADMIN
 */
#include "STM32F103C8.h"
#include "DELAYTIMER.h"

void TIM4_Init(void){

    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN(1); // Enable clock for TIM4
    TIM4->CR1 &= ~TIM4_CR1_DIR_MASK; // Set up timer in upcounting mode
    TIM4->CR1 |= TIM4_CR1_DIR(0); // Clear direction bit

    TIM4->PSC= 72-1; // Set prescaler to 72-1 (for 1 MHz clock)
    TIM4->ARR = 0xFFFF; // Set auto-reload value to maximum
    TIM4->CNT = 0; // Initialize counter to 0

    TIM4->CR1 |= TIM4_CR1_CEN(1); // Enable the timer

}



void delay_us(uint32_t us) {
    TIM4->CNT = 0; // Reset counter
    while (TIM4->CNT < us); // Wait until the counter reaches the desired delay
}

void delay_ms(uint32_t ms) {
    while (ms --)
    {
        delay_us(1000); // Call delay_us for 1000 microseconds (1 millisecond)
    }
}

void delay_s(uint32_t s) {
    while (s --)
    {
        delay_ms(1000); // Call delay_ms for 1000 milliseconds (1 second)
    }
}

