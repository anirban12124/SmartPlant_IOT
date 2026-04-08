#include "sensor_reader.h"
#include <DHT.h>

// ── Failsafe: guarantee PM_DEBUG exists ─────────────────────────
#ifndef PM_DEBUG
#define PM_DEBUG false
#endif

static DHT dht(DHT_PIN, DHT_TYPE);
static float lastTemp = 0.0;
static float lastHum  = 0.0;

void initSensors() {
    dht.begin();
    pinMode(SOIL_AOUT_PIN, INPUT);
    delay(2000);

    if (PM_DEBUG) {
        Serial.println("[SENSOR] DHT22 initialized on pin " + String(DHT_PIN));
        Serial.println("[SENSOR] Soil moisture on pin " + String(SOIL_AOUT_PIN));
    }
}

float readTemperature() {
    float t = dht.readTemperature();
    if (isnan(t)) {
        if (PM_DEBUG) Serial.println("[SENSOR] DHT temp read failed, using last value");
        return lastTemp;
    }
    lastTemp = t;
    return t;
}

float readHumidity() {
    float h = dht.readHumidity();
    if (isnan(h)) {
        if (PM_DEBUG) Serial.println("[SENSOR] DHT humidity read failed, using last value");
        return lastHum;
    }
    lastHum = h;
    return h;
}

int readSoilRaw() {
    const int NUM_SAMPLES = 5;
    int samples[NUM_SAMPLES];

    for (int i = 0; i < NUM_SAMPLES; i++) {
        samples[i] = analogRead(SOIL_AOUT_PIN);
        delayMicroseconds(100);
    }

    for (int i = 1; i < NUM_SAMPLES; i++) {
        int key = samples[i];
        int j = i - 1;
        while (j >= 0 && samples[j] > key) {
            samples[j + 1] = samples[j];
            j--;
        }
        samples[j + 1] = key;
    }

    return samples[NUM_SAMPLES / 2];
}

float soilToPercent(int raw) {
    float pct = map(raw, SOIL_AIR_VALUE, SOIL_WATER_VALUE, 0, 100);
    if (pct < 0.0)   pct = 0.0;
    if (pct > 100.0)  pct = 100.0;
    return pct;
}

String buildSensorJSON() {
    float temp    = readTemperature();
    float hum     = readHumidity();
    int   soilRaw = readSoilRaw();
    float soilPct = soilToPercent(soilRaw);

    String json = "{";
    json += "\"temperature\":" + String(temp, 1) + ",";
    json += "\"humidity\":"    + String(hum, 1)  + ",";
    json += "\"soil_moisture\":" + String(soilPct, 1);
    json += "}";

    if (PM_DEBUG) {
        Serial.println("[SENSOR] JSON: " + json);
    }

    return json;
}