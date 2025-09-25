#ifndef LCDDISPLAY_H
#define LCDDISPLAY_H

#include <LiquidCrystal_I2C.h>
#include <Arduino.h>

class LcdDisplay
{
private:
    LiquidCrystal_I2C lcd;

public:
    LcdDisplay(uint8_t addr = 0x27, uint8_t cols = 16, uint8_t rows = 2);
    void begin();
    void showMessage(const String &line1, const String &line2);
};

#endif