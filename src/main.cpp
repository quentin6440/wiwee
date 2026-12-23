
#include "wildling.h"

SensorData sensors = {};

unsigned long lastDisplayUpdate = 0;

void setup()
{
    Serial.begin(115200);

    Serial.println();
    Serial.println("================================");
    Serial.println("       WIWEE - MOTOR TEST");
    Serial.println("================================");

    Serial.println("[INIT] Motor...");
    initMotor();

    Serial.println("[INIT] Display...");
    initDisplay();

    Serial.println("[READY] System started!");
    Serial.println("[INFO] Motor activates below 18 cm.");
    Serial.println();
}

void loop()
{
    // 1. Read sensors
    readSensors(sensors);

    // 2. Debug distance
    Serial.print("[SENSOR] Distance: ");
    Serial.print(sensors.distance);
    Serial.println(" cm");

    // 3. Update behavior and motor
    updateBehavior(sensors);

    // 4. Update display periodically
    if (millis() - lastDisplayUpdate >= DISPLAY_INTERVAL)
    {
        lastDisplayUpdate = millis();
        updateDisplay(sensors);
    }

    delay(100);
}

