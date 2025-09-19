/*
 * SRF05.c
 *
 *  Created on: Sep 16, 2025
 *      Author: ADMIN
 */


#include "STM32F103C8.h"
#include"INTERRUPT.h"
#include "DELAYTIMER.h"
#include "SRF05.h"

volatile uint32_t ic_rising = 0;
volatile uint32_t ic_falling = 0;
volatile uint8_t capture_done = 0;

void SRF05_Init(void){

    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN(1); // Enable clock for GPIOA
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN(1); // Enable clock for TIM3

    // PA5(TRIDER) = Output Push-Pull, 50MHz
    GPIOA->CRL &= ~(GPIOA_CRL_MODE5_MASK | GPIOA_CRL_CNF5_MASK);
    GPIOA->CRL |= GPIOA_CRL_MODE5(0x03) | GPIOA_CRL_CNF5(0x00);

    // PA6(ECHO) = Input Floating
    GPIOA->CRL &= ~(GPIOA_CRL_MODE6_MASK | GPIOA_CRL_CNF6_MASK);
    GPIOA->CRL |= GPIOA_CRL_MODE6(0x00) | GPIOA_CRL_CNF6(0x01);

    // SET UP TIM3 for Input Capture on channel 1 (PA6)

    TIM3->CR1 &= ~TIM3_CR1_CEN_MASK; // Disable the timer during configuration
    TIM3->PSC = 72 - 1; // Set prescaler to 72-1 (for 1 MHz clock)
    TIM3->ARR = 0xFFFF; // Set auto-reload value to maximum
    TIM3->CNT = 0; // Initialize counter to 0

    // Configure channel 1 as input, IC1 mapped on TI1
    TIM3->CCMR1 &= ~(TIM3_CCMR1_CC1S_MASK);
    TIM3->CCMR1 |= TIM3_CCMR1_CC1S(1); // CC1S = 01

    TIM3->CCER &= ~(TIM3_CCER_CC1E_MASK | TIM3_CCER_CC1P_MASK); // Clear CC1E and CC1P bits
    TIM3->CCER |= (TIM3_CCER_CC1E(1) | TIM3_CCER_CC1P(0)); // CC1E = 1 (enable), CC1P = 0 (rising edge)

    TIM3->DIER &= ~TIM3_DIER_CC1IE_MASK; // Disable CC1 interrupt during configuration
    TIM3->DIER |= TIM3_DIER_CC1IE(1); // Enable CC1 interrupt

    TIM3->CR1 |= TIM3_CR1_CEN(1); // Enable the timer

    NVIC_EnableIRQ(TIM3_IRQn); // Enable TIM3 interrupt in NVIC

}

float SRF05_GetDistance(void){
    uint32_t duration;

    GPIOA->BSRR = GPIOA_BSRR_BS5(1); // Set PA5 high
    delay_us(10); // Wait for 10 microseconds
    GPIOA->BRR = GPIOA_BRR_BR5(1); // Set PA5 low

    capture_done = 0;
    while(!capture_done);

    if (ic_falling >= ic_rising)
        duration = ic_falling - ic_rising;
    else
        duration = (0xFFFF - ic_rising) + ic_falling;

    return duration / 58.0f; // Convert duration to distance in cm

}

void TIM3_IRQHandler(void){
    if(TIM3->SR & TIM3_SR_CC1IF_MASK){
        if ((TIM3->CCER & TIM3_CCER_CC1P_MASK)==0) //RISING EDGE
        {
            ic_rising = TIM3->CCR1;
            TIM3->CCER |= TIM3_CCER_CC1P(1); // Set to capture on falling edge
        }
        else // FALLING EDGE
        {
            ic_falling = TIM3->CCR1;
            TIM3->CCER &= ~TIM3_CCER_CC1P_MASK; // Set to capture on rising edge
            capture_done = 1; // Capture complete
        }
        TIM3->SR &= ~TIM3_SR_CC1IF_MASK; // Clear interrupt flag
    }
}
