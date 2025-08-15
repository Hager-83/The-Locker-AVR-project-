/*
 * EEPROM.c
 *
 * Created: 23/05/2025 12:43:00 ص
 *  Author: Hager
 */ 


#include <avr/io.h>
#include "std_types.h"
#include "std_macros.h"

void EEPROM_WRITE(uint16 add, uint8 data)
{
	EEARL = (uint8)add;
	EEARH = (uint8)(add>>8);
	
	EEDR = data;
	
	SET_BIT(EECR, EEMWE);
	SET_BIT(EECR, EEWE);
	
	while(READ_BIT(EECR, EEWE));
}


uint8 EEPROM_READ(uint16 add)
{
	EEARL = (uint8)add;
	EEARH = (uint8)(add>>8);
	
	SET_BIT(EECR, EERE);
	
	return EEDR;
	
	
}