#include <Arduino.h>

#ifndef RFIDREADER_H
#define RFIDREADER_H

#include <MFRC522.h>
#include <SPI.h>

class RfidReader
{
private:
    MFRC522 mfrc522;
    String lastUID;

public:
    RfidReader(uint8_t ssPin, uint8_t rstPin);
    void begin();
    bool checkCard();
    String getUID();
};

#endif