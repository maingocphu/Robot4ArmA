/*
 * I2C.c
 *
 *  Created on: Aug 12, 2025
 *      Author: ADMIN
 */


#include "STM32F103C8.h"
#include "I2C.h"

void I2C1_Init(void){

    RCC-> APB2ENR |= RCC_APB2ENR_IOPBEN(1); // Enable clock for GPIOB
    RCC-> APB1ENR |= RCC_APB1ENR_I2C1EN(1); // Enable clock for I2C1

    // PB6 (SCL), PB7 (SDA) = Alternate Open-Drain, 50MHz
    GPIOB-> CRL &= ~(GPIOB_CRL_MODE6_MASK | GPIOB_CRL_CNF6_MASK); // Clear mode and configuration for PB6
    GPIOB-> CRL |= GPIOB_CRL_MODE6(0x03) | GPIOB_CRL_CNF6(0x03); // Set PB6 to Alternate Function Open-Drain
    GPIOB-> CRL &= ~(GPIOB_CRL_MODE7_MASK | GPIOB_CRL_CNF7_MASK); // Clear mode and configuration for PB7
    GPIOB-> CRL |= GPIOB_CRL_MODE7(0x03) | GPIOB_CRL_CNF7(0x3); // Set PB7 to Alternate Function Open-Drain

    // reset I2C1
    I2C1-> CR1 &= ~I2C_CR1_PE_MASK; // Disable I2C1 peripheral
    I2C1-> CR1 |= I2C_CR1_SWRST(1); // Set software reset bit
    I2C1-> CR1 &= ~I2C_CR1_SWRST_MASK; // Clear software reset bit


    // configure I2C1
    I2C1-> CR2 |= I2C_CR2_FREQ(36); // Set clock frequency to 36 MHz
    I2C1-> CCR = 180; // Set clock control register for 100 kHz (assuming 36 MHz clock)
    I2C1-> TRISE = 37; // Set maximum rise time for
    I2C1-> CR1 = I2C_CR1_PE(1); // Enable I2C1 peripheral

}

bool I2C_MasterscanAddress(I2C_TypeDef *base, uint8_t address){
    bool match = false;
    uint8_t temp;
    uint32_t timeout;

    base-> CR1 |= I2C_CR1_START(1); // Generate start condition

    timeout = 5000; // Set a timeout for the operation
    while (!(base-> SR1 & I2C_SR1_SB)) {
        if (--timeout == 0) {
            base-> CR1 |= I2C_CR1_STOP(1); // Generate stop condition
            return false; // Timeout occurred
        }
    }

    temp = (address << 1) & ~(1 << 0); // bit 0 = 0 => write operation
    base-> DR = temp & I2C_DR_DR_MASK; // Send address with write bit

    timeout = 5000; // Reset timeout for address check
    while (!(base-> SR1 & (I2C_SR1_ADDR | I2C_SR1_AF_MASK ))) {
        if (--timeout == 0) {
            base-> CR1 |= I2C_CR1_STOP(1); // Generate stop condition
            return false; // Timeout occurred
        }
    }

    if (base-> SR1 & I2C_SR1_ADDR) {
    (void)base->SR2;
    match = true;

    }
    else
    {
        base->SR1 &= ~I2C_SR1_AF_MASK; // Clear acknowledge failure flag
    }

    base-> CR1 |= I2C_CR1_STOP(1); // Generate stop condition
    return match; // Return true if address matched, false otherwise

}

uint8_t I2C_MasterscanBus(uint8_t startAddr) {
    // Đảm bảo bắt đầu quét từ địa chỉ hợp lệ
    if (startAddr < 0x03) startAddr = 0x03;

    for (uint8_t addr = startAddr; addr <= 0x77; addr++) {
        if (I2C_MasterscanAddress(I2C1, addr)) {
            return addr; // Trả về địa chỉ tìm thấy đầu tiên
        }
    }
    return 0; // Không tìm thấy thiết bị
}


void I2C_MasterTransmit(I2C_TypeDef *base, uint8_t *buff, uint32_t len, uint8_t slave_address){
    uint8_t temp;
    uint8_t index = 0;

    base-> CR1 |= I2C_CR1_START(1); // Generate start condition
    while (!(base-> SR1 & I2C_SR1_SB)); // Wait for start bit to be set

    temp =0;
    temp = slave_address << 1; // Set write operation

    temp &= ~(1 << 0); // Clear the least significant bit for write operation
    base-> DR = temp & I2C_DR_DR_MASK; // Send slave address

    while(!(base-> SR1 & I2C_SR1_ADDR));// Wait for address to be sent
    (void)base->SR2; // Read SR2 to clear ADDR flag

    for(index = 0; index < len; index++){
        while (!(base-> SR1 & I2C_SR1_TXE)); // Wait for data register to be empty
        base-> DR = buff[index] & I2C_DR_DR_MASK; // Write data to data register
    }

    while(!(base->SR1 & I2C_SR1_TXE)); // Wait for last byte to be transmitted
    while(!(base->SR1 & I2C_SR1_BTF)); // Wait for byte transfer finished

    base-> CR1 |= I2C_CR1_STOP(1); // Generate stop condition
}
