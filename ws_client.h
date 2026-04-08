#ifndef WS_CLIENT_H
#define WS_CLIENT_H

#include <Arduino.h>
#include "config.h"

void initWebSocket();
void wsLoop();
void wsSend(String message);    // non-const — library requires it
bool isWsConnected();

#endif