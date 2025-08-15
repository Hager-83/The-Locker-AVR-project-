/*
 * LCD.h
 *
 * Created: 07/05/2025 12:02:46 ص
 *  Author: Hager
 */ 


#ifndef LCD_H_
#define LCD_H_

/* CMD */
#define CLR_SCREEN           0X01
#define CURSOR_ON_DISPLAY_ON 0X0e
#define RETURN_HOME          0X02
#define ENTRY_MODE           0X06

#define LCD_DATA_PORT    'A'
#define LCD_CONTROL_PORT 'B'

#ifdef EIGHT_BIT_MODE
#define EN 0X00
#define RS 0x01
#define RW 0X02
#define EIGHT_BITS 0X38

#elif defined FOUR_BIT_MODE 
#define EN 0X00
#define RS 0x01
#define RW 0X02
#define FOUR_BITS 0X28
#endif

void LCD_INIT(void);
static void ENABLE_FALLING_EDGE(void);
void LCD_SEND_CMD(uint8 cmd);
void LCD_SEND_CAHR(uint8 data);
void LCD_CLR_SCREEN(void);
void LCD_SEND_STRING(uint8 *data);
void LCD_MOVE_CURSOR (uint8 row, uint8 col);


#endif /* LCD_H_ */