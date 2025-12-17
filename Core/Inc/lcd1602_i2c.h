#ifndef __LCD1602_I2C_H
#define __LCD1602_I2C_H

#include "main.h"

// 函数声明
void LCD_Init(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_WriteString(char *str);
void LCD_ShowFloat(float num);

#endif