/*
 * File:   main.c
 * Author: David
 *
 * Created on 5 de diciembre de 2018, 08:26 PM
 */
// DSPIC30F3014 Configuration Bit Settings

// 'C' source line config statements

// FOSC
#pragma config FOSFPR = HS              // Oscillator (HS)
#pragma config FCKSMEN = CSW_FSCM_OFF   // Clock Switching and Monitor (Sw Disabled, Mon Disabled)

// FWDT
#pragma config FWPSB = WDTPSB_16        // WDT Prescaler B (1:16)
#pragma config FWPSA = WDTPSA_512       // WDT Prescaler A (1:512)
#pragma config WDT = WDT_OFF            // Watchdog Timer (Disabled)

// FBORPOR
#pragma config FPWRT = PWRT_64          // POR Timer Value (64ms)
#pragma config BODENV = BORV20          // Brown Out Voltage (Reserved)
#pragma config BOREN = PBOR_OFF         // PBOR Enable (Disabled)
#pragma config MCLRE = MCLR_EN          // Master Clear Enable (Enabled)

// FGS
#pragma config GWRP = GWRP_OFF          // General Code Segment Write Protect (Disabled)
#pragma config GCP = CODE_PROT_OFF      // General Segment Code Protection (Disabled)

// FICD
#pragma config ICS = ICS_PGD            // Comm Channel Select (Use PGC/EMUC and PGD/EMUD)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include "xc.h"
#include "config.h"
#include "funcionesUART.h"
#include "HX711.h"
#include "driverPAP.h"

#define BAUDRATE 9600
#define UP 1
#define DOWN 0

DriverPAP motorPAP1;
DriverPAP motorPAP2;
HX711 celda1;
HX711 celda2;

char uartRXrecibido;
const uint32_t stepsDef = 100;
const uint16_t stepDelayDef = 1000;
int stepDelayFree = 100;
int pasosFree = 100;
int unidadDesplazamientoGuard = 0; //en micrometros
int maxDesplazamientoGuard = 0;    //en milimetros
int stepDelayGuard = 0;

void ejecutarPasos(uint16_t stepDelay, uint8_t direccion, uint32_t pasos);
void ejecutarPruebaTestigo(int stepDelay, int unidadDesplazamiento, int maxDesplazamiento);
int main(void) {
    
    setupUART(BAUDRATE);
    HX711_begin(&celda1, RD3, RA11);
    HX711_begin(&celda2, RB9, RB10);
    DriverPAP_begin(&motorPAP1, RB0, RB1, RB2);
    DriverPAP_begin(&motorPAP2, RB3, RB4, RB5);
    __delay_ms(100);
    printText("Lectura del valor del ADC 1:  ");
    printNumberLn(HX711_read(&celda1), 10);
    printText("Lectura del valor del ADC 2:  ");
    printNumberLn(HX711_read(&celda2), 10);
    printTextLn("No ponga ningun  objeto sobre la balanza");
    printTextLn("Destarando...");
    HX711_set_scale(&celda1, 60060.00f); //La escala por defecto es 1
    HX711_tare(&celda1, 20);   //El peso actual es considerado Tara.
    HX711_set_scale(&celda2, 40060.00f); //La escala por defecto es 1
    HX711_tare(&celda2, 20);   //El peso actual es considerado Tara.
   __delay_ms(100);
    printTextLn("Sistema Inicializado :)!");
    __delay_ms(100);
    
    while(0){
        float valorD = (float)HX711_get_value(&celda1, 10);
        printText("Celda 1: ");
        printFloatLn(valorD, 2);
        valorD = (float)HX711_get_value(&celda2, 10);
        printText("Celda 2: ");
        printFloatLn(valorD, 2);
        __delay_ms(500);
    }
    while(1){
        if(getNumberOfElements() > 0){
            uartRXrecibido = getElement();
            __delay_ms(10);
            switch(uartRXrecibido){
                case '0':
                    emptyBuffer();
                    printTextLn("Buffer serial borrado.");
                    break;
                case '1':
                    ejecutarPasos(stepDelayDef, UP, stepsDef);
                    emptyBuffer();
                    break;
                case '2':
                    ejecutarPasos(stepDelayDef, DOWN, stepsDef);
                    emptyBuffer();
                    break;
                case 'A':
                    ejecutarPasos((uint16_t)stepDelayFree, UP, (uint32_t)pasosFree);
                    emptyBuffer();
                    break;
                case 'B':
                    ejecutarPasos((uint16_t)stepDelayFree, DOWN, (uint32_t)pasosFree);
                    emptyBuffer();
                    break;
                case 'C':
                    __delay_ms(100);
                    stepDelayFree = parseInt();
                    pasosFree = parseInt();
                    printText("Delay manual: ");
                    printNumberLn(stepDelayFree, 10);
                    printText("Pasos manual: ");
                    printNumberLn(pasosFree, 10);
                    emptyBuffer();
                    break;
                case 'X':
                    __delay_ms(100);
                    stepDelayGuard = parseInt();
                    unidadDesplazamientoGuard = parseInt();
                    maxDesplazamientoGuard = parseInt();
                    printTextLn("Ejecutando prueba de testigos.");
                    printText("Parametros:");
                    printText(" Delay=");
                    printNumber(stepDelayGuard, 10);
                    printText(" Unidad=");
                    printNumber(unidadDesplazamientoGuard, 10);
                    printText(" Maximo=");
                    printNumberLn(maxDesplazamientoGuard, 10);
                    ejecutarPruebaTestigo(stepDelayGuard, unidadDesplazamientoGuard, maxDesplazamientoGuard);
                    emptyBuffer();
                    break;
                case 'Z':
                    printTextLn("Destarando...");
                    HX711_set_scale(&celda1, 60060.00f); //La escala por defecto es 1
                    HX711_tare(&celda1, 20);   //El peso actual es considerado Tara.
                    HX711_set_scale(&celda2, 40060.00f); //La escala por defecto es 1
                    HX711_tare(&celda2, 20);   //El peso actual es considerado Tara.
                    printTextLn("Listo !");
                    printText("Peso: ");
                    printFloat(HX711_get_units(&celda1, 20),3);
                    printFloat(HX711_get_units(&celda2, 20),3);
                    printTextLn(" kg");
                    __delay_ms(100);
                    emptyBuffer();
                    break;
                default:
                    printTextLn("Comando no reconocido !");
                    emptyBuffer();
                    
            }
        }
           
    }
    return 0;
}

void ejecutarPruebaTestigo(int stepDelay, int unidadDesplazamiento, int maxDesplazamiento){
    
    float fuerza;
    if(unidadDesplazamiento < 10){
        //La maxima resolucion es de 10 uM
        unidadDesplazamiento = 10;
    }
    int pasos = unidadDesplazamiento/10;
    uint32_t maxMover = maxDesplazamiento*1000; //Se convierte a uM
    maxMover = maxMover/unidadDesplazamiento;
    
    setPinIO(motorPAP1._dir, DOWN);
    setPinIO(motorPAP2._dir, DOWN);
    setPinIO(motorPAP1._enable, KEEP);
    setPinIO(motorPAP2._enable, KEEP);
    uint32_t j;
    for (j = 0; j < maxMover; j++) {
        uint32_t i;
        for(i = 0; i<pasos; i++){
            setPinIO(motorPAP1._step, 1);
            setPinIO(motorPAP2._step, 1);
            __delay_us(stepDelay);
            setPinIO(motorPAP1._step, 0);
            setPinIO(motorPAP2._step, 0);
            __delay_us(stepDelay);
        }
        __delay_ms(20);
        fuerza = HX711_get_units(&celda1, 10) + HX711_get_units(&celda2, 10);
        printFloatLn(fuerza, 3);
        
        if(getNumberOfElements() > 0){
            char datoR = getElement();
            if(datoR == 'E'){
                break;
            }
        }
    }
    setPinIO(motorPAP1._enable, NOKEEP);
    setPinIO(motorPAP2._enable, NOKEEP);
    
    ejecutarPasos(stepDelayDef, UP, (pasos*j));
    
    printTextLn("Valores de deformacion (mm):");
    float valorUnitario = (float)unidadDesplazamiento/1000.0f;
    int k;
    for(k=0; k<j; k++){
        printFloatLn((valorUnitario*k), 3);
    }
}


void ejecutarPasos(uint16_t stepDelay, uint8_t direccion, uint32_t pasos){
    
    int conta = 0;
    while(conta < pasos){
        DriverPAP_moveSteps(&motorPAP1, 1, stepDelay, direccion, 1);
        DriverPAP_moveSteps(&motorPAP2, 1, stepDelay, direccion, 1);
        conta++;
    }
    setPinIO(motorPAP1._enable, NOKEEP);
    setPinIO(motorPAP2._enable, NOKEEP);
    
}

void __attribute__((interrupt, no_auto_psv))  _U1RXInterrupt(void)
{
    if ((U1STAbits.FERR==0) && (U1STAbits.PERR==0)){
     addElement(U1RXREG); // Read Data if there is no parity or framing
    }
    IFS0bits.U1RXIF = 0; // clear TX interrupt flag
}