/*
 * BUSH_BUTTON.c
 *
 * Created: 17/04/2025 08:11:04 م
 *  Author: Hager
 */ 

#include "std_types.h"
#include "std_macros.h"
#include "GPIO.h"
#include "PUSH_BUTTON.h"



void PUSH_BUTTON_INIT(uint8 port, uint8 pin)
{
	GPIO_SET_PIN_DIR(port, pin, GPIO_PIN_INPUT);
}

uint8 PUSH_BUTTON_READ(uint8 port, uint8 pin)
{
	uint8 ret_val= 0x00;
	ret_val = GPIO_READ_PIN(port, pin);
	return ret_val;
}