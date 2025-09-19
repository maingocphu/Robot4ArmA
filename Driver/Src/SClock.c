/*
 * SClock.c
 *
 *  Created on: Aug 5, 2025
 *      Author: ADMIN
 */

#include "STM32F103C8.h"
#include "SClock.h"

void SystemClock_HSE_PLL_72MHZ(void){
    // enable HSE
    RCC->CR |= RCC_CR_HSEON(1); // Enable HSE
    while (!(RCC->CR & RCC_CR_HSERDY)); // Wait until H

    // configure Flash latency
    FLASH->ACR |= FLASH_ACR_PRFTBE(1); // Enable prefetch
    FLASH->ACR &= ~FLASH_ACR_PRFTBE_MASK;
    FLASH->ACR |= FLASH_ACR_LATENCY(2); // Set latency to 2 wait states

    // configure PLL: HSE as source, PLLMUL = 9 (72 MHz)
    RCC->CFGR |= RCC_CFGR_PLLSRC(1);
    RCC->CFGR &= ~RCC_CFGR_PLLMULL_MASK; // Clear PLLMUL bits
    RCC->CFGR |= RCC_CFGR_PLLMULL(0x07); // Set PLLMUL to 9 (HSE * 9 = 72 MHz)

    // enable PLL
    RCC->CR |= RCC_CR_PLLON(1); // Enable PLL
    while (!(RCC->CR & RCC_CR_PLLRDY)); // Wait until PLL is ready

    //chose PLL as system clock source
    RCC->CFGR &= ~RCC_CFGR_SW_MASK; // Clear SW bits
    RCC->CFGR |= RCC_CFGR_SW(0x02); // Set SW to 2 (PLL as system clock)
    while ((RCC->CFGR & RCC_CFGR_SWS_MASK) != RCC_CFGR_SWS_PLL); // Wait until PLL is used as system clock

    // configure APB1 prescaler to 2 (36 MHz)
    RCC->CFGR &= ~RCC_CFGR_PPRE1_MASK; // Clear PPRE1 bits
    RCC->CFGR |= RCC_CFGR_PPRE1(0x04); // Set PPRE1 to 4 (APB1 clock = 72 MHz / 2 = 36 MHz)


}

