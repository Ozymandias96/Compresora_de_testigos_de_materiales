/* 
 * File:   config.h
 * Author: David
 *
 * Created on 2 de octubre de 2019, 03:36 PM
 */

#ifndef CONFIG_H
#define	CONFIG_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <xc.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> //Aqui esta para estructuras
#include <string.h>
#include "libpic30.h"


#define _XTAL_FREQ 20000000
#define MIPS _XTAL_FREQ/4000000//Millones de intrucciones por segundo
#define FCY MIPS*1000000 //frecuencia de instrucciones    
#define __delay_ms(x) __delay32((FCY/1000)*x) //delay en milisegundos
#define __delay_us(x) __delay32(MIPS*x) //delay en microsegundos

typedef enum{
    RA11,
    RB0, RB1, RB2, RB3, RB4, RB5, RB6, RB7, RB8, RB9, RB10, RB11, RB12,
    RC13, RC14, RC15,
    RD0, RD1, RD2, RD3, RD8, RD9,
    RF0, RF1, RF2, RF3, RF4, RF5, RF6,
}pinIO;


void configPinIO(pinIO _pin, uint8_t _mode);
void setPinIO(pinIO _pin, uint8_t _state);
uint8_t getPinIO(pinIO _pin);

#ifdef	__cplusplus
}
#endif

#endif	/* CONFIG_H */

