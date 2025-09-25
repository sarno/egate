#include <Arduino.h>
#include "GateServer.h"
#include "LcdDisplay.h"
#include "LedController.h"
#include "StepperGate.h"
#include "Buzzer.h"
#include "UltrasonicSensor.h"
#include "RfidReader.h"
#include <vector>
#include "WhitelistManager.h"
#include "esp_task_wdt.h"

// Pin LED (pastikan sesuai hardware)
// Pin merah 2, pin hijau 4
#define RED_LED_PIN 16
#define GREEN_LED_PIN 17
// Pin buzzer
#define BUZZER_PIN 18

// Stepper motor pin
#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14

// Pin untuk Ultrasonic Sensor
#define TRIG1 33
#define ECHO1 32
// #define TRIG2 19
#define TRIG2 13
#define ECHO2 35

// rfid reader pin
#define RFID_SS 5
#define RFID_RST 4

const char *ssid = "AUTOGATE";
const char *password = "12345678"; // Minimal 8 karakter
const char *hostname = "gate";     // Jadi http://gate.local

// lcd display pin
// default I2C 21, 22
LcdDisplay lcd(0x27, 16, 2);
LedController led(RED_LED_PIN, GREEN_LED_PIN); // Alamat I2C, kolom, baris
Buzzer buzzer(BUZZER_PIN, true);               // Pin buzzer, aktif tinggi
StepperGate stepper(IN1, IN2, IN3, IN4);       // Inisialisasi stepper motor dengan pin yang sesuai

UltrasonicSensor sensorFront(TRIG1, ECHO1);
UltrasonicSensor sensorBack(TRIG2, ECHO2);

WhitelistManager wl;

GateServer gate(ssid, password, hostname, &lcd, &led, &buzzer, &stepper, &sensorFront, &wl, "admin123");

RfidReader rfid(RFID_SS, RFID_RST);
// Daftar UID yang diizinkan
std::vector<String> whitelistUIDs = {
    "62F47A22", // contoh kartu 1
    "A2B13C4D", // contoh kartu 2
    "12AB34CD"  // dst.
};

void setup()
{
  Serial.begin(115200);

  // Inisialisasi watchdog: timeout = 10 detik
  esp_task_wdt_init(10, true); // true = reset jika tidak di-feed
  esp_task_wdt_add(NULL);      // tambahkan task saat ini (loop task)

  lcd.begin();
  led.begin();
  buzzer.begin();
  stepper.begin();
  stepper.attachSensors(&sensorFront, &sensorBack);
  sensorFront.begin();
  sensorBack.begin();
  rfid.begin();
  wl.begin();
  gate.begin();
}

void loop()
{
  gate.handleClient();
  stepper.update(); // check sensor belakang

  if (rfid.checkCard())
  {
    String uid = rfid.getUID();
    Serial.println("Kartu RFID Terdeteksi: " + uid);

    if (!gate.isWhitelisted(uid))
    {
      Serial.println("UID tidak diizinkan");
      lcd.showMessage("RFID Ditolak", uid);
      buzzer.beepPattern(2, 200);
      return;
    }

    float jarakDepan = sensorFront.readDistanceCM();
    if (jarakDepan > 0 && jarakDepan < 30.0)
    {
      lcd.showMessage("RFID: " + uid, "Akses Disetujui");
      buzzer.beepPattern(3, 300);
      led.gateActivated();
      stepper.openGate();
    }
    else
    {
      Serial.println("Tidak ada orang di depan. Akses ditunda.");
    }
  }
  // Feed WDT di akhir loop
  esp_task_wdt_reset();
}

bool isWhitelisted(const String &uid)
{
  for (const auto &allowed : whitelistUIDs)
  {
    if (uid == allowed)
      return true;
  }
  return false;
}
