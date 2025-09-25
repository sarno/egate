#include "LcdDisplay.h"

// VCC	3.3V / 5V
// GND	GND
// SDA	GPIO21 (D21)
// SCL	GPIO22 (D22)

LcdDisplay::LcdDisplay(uint8_t addr, uint8_t cols, uint8_t rows)
    : lcd(addr, cols, rows) {}

void LcdDisplay::begin()
{
    lcd.init();
    lcd.backlight();
    lcd.clear();
    lcd.setCursor(0, 0);
}

void LcdDisplay::showMessage(const String &line1, const String &line2)
{
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(line1);
    lcd.setCursor(0, 1);
    lcd.print(line2);
}