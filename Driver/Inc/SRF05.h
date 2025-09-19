/*
 * SRF05.h
 *
 *  Created on: Sep 16, 2025
 *      Author: ADMIN
 */

#ifndef INC_SRF05_H_
#define INC_SRF05_H_

void SRF05_Init(void);

float SRF05_GetDistance(void);

void TIM3_IRQHandler(void);

#endif /* INC_SRF05_H_ */
