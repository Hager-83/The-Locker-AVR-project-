/*
 * Keypad.h
 *
 * Created: 18/05/2025 10:19:59 م
 *  Author: Hager
 */ 


#ifndef KEYPAD_H_
#define KEYPAD_H_

#define NOT_PRESSED 0Xff
#define KP_PORT 'D'


void KEYPAD_INIT();
uint8 KEYPAD_CHECK_PRESS();

#endif /* KEYPAD_H_ */