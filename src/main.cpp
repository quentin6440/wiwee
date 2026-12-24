
#include "wildling.h"

SensorData sensors = {};

unsigned long lastDisplayUpdate = 0;

void setup()
{
    Serial.begin(115200);

    Serial.println();
    Serial.println("================================");
    Serial.println("         WIWEE - PAN TEST");
    Serial.println("================================");

    initHead();
    initMotor();
    initServo();
    initDisplay();

    Serial.println("[READY] Manual head control enabled");
}

void loop()
{
    readSensors(sensors);

    // Manual PAN control with rotation sensor
    updateHead();

    // Other behaviors
    updateBehavior(sensors);

    if (millis() - lastDisplayUpdate >= DISPLAY_INTERVAL)
    {
        lastDisplayUpdate = millis();
        updateDisplay(sensors);
    }
}
