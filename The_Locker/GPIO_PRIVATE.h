/*
 *  Name   : DIO_PRIVATE.h
 *  Created: 14/09/2024 08:32:26 م
 *  Author : Hager Nagy Shohieb
 *  Layer  : MCAL
 */ 


#ifndef GPIO_PRIVATE_H_
#define GPIO_PRIVATE_H_

/** Group A **/
#define DDRA  *((volatile uint8 *)0x3A)
#define PORTA *((volatile uint8 *)0x3B)
#define PINA  *((volatile uint8 *)0x39)

/** Group B **/	
#define DDRB  *((volatile uint8 *)0x37)
#define PORTB *((volatile uint8 *)0x38)
#define PINB  *((volatile uint8 *)0x36)

/** Group A **/
#define DDRC  *((volatile uint8 *)0x34)
#define PORTC *((volatile uint8 *)0x35)
#define PINC  *((volatile uint8 *)0x33)

/** Group A **/
#define DDRD  *((volatile uint8 *)0x31)
#define PORTD *((volatile uint8 *)0x32)
#define PIND  *((volatile uint8 *)0x30)

/*PULL UP */
#define  SFIOR *((volatile uint8*)0x50)

#endif /* GPIO_PRIVATE_H_ */