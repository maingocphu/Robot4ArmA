/*
 * INTERRUPT.h
 *
 *  Created on: Sep 13, 2025
 *      Author: ADMIN
 */

#ifndef INC_INTERRUPT_H_
#define INC_INTERRUPT_H_

typedef enum{
    EXTI0_IRQn = 6,
    EXTI1_IRQn = 7,
    EXTI2_IRQn = 8,
    EXTI3_IRQn = 9,
    EXTI4_IRQn = 10,
    EXTI9_5_IRQn = 23,
    EXTI15_10_IRQn = 40,

    USART1_IRQn = 37,
    UART2_IRQn = 38,
    UART3_IRQn = 39,

    TIM1_UP_IRQn = 25,
    TIM2_IRQn = 28,
    TIM3_IRQn = 29,
    TIM4_IRQn = 30,

    I2C1_EV_IRQn = 31,
    I2C1_ER_IRQn = 32
}IRQn_Type;

void NVIC_EnableIRQ(IRQn_Type IRQn);
void NVIC_DisableIRQ(IRQn_Type IRQn);
void NVIC_SetPendingIRQ(IRQn_Type IRQn);
void NVIC_ClearPendingIRQ(IRQn_Type IRQn);
uint32_t NVIC_GetActive(IRQn_Type IRQn);
void NVIC_SetPriority(IRQn_Type IRQn, uint32_t priority);
uint32_t NVIC_GetPriority(IRQn_Type IRQn);

#endif /* INC_INTERRUPT_H_ */
