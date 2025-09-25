#ifndef WHITELIST_MANAGER_H
#define WHITELIST_MANAGER_H

#include <Arduino.h>
#include <EEPROM.h>
#include <vector>

#define EEPROM_SIZE 512
#define MAX_UID_LENGTH 10
#define MAX_UID_COUNT 20

class WhitelistManager
{
public:
    void begin();
    bool addUID(const String &uid);
    bool removeUID(uint8_t index);
    std::vector<String> getUIDs();
    bool isWhitelisted(const String &uid);

private:
    void saveToEEPROM();
    void loadFromEEPROM();
    std::vector<String> uidList;
};

#endif
