/*
 * KEYPAD.c
 *
 * Created: 18/05/2025 10:19:13 م
 *  Author: Hager
 */ 
#include "std_macros.h"
#include "std_types.h"
#include "GPIO.h"
#include "Keypad.h"
#define  F_CPU 8000000UL
#include <util/delay.h>

void KEYPAD_INIT()
{
	//GPIO_SET_PORT_DIR(KP_PORT, 0X0F);
	GPIO_SET_PIN_DIR(KP_PORT, 0,1);
	GPIO_SET_PIN_DIR(KP_PORT, 1,1);
	GPIO_SET_PIN_DIR(KP_PORT, 2,1);
	GPIO_SET_PIN_DIR(KP_PORT, 3,1);
	GPIO_SET_PIN_DIR(KP_PORT, 4,0);
	GPIO_SET_PIN_DIR(KP_PORT, 5,0);
	GPIO_SET_PIN_DIR(KP_PORT, 6,0);
	GPIO_SET_PIN_DIR(KP_PORT, 7,0);
	GPIO_INTERNAL_PULLUP(KP_PORT, GPIO_PIN4, 1);
	GPIO_INTERNAL_PULLUP(KP_PORT, GPIO_PIN5, 1);
	GPIO_INTERNAL_PULLUP(KP_PORT, GPIO_PIN6, 1);
	GPIO_INTERNAL_PULLUP(KP_PORT, GPIO_PIN7, 1);
}

uint8 KEYPAD_CHECK_PRESS()
{
	uint8 arr[4][4] = {{'7','8','9','/'},
		               {'4','5','6','*'},
					   {'1','2','3','-'},
					   {'A','0','=','+'}};
	uint8 row = 0X00;
	uint8 col = 0X00;
	uint8 pin_reg_val= 0X00;
	uint8 return_val = NOT_PRESSED;
	for(row=0 ; row<4; row++)
	{
		GPIO_WRITE_PIN(KP_PORT, GPIO_PIN0, 0X01);
		GPIO_WRITE_PIN(KP_PORT, GPIO_PIN1, 0X01);
		GPIO_WRITE_PIN(KP_PORT, GPIO_PIN2, 0X01);
		GPIO_WRITE_PIN(KP_PORT, GPIO_PIN3, 0X01);
		GPIO_WRITE_PIN(KP_PORT, row, 0X00);
		for(col=0; col<4; col++)
		{
			pin_reg_val= GPIO_READ_PIN(KP_PORT , (col+4));
			if(pin_reg_val == 0)
			{
				return_val= arr[row][col];
				break;
			}
		}			
			if(pin_reg_val ==0)
			{
				break;
			}
		}
		return return_val;
	}
			
