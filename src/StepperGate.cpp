#include "StepperGate.h"

// 4-pin stepper, mode HALF4WIRE = 8 step per revolution
StepperGate::StepperGate(uint8_t in1, uint8_t in2, uint8_t in3, uint8_t in4)
    : stepper(AccelStepper::HALF4WIRE, in1, in3, in2, in4) {}

void StepperGate::attachSensors(UltrasonicSensor *front, UltrasonicSensor *back)
{
    sensorFront = front;
    sensorBack = back;
}

void StepperGate::begin()
{
    stepper.setMaxSpeed(500.0);
    stepper.setAcceleration(100.0);
    stepper.setSpeed(300);
}

void StepperGate::openGate()
{
    if (opened || sensorFront == nullptr)
        return;

    float jarakDepan = sensorFront->readDistanceCM();
    Serial.print("Jarak Sensor Depan: ");
    Serial.println(jarakDepan);

    if (jarakDepan > 0 && jarakDepan < 30.0)
    {
        stepper.move(512); // buka 90°
        while (stepper.distanceToGo() != 0)
        {
            stepper.run();
        }
        opened = true;
        waitingToClose = true;
        lastOpenTime = millis();
    }
    else
    {
        Serial.println("Tidak ada orang di depan gate. Gate tidak dibuka.");
    }
}

void StepperGate::closeGate()
{
    stepper.move(-512); // tutup 90°
    while (stepper.distanceToGo() != 0)
    {
        stepper.run();
    }
    opened = false;
    waitingToClose = false;
    Serial.println("Gate ditutup.");
}

void StepperGate::update()
{
    if (waitingToClose && sensorBack != nullptr)
    {
        float jarakBelakang = sensorBack->readDistanceCM();
        Serial.print("Jarak Sensor Belakang: ");
        Serial.println(jarakBelakang);

        if (jarakBelakang > 50.0 && (millis() - lastOpenTime > 2000))
        {
            closeGate();
        }
    }
}
