// arduino
#include <Arduino.h>

#ifndef GATESERVER_H
#define GATESERVER_H

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include "LcdDisplay.h"
#include "LedController.h"
#include "Buzzer.h"
#include "UltrasonicSensor.h"
#include <vector>
#include "WhitelistManager.h"
#include "StepperGate.h"

class GateServer
{
private:
    const char *ssid;
    const char *password;
    const char *hostname;

    LcdDisplay *lcd;
    LedController *led;
    Buzzer *buzzer;
    StepperGate *stepper; // Tambahkan pointer ke StepperGate
    WebServer server;
    UltrasonicSensor *sensorFront;

    String lastNama = "";
    unsigned long lastTriggerTime = 0;
    const unsigned long debounceDuration = 5000; // 5 detik
    // Daftar UID yang diizinkan
    std::vector<String> whitelistUIDs;
    // EEPROM untuk menyimpan whitelist
    WhitelistManager *wl;
    String adminPassword;

    void handleRoot();
    void handleNotFound();
    void handleGateOn();
    void addUID(const String &uid);
    void handleAddUID();
    void handleGetUIDs();
    void handleDeleteUID();
    bool checkAuth();

    void setupRoutes();

public:
    GateServer(const char *ssid, const char *password, const char *hostname,
               LcdDisplay *lcd, LedController *led, Buzzer *buzzer, StepperGate *stepper,
               UltrasonicSensor *sensorFront, WhitelistManager *wl,
               const String &adminPassword = "admin123");
    void begin();
    void handleClient();
    bool isWhitelisted(const String &uid);
};
#endif
