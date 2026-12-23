
#include "wildling.h"

void initMotor()
{
    pinMode(MOTOR_EN, OUTPUT);
    pinMode(MOTOR_IN1, OUTPUT);
    pinMode(MOTOR_IN2, OUTPUT);

    stopMotor();
}

void stopMotor()
{
    analogWrite(MOTOR_EN, 0);

    digitalWrite(MOTOR_IN1, LOW);
    digitalWrite(MOTOR_IN2, LOW);
}
