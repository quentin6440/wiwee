
#include "wildling.h"

// ==========================================
// MOTOR INITIALIZATION
// ==========================================

void initMotor()
{
    pinMode(MOTOR_PIN, OUTPUT);

    stopMotor();
}

// ==========================================
// MOTOR CONTROL
// ==========================================

void stopMotor()
{
    analogWrite(MOTOR_PIN, 0);
}

void updateMotor(const SensorData &sensors)
{
    if (sensors.distance > 0 &&
        sensors.distance < OBSTACLE_THRESHOLD)
    {
        analogWrite(MOTOR_PIN, MOTOR_SPEED);
    }
    else
    {
        stopMotor();
    }
}
