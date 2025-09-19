/*
 * LCD.h
 *
 *  Created on: Aug 12, 2025
 *      Author: ADMIN
 */

#ifndef LCD_H_
#define LCD_H_

void lcd_update_address(uint8_t address);

void lcd_send_cmd(uint8_t cmd);

void lcd_send_data(uint8_t data);

void lcd_clear();

void lcd_put_cur(int row, int col);

void lcd_force_reset(void);

void lcd_init(void);

void lcd_print(const char *str);



#endif /* LCD_H_ */
