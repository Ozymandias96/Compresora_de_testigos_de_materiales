#include "HX711.h"

uint8_t shiftInSlow(pinIO clockPin, pinIO dataPin, uint8_t bitOrder) {
    uint8_t value = 0;
    uint8_t i = 0;

    while(i < 8) {
        setPinIO(clockPin, 1);
        __delay_us(1);
        if(bitOrder == LSBFIRST)
            value |= getPinIO(dataPin) << i;
        else
            value |= getPinIO(dataPin) << (7 - i);
        setPinIO(clockPin, 0);
        __delay_us(1);
        i++;
    }
    return value;
}

void HX711_begin(HX711 *manejador, pinIO _clk,  pinIO _data){
    manejador->pinData = _data;
    manejador->pinClock = _clk;
    manejador->offset = 0;
    manejador->scale = 1;
    
    configPinIO(manejador->pinData, 1);
    configPinIO(manejador->pinClock, 0);
    HX711_set_gain(manejador, gainDef);
}

void HX711_set_gain(HX711 *manejador,uint8_t _gain){
    switch (_gain) {
		case 128:		// channel A, gain factor 128
			manejador->gain = 1;
			break;
		case 64:		// channel A, gain factor 64
			manejador->gain = 3;
			break;
		case 32:		// channel B, gain factor 32
			manejador->gain = 2;
			break;
	}

	setPinIO(manejador->pinClock, 0);
	HX711_read(manejador);
}

long HX711_read(HX711 *manejador){
    // Wait for the chip to become ready.
    HX711_wait_ready(manejador, wait_ready_delay_ms);
    // Define structures for reading data into.
	unsigned long value = 0;
	uint8_t data[3] = { 0 };
	uint8_t filler = 0x00;
    
    // Disable interrupts.
    IEC0bits.U1RXIE=0;  //Interrupcio RX deshabilitada
    
    // Pulse the clock pin 24 times to read the data.
	data[2] = shiftInSlow(manejador->pinClock, manejador->pinData, MSBFIRST);
	data[1] = shiftInSlow(manejador->pinClock, manejador->pinData, MSBFIRST);
	data[0] = shiftInSlow(manejador->pinClock, manejador->pinData, MSBFIRST);

	// Set the channel and the gain factor for the next reading using the clock pin.
    unsigned int conta = 0;
    while(conta < manejador->gain){
        setPinIO(manejador->pinClock, 1);
		__delay_us(1);
		setPinIO(manejador->pinClock, 0);
		__delay_us(1);
        conta++;
    }
    // Enable interrupts again.
	IEC0bits.U1RXIE=1;  //Interrupcio RX habilitada
    
    // Replicate the most significant bit to pad out a 32-bit signed integer
	if (data[2] & 0x80) {
		filler = 0xFF;
	} else {
		filler = 0x00;
	}

	// Construct a 32-bit signed integer
    value = (uint32_t)filler << 24;
    value = value | (uint32_t)data[2] << 16;
    value = value | (uint32_t)data[1] << 8;
    value = value | (uint32_t)data[0];

	return value;        
}

void HX711_wait_ready(HX711 *manejador, unsigned long delay_ms){
    while (!HX711_is_ready(manejador)) {
		// Probably will do no harm on AVR or PIC but will feed the Watchdog Timer (WDT) on ESP.
		// https://github.com/bogde/HX711/issues/73
		__delay_ms(delay_ms);
	}
}

uint8_t HX711_is_ready(HX711 *manejador){
    if((uint8_t)getPinIO(manejador->pinData)){
        return 0;
    }else{
        return 1;
    }
}

uint8_t HX711_wait_ready_retry(HX711 *manejador, int retries, unsigned long delay_ms) {
	// Wait for the chip to become ready by
	// retrying for a specified amount of attempts.
	// https://github.com/bogde/HX711/issues/76
	int count = 0;
	while (count < retries) {
		if (HX711_is_ready(manejador)) {
			return 1;
		}
		__delay_ms(delay_ms);
		count++;
	}
	return 0;
}

/*
uint8_t wait_ready_timeout(unsigned long timeout, unsigned long delay_ms) {
	// Wait for the chip to become ready until timeout.
	// https://github.com/bogde/HX711/pull/96
	unsigned long millisStarted = millis();
	while (millis() - millisStarted < timeout) {
		if (is_ready()) {
			return 1;
		}
		__delay_ms(delay_ms);
	}
	return 0;
}
*/

long HX711_read_average(HX711 *manejador, uint8_t times) {
	long sum = 0;
    uint8_t conta = 0;
    while(conta < times){
        sum += HX711_read(manejador);
		// Probably will do no harm on AVR but will feed the Watchdog Timer (WDT) on ESP.
		// https://github.com/bogde/HX711/issues/73
		__delay_ms(0);
        conta++;
    }
	return sum / times;
}

double HX711_get_value(HX711 *manejador, uint8_t times) {
	return HX711_read_average(manejador, times) - manejador->offset;
}

float HX711_get_units(HX711 *manejador, uint8_t times) {
	return HX711_get_value(manejador, times) / manejador->scale;
}

void HX711_tare(HX711 *manejador, uint8_t times) {
	double sum = HX711_read_average(manejador, times);
	HX711_set_offset(manejador, sum);
}

void HX711_set_scale(HX711 *manejador, float scale) {
	manejador->scale = scale;
}

float HX711_get_scale(HX711 *manejador) {
	return manejador->scale;
}

void HX711_set_offset(HX711 *manejador, long offset) {
	manejador->offset = offset;
}

long HX711_get_offset(HX711 *manejador) {
	return manejador->offset;
}

void HX711_power_down(HX711 *manejador) {
	setPinIO(manejador->pinClock, 0);
	setPinIO(manejador->pinClock, 1);
}

void HX711_power_up(HX711 *manejador) {
	setPinIO(manejador->pinClock, 0);
}