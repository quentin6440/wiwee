
#include "Arduino.h"
#include "wildling.h"

void readSensors(SensorData &sensors)
{
    sensors.distance = analogRead(ULTRASONIC_PIN);

        // Battery voltage measurement
    long batteryRawSum = 0;

    for (int i = 0; i < 10; i++)
    {
        batteryRawSum += analogRead(BATTERY_PIN);
    }

    float batteryRaw = batteryRawSum / 10.0;

    float measuredVoltage =
        batteryRaw * (ADC_REFERENCE_VOLTAGE / 1023.0);

    sensors.batteryVoltage =
        measuredVoltage * BATTERY_DIVIDER_RATIO;

    int potVal = analogRead(POT_PIN);

    sensors.angle = map(potVal, 0, 1023, 0, 179);

}
