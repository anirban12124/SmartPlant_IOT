#ifndef TELEGRAM_DIRECT_H
#define TELEGRAM_DIRECT_H

#include <Arduino.h>
#include "config.h"

void telegramDirectSend(const String& chatId, const String& sensorJSON);

#endif