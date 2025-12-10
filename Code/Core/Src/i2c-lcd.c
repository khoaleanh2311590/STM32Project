#include "i2c-lcd.h"
#include "string.h"
#include "stdio.h"

static void lcd_write(uint8_t data)
{
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, &data, 1, 10);
}

static void lcd_send(uint8_t value, uint8_t mode)
{
    uint8_t high = mode | (value & 0xF0) | 0x08;
    uint8_t low  = mode | ((value << 4) & 0xF0) | 0x08;

    lcd_write(high);
    lcd_write(high | 0x04);
    lcd_write(high & ~0x04);

    lcd_write(low);
    lcd_write(low | 0x04);
    lcd_write(low & ~0x04);
}

void lcd_send_cmd(char cmd)
{
    lcd_send(cmd, 0x00);
}

void lcd_send_data(char data)
{
    lcd_send(data, 0x01);
}

void lcd_clear(void)
{
    lcd_send_cmd(0x01);
    HAL_Delay(2);
}

void lcd_goto_XY(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

void lcd_send_string(char *str)
{
    while (*str) {
        lcd_send_data(*str++);
    }
}

void lcd_init(void)
{
    HAL_Delay(50);
    lcd_send_cmd(0x30);
    HAL_Delay(5);
    lcd_send_cmd(0x30);
    HAL_Delay(1);
    lcd_send_cmd(0x30);
    lcd_send_cmd(0x20);

    lcd_send_cmd(0x28);
    lcd_send_cmd(0x0C);
    lcd_send_cmd(0x06);
    lcd_clear();
}
void lcd_put_cur(uint8_t row, uint8_t col)
{
    lcd_goto_XY(row, col);
}


/* =========================== */
/*   HÀM BẠN TỰ ĐỊNH NGHĨA     */
/* =========================== */

void lcd_send_line(char *str)
{
    lcd_clear();
    lcd_goto_XY(0,0);
    lcd_send_string(str);
}

void lcd_send_7seg(int value)
{
    char buf[16];
    sprintf(buf, "7SEG:%02d", value);
    lcd_clear();
    lcd_send_string(buf);
}

void lcd_send_mode(char *modeName)
{
    char buf[20];
    sprintf(buf, "Mode:%s", modeName);
    lcd_clear();
    lcd_send_string(buf);
}

void lcd_send_traffic_jam(int countPerSec)
{
    char buf[20];
    sprintf(buf, "Jam:%02d/s", countPerSec);
    lcd_clear();
    lcd_send_string(buf);
}

