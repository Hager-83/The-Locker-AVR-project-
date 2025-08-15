/*
 *  Name   : std_macros.c
 *  Created: 14/09/2024 08:32:26 م
 *  Author : Hager Nagy Shohieb
 *  Layer  : MCAL
 */ 

#ifndef _STD_MACROS_H_
#define _STD_MACROS_H_

#define REGISTER_SIZE 8

/**	BIT_MATH **/
#define SET_BIT(reg,bit)     reg|=(1<<bit)
#define CLR_BIT(reg,bit)     reg&=(~(1<<bit))
#define TOG_BIT(reg,bit)     reg^=(1<<bit)
#define READ_BIT(reg,bit)    ((reg&(1<<bit))>>bit)
#define IS_BIT_SET(reg,bit)  (reg&(1<<bit))>>bit
#define IS_BIT_CLR(reg,bit)  !((reg&(1<<bit))>>bit)
#define ROR(reg,num)         reg=(reg<<(REGISTER_SIZE-num))|(reg>>(num))
#define ROL(reg,num)         reg=(reg>>(REGISTER_SIZE-num))|(reg<<(num))

#define TOG_PORT(reg)        reg=(reg^0xff)

/** PIN Defines**/
#define GPIO_PIN0 0
#define GPIO_PIN1 1
#define GPIO_PIN2 2
#define GPIO_PIN3 3
#define GPIO_PIN4 4
#define GPIO_PIN5 5
#define GPIO_PIN6 6
#define GPIO_PIN7 7

/** PIN Direction **/
#define GPIO_PIN_OUTPUT 0x01
#define GPIO_PIN_INPUT  0x00

/** PIN Value **/
#define GPIO_PIN_HIGH   0x01
#define GPIO_PIN_LOW    0x00

/** PORT Direction **/
#define GPIO_PORT_OUTPUT 0xFF
#define GPIO_PORT_INPUT  0x00

/** PORT Value **/
#define GPIO_PORT_HIGH   0xFF
#define GPIO_PORT_LOW    0x00

#endif /*_STD_MACROS_H */