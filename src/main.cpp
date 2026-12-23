
#include "wildling.h"

SensorData sensors = {};

unsigned long lastDisplayUpdate = 0;

void setup()
{
    Serial.begin(115200);

    initHead();
    initMotor();
    initDisplay();
}

void loop()
{
    readSensors(sensors);

    updateHead();

    updateBehavior(sensors);

    if (millis() - lastDisplayUpdate >= DISPLAY_INTERVAL)
    {
        lastDisplayUpdate = millis();
        updateDisplay(sensors);
    }
}
