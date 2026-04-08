#ifndef CONFIG_H
#define CONFIG_H

// =====================================================================
//  WIFI CREDENTIALS
// =====================================================================
#define WIFI_SSID          "P7F-2G"
#define WIFI_PASSWORD      "iiitbbsr"

// =====================================================================
//  TELEGRAM BOT
// =====================================================================
#define TELEGRAM_BOT_TOKEN ""
//  Examples:
//    Railway  → "your-app-production.up.railway.app"
//    Render   → "your-app.onrender.com"
//    Fly.io   → "your-app.fly.dev"
//    Local    → "192.168.1.100"
// =====================================================================
#define WS_HOST            "plant-monitor-backend-wq3b.onrender.com"
#define WS_PORT            443          // 443 for WSS (secure), 80 for WS
#define WS_PATH            "/ws/esp32"
#define USE_SSL            true         // true for wss://, false for ws://

// =====================================================================
//  PIN DEFINITIONS — SENSORS
// =====================================================================
#define DHT_PIN            4            // DHT22 data pin
#define DHT_TYPE           DHT22        // DHT11 or DHT22
#define SOIL_AOUT_PIN      34           // ADC1 channel — MUST be ADC1 for WiFi

// =====================================================================
//  PIN DEFINITIONS — I2C LCD (16x2)
// =====================================================================
#define LCD_SDA_PIN        21           // Default ESP32 I2C SDA
#define LCD_SCL_PIN        22           // Default ESP32 I2C SCL
#define LCD_I2C_ADDR       0x27         // Common: 0x27 or 0x3F — run I2C scanner if unsure
#define LCD_COLS           16
#define LCD_ROWS           2

// =====================================================================
//  PIN DEFINITIONS — LEDs
// =====================================================================
#define LED_GREEN_PIN      25           // Good condition
#define LED_YELLOW_PIN     26           // Moderate condition
#define LED_RED_PIN        27           // Severe / critical condition

// =====================================================================
//  SOIL MOISTURE CALIBRATION
//  ------------------------------------------------------------------
//  Capacitive soil sensor outputs HIGHER voltage when DRY and
//  LOWER voltage when WET. The ESP32 ADC reads 0–4095.
//
//  How to calibrate:
//    1. Hold sensor in open air → note the reading (that's AIR_VALUE)
//    2. Submerge sensor in water → note the reading (that's WATER_VALUE)
//    3. Replace the defaults below with YOUR readings.
// =====================================================================
#define SOIL_AIR_VALUE     3500         // Raw ADC when sensor is in dry air
#define SOIL_WATER_VALUE   1200         // Raw ADC when sensor is submerged in water

// =====================================================================
//  PLANT HEALTH THRESHOLDS (in percentage 0–100)
//  ------------------------------------------------------------------
//  These control which LED lights up.
//    moisture >= GOOD_THRESHOLD      → GREEN
//    moisture >= MODERATE_THRESHOLD   → YELLOW
//    moisture <  MODERATE_THRESHOLD   → RED
// =====================================================================
#define GOOD_THRESHOLD     60           // 60% and above → green
#define MODERATE_THRESHOLD 30           // 30–59% → yellow, below 30% → red

// =====================================================================
//  TIMING
// =====================================================================
#define SENSOR_READ_INTERVAL   5000     // Milliseconds between sensor reads
#define WS_RECONNECT_INTERVAL  5000     // Milliseconds between reconnect attempts
#define WIFI_CONNECT_TIMEOUT   20000    // Max ms to wait for WiFi before reboot

// =====================================================================
//  DEBUG
// =====================================================================
#define SERIAL_BAUD        115200
#define PM_DEBUG        true         // Set false to silence Serial output

#endif // CONFIG_H