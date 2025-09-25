#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>

class Buzzer
{
private:
    uint8_t _pin;
    bool _activeHigh;
    void on();
    void off();

public:
    Buzzer(uint8_t pin, bool activeHigh = true);
    void begin();
    void beep(int durationMs);
    void beepPattern(int times, int intervalMs);
};

#endif