#ifndef SENSOR_READER_H
#define SENSOR_READER_H

#include <Arduino.h>
#include "config.h"

void  initSensors();
float readTemperature();
float readHumidity();
int   readSoilRaw();
float soilToPercent(int raw);
String buildSensorJSON();

#endif