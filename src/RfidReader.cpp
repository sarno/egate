#include "RfidReader.h"

RfidReader::RfidReader(uint8_t ssPin, uint8_t rstPin)
    : mfrc522(ssPin, rstPin) {}

void RfidReader::begin()
{
    SPI.begin();
    mfrc522.PCD_Init();
    Serial.println("RFID Reader siap");
}

bool RfidReader::checkCard()
{
    if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial())
    {
        return false;
    }

    String uid = getUID();
    if (uid != lastUID)
    {
        lastUID = uid;
        return true;
    }

    return false;
}

String RfidReader::getUID()
{
    String uid = "";
    for (byte i = 0; i < mfrc522.uid.size; i++)
    {
        uid += String(mfrc522.uid.uidByte[i], HEX);
    }
    lastUID = uid;
    return lastUID;
}
