
#include "wildling.h"

void updateBehavior(const SensorData &sensors)
{
    if (sensors.distance < 18)
        Serial.println("OBJECT DETECTED");
    
    updateMotor(sensors);

}
