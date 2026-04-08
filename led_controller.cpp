#include "led_controller.h"

#ifndef PM_DEBUG
#define PM_DEBUG false
#endif

void initLEDs() {
    pinMode(LED_GREEN_PIN,  OUTPUT);
    pinMode(LED_YELLOW_PIN, OUTPUT);
    pinMode(LED_RED_PIN,    OUTPUT);

    allLEDsOff();

    digitalWrite(LED_GREEN_PIN, HIGH);
    delay(250);
    digitalWrite(LED_GREEN_PIN, LOW);

    digitalWrite(LED_YELLOW_PIN, HIGH);
    delay(250);
    digitalWrite(LED_YELLOW_PIN, LOW);

    digitalWrite(LED_RED_PIN, HIGH);
    delay(250);
    digitalWrite(LED_RED_PIN, LOW);

    if (PM_DEBUG) {
        Serial.println("[LED] Initialized — G:" + String(LED_GREEN_PIN)
                     + " Y:" + String(LED_YELLOW_PIN)
                     + " R:" + String(LED_RED_PIN));
    }
}

void updateLEDs(float soilMoisturePercent) {
    if (soilMoisturePercent >= GOOD_THRESHOLD) {
        digitalWrite(LED_GREEN_PIN,  HIGH);
        digitalWrite(LED_YELLOW_PIN, LOW);
        digitalWrite(LED_RED_PIN,    LOW);
        if (PM_DEBUG) Serial.println("[LED] GREEN — Good");

    } else if (soilMoisturePercent >= MODERATE_THRESHOLD) {
        digitalWrite(LED_GREEN_PIN,  LOW);
        digitalWrite(LED_YELLOW_PIN, HIGH);
        digitalWrite(LED_RED_PIN,    LOW);
        if (PM_DEBUG) Serial.println("[LED] YELLOW — Moderate");

    } else {
        digitalWrite(LED_GREEN_PIN,  LOW);
        digitalWrite(LED_YELLOW_PIN, LOW);
        digitalWrite(LED_RED_PIN,    HIGH);
        if (PM_DEBUG) Serial.println("[LED] RED — Severe");
    }
}

void setLED(int pin, bool state) {
    digitalWrite(pin, state ? HIGH : LOW);
}

void allLEDsOff() {
    digitalWrite(LED_GREEN_PIN,  LOW);
    digitalWrite(LED_YELLOW_PIN, LOW);
    digitalWrite(LED_RED_PIN,    LOW);
}