/* 
 * File:   HX711.h
 * Author: David
 *
 * Created on 22 de septiembre de 2019, 08:29 PM
 */

#ifndef HX711_H
#define	HX711_H

#include <xc.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> //Aqui esta para estructuras
#include <string.h>
#include "config.h"

#define _XTAL_FREQ 20000000
#define MIPS _XTAL_FREQ/4000000//Millones de intrucciones por segundo
#define FCY MIPS*1000000 //frecuencia de instrucciones
#define BAUDRATE 9600
#define __delay_ms(x) __delay32((FCY/1000)*x) //delay en milisegundos
#define __delay_us(x) __delay32(MIPS*x) //delay en microsegundos

#define LSBFIRST 0
#define MSBFIRST 1
#define gainDef 128
#define wait_ready_delay_ms 0
#define wait_ready_retry_retries_def 3
#define wait_ready_retry_delay_ms 0
#define wait_ready_timeout_timeout 1000
#define wait_ready_timeout_delay_ms  0
#define read_average_times 10
#define get_value_times 1
#define get_units_times 1
#define tare_times 10
#define set_scale_scale 1.f
#define set_offset_offset 0

typedef struct{
    pinIO pinData;
    pinIO pinClock;
    uint8_t gain;
    long offset;
    float scale;
}HX711;

#ifdef	__cplusplus
extern "C" {
#endif
    
    uint8_t shiftInSlow(pinIO clockPin, pinIO dataPin, uint8_t bitOrder);
    
    void HX711_begin(HX711 *manejador, pinIO clk, pinIO data);
    // Check if HX711 is ready
    // from the datasheet: When output data is not ready for retrieval, digital output pin DOUT is high. Serial clock
    // input PD_SCK should be low. When DOUT goes to low, it indicates data is ready for retrieval.
    
    uint8_t HX711_is_ready(HX711 *manejador);

    // Wait for the HX711 to become ready
    void HX711_wait_ready(HX711 *manejador, unsigned long delay_ms);
    uint8_t HX711_wait_ready_retry(HX711 *manejador, int retries, unsigned long delay_ms);
    //uint8_t wait_ready_timeout(unsigned long timeout, unsigned long delay_ms);

    // set the gain factor; takes effect only after a call to read()
    // channel A can be set for a 128 or 64 gain; channel B has a fixed 32 gain
    // depending on the parameter, the channel is also set to either A or B
    
    void HX711_set_gain(HX711 *manejador, uint8_t gain);
    
    // waits for the chip to be ready and returns a reading
    long HX711_read(HX711 *manejador);
    
    // returns an average reading; times = how many times to read
    long HX711_read_average(HX711 *manejador, uint8_t times);
    
    // returns (read_average() - OFFSET), that is the current value without the tare weight; times = how many readings to do
    double HX711_get_value(HX711 *manejador, uint8_t times);
    
    // returns get_value() divided by SCALE, that is the raw value divided by a value obtained via calibration
    // times = how many readings to do
    float HX711_get_units(HX711 *manejador, uint8_t times);
    
    // set the OFFSET value for tare weight; times = how many times to read the tare value
    void HX711_tare(HX711 *manejador, uint8_t times);
    
    // set the SCALE value; this value is used to convert the raw data to "human readable" data (measure units)
    void HX711_set_scale(HX711 *manejador, float scale);
    
    // get the current SCALE
    float HX711_get_scale(HX711 *manejador);

    // set OFFSET, the value that's subtracted from the actual reading (tare weight)
    void HX711_set_offset(HX711 *manejador, long offset);

    // get the current OFFSET
    long HX711_get_offset(HX711 *manejador);

    // puts the chip into power down mode
    void HX711_power_down(HX711 *manejador);

    // wakes up the chip after power down mode
    void HX711_power_up(HX711 *manejador);


#ifdef	__cplusplus
}
#endif

#endif	/* HX711_H */

