/*
 * GPIO.c
 *
 * Created: 13/04/2025 08:46:19 م
 *  Author: Hager
 */ 
#include "std_types.h"
#include "std_macros.h"
#include "GPIO_PRIVATE.h"
#include "GPIO.h"


void GPIO_SET_PIN_DIR(uint8 port, uint8 pin, uint8 dir)
{
	switch(port)
	{
		case'A':
		case'a':
			if(GPIO_PIN_OUTPUT == dir) 
			{
				SET_BIT(DDRA, pin);
			}
			else
			{
				CLR_BIT(DDRA, pin);
			}
			break;
			
		case'B':
		case'b':
			if(GPIO_PIN_OUTPUT == dir)
			{
				SET_BIT(DDRB, pin);
			}
			else
			{
				CLR_BIT(DDRB,pin);
			}
			break;
			
		case'C':
		case'c':
			if(GPIO_PIN_OUTPUT == dir)
			{
				SET_BIT(DDRC, pin);
			}
			else
			{
				CLR_BIT(DDRC,pin);
			}
			break;
		
		case'D':
		case'd':
			if(GPIO_PIN_OUTPUT == dir)
			{
				SET_BIT(DDRD, pin);
			}
			else
			{
				CLR_BIT(DDRD,pin);
			}
			break;
	}
}	
	
void GPIO_WRITE_PIN(uint8 port,uint8 pin, uint8 val)
{
	switch(port)
	{
		case'A':
		case'a':
			if(GPIO_PIN_HIGH == val)
			{
				SET_BIT(PORTA, pin);
			}
			else
			{
				CLR_BIT(PORTA, pin);
			}
			break;
		
		case'B':
		case'b':
			if(GPIO_PIN_HIGH == val)
			{
				SET_BIT(PORTB, pin);
			}
			else
			{
				CLR_BIT(PORTB,pin);
			}
			break;
		
		case'C':
		case'c':
			if(GPIO_PIN_HIGH == val)
			{
				SET_BIT(PORTC, pin);
			}
			else
			{
				CLR_BIT(PORTC,pin);
			}
			break;
		
		case'D':
		case'd':
			if(GPIO_PIN_HIGH == val)
			{
				SET_BIT(PORTD, pin);
			}
			else
			{
			    CLR_BIT(PORTD,pin);
			}
			break;
	}	
}

void GPIO_TOGGLE_PIN(uint8 port, uint8 pin)
{
	switch(port)
	{
		case 'A':
		case 'a':
			TOG_BIT(PORTA, pin);
			break;
			
		case 'B':
		case 'b':
			TOG_BIT(PORTB, pin);
			break;
		case 'C':
		case 'c':
			TOG_BIT(PORTC,pin);
			break;
		case 'D':
		case 'd':
			TOG_BIT(PORTD, pin);
			break;
	}
}

uint8 GPIO_READ_PIN(uint8 port, uint8 pin)
{
	uint8 ret_val = 0X00;
	switch(port)
	{
		case 'A': 
		case 'a':
			ret_val= READ_BIT(PINA, pin);
			break;
		
		case 'B':
		case 'b':
			ret_val= READ_BIT(PINB, pin);
			break;
		case 'C':
		case 'c':
			ret_val= READ_BIT(PINC, pin);
			break;
		
		case 'D':
		case 'd':
			ret_val= READ_BIT(PIND, pin);
			break;
	}
	return ret_val;
}

void GPIO_SET_PORT_DIR(uint8 port, uint8 dir)
{
	switch(port)
	{
		case 'A':
		case 'a':
			DDRA= dir;
			break;
		
		case 'B':
		case 'b':
			DDRB= dir;
			break;
		case 'C':
		case 'c':
			DDRC = dir;
			break;
		case 'D':
		case 'd':
			DDRD = dir;
			break;	
	}
}

void GPIO_WRITE_PORT(uint8 port, uint8 val)
{
	switch(port)
	{
		case 'A':
		case 'a':
			PORTA = val;
			break;
		
		case 'B':
		case 'b':
			PORTB =  val;
			break;
		
		case 'C':
		case 'c':
			PORTC = val;
			break;
		
		case 'D':
		case 'd':
			PORTD = val;
			break; 
	}
}

void DIO_TOGGLE_PORT(uint8 port)
{
	switch(port)
	{
		case 'A':
		case 'a':
		TOG_PORT(PORTA);
		break;

		case 'B':
		case 'b':
		TOG_PORT(PORTB);
		break;
		
		case 'C':
		case 'c':
		TOG_PORT(PORTC);
		break;
		
		case 'D':
		case 'd':
		TOG_PORT(PORTD);
		break;
		
		default:
		break;
	}
}

uint8 GPIO_READ_PORT(uint8 port)
{
	uint8 reg_status= 0X00;
	switch(port)
	{
		case 'A':
		case 'a':
			reg_status= PINA;
			break;
		
		case 'B':
		case 'b':
			reg_status= PINB;
			break;
		
		case 'C':
		case 'c':
			reg_status= PINC;
			break;
		
		case 'D':
		case 'd':
		reg_status= PIND;
		break;		
	}
	return reg_status;
}

void GPIO_INTERNAL_PULLUP(uint8 port, uint8 pin, uint8 connect_pp)
{
	switch(port)
	{
		case 'A':
		case 'a':
		if(1== connect_pp)
		{
			SET_BIT(PORTA,pin);
		}
		else
		{
			CLR_BIT(PORTA, pin);
		}
		break;
		
		case 'B':
		case 'b':
		if(1== connect_pp)
		{
			SET_BIT(PORTB,pin);
		}
		else
		{
			CLR_BIT(PORTB, pin);
		}
		break;
		
		case 'C':
		case 'c':
		if(1 == connect_pp)
		{
			SET_BIT(PORTC,pin);
		}
		else
		{
     		CLR_BIT(PORTC, pin);
		}
		break;
			
		case 'D':
		case 'd':
		if(1== connect_pp)
		{
			SET_BIT(PORTD,pin);
		}
		else
		{
			CLR_BIT(PORTD, pin);
		}
		break;			
		
	}
}


void GPIO_WRITE_LOW_NIBBLE(uint8 port, uint8 val)
{
	val &= 0X0F;
	switch(port)
	{
		case 'A':
		case 'a':
			PORTA &= 0XF0;
			PORTA |= val;
			break;
		
		case 'B':
		case 'b':
			PORTB &= 0XF0;
			PORTB |= val;
			break;
			
		case 'C':
		case 'c':
			PORTC &= 0XF0;
			PORTC |= val;
			break;
			
		case 'D':
		case 'd':
			PORTD &= 0XF0;
			PORTD |= val;
			break;
	}
	
}

void GPIO_WRITE_HIGH_NIBBLE(uint8 port, uint8 val)
{
	val <<= 4;
	switch(port)
	{
		case 'A':
		case 'a':
		PORTA &= 0X0F;
		PORTA |= val;
		break;
		
		case 'B':
		case 'b':
		PORTB &= 0X0F;
		PORTB |= val;
		break;
		
		case 'C':
		case 'c':
		PORTC &= 0X0F;
		PORTC |=val;
		break;
		
		case 'D':
		case 'd':
		PORTD &= 0X0F;
		PORTD |=val;
		break;
	}
	
}
	
