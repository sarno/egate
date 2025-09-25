#ifndef STEPPERGATE_H
#define STEPPERGATE_H
#include <Arduino.h>
#include <AccelStepper.h>
#include "UltrasonicSensor.h"

class StepperGate
{
private:
    AccelStepper stepper;
    bool opened = false;

    UltrasonicSensor *sensorFront = nullptr;
    UltrasonicSensor *sensorBack = nullptr;

    unsigned long lastOpenTime = 0;
    bool waitingToClose = false;

    void closeGate();

public:
    StepperGate(uint8_t in1, uint8_t in2, uint8_t in3, uint8_t in4);
    void begin();
    void openGate(); // buka 90 derajat

    void attachSensors(UltrasonicSensor *front, UltrasonicSensor *back);
    void update(); // dipanggil di loop()
};

#endif