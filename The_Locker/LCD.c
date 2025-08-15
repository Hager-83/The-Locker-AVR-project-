/*
 * LCD.c
 *
 * Created: 07/05/2025 12:02:18 ص
 *  Author: Hager
 */ 
#include "std_macros.h"
#include "std_types.h"
#include "GPIO.h"
#include "LCD_CONFOG.h"
#include "LCD.h"
#define  F_CPU 8000000UL
#include <util/delay.h>

void LCD_INIT(void)
{
	_delay_ms(150);
	#ifdef EIGHT_BIT_MODE
	GPIO_SET_PORT_DIR(LCD_DATA_PORT, GPIO_PORT_OUTPUT);
	GPIO_SET_PIN_DIR(LCD_CONTROL_PORT, EN, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(LCD_CONTROL_PORT, RW, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(LCD_CONTROL_PORT, RS, GPIO_PIN_OUTPUT);
	GPIO_WRITE_PIN(LCD_CONTROL_PORT,   RW, GPIO_PIN_LOW);
	
	LCD_SEND_CMD(EIGHT_BITS);            // Mode (8 bit)
	_delay_ms(1);
	LCD_SEND_CMD(CURSOR_ON_DISPLAY_ON);  // Display on cursor on
	_delay_ms(1);
	LCD_SEND_CMD(CLR_SCREEN);            // Clear screen
	_delay_ms(10);  
	LCD_SEND_CMD(ENTRY_MODE);            // Entry mode 
	_delay_ms(1);
	
	#elif defined FOUR_BIT_MODE
	GPIO_SET_PIN_DIR(LCD_DATA_PORT,GPIO_PIN4, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(LCD_DATA_PORT,GPIO_PIN5, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(LCD_DATA_PORT,GPIO_PIN6, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(LCD_DATA_PORT,GPIO_PIN7, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(LCD_CONTROL_PORT, EN, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(LCD_CONTROL_PORT, RW, GPIO_PIN_OUTPUT);
	GPIO_SET_PIN_DIR(LCD_CONTROL_PORT, RS, GPIO_PIN_OUTPUT);
	GPIO_WRITE_PIN(LCD_CONTROL_PORT,   RW, GPIO_PIN_LOW);
	
	LCD_SEND_CMD(RETURN_HOME);           // Return home
	_delay_ms(10);
	LCD_SEND_CMD(FOUR_BITS);             // Mode (4 bits)
	_delay_ms(1);
	LCD_SEND_CMD(CURSOR_ON_DISPLAY_ON);  //Display cursor on
	_delay_ms(1);
	LCD_SEND_CMD(CLR_SCREEN);            // Clear screen
	_delay_ms(10);
	LCD_SEND_CMD(ENTRY_MODE);            //Entry mode
	_delay_ms(1);
	#endif	
}

static void ENABLE_FALLING_EDGE(void)
{
	GPIO_WRITE_PIN(LCD_CONTROL_PORT, EN, GPIO_PIN_HIGH);
	_delay_ms(2);
	GPIO_WRITE_PIN(LCD_CONTROL_PORT, EN, GPIO_PIN_LOW);
	_delay_ms(2);
}

void LCD_SEND_CMD(uint8 cmd)
{
	#ifdef EIGHT_BIT_MODE
	GPIO_WRITE_PORT(LCD_DATA_PORT, cmd);
	GPIO_WRITE_PIN(LCD_CONTROL_PORT, RS, GPIO_PIN_LOW);
	ENABLE_FALLING_EDGE();
	
	#elif defined FOUR_BIT_MODE
	GPIO_WRITE_HIGH_NIBBLE(LCD_DATA_PORT, cmd>>4);
	GPIO_WRITE_PIN(LCD_CONTROL_PORT, RS, GPIO_PIN_LOW);
	ENABLE_FALLING_EDGE();
	GPIO_WRITE_HIGH_NIBBLE(LCD_DATA_PORT, cmd);
	GPIO_WRITE_PIN(LCD_CONTROL_PORT, RS, GPIO_PIN_LOW);
	ENABLE_FALLING_EDGE();
	#endif	
	_delay_ms(1);
}

void LCD_SEND_CAHR(uint8 data)
{
	#ifdef EIGHT_BIT_MODE
	GPIO_WRITE_PORT(LCD_DATA_PORT, data);
	GPIO_WRITE_PIN(LCD_CONTROL_PORT, RS, GPIO_PIN_HIGH);
	ENABLE_FALLING_EDGE();
	
	#elif defined FOUR_BIT_MODE
	GPIO_WRITE_HIGH_NIBBLE(LCD_DATA_PORT, data>>4);
	GPIO_WRITE_PIN(LCD_CONTROL_PORT, RS, GPIO_PIN_HIGH);
	ENABLE_FALLING_EDGE();
	GPIO_WRITE_HIGH_NIBBLE(LCD_DATA_PORT, data);
	GPIO_WRITE_PIN(LCD_CONTROL_PORT, RS, GPIO_PIN_HIGH);
	ENABLE_FALLING_EDGE();
	#endif	
	_delay_ms(1);
}
void LCD_SEND_STRING(uint8 *data)
{
	while((*data) != '\0')
	{
		LCD_SEND_CAHR(*data);
		data++;
	}
	
}

void LCD_CLR_SCREEN(void)
{
	LCD_SEND_CMD(CLR_SCREEN);
	_delay_ms(10);
}

void LCD_MOVE_CURSOR (uint8 row, uint8 col)
{
	uint8 data= '\0';
	if(row<1 || row>2 || col<1 || col>16)
	{
		data = 0X80;
	}
	else if(row == 1)
	{
		data = 0X80 + (col-1);
	}
	else if(row == 2)
	{
		data = 0Xc0+ (col-1);
	}
	else{}
	LCD_SEND_CMD(data);
	_delay_ms(1);
}