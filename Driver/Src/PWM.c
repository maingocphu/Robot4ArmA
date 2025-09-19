/*
 * PWM.c
 *
 *  Created on: Aug 31, 2025
 *      Author: ADMIN
 */
#include "STM32F103C8.h"
#include "PWM.h"

 void PWM_Init(void){

    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN(1); // Enable clock for TIM2
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN(1); // Enable clock for GPIOA
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN(1); // Enable clock for AFIO
    AFIO->MAPR |= 0; // No remapping for TIM2

    // PA0 (TIM2_CH1), PA1 (TIM2_CH2), PA2 (TIM2_CH3), PA3 (TIM2_CH4) = Alternate Push-Pull, 50MHz
   GPIOA->CRL &= ~(GPIOA_CRL_MODE0_MASK | GPIOA_CRL_CNF0_MASK|
                    GPIOA_CRL_MODE1_MASK | GPIOA_CRL_CNF1_MASK |
                    GPIOA_CRL_MODE2_MASK | GPIOA_CRL_CNF2_MASK |
                    GPIOA_CRL_MODE3_MASK | GPIOA_CRL_CNF3_MASK);

    GPIOA->CRL |=GPIOA_CRL_CNF0(0x02) |GPIOA_CRL_MODE0(0x03) |
                GPIOA_CRL_MODE1(0x03) | GPIOA_CRL_CNF1(0x02)
                | GPIOA_CRL_MODE2(0x03) | GPIOA_CRL_CNF2(0x02)
                | GPIOA_CRL_MODE3(0x03) | GPIOA_CRL_CNF3(0x02);

    // Configure TIM2 for PWM
    TIM2->CR1 &= ~TIM2_CR1_CEN_MASK; // Disable the timer during configuration
    TIM2->PSC = 72 - 1; // Set prescaler to 72-1 (for 1 MHz clock)
    TIM2->ARR = 20000 - 1; // Set auto-reload value for 20ms period (50Hz)


   TIM2->CCR1 = 1500; // Set duty cycle for channel 1 (1.5ms pulse width)
    TIM2->CCR2 = 1500; // Set duty cycle for channel 2 (1.5ms pulse width)
    TIM2->CCR3 = 1500; // Set duty cycle for channel 3 (1.5ms pulse width)
    TIM2->CCR4 = 1500; // Set duty cycle for channel 4 (1.5ms pulse width)


    // Configure PWM mode 1 for all channels and enable preload

    TIM2->CCMR1 &= ~(TIM2_CCMR1_OC1M_MASK | TIM2_CCMR1_OC1PE_MASK);
    TIM2->CCMR1 |= (TIM2_CCMR1_OC1M(6) | TIM2_CCMR1_OC1PE(1));

    /* CH2 (bits 14:12 = OC2M, bit11 = OC2PE) */
    TIM2->CCMR1 &= ~(TIM2_CCMR1_OC2M_MASK | TIM2_CCMR1_OC2PE_MASK);
    TIM2->CCMR1 |= (TIM2_CCMR1_OC2M(6) | TIM2_CCMR1_OC2PE(1));

    /* CH3 (CCMR2 bits 6:4 = OC3M, bit3 = OC3PE) */
    TIM2->CCMR2 &= ~(TIM2_CCMR2_OC3M_MASK | TIM2_CCMR2_OC3PE_MASK);
    TIM2->CCMR2 |= (TIM2_CCMR2_OC3M(6) | TIM2_CCMR2_OC3PE(1));

    /* CH4 (CCMR2 bits 14:12 = OC4M, bit11 = OC4PE) */
    TIM2->CCMR2 &= ~(TIM2_CCMR2_OC4M_MASK | TIM2_CCMR2_OC4PE_MASK);
    TIM2->CCMR2 |= (TIM2_CCMR2_OC4M(6) | TIM2_CCMR2_OC4PE(1));

    TIM2->CR1 |= TIM2_CR1_ARPE(1); // Enable auto-reload preload
    TIM2->EGR = 1;  // TIM_EGR_UG = 1 (generate update)

    TIM2->CCER &= ~( TIM2_CCER_CC1E_MASK | TIM2_CCER_CC3E_MASK | TIM2_CCER_CC4E_MASK); // Clear CCxE bits
    TIM2->CCER |=  TIM2_CCER_CC1E(1)|TIM2_CCER_CC2E(1) | TIM2_CCER_CC3E(1) | TIM2_CCER_CC4E(1); // Enable all channels
    TIM2->CR1 |= TIM2_CR1_CEN(1); // Enable the timer


 }
 void PWM_SetServoAngle(uint8_t channel, float angle) {
    if(angle < 0.0f) angle = 0.0f;
    if(angle > 180.0f) angle = 180.0f;

    uint16_t pulse = 500 + (uint16_t)((angle / 180.0f) * 2000.0f);

    switch(channel) {
        case 1: TIM2->CCR1 = pulse; break;
        case 2: TIM2->CCR2 = pulse; break;
        case 3: TIM2->CCR3 = pulse; break;
        case 4: TIM2->CCR4 = pulse; break;
        default: break;
    }
}


