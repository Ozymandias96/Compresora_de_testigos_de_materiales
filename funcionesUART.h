/* 
 * File:   funcionesUART.h
 * Author: David
 *
 * Created on 6 de diciembre de 2018, 02:31 PM
 */

#ifndef FUNCIONESUART_H
#define	FUNCIONESUART_H

#ifdef	__cplusplus
extern "C" {
#endif
    
#include <xc.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> //Aqui esta para estructuras
#include <string.h>
#include <math.h>
#include "config.h"
#include "BufferRing.h"

#define NO_IGNORE_CHAR  '\x01'

void setupUART(uint32_t baud);
void writeChar(unsigned char ch);
void printText(const char *buffer);
void printTextLn(const char *buffer);
void printN(unsigned long n, uint8_t base);
void printNumber(long n, uint8_t base);
void printNumberLn(long n, uint8_t base);
void printFloat(float n, uint8_t decimales);
void printFloatLn(float n, uint8_t decimales);
long parseInt(void);


#ifdef	__cplusplus
}
#endif

#endif	/* FUNCIONESUART_H */

