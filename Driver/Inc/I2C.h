/*
 * I2C.h
 *
 *  Created on: Aug 12, 2025
 *      Author: ADMIN
 */

#ifndef I2C_H_
#define I2C_H_

void I2C1_Init(void);

bool I2C_MasterscanAddress(I2C_TypeDef *base, uint8_t address);

uint8_t I2C_MasterscanBus(uint8_t address);

void I2C_MasterTransmit(I2C_TypeDef *base, uint8_t *buff, uint32_t len, uint8_t slave_address);





#endif /* I2C_H_ */
