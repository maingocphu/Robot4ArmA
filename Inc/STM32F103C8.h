/*
 * STM32F103C8.h
 *
 *  Created on: Aug 4, 2025
 *      Author: ADMIN
 */

#ifndef STM32F103C8_H_
#define STM32F103C8_H_

#include <stdint.h>
#include <stdbool.h>



typedef struct {
    volatile uint32_t ACR;       // Access control register

} FLASH_TypeDef;

#define FLASH_BASE (0x40022000UL)
#define FLASH ((FLASH_TypeDef *) FLASH_BASE)

#define FLASH_ACR_LATENCY_MASK (0x7U << 0) // Flash latency
#define FLASH_ACR_LATENCY_SHIFT (0U)
#define FLASH_ACR_LATENCY(x) (((x) << FLASH_ACR_LATENCY_SHIFT) & FLASH_ACR_LATENCY_MASK)

#define FLASH_ACR_PRFTBE_MASK (1U << 8) // Prefetch buffer enable
#define FLASH_ACR_PRFTBE_SHIFT (8U)
#define FLASH_ACR_PRFTBE(x) (((x) << FLASH_ACR_PRFTBE_SHIFT) & FLASH_ACR_PRFTBE_MASK)


typedef struct{
    volatile uint32_t CR;        // Clock control register
    volatile uint32_t CFGR;      // Clock configuration register
    volatile uint32_t CIR;       // Clock interrupt register
    volatile uint32_t APB2RSTR;  // APB2 peripheral reset register
    volatile uint32_t APB1RSTR;  // APB1 peripheral reset register
    volatile uint32_t AHBENR;    // AHB peripheral clock enable register
    volatile uint32_t APB2ENR;   // APB2 peripheral clock enable
    volatile uint32_t APB1ENR;   // APB1 peripheral clock enable register
    volatile uint32_t BDCR;      // Backup domain control register
    volatile uint32_t CSR;       // Control/status register

}RCC_TypeDef;

#define RCC_BASE (0x40021000UL)
#define RCC ((RCC_TypeDef *) RCC_BASE)

// Enable clock for GPIOA, GPIOB, GPIOC
#define RCC_APB2ENR_IOPAEN_MASK (1U << 2)  // I/O port A clock enable
#define RCC_APB2ENR_IOPAEN_SHIFT (2U)
#define RCC_APB2ENR_IOPAEN(x) (((x) << RCC_APB2ENR_IOPAEN_SHIFT) & RCC_APB2ENR_IOPAEN_MASK)

#define RCC_APB2ENR_IOPBEN_MASK (1U << 3)  // I/O port A clock enable
#define RCC_APB2ENR_IOPBEN_SHIFT (3U)
#define RCC_APB2ENR_IOPBEN(x) (((x) << RCC_APB2ENR_IOPBEN_SHIFT) & RCC_APB2ENR_IOPBEN_MASK)

#define RCC_APB2ENR_IOPCEN_MASK (1U << 4)  // I/O port C clock enable
#define RCC_APB2ENR_IOPCEN_SHIFT (4U)
#define RCC_APB2ENR_IOPCEN(x) (((x) << RCC_APB2ENR_IOPCEN_SHIFT) & RCC_APB2ENR_IOPCEN_MASK)

#define RCC_APB2ENR_AFIOEN_MASK (1U << 0)  // Alternate function I/O clock enable
#define RCC_APB2ENR_AFIOEN_SHIFT (0U)
#define RCC_APB2ENR_AFIOEN(x) (((x) << RCC_APB2ENR_AFIOEN_SHIFT) & RCC_APB2ENR_AFIOEN_MASK)

#define RCC_APB2ENR_USART1EN_MASK (1U << 14)  // USART1 clock enable
#define RCC_APB2ENR_USART1EN_SHIFT (14U)
#define RCC_APB2ENR_USART1EN(x) (((x) << RCC_APB2ENR_USART1EN_SHIFT) & RCC_APB2ENR_USART1EN_MASK)

// Enable clock for TIM2
#define RCC_APB1ENR_TIM2EN_MASK (1U << 0)  // Timer 2 clock enable
#define RCC_APB1ENR_TIM2EN_SHIFT (0U)
#define RCC_APB1ENR_TIM2EN(x) (((x) << RCC_APB1ENR_TIM2EN_SHIFT) & RCC_APB1ENR_TIM2EN_MASK)

// Enable clock for TIM3
#define RCC_APB1ENR_TIM3EN_MASK (1U << 1)  // Timer 3 clock enable
#define RCC_APB1ENR_TIM3EN_SHIFT (1U)
#define RCC_APB1ENR_TIM3EN(x) (((x) << RCC_APB1ENR_TIM3EN_SHIFT) & RCC_APB1ENR_TIM3EN_MASK)

// enable clock for TIM4
#define RCC_APB1ENR_TIM4EN_MASK (1U << 2)  // Timer 4 clock enable
#define RCC_APB1ENR_TIM4EN_SHIFT (2U)
#define RCC_APB1ENR_TIM4EN(x) (((x) << RCC_APB1ENR_TIM4EN_SHIFT) & RCC_APB1ENR_TIM4EN_MASK)

// Enable clock for I2C1
#define RCC_APB1ENR_I2C1EN_MASK (1U << 21)
#define RCC_APB1ENR_I2C1EN_SHIFT (21U)
#define RCC_APB1ENR_I2C1EN(x) (((x) << RCC_APB1ENR_I2C1EN_SHIFT) & RCC_APB1ENR_I2C1EN_MASK)

//Clock configuration HSE register

#define RCC_CR_HSEON_MASK (1U << 16) // HSE clock enable
#define RCC_CR_HSEON_SHIFT (16U)
#define RCC_CR_HSEON(x) (((x) << RCC_CR_HSEON_SHIFT) & RCC_CR_HSEON_MASK)

#define RCC_CR_HSERDY (1U << 17) // HSE clock ready

#define RCC_CR_PLLON_MASK (1U << 24) // PLL enable
#define RCC_CR_PLLON_SHIFT (24U)
#define RCC_CR_PLLON(x) (((x) << RCC_CR_PLLON_SHIFT) & RCC_CR_PLLON_MASK)

#define RCC_CR_PLLRDY (1U << 25) // PLL clock ready

#define RCC_CFGR_SW_MASK (0x3U << 0) // System clock switch
#define RCC_CFGR_SW_SHIFT (0U)
#define RCC_CFGR_SW(x) (((x) << RCC_CFGR_SW_SHIFT) & RCC_CFGR_SW_MASK)

#define RCC_CFGR_SWS_MASK (0x3U << 2) // System clock switch status
#define RCC_CFGR_SWS_PLL (0x2U << 2) // PLL used as system clock

#define RCC_CFGR_PLLSRC_MASK (0x3U << 16) // PLL clock source
#define RCC_CFGR_PLLSRC_SHIFT (16U)
#define RCC_CFGR_PLLSRC(x) (((x) << RCC_CFGR_PLLSRC_SHIFT) & RCC_CFGR_PLLSRC_MASK)

#define RCC_CFGR_PLLMULL_MASK (0xFU << 18) // PLL multiplication factor
#define RCC_CFGR_PLLMULL_SHIFT (18U)
#define RCC_CFGR_PLLMULL(x) (((x) << RCC_CFGR_PLLMULL_SHIFT) & RCC_CFGR_PLLMULL_MASK)

#define RCC_CFGR_PPRE1_MASK (0x7U << 8) // APB1 prescaler
#define RCC_CFGR_PPRE1_SHIFT (8U)
#define RCC_CFGR_PPRE1(x) (((x) << RCC_CFGR_PPRE1_SHIFT) & RCC_CFGR_PPRE1_MASK)



typedef struct {
    volatile uint32_t CRL;      // Port configuration register low
    volatile uint32_t CRH;      // Port configuration register high
    volatile uint32_t IDR;      // Port input data register
    volatile uint32_t ODR;      // Port output data register
    volatile uint32_t BSRR;     // Port bit set/reset register
    volatile uint32_t BRR;      // Port bit reset register
    volatile uint32_t LCKR;     // Port configuration lock register
} GPIO_TypeDef;

#define GPIOA_BASE (0x40010800UL)
#define GPIOA ((GPIO_TypeDef *) GPIOA_BASE)

#define GPIOA_CRL_MODE0_MASK (0x3U << 0)  // Mode for pin 0
#define GPIOA_CRL_CNF0_MASK (0x3U << 2) // Configuration for pin 0
#define GPIOA_CRL_MODE0_SHIFT (0U)
#define GPIOA_CRL_CNF0_SHIFT (2U)
#define GPIOA_CRL_MODE0(x) (((x) << GPIOA_CRL_MODE0_SHIFT) & GPIOA_CRL_MODE0_MASK)
#define GPIOA_CRL_CNF0(x) (((x) << GPIOA_CRL_CNF0_SHIFT) & GPIOA_CRL_CNF0_MASK)

#define GPIOA_CRL_MODE1_MASK (0x3U << 4)  // Mode for pin 1
#define GPIOA_CRL_CNF1_MASK (0x3U << 6) // Configuration for pin 1
#define GPIOA_CRL_MODE1_SHIFT (4U)
#define GPIOA_CRL_CNF1_SHIFT (6U)
#define GPIOA_CRL_MODE1(x) (((x) << GPIOA_CRL_MODE1_SHIFT) & GPIOA_CRL_MODE1_MASK)
#define GPIOA_CRL_CNF1(x) (((x) << GPIOA_CRL_CNF1_SHIFT) & GPIOA_CRL_CNF1_MASK)

#define GPIOA_CRL_MODE2_MASK (0x3U << 8)  // Mode for pin 2
#define GPIOA_CRL_CNF2_MASK (0x3U << 10) // Configuration for pin 2
#define GPIOA_CRL_MODE2_SHIFT (8U)
#define GPIOA_CRL_CNF2_SHIFT (10U)
#define GPIOA_CRL_MODE2(x) (((x) << GPIOA_CRL_MODE2_SHIFT) & GPIOA_CRL_MODE2_MASK)
#define GPIOA_CRL_CNF2(x) (((x) << GPIOA_CRL_CNF2_SHIFT) & GPIOA_CRL_CNF2_MASK)

#define GPIOA_CRL_MODE3_MASK (0x3U << 12)  // Mode for pin 3
#define GPIOA_CRL_CNF3_MASK (0x3U << 14) // Configuration for pin 3
#define GPIOA_CRL_MODE3_SHIFT (12U)
#define GPIOA_CRL_CNF3_SHIFT (14U)
#define GPIOA_CRL_MODE3(x) (((x) << GPIOA_CRL_MODE3_SHIFT) & GPIOA_CRL_MODE3_MASK)
#define GPIOA_CRL_CNF3(x) (((x) << GPIOA_CRL_CNF3_SHIFT) & GPIOA_CRL_CNF3_MASK)

#define GPIOA_CRL_MODE5_MASK (0x3U << 20)  // Mode for pin 5
#define GPIOA_CRL_CNF5_MASK (0x3U << 22) // Configuration for pin 5
#define GPIOA_CRL_MODE5_SHIFT (20U)
#define GPIOA_CRL_CNF5_SHIFT (22U)
#define GPIOA_CRL_MODE5(x) (((x) << GPIOA_CRL_MODE5_SHIFT) & GPIOA_CRL_MODE5_MASK)
#define GPIOA_CRL_CNF5(x) (((x) << GPIOA_CRL_CNF5_SHIFT) & GPIOA_CRL_CNF5_MASK)

#define GPIOA_CRL_MODE6_MASK (0x3U << 24)  // Mode for pin 6
#define GPIOA_CRL_CNF6_MASK (0x3U << 26) // Configuration for pin 6
#define GPIOA_CRL_MODE6_SHIFT (24U)
#define GPIOA_CRL_CNF6_SHIFT (26U)
#define GPIOA_CRL_MODE6(x) (((x) << GPIOA_CRL_MODE6_SHIFT) & GPIOA_CRL_MODE6_MASK)
#define GPIOA_CRL_CNF6(x) (((x) << GPIOA_CRL_CNF6_SHIFT) & GPIOA_CRL_CNF6_MASK)

#define GPIOA_CRH_MODE9_MASK (0x3U << 4)  // Mode for pin 9
#define GPIOA_CRH_CNF9_MASK (0x3U << 6) // Configuration for pin 9
#define GPIOA_CRH_MODE9_SHIFT (4U)
#define GPIOA_CRH_CNF9_SHIFT (6U)
#define GPIOA_CRH_MODE9(x) (((x) << GPIOA_CRH_MODE9_SHIFT) & GPIOA_CRH_MODE9_MASK)
#define GPIOA_CRH_CNF9(x) (((x) << GPIOA_CRH_CNF9_SHIFT) & GPIOA_CRH_CNF9_MASK)

#define GPIOA_CRH_MODE10_MASK (0x3U << 8)  // Mode for pin 10
#define GPIOA_CRH_CNF10_MASK (0x3U << 10) // Configuration for pin 10
#define GPIOA_CRH_MODE10_SHIFT (8U)
#define GPIOA_CRH_CNF10_SHIFT (10U)
#define GPIOA_CRH_MODE10(x) (((x) << GPIOA_CRH_MODE10_SHIFT) & GPIOA_CRH_MODE10_MASK)
#define GPIOA_CRH_CNF10(x) (((x) << GPIOA_CRH_CNF10_SHIFT) & GPIOA_CRH_CNF10_MASK)

#define GPIOA_BSRR_BS5_MASK (1U << 5) // Set bit 5
#define GPIOA_BSRR_BS5_SHIFT (5U)
#define GPIOA_BSRR_BS5(x) (((x) << GPIOA_BSRR_BS5_SHIFT) & GPIOA_BSRR_BS5_MASK)

#define GPIOA_BRR_BR5_MASK (1U << 5) // Reset bit 5
#define GPIOA_BRR_BR5_SHIFT (5U)
#define GPIOA_BRR_BR5(x) (((x) << GPIOA_BRR_BR5_SHIFT) & GPIOA_BRR_BR5_MASK)


#define GPIOB_BASE (0x40010C00UL)
#define GPIOB ((GPIO_TypeDef *) GPIOB_BASE)

#define GPIOB_CRL_MODE6_MASK (0x3U << 24) // Mode for pin 6
#define GPIOB_CRL_CNF6_MASK (0x3U << 26) // Configuration for pin 6
#define GPIOB_CRL_MODE6_SHIFT (24U)
#define GPIOB_CRL_CNF6_SHIFT (26U)
#define GPIOB_CRL_MODE6(x) (((x) << GPIOB_CRL_MODE6_SHIFT) & GPIOB_CRL_MODE6_MASK)
#define GPIOB_CRL_CNF6(x) (((x) << GPIOB_CRL_CNF6_SHIFT) & GPIOB_CRL_CNF6_MASK)

#define GPIOB_CRL_MODE7_MASK (0x3U << 28) // Mode for pin 7
#define GPIOB_CRL_CNF7_MASK (0x3U << 30) // Configuration for pin 7
#define GPIOB_CRL_MODE7_SHIFT (28U)
#define GPIOB_CRL_CNF7_SHIFT (30U)
#define GPIOB_CRL_MODE7(x) (((x) << GPIOB_CRL_MODE7_SHIFT) & GPIOB_CRL_MODE7_MASK)
#define GPIOB_CRL_CNF7(x) (((x) << GPIOB_CRL_CNF7_SHIFT) & GPIOB_CRL_CNF7_MASK)



#define GPIOC_BASE (0x40011000U)
#define GPIOC ((GPIO_TypeDef *) GPIOC_BASE)


typedef struct {
    volatile uint32_t CR1;       // Control register 1
    volatile uint32_t CR2;       // Control register 2
    volatile uint32_t SMCR;      // Slave mode control register
    volatile uint32_t DIER;      // DMA/interrupt enable register
    volatile uint32_t SR;        // Status register
    volatile uint32_t EGR;       // Event generation register
    volatile uint32_t CCMR1;     // Capture/compare mode register 1
    volatile uint32_t CCMR2;     // Capture/compare mode register 2
    volatile uint32_t CCER;      // Capture/compare enable register
    volatile uint32_t CNT;       // Counter register
    volatile uint32_t PSC;       // Prescaler register
    volatile uint32_t ARR;       // Auto-reload register
    volatile uint32_t RCR;       // Repetition counter register
    volatile uint32_t CCR1;      // Capture/compare register 1
    volatile uint32_t CCR2;      // Capture/compare register 2
    volatile uint32_t CCR3;      // Capture/compare register 3
    volatile uint32_t CCR4;      // Capture/compare register 4
    volatile uint32_t DCR;       // DMA control register
    volatile uint32_t DMAR;      // DMA address for full transfer
} TIM_TypeDef;

#define TIM2_BASE (0x40000000UL)
#define TIM2 ((TIM_TypeDef *) TIM2_BASE)

#define TIM3_BASE (0x40000400UL)
#define TIM3 ((TIM_TypeDef *) TIM3_BASE)

#define TIM4_BASE (0x40000800UL)
#define TIM4 ((TIM_TypeDef *) TIM4_BASE)

#define TIM2_CR1_CEN_MASK (1U << 0)        // Counter enable
#define TIM2_CR1_CEN_SHIFT (0U)
#define TIM2_CR1_CEN(x) (((x) << TIM2_CR1_CEN_SHIFT) & TIM2_CR1_CEN_MASK)

#define TIM2_CR1_DIR_MASK (1U << 4)       // Update disable
#define TIM2_CR1_DIR_SHIFT (4U)
#define TIM2_CR1_DIR(x) (((x) << TIM2_CR1_DIR_SHIFT) & TIM2_CR1_DIR_MASK)

#define TIM2_CR1_ARPE_MASK (1U << 7)       // Auto-reload preload enable
#define TIM2_CR1_ARPE_SHIFT (7U)
#define TIM2_CR1_ARPE(x) (((x) << TIM2_CR1_ARPE_SHIFT) & TIM2_CR1_ARPE_MASK)

#define TIM2_CCMR1_OC1M_MASK (0x7U << 4) // Output compare 1 mode
#define TIM2_CCMR1_OC1M_SHIFT (4U)
#define TIM2_CCMR1_OC1M(x) (((x) << TIM2_CCMR1_OC1M_SHIFT) & TIM2_CCMR1_OC1M_MASK)

#define TIM2_CCMR1_OC1PE_MASK (1U << 3) // Output compare 1 preload enable
#define TIM2_CCMR1_OC1PE_SHIFT (3U)
#define TIM2_CCMR1_OC1PE(x) (((x) << TIM2_CCMR1_OC1PE_SHIFT) & TIM2_CCMR1_OC1PE_MASK)

#define TIM2_CCMR1_OC2M_MASK (0x7U << 12) // Output compare 2 mode
#define TIM2_CCMR1_OC2M_SHIFT (12U)
#define TIM2_CCMR1_OC2M(x) (((x) << TIM2_CCMR1_OC2M_SHIFT) & TIM2_CCMR1_OC2M_MASK)

#define TIM2_CCMR1_OC2PE_MASK (1U << 11) // Output compare 2 preload enable
#define TIM2_CCMR1_OC2PE_SHIFT (11U)
#define TIM2_CCMR1_OC2PE(x) (((x) << TIM2_CCMR1_OC2PE_SHIFT) & TIM2_CCMR1_OC2PE_MASK)

#define TIM2_CCMR2_OC3M_MASK (0x7U << 4) // Output compare 3 mode
#define TIM2_CCMR2_OC3M_SHIFT (4U)
#define TIM2_CCMR2_OC3M(x) (((x) << TIM2_CCMR2_OC3M_SHIFT) & TIM2_CCMR2_OC3M_MASK)

#define TIM2_CCMR2_OC3PE_MASK (1U << 3) // Output compare 3 preload enable
#define TIM2_CCMR2_OC3PE_SHIFT (3U)
#define TIM2_CCMR2_OC3PE(x) (((x) << TIM2_CCMR2_OC3PE_SHIFT) & TIM2_CCMR2_OC3PE_MASK)

#define TIM2_CCMR2_OC4M_MASK (0x7U << 12) // Output compare 4 mode
#define TIM2_CCMR2_OC4M_SHIFT (12U)
#define TIM2_CCMR2_OC4M(x) (((x) << TIM2_CCMR2_OC4M_SHIFT) & TIM2_CCMR2_OC4M_MASK)

#define TIM2_CCMR2_OC4PE_MASK (1U << 11) // Output compare 4 preload enable
#define TIM2_CCMR2_OC4PE_SHIFT (11U)
#define TIM2_CCMR2_OC4PE(x) (((x) << TIM2_CCMR2_OC4PE_SHIFT) & TIM2_CCMR2_OC4PE_MASK)

#define TIM2_CCER_CC1E_MASK (1U << 0) // Capture/compare 1 output enable
#define TIM2_CCER_CC1E_SHIFT (0U)
#define TIM2_CCER_CC1E(x) (((x) << TIM2_CCER_CC1E_SHIFT) & TIM2_CCER_CC1E_MASK)

#define TIM2_CCER_CC2E_MASK (1U << 4) // Capture/compare 2 output enable
#define TIM2_CCER_CC2E_SHIFT (4U)
#define TIM2_CCER_CC2E(x) (((x) << TIM2_CCER_CC2E_SHIFT) & TIM2_CCER_CC2E_MASK)

#define TIM2_CCER_CC3E_MASK (1U << 8) // Capture/compare 3 output enable
#define TIM2_CCER_CC3E_SHIFT (8U)
#define TIM2_CCER_CC3E(x) (((x) << TIM2_CCER_CC3E_SHIFT) & TIM2_CCER_CC3E_MASK)

#define TIM2_CCER_CC4E_MASK (1U << 12) // Capture/compare 4 output enable
#define TIM2_CCER_CC4E_SHIFT (12U)
#define TIM2_CCER_CC4E(x) (((x) << TIM2_CCER_CC4E_SHIFT) & TIM2_CCER_CC4E_MASK)
// Configuration for TIM3

#define TIM3_CR1_CEN_MASK (1U << 0)        // Counter enable
#define TIM3_CR1_CEN_SHIFT (0U)
#define TIM3_CR1_CEN(x) (((x) << TIM3_CR1_CEN_SHIFT) & TIM3_CR1_CEN_MASK)

#define TIM3_CR1_DIR_MASK (1U << 4)       // Update disable
#define TIM3_CR1_DIR_SHIFT (4U)
#define TIM3_CR1_DIR(x) (((x) << TIM3_CR1_DIR_SHIFT) & TIM3_CR1_DIR_MASK)

#define TIM3_CCMR1_CC1S_MASK (0x3U << 0) // Capture/compare 1 selection
#define TIM3_CCMR1_CC1S_SHIFT (0U)
#define TIM3_CCMR1_CC1S(x) (((x) << TIM3_CCMR1_CC1S_SHIFT) & TIM3_CCMR1_CC1S_MASK)

#define TIM3_CCER_CC1E_MASK (1U << 0) // Capture/compare 1 output enable
#define TIM3_CCER_CC1E_SHIFT (0U)
#define TIM3_CCER_CC1E(x) (((x) << TIM3_CCER_CC1E_SHIFT) & TIM3_CCER_CC1E_MASK)

#define TIM3_CCER_CC1P_MASK (1U << 1) // Capture/compare 1 output polarity
#define TIM3_CCER_CC1P_SHIFT (1U)
#define TIM3_CCER_CC1P(x) (((x) << TIM3_CCER_CC1P_SHIFT) & TIM3_CCER_CC1P_MASK)

#define TIM3_DIER_CC1IE_MASK (1U << 1) // Capture/compare 1 interrupt enable
#define TIM3_DIER_CC1IE_SHIFT (1U)
#define TIM3_DIER_CC1IE(x) (((x) << TIM3_DIER_CC1IE_SHIFT) & TIM3_DIER_CC1IE_MASK)

#define TIM3_SR_CC1IF_MASK (1U << 1) // Capture/compare 1 interrupt flag
#define TIM3_SR_CC1IF_SHIFT (1U)
#define TIM3_SR_CC1IF(x) (((x) << TIM3_SR_CC1IF_SHIFT) & TIM3_SR_CC1IF_MASK)



// Configuration for TIM4


#define TIM4_CR1_CEN_MASK (1U << 0)        // Counter enable
#define TIM4_CR1_CEN_SHIFT (0U)
#define TIM4_CR1_CEN(x) (((x) << TIM4_CR1_CEN_SHIFT) & TIM4_CR1_CEN_MASK)

#define TIM4_CR1_DIR_MASK (1U << 4)       // Update disable
#define TIM4_CR1_DIR_SHIFT (4U)
#define TIM4_CR1_DIR(x) (((x) << TIM4_CR1_DIR_SHIFT) & TIM4_CR1_DIR_MASK)


typedef struct {
    volatile uint32_t CR1;       // Control register 1
    volatile uint32_t CR2;       // Control register 2
    volatile uint32_t OAR1;      // Own address register 1
    volatile uint32_t OAR2;      // Own address register 2
    volatile uint32_t DR;        // Data register
    volatile uint32_t SR1;       // Status register 1
    volatile uint32_t SR2;       // Status register 2
    volatile uint32_t CCR;       // Clock control register
    volatile uint32_t TRISE;     // TRISE register
} I2C_TypeDef;

#define I2C1_BASE (0x40005400UL)
#define I2C1 ((I2C_TypeDef *) I2C1_BASE)


#define I2C_CR1_PE_MASK (1U << 0)        // Peripheral enable
#define I2C_CR1_PE_SHIFT (0U)
#define I2C_CR1_PE(x) (((x) << I2C_CR1_PE_SHIFT) & I2C_CR1_PE_MASK)

#define I2C_CR1_START_MASK (1U << 8)    // Start generation
#define I2C_CR1_START_SHIFT (8U)
#define I2C_CR1_START(x) (((x) << I2C_CR1_START_SHIFT) & I2C_CR1_START_MASK)

#define I2C_CR1_STOP_MASK (1U << 9)     // Stop generation
#define I2C_CR1_STOP_SHIFT (9U)
#define I2C_CR1_STOP(x) (((x) << I2C_CR1_STOP_SHIFT) & I2C_CR1_STOP_MASK)

#define I2C_CR1_SWRST_MASK (1U << 15)   // Software reset
#define I2C_CR1_SWRST_SHIFT (15U)
#define I2C_CR1_SWRST(x) (((x) << I2C_CR1_SWRST_SHIFT) & I2C_CR1_SWRST_MASK)

#define I2C_CR2_FREQ_MASK (0x3FU << 0)  // Frequency
#define I2C_CR2_FREQ_SHIFT (0U)
#define I2C_CR2_FREQ(x) (((x) << I2C_CR2_FREQ_SHIFT) & I2C_CR2_FREQ_MASK)

#define I2C_DR_DR_MASK (0xFFU << 0 )        // Data register
#define I2C_DR_DR_SHIFT (0U)
#define I2C_DR_DR(x) (((x) << I2C_DR_DR_SHIFT) & I2C_DR_DR_MASK)

#define I2C_SR1_SB (1U << 0)        // Start bit

#define I2C_SR1_AF_MASK (1U << 4)        // Acknowledge failure
#define I2C_SR1_AF_SHIFT (4U)
#define I2C_SR1_AF(x) (((x) << I2C_SR1_AF_SHIFT) & I2C_SR1_AF_MASK)

#define I2C_SR1_ADDR (1U << 1)     // Address sent/received

#define I2C_SR1_BTF (1U << 2)      // Byte transfer finished

#define I2C_SR1_TXE (1U << 7)       // Data register empty

typedef struct {
    volatile uint32_t EVCR;      // 0x00
    volatile uint32_t MAPR;      // 0x04
    volatile uint32_t EXTICR1;   // 0x08
    volatile uint32_t EXTICR2;   // 0x0C
    volatile uint32_t EXTICR3;   // 0x10
    volatile uint32_t EXTICR4;   // 0x14
    volatile uint32_t MAPR2;     // 0x18
} AFIO_TypeDef;


#define AFIO_BASE   0x40010000UL

#define AFIO   ((AFIO_TypeDef*) AFIO_BASE)

typedef struct
{
    volatile uint32_t IMR;   // Interrupt mask register
    volatile uint32_t EMR;   // Event mask register
    volatile uint32_t RTSR;  // Rising trigger selection register
    volatile uint32_t FTSR;  // Falling trigger selection register
    volatile uint32_t SWIER; // Software interrupt event register
    volatile uint32_t PR;    // Pending register
}EXTI_TypeDef;

#define EXTI_BASE 0x40010400UL
#define EXTI ((EXTI_TypeDef *) EXTI_BASE)

#define EXTI_IMR_MR(x) (1U << (x)) // Interrupt mask on line x

#define EXTI_RTSR_TR(x) (1U << (x)) // Rising trigger event configuration bit of lin

#define EXTI_FTSR_TR(x) (1U << (x)) // Falling trigger event configuration bit of line x

#define EXTI_PR_PR(x) (1U << (x)) // Pending bit for line x

typedef struct
{
    uint32_t ISER[3];
    uint32_t RESERVED0[29];
    uint32_t ICER[3];
    uint32_t RESERVED1[29];
    uint32_t ISPR[3];
    uint32_t RESERVED2[29];
    uint32_t ICPR[3];
    uint32_t RESERVED3[29];
    uint32_t IABR[3];
    uint32_t RESERVED4[29];
    uint32_t IPR[20];
    uint32_t RESERVED5[695];
    uint32_t STIR;
}NVIC_TypeDef;

#define NVIC_BASE 0xE000E100UL
#define NVIC ((NVIC_TypeDef *) NVIC_BASE)



typedef struct
{
    volatile uint32_t SR;   // Status register
    volatile uint32_t DR;   // Data register
    volatile uint32_t BRR;  // Baud rate register
    volatile uint32_t CR1;  // Control register 1
    volatile uint32_t CR2;  // Control register 2
    volatile uint32_t CR3;  // Control register 3
    volatile uint32_t GTPR; // Guard time and prescaler register
}USART_TypeDef;

#define USART1_BASE 0x40013800UL
#define USART1 ((USART_TypeDef *) USART1_BASE)

#define USART_SR_RXNE (1U << 5) // Read data register not empty

#define USART_SR_TXE (1U << 7) // Transmit data register empty

#define USART_CR1_RE_MASK (1U << 2) // Receiver enable
#define USART_CR1_RE_SHIFT (2U)
#define USART_CR1_RE(x) (((x) << USART_CR1_RE_SHIFT) & USART_CR1_RE_MASK)

#define USART_CR1_TE_MASK (1U << 3) // Transmitter enable
#define USART_CR1_TE_SHIFT (3U)
#define USART_CR1_TE(x) (((x) << USART_CR1_TE_SHIFT) & USART_CR1_TE_MASK)

#define USART_CR1_UE_MASK (1U << 13) // USART enable
#define USART_CR1_UE_SHIFT (13U)
#define USART_CR1_UE(x) (((x) << USART_CR1_UE_SHIFT) & USART_CR1_UE_MASK)

#define USART_CR1_RXNEIE_MASK (1U << 5) // RXNE interrupt enable
#define USART_CR1_RXNEIE_SHIFT (5U)
#define USART_CR1_RXNEIE(x) (((x) << USART_CR1_RXNEIE_SHIFT) & USART_CR1_RXNEIE_MASK)


#endif /* STM32F103C8_H_ */
