#include "LedController.h"

LedController::LedController(uint8_t redPin, uint8_t greenPin)
    : _redPin(redPin), _greenPin(greenPin) {}

void LedController::begin()
{
    pinMode(_redPin, OUTPUT);
    pinMode(_greenPin, OUTPUT);
    setIdle();
}

void LedController::setIdle()
{
    digitalWrite(_greenPin, LOW);
    digitalWrite(_redPin, HIGH);
}

void LedController::gateActivated()
{
    digitalWrite(_redPin, LOW);
    blinkGreen(3000); // Kedip 3 detik
    setIdle();
}

void LedController::blinkGreen(int durationMs)
{
    int elapsed = 0;
    const int interval = 250; // ms
    while (elapsed < durationMs)
    {
        digitalWrite(_greenPin, HIGH);
        delay(interval / 2);
        digitalWrite(_greenPin, LOW);
        delay(interval / 2);
        elapsed += interval;
    }
}