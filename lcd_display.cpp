#include "lcd_display.h"
#include <Wire.h>
#include <LCD_I2C.h>          // ← CHANGED: was LiquidCrystal_I2C.h

#ifndef PM_DEBUG
#define PM_DEBUG false
#endif

static LCD_I2C lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);   // ← CHANGED: was LiquidCrystal_I2C

void initLCD() {
    // ESP32 uses non-default I2C pins, so we must tell Wire first
    Wire.begin(LCD_SDA_PIN, LCD_SCL_PIN);

    lcd.begin();              // ← CHANGED: was lcd.init()
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("Plant Monitor   ");
    lcd.setCursor(0, 1);
    lcd.print("Booting...      ");

    if (PM_DEBUG) {
        Serial.println("[LCD] Initialized at address 0x"
                       + String(LCD_I2C_ADDR, HEX));
    }
}

void updateLCD(float moisturePercent, float tempC, float humidityPercent) {
    // ── ROW 0: Moisture ─────────────────────────────────────────
    char row0[17];
    char moistStr[6];
    dtostrf(moisturePercent, 4, 1, moistStr);

    snprintf(row0, sizeof(row0), "MOISTURE:%s%%  ", moistStr);
    for (int i = strlen(row0); i < 16; i++) row0[i] = ' ';
    row0[16] = '\0';

    lcd.setCursor(0, 0);
    lcd.print(row0);

    // ── ROW 1: Temperature & Humidity ───────────────────────────
    char row1[17];
    int tempInt = (int)round(tempC);
    int humInt  = (int)round(humidityPercent);

    snprintf(row1, sizeof(row1), "TEM:%d' HUM:%d%%", tempInt, humInt);
    for (int i = strlen(row1); i < 16; i++) row1[i] = ' ';
    row1[16] = '\0';

    lcd.setCursor(0, 1);
    lcd.print(row1);

    if (PM_DEBUG) {
        Serial.println("[LCD] R0: " + String(row0));
        Serial.println("[LCD] R1: " + String(row1));
    }
}

void lcdShowStatus(const char* line1, const char* line2) {
    char buf[17];

    lcd.setCursor(0, 0);
    snprintf(buf, sizeof(buf), "%-16s", line1);
    lcd.print(buf);

    lcd.setCursor(0, 1);
    snprintf(buf, sizeof(buf), "%-16s", line2);
    lcd.print(buf);
}