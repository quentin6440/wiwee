
#include "wildling.h"
#include <Servo.h>

static Servo radarServo;

static int radarAngle = RADAR_MIN;
static int radarDirection = RADAR_STEP;

void initHead()
{
    radarServo.attach(SERVO_PIN);
    radarServo.write(radarAngle);
}

void updateHead()
{
    radarAngle += radarDirection;

    if (radarAngle >= RADAR_MAX || radarAngle <= RADAR_MIN)
        radarDirection = -radarDirection;

    radarServo.write(radarAngle);
}
