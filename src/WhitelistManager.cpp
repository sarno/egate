#include "WhitelistManager.h"

void WhitelistManager::begin()
{
    EEPROM.begin(EEPROM_SIZE);
    loadFromEEPROM();
}

void WhitelistManager::saveToEEPROM()
{
    EEPROM.write(0, uidList.size());
    int addr = 1;
    for (const auto &uid : uidList)
    {
        for (size_t i = 0; i < MAX_UID_LENGTH; i++)
        {
            EEPROM.write(addr++, i < uid.length() ? uid[i] : 0);
        }
    }
    EEPROM.commit();
}

void WhitelistManager::loadFromEEPROM()
{
    uidList.clear();
    uint8_t count = EEPROM.read(0);
    int addr = 1;
    for (uint8_t i = 0; i < count && i < MAX_UID_COUNT; i++)
    {
        char buffer[MAX_UID_LENGTH + 1];
        for (int j = 0; j < MAX_UID_LENGTH; j++)
        {
            buffer[j] = EEPROM.read(addr++);
        }
        buffer[MAX_UID_LENGTH] = '\0';
        uidList.push_back(String(buffer));
    }
}

bool WhitelistManager::addUID(const String &uid)
{
    if (isWhitelisted(uid) || uidList.size() >= MAX_UID_COUNT)
        return false;
    uidList.push_back(uid);
    saveToEEPROM();
    return true;
}

bool WhitelistManager::removeUID(uint8_t index)
{
    if (index >= uidList.size())
        return false;
    uidList.erase(uidList.begin() + index);
    saveToEEPROM();
    return true;
}

std::vector<String> WhitelistManager::getUIDs()
{
    return uidList;
}

bool WhitelistManager::isWhitelisted(const String &uid)
{
    for (auto &item : uidList)
    {
        if (item == uid)
            return true;
    }
    return false;
}
