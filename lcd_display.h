#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include <Arduino.h>
#include "config.h"

void initLCD();
void updateLCD(float moisturePercent, float tempC, float humidityPercent);
void lcdShowStatus(const char* line1, const char* line2);

#endif