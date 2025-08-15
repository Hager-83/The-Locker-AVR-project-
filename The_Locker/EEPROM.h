/*
 * EEPROM.h
 *
 * Created: 23/05/2025 12:43:17 ص
 *  Author: Hager
 */ 


#ifndef EEPROM_H_
#define EEPROM_H_

void EEPROM_WRITE(uint16 add, uint8 data);
uint8 EEPROM_READ(uint16 add);


#endif /* EEPROM_H_ */