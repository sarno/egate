#ifndef LEDCONTROLLER_H
#define LEDCONTROLLER_H

#include <Arduino.h>

class LedController
{
private:
    uint8_t _redPin;
    uint8_t _greenPin;

    void turnOnRed();
    void blinkGreen(int durationMs);

public:
    LedController(uint8_t redPin, uint8_t greenPin);
    void begin();
    void setIdle();
    void gateActivated();
};

#endif