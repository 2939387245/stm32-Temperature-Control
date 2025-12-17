#include "lcd1602_i2c.h"
#include <stdio.h>

// 引用 main.c 中定义的 I2C 句柄
extern I2C_HandleTypeDef hi2c1;

// I2C 地址 (HAL库地址需要左移1位)
// 如果屏幕不显示，尝试将 0x27 改为 0x3F
#define LCD_ADDR (0x27 << 1) 

// 内部函数：发送数据字节
// mode: 0=命令, 1=数据
// PCF8574 映射: P0=RS, P1=RW, P2=EN, P3=Backlight, P4-P7=D4-D7
void LCD_Write_Byte(uint8_t val, uint8_t mode) {
    uint8_t data_t[4];
    uint8_t high_nibble = val & 0xF0;
    uint8_t low_nibble = (val << 4) & 0xF0;
    
    // RS位在 bit0, 背光在 bit3 (0x08), EN在 bit2 (0x04)
    
    // 发送高四位
    data_t[0] = high_nibble | 0x08 | 0x04 | mode; // EN=1
    data_t[1] = high_nibble | 0x08 | 0x00 | mode; // EN=0
    
    // 发送低四位
    data_t[2] = low_nibble  | 0x08 | 0x04 | mode; // EN=1
    data_t[3] = low_nibble  | 0x08 | 0x00 | mode; // EN=0
    
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data_t, 4, 100);
}

void LCD_SendCommand(uint8_t cmd) {
    LCD_Write_Byte(cmd, 0);
}

void LCD_SendData(uint8_t data) {
    LCD_Write_Byte(data, 1);
}

// 初始化 LCD
void LCD_Init(void) {
    HAL_Delay(50); // 等待上电稳定
    LCD_SendCommand(0x33);
    HAL_Delay(5);
    LCD_SendCommand(0x32);
    HAL_Delay(5);
    LCD_SendCommand(0x28); // 4位模式，2行，5x7点阵
    HAL_Delay(1);
    LCD_SendCommand(0x0C); // 显示开，光标关
    HAL_Delay(1);
    LCD_SendCommand(0x06); // 文字输入后光标右移
    HAL_Delay(1);
    LCD_SendCommand(0x01); // 清屏
    HAL_Delay(2);
}

void LCD_Clear(void) {
    LCD_SendCommand(0x01);
    HAL_Delay(2);
}

// 设置光标位置 (row: 0-1, col: 0-15)
void LCD_SetCursor(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? 0x80 : 0xC0;
    addr += col;
    LCD_SendCommand(addr);
}

void LCD_WriteString(char *str) {
    while (*str) {
        LCD_SendData(*str++);
    }
}

void LCD_ShowFloat(float num) {
    char str[10];
    sprintf(str, "%.1f", num); // 保留1位小数
    LCD_WriteString(str);
}