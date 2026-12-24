
#include "wildling.h"

void updateBehavior(const SensorData &sensors)
{
    if (sensors.distance < 18)
    {
        Serial.println("OBJECT DETECTED");
        Serial.print(" | BATTERY: ");
        Serial.print(sensors.batteryVoltage, 2);
        Serial.println(" V");    
    }

    updateMotor(sensors);
    updateServo(sensors);

}
