#include "config.h"

void configPinIO(pinIO _pin, uint8_t _mode){
    if(_pin < 1){
        TRISAbits.TRISA11 = _mode;
    }else if(_pin < 14){
        ADPCFG |= 0x0001 << (_pin-1); //Pone el pin para usarlo como digital
        if(_mode)
            TRISB |= 0x0001 << (_pin-1);
        else
            TRISB &= ~(0x0001 << (_pin-1));
    }else if(_pin < 17) {
        if(_mode)
            TRISC |= 0x0001 << (_pin-1);
        else
            TRISC &= ~(0x0001 << (_pin-1));
    }else if(_pin < 21){
        if(_mode)
            TRISD |= 0x0001 << (_pin-17);
        else
            TRISD &= ~(0x0001 << (_pin-17));
    }else if(_pin == 21){
        TRISDbits.TRISD8 = _mode;
    }else if(_pin == 22){
        TRISDbits.TRISD9 = _mode;
    }else if(_pin < 30){
        if(_mode)
            TRISF |= 0x0001 << (_pin-23);
        else
            TRISF &= ~(0x0001 << (_pin-23));
    }else{
        return;
    }   
}

void setPinIO(pinIO _pin, uint8_t _state){
    if(_pin < 1){
        LATAbits.LATA11 = _state;
    }else if(_pin < 14){
        if(_state)
            LATB |= 0x0001 << (_pin-1);
        else
            LATB &= ~(0x0001 << (_pin-1));
    }else if(_pin < 17) {
        if(_state)
            LATC |= 0x0001 << (_pin-1);
        else
            LATC &= ~(0x0001 << (_pin-1));
    }else if(_pin < 21){
        if(_state)
            LATD |= 0x0001 << (_pin-17);
        else
            LATD &= ~(0x0001 << (_pin-17));
    }else if(_pin == 21){
        LATDbits.LATD8 = _state;
    }else if(_pin == 22){
        LATDbits.LATD9 = _state;
    }else if(_pin < 30){
        if(_state)
            LATF |= 0x0001 << (_pin-23);
        else
            LATF &= ~(0x0001 << (_pin-23));
    }else{
        return;
    }  
}

uint8_t getPinIO(pinIO _pin){
    if(_pin < 1){
        return (uint8_t)PORTAbits.RA11;
    }else if(_pin < 14){
        return (uint8_t)((PORTB >> (_pin-1)) & 0x0001);
    }else if(_pin < 17) {
        return (uint8_t)(PORTC >> (_pin-1)) & 0x0001;
    }else if(_pin < 21){
        return (uint8_t)(PORTD >> (_pin-17)) & 0x0001;
    }else if(_pin == 21){
        return (uint8_t)PORTDbits.RD8;
    }else if(_pin == 22){
        return (uint8_t)PORTDbits.RD9;
    }else if(_pin < 30){
        return (uint8_t)((PORTF >> (_pin-23)) & 0x0001);
    }else{
        return 0;
    }
}