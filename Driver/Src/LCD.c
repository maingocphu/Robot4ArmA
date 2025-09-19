/*
 * LCD.c
 *
 *  Created on: Aug 12, 2025
 *      Author: ADMIN
 */

#include "STM32F103C8.h"
#include "DELAYTIMER.h"
#include "I2C.h"
#include "LCD.h"

static uint8_t slave_address = 0;

void lcd_update_address(uint8_t address) {
    slave_address = address;
}

void lcd_send_cmd(uint8_t cmd){
    uint8_t data_u, data_l;
    uint8_t buff[4];

    data_u = (cmd & 0xF0); // Get upper nibble
    data_l = (cmd << 4) & 0xF0; // Get lower nibble

    buff[0] = data_u | 0x0C; // RS=0, RW=0, E=1 (for upper nibble)
    buff[1] = data_u | 0x08; // RS=0, RW=0, E=0 (for upper nibble)
    buff[2] = data_l | 0x0C; // RS=0, RW=0, E=1 (for lower nibble)
    buff[3] = data_l | 0x08; // RS=0, RW=0, E=0 (for lower nibble)

    I2C_MasterTransmit(I2C1, buff, 4, slave_address); // Send command to LCD
    delay_us(100); // tăng delay xung E
}

void lcd_send_data(uint8_t data){
    uint8_t data_u, data_l;
    uint8_t buff[4];

    data_u = (data & 0xF0); // Get upper nibble
    data_l = (data << 4) & 0xF0; // Get lower nibble

    buff[0] = data_u | 0x0D; // RS=1, RW=0, E=1 (for upper nibble)
    buff[1] = data_u | 0x09; // RS=1, RW=0, E=0 (for upper nibble)
    buff[2] = data_l | 0x0D; // RS=1, RW=0, E=1 (for lower nibble)
    buff[3] = data_l | 0x09; // RS=1, RW=0, E=0 (for lower nibble)

    I2C_MasterTransmit(I2C1, buff, 4, slave_address); // Send data to LCD
    delay_us(100);
}

void lcd_clear(){
    lcd_send_cmd(0x01); // Clear display command
    delay_ms(5); // Wait for the command to complete
}

void lcd_put_cur(int row, int col){
    switch (row)
    {
    case 0:
        col |= 0x80; // Set DDRAM address for first row
        break;
    case 1:
        col |= 0xC0; // Set DDRAM address for second row
        break;
    }
    lcd_send_cmd(col); // Send command to set cursor position
}

void lcd_force_reset(void) {
    delay_ms(50);        // Đợi LCD khởi động
    lcd_send_cmd(0x30);  // Wake up
    delay_ms(5);
    lcd_send_cmd(0x30);  // Wake up lần 2
    delay_ms(5);
    lcd_send_cmd(0x30);  // Wake up lần 3
    delay_ms(5);
    lcd_send_cmd(0x20);  // 4-bit mode
    delay_ms(5);
}

void lcd_init(void){
    lcd_force_reset();

    lcd_send_cmd(0x28); // Function set: 4-bit mode, 2 lines, 5x8 dots
    delay_ms(5);
    /*lcd_send_cmd(0x08); // Display ON, Cursor OFF
    delay_ms(5);*/
    lcd_send_cmd(0x01); // Clear display
    delay_ms(5); // Wait for clear command to complete
    lcd_send_cmd(0x06); // Entry mode set: Increment cursor, no shift
    delay_ms(5);
    lcd_send_cmd(0x0C); // Display ON, Cursor OFF, Blink OFF
    delay_ms(5);
}

void lcd_print(const char *str){
    while (*str) {
        lcd_send_data(*str++); // Send each character to LCD
    }
}

