
#include "wildling.h"

// ==========================================
// MOTOR INITIALIZATION
// ==========================================

void initMotor()
{
    pinMode(MOTOR_PIN, OUTPUT);

    pinMode(MOTOR_EN, OUTPUT);
    pinMode(MOTOR_IN1, OUTPUT);
    pinMode(MOTOR_IN2, OUTPUT);

    stopMotor();
}

// ==========================================
// MOTOR CONTROL
// ==========================================

void stopMotor()
{
    analogWrite(MOTOR_PIN, 0);

    // L293DNE motor
    analogWrite(MOTOR_EN, 0);
    digitalWrite(MOTOR_IN1, LOW);
    digitalWrite(MOTOR_IN2, LOW);
}

void updateMotor(const SensorData &sensors)
{
    if (sensors.distance > 0 &&
        sensors.distance < OBSTACLE_THRESHOLD)
    {
        analogWrite(MOTOR_PIN, MOTOR_SPEED);
    // L293DNE motor
        digitalWrite(MOTOR_IN1, HIGH);
        digitalWrite(MOTOR_IN2, LOW);
        analogWrite(MOTOR_EN, MOTOR_SPEED);
    }
    else
    {
        stopMotor();
    }
}
