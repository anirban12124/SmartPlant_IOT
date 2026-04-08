#include <WiFi.h>
#include "config.h"
#include "sensor_reader.h"
#include "lcd_display.h"
#include "led_controller.h"
#include "ws_client.h"
#include "telegram_direct.h"

static unsigned long lastSensorRead = 0;

void connectToWiFi() {
    if (PM_DEBUG) {
        Serial.println();
        Serial.println("====================================");
        Serial.println("  Smart Plant Monitor — Starting");
        Serial.println("====================================");
        Serial.print("[WIFI] Connecting to: ");
        Serial.println(WIFI_SSID);
    }

    lcdShowStatus("Connecting to", "WiFi...");

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long startAttempt = millis();

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        if (PM_DEBUG) Serial.print(".");

        if (millis() - startAttempt >= WIFI_CONNECT_TIMEOUT) {
            if (PM_DEBUG) {
                Serial.println();
                Serial.println("[WIFI] Connection timeout! Rebooting...");
            }
            lcdShowStatus("WiFi FAILED", "Rebooting...");
            delay(2000);
            ESP.restart();
        }
    }

    if (PM_DEBUG) {
        Serial.println();
        Serial.println("[WIFI] Connected!");
        Serial.print("[WIFI] IP Address: ");
        Serial.println(WiFi.localIP());
        Serial.print("[WIFI] RSSI: ");
        Serial.print(WiFi.RSSI());
        Serial.println(" dBm");
    }

    char ipStr[16];
    WiFi.localIP().toString().toCharArray(ipStr, 16);
    lcdShowStatus("WiFi Connected!", ipStr);
    delay(2000);
}

void setup() {
    Serial.begin(SERIAL_BAUD);
    delay(100);

    initLCD();
    initLEDs();
    initSensors();

    connectToWiFi();

    lcdShowStatus("Connecting to", "Backend...");
    initWebSocket();
    delay(1000);

    lcdShowStatus("System Ready!", "Monitoring...");
    delay(1500);

    if (PM_DEBUG) {
        Serial.println();
        Serial.println("====================================");
        Serial.println("  System Ready — Entering Main Loop");
        Serial.println("====================================");
        Serial.println();
    }

    lastSensorRead = millis() - SENSOR_READ_INTERVAL;
}

void loop() {
    wsLoop();

    unsigned long now = millis();

    if (now - lastSensorRead >= SENSOR_READ_INTERVAL) {
        lastSensorRead = now;

        float temperature  = readTemperature();
        float humidity     = readHumidity();
        int   soilRaw      = readSoilRaw();
        float soilMoisture = soilToPercent(soilRaw);

        updateLCD(soilMoisture, temperature, humidity);
        updateLEDs(soilMoisture);

        if (PM_DEBUG) {
            Serial.println("── Sensor Reading ──────────────────────");
            Serial.printf("  Temperature  : %.1f °C\n", temperature);
            Serial.printf("  Humidity     : %.1f %%\n", humidity);
            Serial.printf("  Soil Raw ADC : %d\n", soilRaw);
            Serial.printf("  Soil Moisture: %.1f %%\n", soilMoisture);
            Serial.printf("  WiFi RSSI    : %d dBm\n", WiFi.RSSI());
            Serial.printf("  WS Connected : %s\n", isWsConnected() ? "YES" : "NO");
            Serial.println("────────────────────────────────────────");
        }
    }

    if (WiFi.status() != WL_CONNECTED) {
        if (PM_DEBUG) Serial.println("[WIFI] Connection lost! Reconnecting...");
        lcdShowStatus("WiFi Lost!", "Reconnecting...");
        connectToWiFi();
        initWebSocket();
    }
}