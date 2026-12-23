
#include "wildling.h"

// ==========================================
// STEPPER SEQUENCE - HALF STEP
// ==========================================

const uint8_t stepSequence[8][4] =
{
    {1, 0, 0, 0},
    {1, 1, 0, 0},
    {0, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 1, 0},
    {0, 0, 1, 1},
    {0, 0, 0, 1},
    {1, 0, 0, 1}
};

// ==========================================
// HEAD STATE
// ==========================================

static long currentPosition = 0;
static long targetPosition = 0;

static int currentStep = 0;

static unsigned long lastStepTime = 0;
static unsigned long lastDebugTime = 0;

// ==========================================
// MOTOR OUTPUT
// ==========================================

static void setStep(int step)
{
    digitalWrite(HEAD_IN1, stepSequence[step][0]);
    digitalWrite(HEAD_IN2, stepSequence[step][1]);
    digitalWrite(HEAD_IN3, stepSequence[step][2]);
    digitalWrite(HEAD_IN4, stepSequence[step][3]);
}

// ==========================================
// INITIALIZATION
// ==========================================

void initHead()
{
    pinMode(HEAD_IN1, OUTPUT);
    pinMode(HEAD_IN2, OUTPUT);
    pinMode(HEAD_IN3, OUTPUT);
    pinMode(HEAD_IN4, OUTPUT);

    pinMode(ROTATION_PIN, INPUT);

    // All coils OFF
    digitalWrite(HEAD_IN1, LOW);
    digitalWrite(HEAD_IN2, LOW);
    digitalWrite(HEAD_IN3, LOW);
    digitalWrite(HEAD_IN4, LOW);

    currentPosition = 0;
    targetPosition = 0;
    currentStep = 0;

    lastStepTime = micros();

    Serial.println("[HEAD] Stepper initialized");
    Serial.println("[HEAD] PAN range: -90 to +90 degrees");
}

// ==========================================
// ROTATION SENSOR
// ==========================================

static int readRotationSensor()
{
    int rawValue = analogRead(ROTATION_PIN);

    int position = map(
        rawValue,
        ROTATION_RAW_MIN,
        ROTATION_RAW_MAX,
        ROTATION_MIN,
        ROTATION_MAX
    );

    position = constrain(
        position,
        ROTATION_MIN,
        ROTATION_MAX
    );

    return position;
}

// ==========================================
// UPDATE HEAD
// ==========================================

void updateHead()
{
    // 1. Read rotation sensor
    int rotationPosition = readRotationSensor();

//    // 2. Convert sensor position into stepper position
 //   targetPosition = map(rotationPosition, ROTATION_MIN, ROTATION_MAX,
 //                        -PAN_LIMIT_HALFSTEPS, PAN_LIMIT_HALFSTEPS);
    // Commande proportionnelle 1:1 :
    // 360 degrés sur le potentiomètre = 360 degrés sur le stepper

    targetPosition = ((long)(rotationPosition - POT_DEGREES_CENTER) *
                      STEPPER_HALFSTEPS_PER_REV) /
                     360;

    // 3. Debug information every 250 ms
    if (millis() - lastDebugTime >= 250)
    {
        lastDebugTime = millis();

        Serial.print("[HEAD] Control: ");
        Serial.print(rotationPosition);

        Serial.print(" | Target: ");
        Serial.print(targetPosition);

        Serial.print(" | Current: ");
        Serial.println(currentPosition);
    }

    // 4. No movement needed
    if (currentPosition == targetPosition)
        return;

    // 5. Respect step timing
    unsigned long now = micros();

    if (now - lastStepTime < HEAD_STEP_INTERVAL_US)
        return;

    lastStepTime = now;

    // 6. Determine direction
    if (targetPosition > currentPosition)
    {
        currentPosition++;
        currentStep = (currentStep + 1) % 8;
    }
    else
    {
        currentPosition--;
        currentStep = (currentStep + 7) % 8;
    }

    // 7. Move one half-step
    setStep(currentStep);
}
