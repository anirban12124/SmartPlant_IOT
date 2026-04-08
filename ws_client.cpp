#include "ws_client.h"
#include "sensor_reader.h"
#include "telegram_direct.h"
#include <WebSocketsClient.h>

#ifndef PM_DEBUG
#define PM_DEBUG false
#endif

static WebSocketsClient webSocket;
static bool wsConnected = false;

static void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);

void initWebSocket() {
    if (PM_DEBUG) {
        Serial.println("[WS] Connecting to " + String(WS_HOST)
                     + ":" + String(WS_PORT) + String(WS_PATH));
    }

    webSocket.onEvent(webSocketEvent);
    webSocket.setReconnectInterval(WS_RECONNECT_INTERVAL);
    webSocket.enableHeartbeat(15000, 3000, 2);

    #if USE_SSL
        webSocket.beginSSL(WS_HOST, WS_PORT, WS_PATH,"", "");
    #else
        webSocket.begin(WS_HOST, WS_PORT, WS_PATH);
    #endif
}

void wsLoop() {
    webSocket.loop();
}

void wsSend(String message) {
    if (wsConnected) {
        webSocket.sendTXT(message);
        if (PM_DEBUG) Serial.println("[WS] Sent: " + message);
    } else {
        if (PM_DEBUG) Serial.println("[WS] Cannot send — not connected");
    }
}

bool isWsConnected() {
    return wsConnected;
}

static void webSocketEvent(WStype_t type, uint8_t* payload, size_t length) {
    switch (type) {

        case WStype_DISCONNECTED: {
            wsConnected = false;
            if (PM_DEBUG) Serial.println("[WS] Disconnected from backend");
            break;
        }

        case WStype_CONNECTED: {
            wsConnected = true;
            if (PM_DEBUG) {
                Serial.print("[WS] Connected to: ");
                Serial.println((char*)payload);
            }

            String hello = "{\"type\":\"ESP32_HELLO\",\"status\":\"online\"}";
            webSocket.sendTXT(hello);
            break;
        }

        case WStype_TEXT: {
            String message = String((char*)payload);

            if (PM_DEBUG) Serial.println("[WS] Received: " + message);

            if (message == "COMMAND:GATHER_DATA") {
                if (PM_DEBUG) Serial.println("[WS] Executing GATHER_DATA");
                String sensorJSON = buildSensorJSON();
                wsSend(sensorJSON);
            }
            else if (message.startsWith("COMMAND:SEND_DATA:")) {
                String chatId = message.substring(strlen("COMMAND:SEND_DATA:"));
                chatId.trim();
                if (PM_DEBUG) Serial.println("[WS] Executing SEND_DATA for chat: " + chatId);
                String sensorJSON = buildSensorJSON();
                telegramDirectSend(chatId, sensorJSON);
            }
            else {
                if (PM_DEBUG) Serial.println("[WS] Unknown message: " + message);
            }
            break;
        }

        case WStype_BIN:
        case WStype_PING:
        case WStype_PONG:
        case WStype_ERROR:
        case WStype_FRAGMENT_TEXT_START:
        case WStype_FRAGMENT_BIN_START:
        case WStype_FRAGMENT:
        case WStype_FRAGMENT_FIN:
            break;
    }
}