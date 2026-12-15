/* 
 * File:   driverPAP.h
 * Author: David
 *
 * Created on 25 de octubre de 2019, 12:32 AM
 */

#ifndef DRIVERPAP_H
#define	DRIVERPAP_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <xc.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> //Aqui esta para estructuras
#include <string.h>
#include "config.h"
    
#define HORARIO 0
#define ANTIHORARIO 1
#define KEEP 0
#define NOKEEP 1
    
    typedef struct{
        pinIO _enable;
        pinIO _dir;
        pinIO _step;
    }DriverPAP;
    
    void DriverPAP_begin(DriverPAP *handle, pinIO pinEnable, pinIO pinDir, 
            pinIO pinStep);
    void DriverPAP_keep(DriverPAP *handle, uint8_t keep);
    void DriverPAP_moveSteps(DriverPAP *handle, uint8_t keep, uint16_t delayUs, 
            uint8_t dir, uint32_t steps);       //keep = mantener
    void DriverPAP_moveMicroM(DriverPAP *handle, uint8_t keep, uint16_t delayUs, 
             uint8_t dir,uint16_t stepsPerMicroM, uint16_t microMeters);
    void DriverPAP_moveMilliM(DriverPAP *handle, uint8_t keep, uint16_t delayUs, 
             uint8_t dir,uint16_t stepsPerMilliM, uint16_t milliMeters);

#ifdef	__cplusplus
}
#endif

#endif	/* DRIVERPAP_H */

