
#include "wildling.h"
#include <Wire.h>
#include <DFRobot_RGBLCD1602.h>

static DFRobot_RGBLCD1602 lcd(0x60, 16, 2);

void initDisplay()
{
    lcd.init();
    lcd.setRGB(100, 50, 55);
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("WILDLING");

    lcd.setCursor(0, 1);
    lcd.print("SYSTEM ONLINE");
}

void updateDisplay(const SensorData &sensors)
{
    lcd.setCursor(0, 0);
    lcd.print("WILDLING        ");

    lcd.setCursor(0, 1);
    lcd.print("US: ");
    lcd.print(sensors.distance);
    lcd.print("       ");
}
