#include "wildling.h"
#include <Servo.h>

static const Servo tiltServo;

void initServo()
{
    tiltServo.attach(SERVO_PIN);
}

void updateServo(const SensorData &sensors) {

    tiltServo.write(sensors.angle);
    delay(15);
}