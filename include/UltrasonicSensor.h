#ifndef ULTRASONICSENSOR_H
#define ULTRASONICSENSOR_H

#include <Arduino.h>

class UltrasonicSensor
{
public:
    UltrasonicSensor(uint8_t trigPin, uint8_t echoPin);
    void begin();
    float readDistanceCM();

private:
    uint8_t _trigPin;
    uint8_t _echoPin;
};

#endif