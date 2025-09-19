/*
 * INTERRUPT.c
 *
 *  Created on: Sep 13, 2025
 *      Author: ADMIN
 */


#include "STM32F103C8.h"
#include "INTERRUPT.h"


// ENable interrupt in NVIC
void NVIC_EnableIRQ(IRQn_Type IRQn){
    if(IRQn >= 0 && IRQn < 60){
        NVIC->ISER[IRQn / 32] = (1U << (IRQn % 32));
    }
}

void NVIC_DisableIRQ(IRQn_Type IRQn){
    if(IRQn >= 0 && IRQn < 60){
        NVIC->ICER[IRQn / 32] = (1U << (IRQn % 32));
    }
}

void NVIC_SetPendingIRQ(IRQn_Type IRQn){
    if(IRQn >= 0 && IRQn < 60){
        NVIC->ISPR[IRQn / 32] = (1U << (IRQn % 32));
    }
}

void NVIC_ClearPendingIRQ(IRQn_Type IRQn){
    if(IRQn >= 0 && IRQn < 60){
        NVIC->ICPR[IRQn / 32] = (1U << (IRQn % 32));
    }
}

uint32_t NVIC_GetActive(IRQn_Type IRQn){
    if(IRQn >= 0 && IRQn < 60){
        return (NVIC->IABR[IRQn >> 5] & (1U << (IRQn & 0x1F))) ? 1U : 0U;
    }
    return 0;
}

void NVIC_SetPriority(IRQn_Type IRQn, uint32_t priority){
    if(IRQn >= 0 && IRQn < 60){
        NVIC->IPR[IRQn] = (priority & 0x0F) << 4; // Only upper 4 bits are used
    }
}

uint32_t NVIC_GetPriority(IRQn_Type IRQn){
    if(IRQn >= 0 && IRQn < 60){
        return (NVIC->IPR[IRQn] >> 4) & 0x0F; // Only upper 4 bits are used
    }
    return 0; // Invalid IRQn
}