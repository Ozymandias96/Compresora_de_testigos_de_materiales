#include "driverPAP.h"
void DriverPAP_begin(DriverPAP *handle, pinIO pinEnable, pinIO pinDir, pinIO pinStep){
    handle->_enable = pinEnable;
    handle->_dir = pinDir;
    handle->_step = pinStep;
    
    configPinIO(handle->_enable, 0);
    configPinIO(handle->_dir, 0);
    configPinIO(handle->_step, 0);
    
    setPinIO(handle->_enable, 1);
    setPinIO(handle->_dir, 0);
    setPinIO(handle->_step, 0);
}

void DriverPAP_keep(DriverPAP *handle, uint8_t keep){
    setPinIO(handle->_enable, keep);
}

void DriverPAP_moveSteps(DriverPAP *handle, uint8_t keep, uint16_t delayUs, 
        uint8_t dir, uint32_t steps){
    uint32_t i = 0;
    
    setPinIO(handle->_dir, dir);
    setPinIO(handle->_enable, KEEP);
    while(i < steps){
        setPinIO(handle->_step, 1);
        __delay_us(delayUs);
        setPinIO(handle->_step, 0);
        __delay_us(delayUs);
        i++;
    }
    setPinIO(handle->_enable, keep);
}

void DriverPAP_moveMicroM(DriverPAP *handle, uint8_t keep, uint16_t delayUs, 
             uint8_t dir,uint16_t stepsPerMicroM, uint16_t microMeters){
    uint32_t steps = stepsPerMicroM * microMeters;
    DriverPAP_moveSteps(handle, keep, delayUs, dir, steps);
}

void DriverPAP_moveMilliM(DriverPAP *handle, uint8_t keep, uint16_t delayUs, 
             uint8_t dir,uint16_t stepsPerMilliM, uint16_t milliMeters){
    uint32_t steps = stepsPerMilliM * milliMeters;
    DriverPAP_moveSteps(handle, keep, delayUs, dir, steps);
}