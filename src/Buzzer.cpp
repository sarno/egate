#include "Buzzer.h"

Buzzer::Buzzer(uint8_t pin, bool activeHigh)
    : _pin(pin), _activeHigh(activeHigh) {}

void Buzzer::begin()
{
    pinMode(_pin, OUTPUT);
    off();
}

void Buzzer::on()
{
    digitalWrite(_pin, _activeHigh ? HIGH : LOW);
}

void Buzzer::off()
{
    digitalWrite(_pin, _activeHigh ? LOW : HIGH);
}

void Buzzer::beep(int durationMs)
{
    on();
    delay(durationMs);
    off();
}

void Buzzer::beepPattern(int times, int intervalMs)
{
    for (int i = 0; i < times; i++)
    {
        on();
        delay(intervalMs / 2);
        off();
        delay(intervalMs / 2);
    }
}
