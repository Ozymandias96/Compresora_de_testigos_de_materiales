
/* 
 * File:   BufferRing.h
 * Author: David
 *
 * Created on 25 de febrero de 2018, 09:53 PM
 */

#ifndef BUFFERRING_H
#define	BUFFERRING_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <xc.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> //Aqui esta para estructuras
#include <string.h>

#define BUFFER_SIZE 128

// Check if the buffer it is full
uint8_t isFull(void);

// Check if the buffer it is empty	
uint8_t isEmpty(void);

// Get the first element from the FIFO queue
uint8_t getElement(void);

// Add an element to the FIFO queue
uint8_t addElement(uint8_t data);

// Return the number of Elements that are in the FIFO queue
uint8_t getNumberOfElements(void);

void emptyBuffer(void);



#ifdef	__cplusplus
}
#endif

#endif	/* BUFFERRING_H */



