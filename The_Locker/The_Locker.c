/*
 * The_Locker.c
 *
 * Created: 27/05/2025 06:25:26 م
 *  Author: Hager
 */ 


//#include <avr/io.h>
#include <avr/interrupt.h>
#define  F_CPU 8000000UL
#include <util/delay.h>
#include "std_macros.h"
#include "std_types.h"
#include "Keypad.h"

#define STATUS_LOCATION 0X20
#define PASS_LOCATION_1 0X21
#define PASS_LOCATION_2 0X22
#define PASS_LOCATION_3 0X23
#define PASS_LOCATION_4 0X24
#define MAX_TRIES 0X03

uint8 pass_arr[4];
uint8 pass_val = NOT_PRESSED;
uint8 tries = MAX_TRIES;
uint8 flag=0;
uint8 i;


int main(void)
{
	LCD_INIT();
	KEYPAD_INIT();
	/*
	PUSH_BUTTON_INIT('D',GPIO_PIN2);
	sei();   // to open global interrupt bit (I-bit)
	MCUCR |= (1<<ISC01)|(1<<ISC00); // to select rising edge mode
	GICR  |= (1<<INT0);*/

	if(NOT_PRESSED == EEPROM_READ(STATUS_LOCATION))
	{
		/** SET PASSWORD **/
		LCD_SEND_STRING("Set pass:");
		for(i=0; i<4; i++)
		{
			do
			{
				pass_val = KEYPAD_CHECK_PRESS();
			} while (NOT_PRESSED == pass_val);
			LCD_SEND_CAHR(pass_val);
			_delay_ms(300);
			LCD_MOVE_CURSOR(1,10+i);
			LCD_SEND_CAHR('*');
			EEPROM_WRITE(PASS_LOCATION_1+i,pass_val);
		}
		EEPROM_WRITE(STATUS_LOCATION, 0X00);	
	}
	
    while(!flag)
    {
        //TODO:: Please write your application code 
		pass_arr[0] = pass_arr[1] = pass_arr[2] = pass_arr[3]= NOT_PRESSED;
		LCD_CLR_SCREEN();
		LCD_SEND_STRING("write pass:");
		for(i=0; i<4; i++)
		{
			do 
			{
				pass_arr[i] = KEYPAD_CHECK_PRESS(); 
			} while (pass_arr[i] == NOT_PRESSED);
			LCD_SEND_CAHR(pass_arr[i]);
			_delay_ms(300);
			LCD_MOVE_CURSOR(1,12+i);
			LCD_SEND_CAHR('*');
		}
		if((EEPROM_READ(PASS_LOCATION_1)==pass_arr[0]) && EEPROM_READ(PASS_LOCATION_2)== pass_arr[1] && EEPROM_READ(PASS_LOCATION_3)== pass_arr[2] && EEPROM_READ(PASS_LOCATION_4)== pass_arr[3])
		{
			LCD_CLR_SCREEN();
			LCD_SEND_STRING("Right password");
			LCD_MOVE_CURSOR(2,1);
			LCD_SEND_STRING("Welcome. ^^");
			flag= 0X01;
		}
		else
		{
			tries--;
			if(tries>0)
			{
				LCD_CLR_SCREEN();
				LCD_SEND_STRING("Wrong password! ");
				_delay_ms(500);
				LCD_MOVE_CURSOR(2,1);
				LCD_SEND_CAHR(tries+48);
				LCD_SEND_STRING(" Tries left.");
				_delay_ms(1000);
			}
			else
			{
				LCD_CLR_SCREEN();
				LCD_SEND_STRING("Wrong password! ");
				_delay_ms(400);
				LCD_MOVE_CURSOR(2,1);
				LCD_SEND_STRING("No tries left.");
				_delay_ms(600);
				LCD_CLR_SCREEN();
				LCD_SEND_STRING("Try agin after");
				LCD_MOVE_CURSOR(2,1);
				LCD_SEND_STRING("later.");
				_delay_ms(400);
				LCD_CLR_SCREEN();
				LCD_SEND_STRING("Locker closed. --)");
				flag=1;
				/*
				_delay_ms(1500);
				LCD_CLR_SCREEN();
				LCD_SEND_STRING("Be carful ");
				_delay_ms(300);
				flag=0;
				*/
				
			}
		}
		
    }
}

/*
ISR(INT0_vect)
{
	EEPROM_WRITE(STATUS_LOCATION,NOT_PRESSED);
	
}*/