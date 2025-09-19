/*
 * DELAYTIMER.h
 *
 *  Created on: Aug 5, 2025
 *      Author: ADMIN
 */

#ifndef DELAYTIMER_H_
#define DELAYTIMER_H_


void TIM4_Init(void);

void delay_us(uint32_t us);

void delay_ms(uint32_t ms);

void delay_s(uint32_t s);


#endif /* DELAYTIMER_H_ */
