#ifndef I2C_LCD_H_
#define I2C_LCD_H_

#include "stm32f1xx_hal.h"
#include "main.h"
extern I2C_HandleTypeDef hi2c1;

#define LCD_ADDR (0x27 << 1)
void lcd_init(void);
void lcd_send_cmd(char cmd);
void lcd_send_data(char data);
void lcd_clear(void);
void lcd_goto_XY(uint8_t row, uint8_t col);
void lcd_send_string(char *str);
void lcd_send_line(char *str);
void lcd_send_7seg(int value);
void lcd_send_mode(char *modeName);
void lcd_send_traffic_jam(int countPerSec);
void lcd_put_cur(uint8_t row, uint8_t col);
#endif
