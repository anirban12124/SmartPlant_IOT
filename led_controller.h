#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H

#include <Arduino.h>
#include "config.h"

void initLEDs();
void updateLEDs(float soilMoisturePercent);
void setLED(int pin, bool state);
void allLEDsOff();

#endif