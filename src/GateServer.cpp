#include <ArduinoJson.h>
#include "GateServer.h"
#include "LcdDisplay.h"
#include "LedController.h"
#include "Buzzer.h"
#include "StepperGate.h"

GateServer::GateServer(const char *ssid, const char *password, const char *hostname, LcdDisplay *lcd,
                       LedController *led, Buzzer *buzzer, StepperGate *stepper, UltrasonicSensor *sensorFront, WhitelistManager *wl, const String &adminPassword)
    : ssid(ssid), password(password), hostname(hostname), server(80), lcd(lcd), led(led), buzzer(buzzer), stepper(stepper), sensorFront(sensorFront) {}

void GateServer::begin()
{
    Serial.begin(115200);
    WiFi.softAP(ssid, password);
    IPAddress IP = WiFi.softAPIP();

    Serial.println("ESP32 Access Point aktif.");
    Serial.print("IP address: ");
    Serial.println(IP);

    if (MDNS.begin(hostname))
    {
        Serial.println("mDNS responder aktif");
        MDNS.addService("http", "tcp", 80);
    }
    else
    {
        Serial.println("Error memulai mDNS");
    }

    setupRoutes();
    server.begin();
    Serial.println("Web server aktif di port 80");
    Serial.println("Akses melalui http://" + String(hostname) + ".local");
}

void GateServer::handleClient()
{
    server.handleClient();
}

void GateServer::handleRoot()
{
    server.send(200, "text/html", "<h1>Selamat datang di BPVP Surakarta</h1><p>ini adalah elektronik gate</p>");
}

void GateServer::handleNotFound()
{
    server.send(404, "text/plain", "Halaman tidak ditemukan");
}

bool GateServer::isWhitelisted(const String &uid)
{
    for (const auto &item : whitelistUIDs)
    {
        if (item == uid)
            return true;
    }
    return false;
}

void GateServer::addUID(const String &uid)
{
    if (!isWhitelisted(uid))
    {
        whitelistUIDs.push_back(uid);
        Serial.println("UID berhasil ditambahkan: " + uid);
    }
}

// void GateServer::handleAddUID()
// {
//     if (server.method() != HTTP_POST)
//     {
//         server.send(405, "text/plain", "Gunakan metode POST");
//         return;
//     }

//     if (!server.hasArg("plain"))
//     {
//         server.send(400, "text/plain", "Body kosong");
//         return;
//     }

//     String body = server.arg("plain");
//     StaticJsonDocument<128> doc;
//     DeserializationError error = deserializeJson(doc, body);

//     if (error)
//     {
//         server.send(400, "application/json", "{\"error\":\"JSON tidak valid\"}");
//         return;
//     }

//     String uid = doc["uid"] | "";

//     if (uid == "")
//     {
//         server.send(400, "application/json", "{\"error\":\"UID kosong\"}");
//         return;
//     }

//     uid.toUpperCase();
//     addUID(uid);

//     server.send(200, "application/json", "{\"message\":\"UID berhasil ditambahkan: " + uid + "\"}");
// }

void GateServer::handleGateOn()
{

    if (server.method() != HTTP_POST)
    {
        server.send(405, "text/plain", "Hanya menerima POST");
        return;
    }

    if (!server.hasArg("plain"))
    {
        server.send(400, "text/plain", "Data JSON tidak ditemukan");
        return;
    }

    String body = server.arg("plain");

    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, body);

    if (error)
    {
        server.send(400, "application/json", "{\"error\":\"JSON tidak valid\"}");
        return;
    }

    String nama = doc["nama"] | "-";
    String jamMasuk = doc["jam_masuk"] | "-";
    String status = doc["status"] | "-";

    unsigned long currentTime = millis();

    // ✅ Cegah trigger berulang dalam 5 detik untuk nama yang sama
    if (nama == lastNama && (currentTime - lastTriggerTime) < debounceDuration)
    {
        server.send(200, "application/json", "{\"message\":\"Gate sudah dibuka baru saja untuk " + nama + "\"}");
        Serial.println("Permintaan duplikat ditolak (debounce)");
        return;
    }

    float jarakDepan = sensorFront->readDistanceCM();
    Serial.print("Jarak sensor depan: ");
    Serial.println(jarakDepan);

    if (jarakDepan > 0 && jarakDepan < 30.0)
    {
        // ✅ Hanya aktifkan LCD, LED, buzzer kalau ada orang
        lcd->showMessage("Nama: " + nama, status + " - " + jamMasuk);
        buzzer->beepPattern(6, 500);
        led->gateActivated();
        stepper->openGate();

        // Simpan waktu dan nama terakhir
        lastNama = nama;
        lastTriggerTime = currentTime;

        server.send(200, "application/json", "{\"message\":\"Gate dibuka untuk " + nama + "\"}");
    }
    else
    {
        server.send(200, "application/json", "{\"message\":\"Tidak ada orang di depan gate. Gate tidak dibuka.\"}");
    }

    Serial.println("=== GATE ON ===");
    Serial.println("Nama: " + nama);
    Serial.println("Jam Masuk: " + jamMasuk);
    Serial.println("Status: " + status);
    Serial.println("================");

    server.send(200, "application/json", "{\"message\":\"Gate diaktifkan untuk " + nama + "\"}");
}

bool GateServer::checkAuth()
{
    String token = server.header("X-Admin-Token");
    return token == adminPassword;
}

void GateServer::handleAddUID()
{
    if (!checkAuth())
    {
        server.send(401, "application/json", "{\"error\":\"Unauthorized\"}");
        return;
    }

    String body = server.arg("plain");
    StaticJsonDocument<128> doc;
    deserializeJson(doc, body);
    String uid = doc["uid"] | "";

    if (uid == "")
    {
        server.send(400, "application/json", "{\"error\":\"UID kosong\"}");
        return;
    }

    uid.toUpperCase();
    if (wl->addUID(uid))
    {
        server.send(200, "application/json", "{\"message\":\"UID ditambahkan\"}");
    }
    else
    {
        server.send(409, "application/json", "{\"error\":\"UID duplikat atau penuh\"}");
    }
}

void GateServer::handleGetUIDs()
{
    if (!checkAuth())
    {
        server.send(401, "application/json", "{\"error\":\"Unauthorized\"}");
        return;
    }

    StaticJsonDocument<512> doc;
    JsonArray arr = doc.createNestedArray("uids");
    for (const auto &uid : wl->getUIDs())
    {
        arr.add(uid);
    }
    String response;
    serializeJson(doc, response);
    server.send(200, "application/json", response);
}

void GateServer::handleDeleteUID()
{
    if (!checkAuth())
    {
        server.send(401, "application/json", "{\"error\":\"Unauthorized\"}");
        return;
    }

    String path = server.uri(); // /uid/3
    int index = path.substring(path.lastIndexOf("/") + 1).toInt();

    if (wl->removeUID(index))
    {
        server.send(200, "application/json", "{\"message\":\"UID dihapus\"}");
    }
    else
    {
        server.send(404, "application/json", "{\"error\":\"Index tidak ditemukan\"}");
    }
}

void GateServer::setupRoutes()
{
    server.on("/", std::bind(&GateServer::handleRoot, this));
    server.onNotFound(std::bind(&GateServer::handleNotFound, this));
    server.on("/gate-on", HTTP_POST, std::bind(&GateServer::handleGateOn, this));
    server.on("/add-uid", HTTP_POST, std::bind(&GateServer::handleAddUID, this));
    server.on("/add-uid", HTTP_POST, std::bind(&GateServer::handleAddUID, this));
    server.on("/uids", HTTP_GET, std::bind(&GateServer::handleGetUIDs, this));
    server.on("/uid/", HTTP_DELETE, std::bind(&GateServer::handleDeleteUID, this)); // match wildcard
}
