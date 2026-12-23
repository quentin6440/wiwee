
#include "wildling.h"

void readSensors(SensorData &sensors)
{
    sensors.distance = analogRead(ULTRASONIC_PIN);
}
