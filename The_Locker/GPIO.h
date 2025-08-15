/*
 * GPIO.h
 *
 * Created: 13/04/2025 08:44:08 م
 *  Author: Hager
 */ 


#ifndef GPIO_H_
#define GPIO_H_

void  GPIO_SET_PIN_DIR(uint8 port, uint8 pin, uint8 dir);
void  GPIO_WRITE_PIN(uint8 port,uint8 pin, uint8 val );
void  GPIO_TOGGLE_PIN(uint8 port, uint8 pin);
uint8 GPIO_READ_PIN(uint8 port, uint8 pin);

void  GPIO_SET_PORT_DIR(uint8 port, uint8 dir);
void  GPIO_WRITE_PORT(uint8 port, uint8 val);
void  GPIO_TOGGLE_PORT(uint8 port);
uint8 GPIO_READ_PORT(uint8 port);

void GPIO_INTERNAL_PULLUP(uint8 port, uint8 pin, uint8 connect_pp);

void GPIO_WRITE_LOW_NIBBLE(uint8 port, uint8 val);
void GPIO_WRITE_HIGH_NIBBLE(uint8 port, uint8 val);

 
#endif /* GPIO_H_ */