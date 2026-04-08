#include "telegram_direct.h"
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

#ifndef PM_DEBUG
#define PM_DEBUG false
#endif

static String parseJSONValue(const String& json, const String& key) {
    String searchKey = "\"" + key + "\":";
    int startIndex = json.indexOf(searchKey);
    if (startIndex == -1) return "N/A";

    startIndex += searchKey.length();

    int endIndex = json.indexOf(',', startIndex);
    if (endIndex == -1) endIndex = json.indexOf('}', startIndex);
    if (endIndex == -1) endIndex = json.length();

    String value = json.substring(startIndex, endIndex);
    value.trim();
    return value;
}

void telegramDirectSend(const String& chatId, const String& sensorJSON) {
    if (PM_DEBUG) {
        Serial.println("[TG] Preparing direct send to chat: " + chatId);
        Serial.println("[TG] Raw data: " + sensorJSON);
    }

    String tempStr     = parseJSONValue(sensorJSON, "temperature");
    String humStr      = parseJSONValue(sensorJSON, "humidity");
    String moistureStr = parseJSONValue(sensorJSON, "soil_moisture");

    float moisture = moistureStr.toFloat();
    String statusEmoji;
    String statusLabel;

    if (moisture >= GOOD_THRESHOLD) {
        statusEmoji = "🟢";
        statusLabel = "Good";
    } else if (moisture >= MODERATE_THRESHOLD) {
        statusEmoji = "🟡";
        statusLabel = "Moderate";
    } else {
        statusEmoji = "🔴";
        statusLabel = "Severe";
    }

    String message = "🌱 *Live Plant Data*\n";
    message += "━━━━━━━━━━━━━━━━━\n";
    message += "🌡 *Temperature:* " + tempStr + "°C\n";
    message += "💧 *Humidity:* " + humStr + "%\n";
    message += "🪴 *Soil Moisture:* " + moistureStr + "%\n";
    message += "━━━━━━━━━━━━━━━━━\n";
    message += statusEmoji + " *Status:* " + statusLabel + "\n";
    message += "━━━━━━━━━━━━━━━━━\n";
    message += "📡 _Read directly from ESP32_";

    String url = "https://api.telegram.org/bot";
    url += TELEGRAM_BOT_TOKEN;
    url += "/sendMessage";

    String jsonBody = "{";
    jsonBody += "\"chat_id\":\"" + chatId + "\",";
    jsonBody += "\"parse_mode\":\"Markdown\",";
    jsonBody += "\"text\":\"" + message + "\"";
    jsonBody += "}";

    jsonBody.replace("\n", "\\n");

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    http.begin(client, url);
    http.addHeader("Content-Type", "application/json");

    if (PM_DEBUG) {
        Serial.println("[TG] POST to: " + url);
    }

    int httpCode = http.POST(jsonBody);

    if (httpCode > 0) {
        if (PM_DEBUG) {
            Serial.println("[TG] HTTP " + String(httpCode));
        }
        if (httpCode == 200) {
            if (PM_DEBUG) Serial.println("[TG] Message sent successfully!");
        }
    } else {
        if (PM_DEBUG) {
            Serial.println("[TG] POST failed: " + http.errorToString(httpCode));
        }
    }

    http.end();
}